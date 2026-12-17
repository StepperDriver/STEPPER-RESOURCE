#include "drv_enc_icmu.h"
#include "misc_export.h"
#include "misc_config.h"
#include "hal_encoder.h"
#include "hpm_spi_drv.h"

#include "hpm_trgm_drv.h"
#include "hpm_qeiv2_drv.h"
#include "hpm_gpio_drv.h"
#include "hpm_plb_drv.h"

#if  ICMU_DMA_GET_POS
//#include "hpm_trgm_drv.h"
#include "hpm_dmamux_drv.h"
#include "hpm_dmav2_drv.h"
#include "misc_log.h"
#include "hpm_gpio_drv.h"
#include "board.h"
#endif

//调用例子代码
//set the motor encoder abs pulse
//hal_encoder_operation(gdev_group.p_enc_mot, IC_MU_OPCODE_SDAD_TRANS,NULL, &pos_temp);
//pos_temp = pos_temp >> 4;
//hal_encoder_set_pos(gdev_group.p_enc_mot, &pos_temp);

//set secondary encoder abs pulse
//hal_encoder_operation(gdev_group.p_enc_til, IC_MU_OPCODE_SDAD_TRANS,NULL, &pos2_temp);
//pos2_temp = pos2_temp >> 5;
//hal_encoder_set_pos(gdev_group.p_enc_til,&pos2_temp);

//hal_encoder_operation(gdev_group.p_enc_mot, IC_MU_OPCODE_SDAD_TRANS,NULL, &pos_temp);
//pos_temp = pos_temp >> 4;
//m_resv->erro_cnt = 0;
//m_resv->pos_in = (int32_t)pos_temp;

//FIXME:use qei or use spi
//hal_encoder_get_pos(gdev_group.p_enc_mot, &pos_temp);
//m_resv->pos_in = pos_temp;
//m_resv->erro_cnt = 0;


//DONE:get the second encoder position
//hal_encoder_operation(gdev_group.p_enc_til, IC_MU_OPCODE_SDAD_TRANS,NULL, &pos2_temp);
//pos2_temp = pos2_temp >> 5;


//FIXME:use qei or use spi
//hal_encoder_get_pos(gdev_group.p_enc_til, &pos2_temp);

//driver data
static drv_encoder_data_t enc_drviver_data[] = 
{
	{
		//index of encoder
		.index    = 0,

		//trgm
		.trgm_base = HPM_TRGM0,

		
		//spi configure
		.spi_base = HPM_SPI4,
		.spi_clock = 0,
		.spi_clock_name = clock_spi4,
		.cs_index = spi_cs_0,

		//PLB
		.plb_base = HPM_PLB,
		.plb_channel = 0,
		.plb_table = 0,

		.plb_input0 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
		.plb_input1 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
		.plb_out   = HPM_TRGM0_INPUT_SRC_PLB_OUT00,

		//qei configure
		.qei_base = HPM_QEI0,
		.res_shl = 2,			//abz 18bits abs 20bits
		.resolution = 1 << 18,
		.qei_in = TRGM_TRGOCFG_QEI0_TRIG_IN,

		//Enable pin
		.gpio_base  = HPM_GPIO0,
		.ioc_index  = IOC_PAD_PC03,
		.gpio_index = GPIO_DO_GPIOC,
		.pin        = 3,

#if  ICMU_DMA_GET_POS
		//PWM DMA request src
		.pwm_base = PWM_INVERT_BASE,
		.cmp_src  = PWM_CMP_POSITION_UPDATE,
		.pwm_dma_chl = 0,

		//TRGM link pwm req to dmamux
		//.trgm_base = HPM_TRGM0,
		.trgm_dmareq_index = TRGM_DMACFG_0,
		//.trgm_dmareq_index = TRGM_TRGOCFG_TRGM_DMA0,
		.trgm_dmasrc_index = HPM_TRGM0_DMA_SRC_PWM1_REQ0,

		//DMA dmamux link req to dma channel
		.dma_base = HPM_HDMA,
		.dma_channel = 0,
		.dmamux_base = HPM_DMAMUX,
		.dma_src     = HPM_DMA_SRC_MOT_0,
#endif
	},
//	{
//		.index    = 1,

//		.trgm_base = HPM_TRGM0,


//		.spi_base = HPM_SPI7,
//		.spi_clock = 0,	
//		.spi_clock_name = clock_spi7,
//		.cs_index = spi_cs_0,

//		//PLB
//		.plb_base = HPM_PLB,
//		.plb_channel = 0,
//		.plb_table = 0,
//		.plb_input0 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
//		.plb_input1 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
//		.plb_out   = HPM_TRGM0_INPUT_SRC_PLB_OUT00,

//		.qei_base = HPM_QEI1,
//		.res_shl = 1,			//abz 18bits abs 19bits
//		.resolution = 1 << 18,
//		.qei_in = TRGM_TRGOCFG_QEI1_TRIG_IN,

//		//Enable pin
//		.gpio_base  = HPM_GPIO0,
//		.ioc_index  = IOC_PAD_PC04,
//		.gpio_index = GPIO_DO_GPIOC,
//		.pin        = 4,

//#if  ICMU_DMA_GET_POS
//		.pwm_base = PWM_INVERT_BASE,
//		.cmp_src  = PWM_CMP_FIRST_UPDATE,
//		.pwm_dma_chl = 1,

//		//TRGM
//		//.trgm_base = HPM_TRGM0,
//		.trgm_dmareq_index = TRGM_DMACFG_1,
//		//.trgm_dmareq_index = TRGM_TRGOCFG_TRGM_DMA1,
//		.trgm_dmasrc_index = HPM_TRGM0_DMA_SRC_PWM1_REQ1,

//		.dma_base = HPM_HDMA,
//		.dma_channel = 1,

//		.dmamux_base = HPM_DMAMUX,
//		.dma_src     = HPM_DMA_SRC_MOT_1,
//#endif
//	},

};

static int16_t _get_pos(hal_encoder_t * const me,uint32_t *pos);
static int16_t _set_pos(hal_encoder_t * const me,uint32_t *pos);
static int16_t _get_status(hal_encoder_t * const me,uint32_t *status);

static int16_t _spi_wr(hal_encoder_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
static hal_encoder_ops_t _ops = 
{
	//.get_pos    = _get_pos,
	//.set_pos    = _set_pos,
	.get_status = _get_status,
	.wr         = _spi_wr,
};

static hal_encoder_t enc_dev[MISC_ARRAY_NUM(enc_drviver_data)];

static const char* enc_dev_name[MISC_ARRAY_NUM(enc_drviver_data)] = 
{
	DEV_NAME_ENCODER_MOTOR,
	//DEV_NAME_ENCODER_TAIL,

};

//for spi icmu initialization active RACTIVE and PACTIVE
ATTR_PLACE_AT_NONCACHEABLE_WITH_ALIGNMENT(4)
uint8_t icmu_init_buff[2];
ATTR_PLACE_AT_NONCACHEABLE_WITH_ALIGNMENT(4)
uint8_t read_buffer_icmu[2];

#if  ICMU_DMA_GET_POS

//for dma descriptors are used to dma link list
ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(8)
dma_linked_descriptor_t g_enc_descriptors[MISC_ARRAY_NUM(enc_drviver_data)][ICMU_DMA_LINKER_LENGTH];

//SPI CONTROL for operation sequence
ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(8)
static uint32_t g_spi_transctrl[MISC_ARRAY_NUM(enc_drviver_data)];

//for store enc pos
ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(8)
static uint32_t g_enc_pos[MISC_ARRAY_NUM(enc_drviver_data)] = {0,0};

//for store enc status
ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(8)
static uint32_t g_enc_status[MISC_ARRAY_NUM(enc_drviver_data)] = {0,0};

ATTR_PLACE_AT_NONCACHEABLE_WITH_ALIGNMENT(ADC_SOC_DMA_ADDR_ALIGNMENT)
uint8_t sendbuff[4];

//ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(8)
//static uint32_t dma_test[MISC_ARRAY_NUM(enc_drviver_data)] = {0x5a5a5a5a,0xa5a5a5a5};

//ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(4)
//static uint32_t dummy_data1[2] = {0x5a5a5a5a,0x5a5a5a5a};

//ATTR_PLACE_AT_NONCACHEABLE_BSS_WITH_ALIGNMENT(4)
//static uint32_t dummy_data2[2] = {0};
#endif

int16_t drv_enc_init(void)
{
	//data init
	uint32_t pad_ctl;
	icmu_init_buff[0] = 0xB0;
	icmu_init_buff[1] = 0x83;
	//configure struct
	spi_timing_config_t  timing_config  = {0};
	spi_format_config_t  format_config  = {0};
	trgm_output_t trgm_output_cfg;
	plb_type_a_truth_t plb_type_a_lut;
	//spi_control_config_t control_config = {0};

#if  ICMU_DMA_GET_POS
	dma_channel_config_t dma_ch_config  = {0};
#endif

	//SPI IO init
	HPM_IOC->PAD[IOC_PAD_PD04].FUNC_CTL = IOC_PD04_FUNC_CTL_SPI4_SCLK | IOC_PAD_FUNC_CTL_LOOP_BACK_SET(1);
	HPM_IOC->PAD[IOC_PAD_PD05].FUNC_CTL = IOC_PD05_FUNC_CTL_SPI4_CS_0;
	HPM_IOC->PAD[IOC_PAD_PD06].FUNC_CTL = IOC_PD06_FUNC_CTL_SPI4_MISO;
	HPM_IOC->PAD[IOC_PAD_PD07].FUNC_CTL = IOC_PD07_FUNC_CTL_SPI4_MOSI;

	//HPM_IOC->PAD[IOC_PAD_PD10].FUNC_CTL = IOC_PD10_FUNC_CTL_SPI5_SCLK | IOC_PAD_FUNC_CTL_LOOP_BACK_SET(1);;
	//HPM_IOC->PAD[IOC_PAD_PD11].FUNC_CTL = IOC_PD11_FUNC_CTL_SPI5_CS_0;
	//HPM_IOC->PAD[IOC_PAD_PD12].FUNC_CTL = IOC_PD12_FUNC_CTL_SPI5_MISO;
	//HPM_IOC->PAD[IOC_PAD_PD13].FUNC_CTL = IOC_PD13_FUNC_CTL_SPI5_MOSI;

    HPM_IOC->PAD[IOC_PAD_PD20].FUNC_CTL = IOC_PD20_FUNC_CTL_SPI7_SCLK | IOC_PAD_FUNC_CTL_LOOP_BACK_MASK;
    HPM_IOC->PAD[IOC_PAD_PD21].FUNC_CTL = IOC_PD21_FUNC_CTL_SPI7_CS_0;
    HPM_IOC->PAD[IOC_PAD_PD22].FUNC_CTL = IOC_PD22_FUNC_CTL_SPI7_MISO;
    HPM_IOC->PAD[IOC_PAD_PD23].FUNC_CTL = IOC_PD23_FUNC_CTL_SPI7_MOSI;

	//QEI IO init
	//QEI0
    HPM_IOC->PAD[IOC_PAD_PC07].FUNC_CTL = IOC_PC07_FUNC_CTL_QEI0_A;
    HPM_IOC->PAD[IOC_PAD_PC06].FUNC_CTL = IOC_PC06_FUNC_CTL_QEI0_B;
    HPM_IOC->PAD[IOC_PAD_PC05].FUNC_CTL = IOC_PC05_FUNC_CTL_QEI0_Z;
	//HPM_IOC->PAD[IOC_PAD_PC03].FUNC_CTL = IOC_PC03_FUNC_CTL_QEI0_F;

	//encoder0 fault pin


	//QEI1
    HPM_IOC->PAD[IOC_PAD_PC30].FUNC_CTL = IOC_PC30_FUNC_CTL_QEI1_A;
    HPM_IOC->PAD[IOC_PAD_PC31].FUNC_CTL = IOC_PC31_FUNC_CTL_QEI1_B;
    HPM_IOC->PAD[IOC_PAD_PC29].FUNC_CTL = IOC_PC29_FUNC_CTL_QEI1_Z;
	
	//encoder1 fault pin

	
#if  ICMU_DMA_GET_POS
	//DMA reset
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(enc_drviver_data); i++) 
	{
		dma_reset(enc_drviver_data[i].dma_base);
	}
#endif

	//SPI and DMA linker INIT
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(enc_drviver_data); i++) 
	{
		//init spi clock and get the clock frequency in Hz
		//spi clock
		clock_add_to_group(enc_drviver_data[i].spi_clock_name, 0);
		enc_drviver_data[i].spi_clock = clock_get_frequency(enc_drviver_data[i].spi_clock_name);

		//get spi master default timing config
		spi_master_get_default_timing_config(&timing_config);
		
		//the parameters are fixed,if the icmus are replaced
		timing_config.master_config.clk_src_freq_in_hz = enc_drviver_data[i].spi_clock;	//src clk

		//
		timing_config.master_config.sclk_freq_in_hz    = ICMU_SCLK_FREQ_MAX;			//slave max input frequency
		timing_config.master_config.cs2sclk            = spi_cs2sclk_half_sclk_4;		//50ns min sclk*(cs2clk+1)/2
		timing_config.master_config.csht               = spi_csht_half_sclk_16;			//500ns sclk*(csht+1)/2
		
		//set master timing configure
		spi_master_timing_init(enc_drviver_data[i].spi_base, &timing_config);
		
		//get master default format configure 
		spi_master_get_default_format_config(&format_config);

		format_config.master_config.addr_len_in_bytes = 1U;							//the address length in bytes
		format_config.common_config.data_len_in_bits  = 8U;							//data length in bits
		format_config.common_config.data_merge        = false;
		format_config.common_config.mosi_bidir        = false;
		format_config.common_config.lsb               = false;						//MSB		
	    format_config.common_config.mode = spi_master_mode;							//master mode ;run in mode 3
	    format_config.common_config.cpol = spi_sclk_high_idle;
	    format_config.common_config.cpha = spi_sclk_sampling_even_clk_edges;
		
		//set master format configure 
		spi_format_init(enc_drviver_data[i].spi_base, &format_config);

		//spi control config
		spi_master_get_default_control_config(&enc_drviver_data[i].spi_ctrl);
		enc_drviver_data[i].spi_ctrl.master_config.cmd_enable = false;
		enc_drviver_data[i].spi_ctrl.master_config.addr_enable = false;
		enc_drviver_data[i].spi_ctrl.common_config.trans_mode     = spi_trans_write_read_together;
		enc_drviver_data[i].spi_ctrl.common_config.cs_index       = enc_drviver_data[i].cs_index;
		

		//active RACTIVE AND PACTIVE
		spi_transfer(enc_drviver_data[i].spi_base,&enc_drviver_data[i].spi_ctrl,NULL,NULL,\
					(uint8_t*)icmu_init_buff,MISC_ARRAY_NUM(icmu_init_buff),(uint8_t*)read_buffer_icmu,MISC_ARRAY_NUM(read_buffer_icmu));
		
		
		//only need Initialize once 
		if(i == 0)
		{
			//TRGM link PWM to PLB
		    trgm_output_cfg.invert = false;
		    trgm_output_cfg.type   = trgm_output_same_as_input;
		    trgm_output_cfg.input  = enc_drviver_data[i].plb_input0;									//PWM_OUT2
		    trgm_output_config(enc_drviver_data[i].trgm_base, HPM_TRGM0_OUTPUT_SRC_PLB_IN_00, &trgm_output_cfg);//PLB_IN0

		    trgm_output_cfg.invert = false;
		    trgm_output_cfg.type   = trgm_output_same_as_input;
		    trgm_output_cfg.input  = enc_drviver_data[i].plb_input1;									//PWM_OUT3
		    trgm_output_config(enc_drviver_data[i].trgm_base, HPM_TRGM0_OUTPUT_SRC_PLB_IN_01, &trgm_output_cfg);//PLB_IN1

			//PLB set look up table
			plb_type_a_inject_by_sw(enc_drviver_data[i].plb_base, enc_drviver_data[i].plb_channel, 0);
			plb_type_a_lut.val = 0x0012;
			plb_type_a_set_lut(enc_drviver_data[i].plb_base, enc_drviver_data[i].plb_channel, enc_drviver_data[i].plb_table, &plb_type_a_lut);
			plb_type_a_inject_by_sw(enc_drviver_data[i].plb_base, enc_drviver_data[i].plb_channel, 0);

			//HPM_IOC->PAD[IOC_PAD_PB24].FUNC_CTL = IOC_PB24_FUNC_CTL_TRGM_P_24;
		 //   trgm_output_cfg.invert = false;
		 //   trgm_output_cfg.type   = trgm_output_same_as_input;
		 //   trgm_output_cfg.input  = enc_drviver_data[i].plb_input0;								//out 00
		 //   trgm_output_config(enc_drviver_data[i].trgm_base, TRGM_TRGOCFG_MOT_GPIO24, &trgm_output_cfg);
		 //   trgm_enable_io_output(enc_drviver_data[i].trgm_base, 1 << 24);

			//HPM_IOC->PAD[IOC_PAD_PB25].FUNC_CTL = IOC_PB25_FUNC_CTL_TRGM_P_25;
		 //   trgm_output_cfg.invert = false;
		 //   trgm_output_cfg.type   = trgm_output_same_as_input;
		 //   trgm_output_cfg.input  = enc_drviver_data[i].plb_input1;								//out 00
		 //   trgm_output_config(enc_drviver_data[i].trgm_base, TRGM_TRGOCFG_MOT_GPIO25, &trgm_output_cfg);
		 //   trgm_enable_io_output(enc_drviver_data[i].trgm_base, 1 << 25);

			//HPM_IOC->PAD[IOC_PAD_PB08].FUNC_CTL = IOC_PB08_FUNC_CTL_TRGM_P_08;
		 //   trgm_output_cfg.invert = false;
		 //   trgm_output_cfg.type   = trgm_output_pulse_at_input_both_edge;
		 //   trgm_output_cfg.input  = enc_drviver_data[i].plb_out;								//out 00
		 //   trgm_output_config(enc_drviver_data[i].trgm_base, TRGM_TRGOCFG_MOT_GPIO8, &trgm_output_cfg);
		 //   trgm_enable_io_output(enc_drviver_data[i].trgm_base, 1 << 8);

		}

		
		//TRGM link PLB to QEI
		trgm_output_cfg.invert = false;
		trgm_output_cfg.type   = trgm_output_pulse_at_input_both_edge;
		trgm_output_cfg.input  = enc_drviver_data[i].plb_out;
		trgm_output_config(enc_drviver_data[i].trgm_base,enc_drviver_data[i].qei_in,&trgm_output_cfg);
		
		//QEI configure
		qeiv2_reset_counter(enc_drviver_data[i].qei_base);
		qeiv2_set_work_mode(enc_drviver_data[i].qei_base, qeiv2_work_mode_abz);		//set as abz
		qeiv2_select_spd_tmr_register_content(enc_drviver_data[i].qei_base, qeiv2_spd_tmr_as_spd_tm);		
		qeiv2_config_z_phase_counter_mode(enc_drviver_data[i].qei_base, qeiv2_z_count_inc_on_z_input_assert);
		qeiv2_config_phmax_phparam(enc_drviver_data[i].qei_base, enc_drviver_data[i].resolution);				//set resolution
		qeiv2_pause_pos_counter_on_fault(enc_drviver_data[i].qei_base, false);
		qeiv2_config_abz_uvw_signal_edge(enc_drviver_data[i].qei_base, true, true, true, true, true);
		
		//enable snap
		qeiv2_enable_snap(enc_drviver_data[i].qei_base);

		qeiv2_release_counter(enc_drviver_data[i].qei_base);
		qeiv2_set_z_phase(enc_drviver_data[i].qei_base, 0);
		//FIXME:这里将初始值设置为0，
		//可以直接在这使用SPI进行位置的读取，然后将偏移值设置进寄存器中，这样就不需要在应用层进行处理
		//暂时不改。
		qeiv2_set_phase_cnt(enc_drviver_data[i].qei_base, 0);

		//fault IO init
		pad_ctl = IOC_PAD_PAD_CTL_PE_SET(0) | IOC_PAD_PAD_CTL_HYS_SET(0);
		HPM_IOC->PAD[enc_drviver_data[i].ioc_index].PAD_CTL = pad_ctl;
		gpio_set_pin_input(enc_drviver_data[i].gpio_base, enc_drviver_data[i].gpio_index,enc_drviver_data[i].pin);

#if ICMU_DMA_GET_POS
		//test for tail encoder dma spi
		if(i == 1)
		{
			//set the control register value of spi control
			g_spi_transctrl[i] = enc_drviver_data[i].spi_base->TRANSCTRL;

			static uint8_t dummy_cmd = 0xFF;
			static uint8_t dummy_buff1 = 0xFF;
			static uint8_t dummy_buff2 = 0xFF;
			sendbuff[0] = 0xA6;
			sendbuff[1] = 0xFF;
			sendbuff[2] = 0xFF;
			sendbuff[3] = 0xFF;
 			
			//DMA request enable in pwm module and use trgm link to dmamux
			//PWM比较事件生成DMA请求
			pwmv2_enable_dma_at_compare_point(enc_drviver_data[i].pwm_base,enc_drviver_data[i].pwm_dma_chl, enc_drviver_data[i].cmp_src);
			//分配PWM触发事件为TRGM_DMACFG_1
			//链接DMA事件
			trgm_dma_request_config(enc_drviver_data[i].trgm_base,enc_drviver_data[i].trgm_dmareq_index , enc_drviver_data[i].trgm_dmasrc_index);

			//DMA control linker set
			dma_default_channel_config(enc_drviver_data[i].dma_base, &dma_ch_config);
	
			//FIXME:set spi transfer control;the sequence of read spi encoder
		    dma_ch_config.size_in_byte = 4;
		    dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_spi_transctrl[i]);
		    dma_ch_config.dst_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&enc_drviver_data[i].spi_base->TRANSCTRL);
		    dma_ch_config.src_width = DMA_TRANSFER_WIDTH_WORD;
		    dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_WORD;
		    dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
		    dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_HANDSHAKE;
		    dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.linked_ptr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_enc_descriptors[i][1]);
		    dma_config_linked_descriptor(enc_drviver_data[i].dma_base, &g_enc_descriptors[i][0], enc_drviver_data[i].dma_channel, &dma_ch_config);
			

			//SPI CMD
		    dma_ch_config.size_in_byte = 1;
		    dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&dummy_cmd);
		    dma_ch_config.dst_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&enc_drviver_data[i].spi_base->CMD);
		    dma_ch_config.src_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
		    dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.linked_ptr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_enc_descriptors[i][2]);
		    dma_config_linked_descriptor(enc_drviver_data[i].dma_base, &g_enc_descriptors[i][1], enc_drviver_data[i].dma_channel, &dma_ch_config);
			
			//command 
			dma_ch_config.size_in_byte = sizeof(sendbuff);
		    dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&sendbuff);
		    dma_ch_config.dst_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&enc_drviver_data[i].spi_base->DATA);
		    dma_ch_config.src_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
		    dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;
		    dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.linked_ptr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_enc_descriptors[i][3]);
		    dma_config_linked_descriptor(enc_drviver_data[i].dma_base, &g_enc_descriptors[i][2], enc_drviver_data[i].dma_channel, &dma_ch_config);
			
		    // dummy wait
		    dma_ch_config.size_in_byte = 100;
		    dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&dummy_buff1);
		    dma_ch_config.dst_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&dummy_buff2);
		    dma_ch_config.src_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
		    dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.linked_ptr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_enc_descriptors[i][4]);
		    dma_config_linked_descriptor(enc_drviver_data[i].dma_base, &g_enc_descriptors[i][3], enc_drviver_data[i].dma_channel, &dma_ch_config);
		    
			//copy data
			dma_ch_config.size_in_byte = sizeof(g_enc_pos[i]);
		    dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&enc_drviver_data[i].spi_base->DATA);
		    dma_ch_config.dst_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_enc_pos[i]);
		    dma_ch_config.src_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_BYTE;
		    dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
		    dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.dst_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_INCREMENT;
		    dma_ch_config.linked_ptr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_enc_descriptors[i][0]);
		    dma_config_linked_descriptor(enc_drviver_data[i].dma_base, &g_enc_descriptors[i][4], enc_drviver_data[i].dma_channel, &dma_ch_config);
		    
			//dma reset
			dma_reset(enc_drviver_data[i].dma_base);

			//dma linker start and the jump to the start of dma linker
			dma_default_channel_config(enc_drviver_data[i].dma_base, &dma_ch_config);
			
			//0
			dma_ch_config.src_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_spi_transctrl[i]);
		    dma_ch_config.dst_addr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_spi_transctrl[i]);
		    dma_ch_config.src_width = DMA_TRANSFER_WIDTH_WORD;
		    dma_ch_config.dst_width = DMA_TRANSFER_WIDTH_WORD;
		    dma_ch_config.size_in_byte = 4;
		    dma_ch_config.src_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.dst_addr_ctrl = DMA_ADDRESS_CONTROL_FIXED;
		    dma_ch_config.src_mode = DMA_HANDSHAKE_MODE_NORMAL;
		    dma_ch_config.src_burst_size = DMA_NUM_TRANSFER_PER_BURST_1T;
			dma_ch_config.burst_opt = DMA_SRC_BURST_OPT_STANDAND_SIZE;
		    dma_ch_config.linked_ptr = core_local_mem_to_sys_address(HPM_CORE0, (uint32_t)&g_enc_descriptors[i][0]);

		    //warning! fixed addr no support burst!
		    if(status_success != dma_setup_channel(enc_drviver_data[i].dma_base, enc_drviver_data[i].dma_channel, &dma_ch_config, true))
		    {
				MISC_LOG_ERROR("DMA SETUP FAILURE\r\n");
		    }	
		

			//DMAMUX config link to DMA
			dmamux_config(enc_drviver_data[i].dmamux_base, enc_drviver_data[i].dma_channel, enc_drviver_data[i].dma_src,true);
		
		}
#endif
		//register the driver to device
		hal_enc_register(&enc_dev[i], enc_dev_name[i], &_ops, &enc_drviver_data[i]);
	}

	//return
	return SERVO_OK;

}
MISC_INIT_DRIVER_EXPORT(drv_enc_init);





static int16_t _get_pos(hal_encoder_t * const me,uint32_t *pos)
{
	drv_encoder_data_t *m_drv = (drv_encoder_data_t *)me->base.driver_data;
	uint32_t pos_tmp;

#if  ICMU_DMA_GET_POS
	*pos = (g_enc_pos[m_drv->index] >> 8);
#else

	//get current ab phase count from snap0 event
	pos_tmp = QEIV2_COUNT_PH_PHCNT_GET(qeiv2_get_count_on_snap0_event(m_drv->qei_base,qeiv2_counter_type_phase));
	
	*pos = (pos_tmp << m_drv->res_shl);
#endif

	return SERVO_OK;
}

static int16_t _set_pos(hal_encoder_t * const me,uint32_t *pos)
{
	drv_encoder_data_t *m_drv = (drv_encoder_data_t *)me->base.driver_data;
	uint32_t pos_tmp;
	pos_tmp = (*pos >> m_drv->res_shl);
	qeiv2_set_phase_cnt(m_drv->qei_base, pos_tmp);

	return SERVO_OK;
}

static int16_t _get_status(hal_encoder_t * const me,uint32_t *status)
{

	drv_encoder_data_t *m_drv = (drv_encoder_data_t *)me->base.driver_data;
#if  ICMU_DMA_GET_POS
	*status = g_enc_status[m_drv->index];
#endif
	
	//get encoder fault pin status
	*status = gpio_read_pin(m_drv->gpio_base, m_drv->gpio_index,m_drv->pin);
	
	return SERVO_OK;
}



static int16_t _spi_wr(hal_encoder_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen)
{
	
	hpm_stat_t stat;
	drv_encoder_data_t *m_drv =  (drv_encoder_data_t *)me->base.driver_data;
	
	//SPI transfer
	stat = spi_transfer(m_drv->spi_base,&m_drv->spi_ctrl,NULL,NULL,\
				(uint8_t *)wbuf,wlen,(uint8_t *)rbuf,rlen);

	if(stat != status_success)
	{
		return SERVO_NG;
	}
	else 
	{
		return SERVO_OK;
	}

}
