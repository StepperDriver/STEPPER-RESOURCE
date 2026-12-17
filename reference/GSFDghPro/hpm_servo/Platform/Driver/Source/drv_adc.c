#include "drv_adc.h"
#include "hal_adc.h"
#include "board.h"
#include "misc_export.h"
#include "misc_config.h"

volatile ATTR_PLACE_AT_NONCACHEABLE_WITH_ALIGNMENT(ADC_SOC_DMA_ADDR_ALIGNMENT) uint32_t adc_buff[2][BOARD_BLDC_ADC_PMT_DMA_SIZE_IN_4BYTES];

#define ADC_AXIS0_BUFF_INDEX 0
#define ADC_AXIS1_BUFF_INDEX 1

//各轴采样通道表(顺序:AIN1,AIN2,VDC,NTC,TTC;全部走序列队列)
static const uint8_t adc_axis0_ch[ADC_AXIS_CH_NUM] = {ADC_AXIS0_AIN1_CH, ADC_AXIS0_AIN2_CH, ADC_AXIS0_VDC_CH, ADC_AXIS0_NTC_CH, ADC_AXIS0_TTC_CH};
static const uint8_t adc_axis1_ch[ADC_AXIS_CH_NUM] = {ADC_AXIS1_AIN1_CH, ADC_AXIS1_AIN2_CH, ADC_AXIS1_VDC_CH, ADC_AXIS1_NTC_CH, ADC_AXIS1_TTC_CH};

//序列槽位->通道表索引:AIN1/AIN2/VDC各连续4槽,NTC/TTC各2槽,共16槽
static const uint8_t adc_slot_ch[ADC_SEQ_LEN] = {0, 0, 0, 0,  1, 1, 1, 1,  2, 2, 2, 2,  3, 3,  4, 4};

//各设备通道->序列缓冲(起始槽,槽长)映射,与adc_slot_ch保持一致
static const drv_adc_blk_t adc_blk_ain[ADC_AXIS_CH_NUM] =
{
	{0, ADC_TRG_LEN},					//通道0:AIN1(槽0~3)
	{ADC_TRG_LEN, ADC_TRG_LEN}			//通道1:AIN2(槽4~7)
};
static const drv_adc_blk_t adc_blk_mon[ADC_AXIS_CH_NUM] =
{
	{2 * ADC_TRG_LEN, ADC_TRG_LEN},		//通道0:VDC(槽8~11)
	{3 * ADC_TRG_LEN, ADC_MON_SHORT_LEN},	//通道1:NTC(槽12~13)
	{3 * ADC_TRG_LEN + ADC_MON_SHORT_LEN, ADC_MON_SHORT_LEN}	//通道2:TTC(槽14~15)
};

static drv_adc_data_t adc_drive_data[] =
{

	{ADC_AXIS0_BASE, (adc16_pmt_dma_data_t *)adc_buff[ADC_AXIS0_BUFF_INDEX], adc_blk_ain, {0}},
    {ADC_AXIS0_BASE, (adc16_pmt_dma_data_t *)adc_buff[ADC_AXIS0_BUFF_INDEX], adc_blk_mon, {0}},
	{ADC_AXIS1_BASE, (adc16_pmt_dma_data_t *)adc_buff[ADC_AXIS1_BUFF_INDEX], adc_blk_ain, {0}},
    {ADC_AXIS1_BASE, (adc16_pmt_dma_data_t *)adc_buff[ADC_AXIS1_BUFF_INDEX], adc_blk_mon, {0}}

};


//每轴"已完成序列轮次"计数(轴0=ADC2,轴1=ADC3;AIN/MON同轴共用,配合SEQ_CMPT轮询)
static volatile uint32_t adc_seq_round[2] = {0, 0};


static hal_adc_t adc_dev[MISC_ARRAY_NUM(adc_drive_data)];

static char *adc_dev_name[MISC_ARRAY_NUM(adc_drive_data)] =
{

	DEV_NAME_ADC_AIN0,
    DEV_NAME_ADC_MON0,
	DEV_NAME_ADC_AIN1,
    DEV_NAME_ADC_MON1

};


static int16_t _read(hal_adc_t * const me, uint32_t channel, int32_t *data);

static hal_adc_ops_t _adc_ops =
{
	.read = _read,

};

static int16_t adc_gpio_init(void)
{
	//axis0
    HPM_IOC->PAD[IOC_PAD_PF19].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ain1
    HPM_IOC->PAD[IOC_PAD_PF17].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ain2
    HPM_IOC->PAD[IOC_PAD_PF20].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//vbus
    HPM_IOC->PAD[IOC_PAD_PF31].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ntc
    HPM_IOC->PAD[IOC_PAD_PF29].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ttc

	//axis1
    HPM_IOC->PAD[IOC_PAD_PF24].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ain1
    HPM_IOC->PAD[IOC_PAD_PF16].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ain2
    HPM_IOC->PAD[IOC_PAD_PF18].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//vbus
    HPM_IOC->PAD[IOC_PAD_PF27].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ntc
    HPM_IOC->PAD[IOC_PAD_PF25].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;	//ttc

    return SERVO_OK;
}


//配置一个轴的序列队列:按adc_slot_ch展开16槽,SEQ DMA独占整块缓冲,每轮16字写满自动回卷覆写
static void adc_seq_config_axis(ADC16_Type *base, const uint8_t *ch, uint32_t dma_addr)
{
	adc16_seq_config_t seq_cfg;
	adc16_dma_config_t dma_cfg;

	for(uint8_t slot = 0; slot < ADC_SEQ_LEN; slot++)
	{
		seq_cfg.queue[slot].ch = ch[adc_slot_ch[slot]];	//槽位->通道索引见adc_slot_ch表
		seq_cfg.queue[slot].seq_int_en = false;
	}

	//CONT_EN=1:一次触发连续转完整16槽(官方例程标准配置);RESTART_EN=0:跑完一轮等下一次触发
	seq_cfg.restart_en = false;
	seq_cfg.cont_en = true;
	seq_cfg.sw_trig_en = false;
	seq_cfg.hw_trig_en = false;	//触发接收由调用方在DMA就绪后统一使能(见drv_adc_init次序说明)
	seq_cfg.seq_len = ADC_SEQ_LEN;
	adc16_set_seq_config(base, &seq_cfg);

	//SEQ DMA长度恰为一轮,写满自动回卷(cycle_bit逐轮0/1翻转)
	dma_cfg.start_addr = (uint32_t *)dma_addr;
	dma_cfg.buff_len_in_4bytes = ADC_SEQ_LEN;
	dma_cfg.stop_en = false;
	dma_cfg.stop_pos = 0;
	adc16_init_seq_dma(base, &dma_cfg);
}



int16_t drv_adc_init(void)
{
	//init clock
	board_init_adc_clock(ADC_AXIS0_BASE, true);
    board_init_adc_clock(ADC_AXIS1_BASE, true);
	adc_gpio_init();

    //Clear the buffer
    for(uint8_t i = 0; i < BOARD_BLDC_ADC_PMT_DMA_SIZE_IN_4BYTES; i++)
    {
        adc_buff[0][i] = 0x00;
        adc_buff[1][i] = 0x00;
    }

	drv_adc_config_t adc_cfg;
	drv_adc_channel_config_t adc_chcfg;
	trgm_output_t trgm_output_cfg;

	//ADC模块基础设置--------------------------------------------------------------------------
	//get the default config
	adc16_get_default_config(&adc_cfg.adc16);
	adc16_get_channel_default_config(&adc_chcfg.adc16_ch);


	//config init adc16 module
	adc_cfg.adc16.res          = adc16_res_12_bits;           //12bits(配合过采样,单次转换14个转换时钟)
	adc_cfg.adc16.conv_mode    = adc16_conv_mode_sequence;    //纯序列拓扑(conv_mode不写入硬件仅作标注)
	adc_cfg.adc16.adc_clk_div  = adc16_clock_divider_3;       //时钟3分频 200MHz/3≈66.7MHz
	adc_cfg.adc16.sel_sync_ahb = true;                        //AHB时钟同步
	adc_cfg.adc16.adc_ahb_en   = true;                        //DMA搬运使能


	//轴0采样
	adc_cfg.adc_base = ADC_AXIS0_BASE;
	adc16_init(adc_cfg.adc_base, &adc_cfg.adc16);

    //轴1采样
	adc_cfg.adc_base = ADC_AXIS1_BASE;
	adc16_init(adc_cfg.adc_base, &adc_cfg.adc16);

	//config init adc16 channel(全通道统一最短采样窗)
	adc_chcfg.adc16_ch.sample_cycle = 1;                     //1 cycle(最短采样窗口)
	adc_chcfg.adc_base = ADC_AXIS0_BASE;

	adc_chcfg.adc16_ch.ch = ADC_AXIS0_AIN1_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

	adc_chcfg.adc16_ch.ch = ADC_AXIS0_AIN2_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

	adc_chcfg.adc16_ch.ch = ADC_AXIS0_VDC_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

    adc_chcfg.adc16_ch.ch = ADC_AXIS0_NTC_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

    adc_chcfg.adc16_ch.ch = ADC_AXIS0_TTC_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

	adc_chcfg.adc_base = ADC_AXIS1_BASE;

	adc_chcfg.adc16_ch.ch = ADC_AXIS1_AIN1_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

	adc_chcfg.adc16_ch.ch = ADC_AXIS1_AIN2_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

	adc_chcfg.adc16_ch.ch = ADC_AXIS1_VDC_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

    adc_chcfg.adc16_ch.ch = ADC_AXIS1_NTC_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

    adc_chcfg.adc16_ch.ch = ADC_AXIS1_TTC_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);


	//事件触发采样设置---------------------------------------------------------------------------
    //将引脚设置为事件输入
    HPM_IOC->PAD[IOC_PAD_PD05].FUNC_CTL = IOC_PD05_FUNC_CTL_TRGM_P_05;

	//初始化次序关键(PD05在MCU复位期间仍在跑:若触发先于DMA就绪打入,会造成SEQ DMA槽位/指针错相或
	//总线abort,即复位后小概率出现数值永久偏移/冻结的根因,已按此序80次复位复测无复发):先配置序列
	//与DMA地址(触发接收关闭)→再使能接收→最后才接通TRGM输出
	adc_seq_config_axis(ADC_AXIS0_BASE, adc_axis0_ch, (uint32_t)adc_buff[ADC_AXIS0_BUFF_INDEX]);
	adc_seq_config_axis(ADC_AXIS1_BASE, adc_axis1_ch, (uint32_t)adc_buff[ADC_AXIS1_BUFF_INDEX]);

	//DMA就绪后才使能序列硬件触发接收
	adc16_seq_enable_hw_trigger(ADC_AXIS0_BASE);
	adc16_seq_enable_hw_trigger(ADC_AXIS1_BASE);

	//最后接通TRGM输出(PD05同沿两路:两轴序列队列各转16槽)
	//config the trigger
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_pulse_at_input_rising_edge;
	trgm_output_cfg.input  = ADC_TRIGMUX_INPUT_0;
	trgm_output_config(ADC_TRGM0, ADC_TRIGMUX_OUTPUT_NUM1, &trgm_output_cfg);
	trgm_output_config(ADC_TRGM0, ADC_TRIGMUX_OUTPUT_NUM2, &trgm_output_cfg);


	//register in device group
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(adc_drive_data); i++)
	{

		hal_adc_register(&adc_dev[i], adc_dev_name[i], &_adc_ops, &adc_drive_data[i]);

	}

	return SERVO_OK;

}
MISC_INIT_DEVICE_EXPORT(drv_adc_init);



static int16_t _read(hal_adc_t * const me, uint32_t channel, int32_t *data)
{

	drv_adc_data_t *m_drv = (drv_adc_data_t *)me->base.driver_data;
	const drv_adc_blk_t *blk = &m_drv->blk[channel];
	uint32_t axis = (m_drv->base == ADC_AXIS0_BASE) ? 0U : 1U;

	//轮询"序列完成"标志(SEQ_CMPT):每完整一轮(一次触发16槽)置1,读后清0,置位型不混叠
	uint32_t st = adc16_get_status_flags(m_drv->base);
	if(ADC16_INT_STS_SEQ_CMPT_GET(st))
	{
		adc16_clear_status_flags(m_drv->base, ADC16_INT_STS_SEQ_CMPT_MASK);
		adc_seq_round[axis]++;
	}

	//只有轮次变化才重新计算(缓存语义,AIN/MON同轴共用轮次计数)
	if(adc_seq_round[axis] != m_drv->last_round[channel])
	{
		int32_t sum = 0;

		for(uint32_t i = 0; i < blk->len; i++)
		{
			sum += (int32_t)m_drv->data[blk->start + i].result;
		}
		m_drv->last_data[channel] = (sum + (int32_t)(blk->len / 2U)) / (int32_t)blk->len;
		m_drv->last_round[channel] = adc_seq_round[axis];
	}

	*data = m_drv->last_data[channel];

	return SERVO_OK;
}
