#include "drv_adc.h"
#include "hal_adc.h"
#include "board.h"
#include "misc_export.h"
#include "misc_config.h"

volatile ATTR_PLACE_AT_NONCACHEABLE_WITH_ALIGNMENT(ADC_SOC_DMA_ADDR_ALIGNMENT) uint32_t adc_buff[3][BOARD_BLDC_ADC_PMT_DMA_SIZE_IN_4BYTES] = {0};

#define ADCU_INDEX  0
#define ADCV_INDEX  1
#define ADCVA_INDEX 2

//adc16_pmt_dma_data_t *dma_data = (adc16_pmt_dma_data_t *)adc_buff[1];

#define HPM_ADC_PMP_MAX_CNT (2)

static drv_adc_data_t adc_drive_data[] = 
{
	{HALL_U_OUT,2,HALL_U_OUT_CH,(adc16_pmt_dma_data_t *)adc_buff[ADCU_INDEX]},

	{HALL_V_OUT,2,HALL_V_OUT_CH,(adc16_pmt_dma_data_t *)adc_buff[ADCV_INDEX]},

	{HALL_VBUS_AIN,2,HALL_AIN_CH,(adc16_pmt_dma_data_t *)adc_buff[ADCVA_INDEX]}

};


static hal_adc_t adc_dev[MISC_ARRAY_NUM(adc_drive_data)];

static const char *adc_dev_name[MISC_ARRAY_NUM(adc_drive_data)] = 
{
	DEV_NAME_ADC_U_CUR,
	DEV_NAME_ADC_V_CUR,
	DEV_NAME_ADC_MISC,

};


static int16_t _read(hal_adc_t * const me,uint32_t channel,int32_t *data);

static const hal_adc_ops_t _adc_ops = 
{
	.read = _read,

};

static int16_t adc_gpio_init(void)
{
	//u phase current
    HPM_IOC->PAD[IOC_PAD_PF15].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
	
	//v phase current 
    //HPM_IOC->PAD[IOC_PAD_PF27].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
	HPM_IOC->PAD[IOC_PAD_PF00].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
	
	//ain1
    HPM_IOC->PAD[IOC_PAD_PF26].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;
	
	//vbus
    HPM_IOC->PAD[IOC_PAD_PF18].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;

	//bat
	HPM_IOC->PAD[IOC_PAD_PF28].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;

    //MOS temp
    HPM_IOC->PAD[IOC_PAD_PF30].FUNC_CTL = IOC_PAD_FUNC_CTL_ANALOG_MASK;

    return SERVO_OK;
}



int16_t drv_adc_init(void)
{
	adc_gpio_init();

	drv_adc_config_t adc_cfg;
	drv_adc_channel_config_t adc_chcfg;
	trgm_output_t trgm_output_cfg;
	adc_pmt_config_t pmt_cfg;

	//ADC模块基础设置--------------------------------------------------------------------------
	//get the default config
	adc16_get_default_config(&adc_cfg.adc16);
	adc16_get_channel_default_config(&adc_chcfg.adc16_ch);

	//init clock
	board_init_adc_clock(HALL_U_OUT, true);			//u phase
	board_init_adc_clock(HALL_V_OUT, true);			//v phase
	board_init_adc_clock(HALL_VBUS_AIN, true);		//vdc ain

	//config init adc16 module
	adc_cfg.adc16.res          = adc16_res_16_bits;           //16bits
	adc_cfg.adc16.conv_mode    = adc16_conv_mode_preemption;  //抢占式转换方式
	adc_cfg.adc16.adc_clk_div  = adc16_clock_divider_4;       //时钟4分频 最大时钟频率为50MHz
	adc_cfg.adc16.sel_sync_ahb = true;                        //AHB时钟同步
	adc_cfg.adc16.adc_ahb_en   = true;                        //DMA搬运使能
	
	//u phase current module
	adc_cfg.adc_base = HALL_U_OUT;
	adc16_init(adc_cfg.adc_base, &adc_cfg.adc16);
	
	//v phase current module
	adc_cfg.adc_base = HALL_V_OUT;
	adc16_init(adc_cfg.adc_base, &adc_cfg.adc16);
	
	//vdc and ain module
	adc_cfg.adc_base = HALL_VBUS_AIN;
	adc16_init(adc_cfg.adc_base, &adc_cfg.adc16);

	//config init adc16 channel

	//the channel of u phase current
	adc_chcfg.adc16_ch.sample_cycle = 20;                     //20 cycle
	adc_chcfg.adc_base = HALL_U_OUT;
	adc_chcfg.adc16_ch.ch = HALL_U_OUT_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);
	
	//the channel of v phase current
	adc_chcfg.adc_base = HALL_V_OUT;
	adc_chcfg.adc16_ch.ch = HALL_V_OUT_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

	//模拟量输入通道
	adc_chcfg.adc_base = HALL_VBUS_AIN;
	adc_chcfg.adc16_ch.ch = HALL_AIN_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);
	
	//母线电压通道
	adc_chcfg.adc_base = HALL_VBUS_AIN;
	adc_chcfg.adc16_ch.ch = HALL_VDC_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

	//编码器电池电压通道
	adc_chcfg.adc_base = HALL_VBUS_AIN;
	adc_chcfg.adc16_ch.ch = HALL_VBT_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);

    //MOS温度
    adc_chcfg.adc_base = HALL_VBUS_AIN;
	adc_chcfg.adc16_ch.ch = HALL_TEMP_CH;
	adc16_init_channel(adc_chcfg.adc_base, &adc_chcfg.adc16_ch);
	
	//事件触发采样设置---------------------------------------------------------------------------

	//config the trigger 配置输入输出 PWM1_0 PWM1_1均触发ADC转换
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_pulse_at_input_rising_edge;

	//触发条件1设置
	trgm_output_cfg.input  = ADC_TRIGMUX_INPUT_0;
	trgm_output_config(ADC_TRGM0,ADC_TRIGMUX_OUTPUT_NUM0,&trgm_output_cfg);

	//触发条件2设置
	trgm_output_cfg.input  = ADC_TRIGMUX_INPUT_1;
	trgm_output_config(ADC_TRGM0,ADC_TRIGMUX_OUTPUT_NUM1,&trgm_output_cfg);

	//A组具体配置 UV两相电流采样 以及模拟量输入和母线电压-------------------------------------------
	pmt_cfg.adc16_pmt.trig_ch = ADC_TRG_GROUP0;

	
	//u phase current
	pmt_cfg.adc16_pmt.adc_ch[0] = HALL_U_OUT_CH;
	pmt_cfg.adc16_pmt.trig_len = ADC_HALL_U_OUT_LEN;
	pmt_cfg.adc16_pmt.inten[0] = true;

	pmt_cfg.adc_base = HALL_U_OUT;
	adc16_set_pmt_config(pmt_cfg.adc_base, &pmt_cfg.adc16_pmt);
	
	//v phase current
	pmt_cfg.adc16_pmt.adc_ch[0] = HALL_V_OUT_CH;
	pmt_cfg.adc16_pmt.trig_len = ADC_HALL_V_OUT_LEN;
	pmt_cfg.adc16_pmt.inten[0] = true;

	pmt_cfg.adc_base = HALL_V_OUT;
	adc16_set_pmt_config(pmt_cfg.adc_base, &pmt_cfg.adc16_pmt);

	//配置模拟量输入，以及母线电压采样
	pmt_cfg.adc16_pmt.trig_len = ADC_HALL_VBUS_AIN_LEN;
	pmt_cfg.adc16_pmt.inten[0] = false;
	pmt_cfg.adc16_pmt.inten[1] = false;
    pmt_cfg.adc16_pmt.inten[2] = false;
    pmt_cfg.adc16_pmt.inten[3] = true;

	pmt_cfg.adc16_pmt.adc_ch[0] = HALL_AIN_CH;
	pmt_cfg.adc16_pmt.adc_ch[1] = HALL_VDC_CH;
    pmt_cfg.adc16_pmt.adc_ch[2] = HALL_VBT_CH;
    pmt_cfg.adc16_pmt.adc_ch[3] = HALL_TEMP_CH;

	pmt_cfg.adc_base = HALL_VBUS_AIN;
	adc16_set_pmt_config(pmt_cfg.adc_base, &pmt_cfg.adc16_pmt);

	//B组也配置一份 配制和A组一样--------------------------------------------------------------------
	pmt_cfg.adc16_pmt.trig_ch = ADC_TRG_GROUP1;

	//u phase current
	pmt_cfg.adc16_pmt.adc_ch[0] = HALL_U_OUT_CH;
	pmt_cfg.adc16_pmt.trig_len = ADC_HALL_U_OUT_LEN;
	pmt_cfg.adc16_pmt.inten[0] = true;


	pmt_cfg.adc_base = HALL_U_OUT;
	adc16_set_pmt_config(pmt_cfg.adc_base, &pmt_cfg.adc16_pmt);

	//v phase current
	pmt_cfg.adc16_pmt.adc_ch[0] = HALL_V_OUT_CH;
	pmt_cfg.adc16_pmt.trig_len = ADC_HALL_V_OUT_LEN;
	pmt_cfg.adc16_pmt.inten[0] = true;

	pmt_cfg.adc_base = HALL_V_OUT;
	adc16_set_pmt_config(pmt_cfg.adc_base, &pmt_cfg.adc16_pmt);

	//配置模拟量输入，以及母线电压采样
	pmt_cfg.adc16_pmt.trig_len = ADC_HALL_VBUS_AIN_LEN;
	pmt_cfg.adc16_pmt.inten[0] = false;
	pmt_cfg.adc16_pmt.inten[1] = false;
    pmt_cfg.adc16_pmt.inten[2] = false;
    pmt_cfg.adc16_pmt.inten[3] = true;

	pmt_cfg.adc16_pmt.adc_ch[0] = HALL_AIN_CH;
	pmt_cfg.adc16_pmt.adc_ch[1] = HALL_VDC_CH;
    pmt_cfg.adc16_pmt.adc_ch[2] = HALL_VBT_CH;
    pmt_cfg.adc16_pmt.adc_ch[3] = HALL_TEMP_CH;

	pmt_cfg.adc_base = HALL_VBUS_AIN;
	adc16_set_pmt_config(pmt_cfg.adc_base, &pmt_cfg.adc16_pmt);

	//使能ADC的抢占式转换
	adc16_set_pmt_queue_enable(HALL_U_OUT, ADC_TRG_GROUP0, true);
	adc16_set_pmt_queue_enable(HALL_V_OUT, ADC_TRG_GROUP0, true);
	adc16_set_pmt_queue_enable(HALL_VBUS_AIN, ADC_TRG_GROUP0, true);

	adc16_set_pmt_queue_enable(HALL_U_OUT, ADC_TRG_GROUP1, true);
	adc16_set_pmt_queue_enable(HALL_V_OUT, ADC_TRG_GROUP1, true);
	adc16_set_pmt_queue_enable(HALL_VBUS_AIN, ADC_TRG_GROUP1, true);

	//使能DMA功能，将数据搬移到指定的内存中
	adc16_init_pmt_dma(HALL_U_OUT, (uint32_t)adc_buff[ADCU_INDEX]);
	adc16_init_pmt_dma(HALL_V_OUT, (uint32_t)adc_buff[ADCV_INDEX]);
	adc16_init_pmt_dma(HALL_VBUS_AIN, (uint32_t)adc_buff[ADCVA_INDEX]);

	//init adc interrupt
	adc16_enable_interrupts(ADC_IRQ_BASE, ADC_TRIG_FLAG);
	intc_m_enable_irq_with_priority(ADC_IRQn, MISC_CUR_IRQ_PRIORITY);
	
	//register in device group
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(adc_drive_data); i++) 
	{

		hal_adc_register(&adc_dev[i], adc_dev_name[i],&_adc_ops, &adc_drive_data[i]);

	}

	return SERVO_OK;

}
MISC_INIT_DEVICE_EXPORT(drv_adc_init);



static int16_t _read(hal_adc_t * const me,uint32_t channel,int32_t *data)
{
	uint8_t i = 0;
	uint8_t addr = 0;
	drv_adc_data_t *m_drv = (drv_adc_data_t *)me->base.driver_data;
    
	
	//get which group
	for(i = 0;i < m_drv->count;i++)
	{
		addr = (i << HPM_ADC_PMP_MAX_CNT) + channel;
		if(m_drv->data[addr].cycle_bit == 1)
		{
			//clear the bit
			m_drv->data[addr].cycle_bit = 0;
			break;
		}
	}
	
	//get the value
	*data = (int32_t)m_drv->data[addr].result;



	return SERVO_OK;
}

