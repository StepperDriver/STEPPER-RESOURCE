#include "drv_encoder.h"
#include "misc_config.h"
#include "misc_export.h"
#include "hpm_synt_drv.h"
#include "hpm_trgm_drv.h"
#include "hpm_gpio_drv.h"
#include "hpm_qeiv2_drv.h"
#include "hpm_plb_drv.h"

static drv_encdata_t enc_drviver_data[] = 
{
	{
		.index = 0,

        //for sel
        .dea_ioc_index  = 0xFFFFFFFF,
        .dea_gpio_index = 0xFFFFFFFF,
        .dea_pin        = 0xFF,

        .deb_ioc_index  = 0xFFFFFFFF,
        .deb_gpio_index = 0xFFFFFFFF,
        .deb_pin        = 0xFF,

        //for sei
        .idx_start      = 0,
        .sei_cmd        = SEI_DAT_1,
		
		//for bissc
		.sei_base = HPM_SEI,
		.sei_index = SEI_CTRL_0,
		.sei_clock_name = clock_mot0,
		.sei_data_ins = SEI_DAT_0,
		.sei_data_mt  = SEI_DAT_2,
		.sei_data_st  = SEI_DAT_3,
		.sei_data_ew  = SEI_DAT_4,
		.sei_data_crc = SEI_DAT_5,
		.sei_latch_idx0 = SEI_LATCH_0,
		.sei_latch_idx1 = SEI_LATCH_1,
		
		.trgm_base   = HPM_TRGM0,
		.sei_input0  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
		.sei_input1  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
		.sei_output0 = HPM_TRGM0_OUTPUT_SRC_SEI_TRIG_IN0,
		.sei_output1 = HPM_TRGM0_OUTPUT_SRC_SEI_TRIG_IN1,
		
		//for ABZ
		//qei configure
		.qei_base = HPM_QEI0,
		.qei_in   = TRGM_TRGOCFG_QEI0_TRIG_IN,

		.plb_base    = HPM_PLB,
		.plb_channel = 0,
		.plb_table   = 0,
		.plb_input0  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
		.plb_input1  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
		.plb_out     = HPM_TRGM0_INPUT_SRC_PLB_OUT00,

		//Enable pin
		.gpio_base  = HPM_GPIO0,
		.ioc_index  = IOC_PAD_PC03,
		.gpio_index = GPIO_DO_GPIOC,
		.pin        = 3,

        //for tamagawa nikon              nikon
        .sei_data_non   = SEI_DAT_0,  //ignore
        .sei_data_tcf   = SEI_DAT_2,  //sink code
        .sei_data_rcf   = SEI_DAT_3,  
        .sei_data_rsf   = SEI_DAT_4,  
        .sei_data_rabs  = SEI_DAT_5,  
        .sei_data_renid = SEI_DAT_6,  
        .sei_data_rabm  = SEI_DAT_7,
        .sei_data_ralmc = SEI_DAT_8,
        .sei_data_rcrc  = SEI_DAT_9,
		
	},
	{
		.index = 1,

        //for sel
        .dea_ioc_index = 0xFFFFFFFF,
        .dea_gpio_index = 0xFFFFFFFF,
        .dea_pin        = 0xFF,

        .deb_ioc_index = 0xFFFFFFFF,
        .deb_gpio_index = 0xFFFFFFFF,
        .deb_pin        = 0xFF,
		
        .idx_start      = 0,
        .sei_cmd        = SEI_DAT_1,

		//for bissc
		.sei_base = HPM_SEI,
		.sei_index = SEI_CTRL_1,
		.sei_clock_name = clock_mot0,
		.sei_data_ins = SEI_DAT_0,
		.sei_data_mt  = SEI_DAT_6,
		.sei_data_st  = SEI_DAT_7,
		.sei_data_ew  = SEI_DAT_8,
		.sei_data_crc = SEI_DAT_9,
		.sei_latch_idx0 = SEI_LATCH_0,
		.sei_latch_idx1 = SEI_LATCH_1,

		.trgm_base   = HPM_TRGM0,
		.sei_input0  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
		.sei_input1  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
		.sei_output0 = HPM_TRGM0_OUTPUT_SRC_SEI_TRIG_IN0,
		.sei_output1 = HPM_TRGM0_OUTPUT_SRC_SEI_TRIG_IN1,
		
		//for ABZ
		//.qei_base = HPM_QEI1,
		//.qei_in = TRGM_TRGOCFG_QEI1_TRIG_IN,

		////PLB
		//.plb_base = HPM_PLB,
		//.plb_channel = 0,
		//.plb_table   = 0,
		//.plb_input0 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
		//.plb_input1 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
		//.plb_out   = HPM_TRGM0_INPUT_SRC_PLB_OUT00,


		////Enable pin
		//.gpio_base  = HPM_GPIO0,
		//.ioc_index  = IOC_PAD_PC04,
		//.gpio_index = GPIO_DO_GPIOC,
		//.pin        = 4,
		
		////multi erro
		//.io_nerr    = IOC_PAD_PC02,
		//.group_nerr = GPIO_DO_GPIOC,
		//.pin_nerr   = 2,

		////bat erro
		//.io_nwrn    = IOC_PAD_PC16,
		//.group_nwrn = GPIO_DO_GPIOC,
		//.pin_nwrn   = 16,

        .sei_data_non   = SEI_DAT_0,
        .sei_data_tcf   = SEI_DAT_10,
        .sei_data_rcf   = SEI_DAT_11,
        .sei_data_rsf   = SEI_DAT_12,
        .sei_data_rabs  = SEI_DAT_13,
        .sei_data_renid = SEI_DAT_14,
        .sei_data_rabm  = SEI_DAT_15,
        .sei_data_ralmc = SEI_DAT_16,
        .sei_data_rcrc  = SEI_DAT_17,

	},
	{
		.index = 2,

        //for sel
        .dea_ioc_index = 0xFFFFFFFF,
        .dea_gpio_index = 0xFFFFFFFF,
        .dea_pin        = 0xFF,

        .deb_ioc_index = 0xFFFFFFFF,
        .deb_gpio_index = 0xFFFFFFFF,
        .deb_pin        = 0xFF,

		//for bissc
		.sei_base = HPM_SEI,
		.sei_index = SEI_CTRL_3,
		.sei_clock_name = clock_mot0,
		.sei_data_ins = SEI_DAT_0,
		.sei_data_mt  = SEI_DAT_10,
		.sei_data_st  = SEI_DAT_11,
		.sei_data_ew  = SEI_DAT_12,
		.sei_data_crc = SEI_DAT_13,
		.sei_latch_idx0 = SEI_LATCH_0,
		.sei_latch_idx1 = SEI_LATCH_1,

		.trgm_base   = HPM_TRGM0,
		.sei_input0  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
		.sei_input1  = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
		.sei_output0 = HPM_TRGM0_OUTPUT_SRC_SEI_TRIG_IN0,
		.sei_output1 = HPM_TRGM0_OUTPUT_SRC_SEI_TRIG_IN1,
		
		//for ABZ
		//.qei_base = HPM_QEI1,
		//.qei_in = TRGM_TRGOCFG_QEI1_TRIG_IN,

		////PLB
		//.plb_base = HPM_PLB,
		//.plb_channel = 0,
		//.plb_table   = 0,
		//.plb_input0 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_2,
		//.plb_input1 = HPM_TRGM0_INPUT_SRC_PWM1_TRGO_3,
		//.plb_out   = HPM_TRGM0_INPUT_SRC_PLB_OUT00,


		////Enable pin
		//.gpio_base  = HPM_GPIO0,
		//.ioc_index  = IOC_PAD_PC04,
		//.gpio_index = GPIO_DO_GPIOC,
		//.pin        = 4,
		
		////multi erro
		//.io_nerr    = IOC_PAD_PC02,
		//.group_nerr = GPIO_DO_GPIOC,
		//.pin_nerr   = 2,

		////bat erro
		//.io_nwrn    = IOC_PAD_PC16,
		//.group_nwrn = GPIO_DO_GPIOC,
		//.pin_nwrn   = 16,
		
	},

};


static int16_t _get_multi_pos(hal_encoder_t * const me,uint32_t *pos);
static int16_t _get_single_pos(hal_encoder_t * const me,uint32_t *pos);
static int16_t _get_status(hal_encoder_t * const me,hal_enc_status_t *m_status);
static int16_t _clear_status(hal_encoder_t * const me,hal_enc_status_t *m_status);
static int16_t _set_pos(hal_encoder_t * const me,uint32_t *pos);
static int16_t _config(hal_encoder_t * const me,hal_encoder_config_t *cfg);

static int16_t _set_enc_channel_dir(drv_encdata_t *m_drv,uint8_t m_channel,uint8_t m_dir);

static hal_encoder_ops_t _ops = 
{
	.get_multi_pos  = _get_multi_pos,
	.get_single_pos = _get_single_pos,
	.get_status     = _get_status,
    .clear_status   = _clear_status,
	.set_pos        = _set_pos,
	.config         = _config,
};

static hal_encoder_t enc_dev[MISC_ARRAY_NUM(enc_drviver_data)];

static const char* enc_dev_name[MISC_ARRAY_NUM(enc_drviver_data)] = 
{
	DEV_NAME_ENCODER_MOTOR,
	DEV_NAME_ENCODER_TAIL,
	DEV_NAME_ENCODER_COMP,

};


int16_t drv_encoder_init(void)
{
	int16_t rtn = SERVO_OK;
	uint32_t pad_ctl;
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(enc_drviver_data); i++) 
	{
		//donot config at here ;config by user
        if(enc_drviver_data[i].dea_ioc_index != 0xFFFFFFFF&&\
          enc_drviver_data[i].dea_gpio_index != 0xFFFFFFFF&&\
          enc_drviver_data[i].dea_pin != 0xFF)
        {

    		//set pin as gpio
    		HPM_IOC->PAD[enc_drviver_data[i].dea_ioc_index].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0);
            pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);		
			HPM_IOC->PAD[enc_drviver_data[i].dea_ioc_index].PAD_CTL = pad_ctl;
			//gpio set as output
			gpio_set_pin_output(enc_drviver_data[i].gpio_base, enc_drviver_data[i].dea_gpio_index,enc_drviver_data[i].dea_pin);
			gpio_write_pin(enc_drviver_data[i].gpio_base, enc_drviver_data[i].dea_gpio_index,enc_drviver_data[i].dea_pin,0);
        
        }

        if(enc_drviver_data[i].deb_ioc_index != 0xFFFFFFFF&&\
          enc_drviver_data[i].deb_gpio_index != 0xFFFFFFFF&&\
          enc_drviver_data[i].deb_pin != 0xFF)
        {
    		//set pin as gpio
    		HPM_IOC->PAD[enc_drviver_data[i].deb_ioc_index].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0);
            pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);		
			HPM_IOC->PAD[enc_drviver_data[i].deb_ioc_index].PAD_CTL = pad_ctl;
			//gpio set as output
			gpio_set_pin_output(enc_drviver_data[i].gpio_base, enc_drviver_data[i].deb_gpio_index,enc_drviver_data[i].deb_pin);
			gpio_write_pin(enc_drviver_data[i].gpio_base, enc_drviver_data[i].deb_gpio_index,enc_drviver_data[i].deb_pin,0);

        }
		//register
		rtn = hal_enc_register(&enc_dev[i],enc_dev_name[i], &_ops, &enc_drviver_data[i]);

	}

	//multi error and bat error for ic-hac
	//fault IO init
	//pad_ctl = IOC_PAD_PAD_CTL_PE_SET(0) | IOC_PAD_PAD_CTL_HYS_SET(0);
	//HPM_IOC->PAD[IOC_PAD_PC02].PAD_CTL = pad_ctl;
	//gpio_set_pin_input(HPM_GPIO0, GPIO_DO_GPIOC,2);

	//pad_ctl = IOC_PAD_PAD_CTL_PE_SET(0) | IOC_PAD_PAD_CTL_HYS_SET(0);
	//HPM_IOC->PAD[IOC_PAD_PC16].PAD_CTL = pad_ctl;
	//gpio_set_pin_input(HPM_GPIO0, GPIO_DO_GPIOC,16);

	return rtn;
}
MISC_INIT_DRIVER_EXPORT(drv_encoder_init);


static int16_t _config_abz(drv_encdata_t *drv_data)
{
	
	int16_t rtn = SERVO_OK;
	uint32_t pad_ctl;
	trgm_output_t trgm_output_cfg;
	plb_type_a_truth_t plb_type_a_lut;
    qeiv2_mode_config_t mode_config = {0};
	switch (drv_data->index) 
	{
		case 0:
			//QEI0
            //HPM_IOC->PAD[IOC_PAD_PC07].FUNC_CTL = IOC_PC07_FUNC_CTL_QEI0_A;
            //HPM_IOC->PAD[IOC_PAD_PC06].FUNC_CTL = IOC_PC06_FUNC_CTL_QEI0_B;
            //HPM_IOC->PAD[IOC_PAD_PC05].FUNC_CTL = IOC_PC05_FUNC_CTL_QEI0_Z;

		break;

		case 1:
			//QEI1
		    //HPM_IOC->PAD[IOC_PAD_PC30].FUNC_CTL = IOC_PC30_FUNC_CTL_QEI1_A;
		    //HPM_IOC->PAD[IOC_PAD_PC31].FUNC_CTL = IOC_PC31_FUNC_CTL_QEI1_B;
		    //HPM_IOC->PAD[IOC_PAD_PC29].FUNC_CTL = IOC_PC29_FUNC_CTL_QEI1_Z;
		break;
        case 2:


        break;


		default:
			return SERVO_NG;
		break;
	}

	//fault IO init
	pad_ctl = IOC_PAD_PAD_CTL_PE_SET(0) | IOC_PAD_PAD_CTL_HYS_SET(0);
	HPM_IOC->PAD[drv_data->ioc_index].PAD_CTL = pad_ctl;
	gpio_set_pin_input(drv_data->gpio_base, drv_data->gpio_index,drv_data->pin);

	//TRGM link PWM to PLB
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_same_as_input;
	trgm_output_cfg.input  = drv_data->plb_input0;									//PWM_OUT2
	trgm_output_config(drv_data->trgm_base, HPM_TRGM0_OUTPUT_SRC_PLB_IN_00, &trgm_output_cfg);//PLB_IN0

	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_same_as_input;
	trgm_output_cfg.input  = drv_data->plb_input1;									//PWM_OUT3
	trgm_output_config(drv_data->trgm_base, HPM_TRGM0_OUTPUT_SRC_PLB_IN_01, &trgm_output_cfg);//PLB_IN1

	//PLB set look up table
	plb_type_a_inject_by_sw(drv_data->plb_base, drv_data->plb_channel, 0);
	plb_type_a_lut.val = 0x0012;
	plb_type_a_set_lut(drv_data->plb_base, drv_data->plb_channel, drv_data->plb_table, &plb_type_a_lut);
	plb_type_a_inject_by_sw(drv_data->plb_base, drv_data->plb_channel, 0);

	//TRGM link PLB to QEI
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_pulse_at_input_both_edge;
	trgm_output_cfg.input  = drv_data->plb_out;
	trgm_output_config(drv_data->trgm_base,drv_data->qei_in,&trgm_output_cfg);
	

	//QEI configure
    /*  mode config */
    mode_config.work_mode = qeiv2_work_mode_abz;
    mode_config.spd_tmr_content_sel = qeiv2_spd_tmr_as_spd_tm;
    mode_config.z_count_inc_mode = qeiv2_z_count_inc_on_z_input_assert;
    mode_config.phcnt_max = drv_data->config.ABZ.st_bits;
    mode_config.z_cali_enable = false;
    mode_config.z_cali_ignore_ab = false;
    mode_config.phcnt_idx = 0;
    qeiv2_config_mode(drv_data->qei_base, &mode_config);



	//enable snap
	qeiv2_enable_snap(drv_data->qei_base);

	qeiv2_release_counter(drv_data->qei_base);
	qeiv2_set_z_phase(drv_data->qei_base, 0);

	return rtn;

}


static int16_t _config_sei_pin(drv_encdata_t *drv_data)
{
	switch (drv_data->index) 
	{
		case 0:
			//set pin
		    HPM_IOC->PAD[IOC_PAD_PB04].FUNC_CTL = IOC_PB04_FUNC_CTL_SEI0_CK;
		    HPM_IOC->PAD[IOC_PAD_PB05].FUNC_CTL = IOC_PB05_FUNC_CTL_SEI0_DE;
		    HPM_IOC->PAD[IOC_PAD_PB06].FUNC_CTL = IOC_PB06_FUNC_CTL_SEI0_RX;
		    HPM_IOC->PAD[IOC_PAD_PB07].FUNC_CTL = IOC_PB07_FUNC_CTL_SEI0_TX;
		break;

		case 1:
			//set pin
			HPM_IOC->PAD[IOC_PAD_PD20].FUNC_CTL = IOC_PD20_FUNC_CTL_SEI1_CK;
		    HPM_IOC->PAD[IOC_PAD_PD21].FUNC_CTL = IOC_PD21_FUNC_CTL_SEI1_DE;
		    HPM_IOC->PAD[IOC_PAD_PD22].FUNC_CTL = IOC_PD22_FUNC_CTL_SEI1_RX;
		    HPM_IOC->PAD[IOC_PAD_PD23].FUNC_CTL = IOC_PD23_FUNC_CTL_SEI1_TX;
		break;
		case 2:
			HPM_IOC->PAD[IOC_PAD_PC28].FUNC_CTL = IOC_PC28_FUNC_CTL_SEI3_CK;
		    HPM_IOC->PAD[IOC_PAD_PC29].FUNC_CTL = IOC_PC29_FUNC_CTL_SEI3_DE;
		    HPM_IOC->PAD[IOC_PAD_PC30].FUNC_CTL = IOC_PC30_FUNC_CTL_SEI3_RX;
		    HPM_IOC->PAD[IOC_PAD_PC31].FUNC_CTL = IOC_PC31_FUNC_CTL_SEI3_TX;

		break;

		default:
			return SERVO_NG;
		break;
	}



    return SERVO_OK;
}

//for sei control | public
static uint8_t instr_idx = 0;

static int16_t _config_bissc(drv_encdata_t *drv_data)
{
	int16_t rtn = SERVO_OK;
	sei_tranceiver_config_t tranceiver_config = {0};
	sei_data_format_config_t data_format_config = {0};
	sei_engine_config_t engine_config = {0};
	//sei_state_transition_config_t state_transition_config = {0};
	//sei_state_transition_latch_config_t state_transition_latch_config = {0};
	//sei_sample_config_t sample_config = {0};
	//sei_update_config_t update_config = {0};
	sei_trigger_input_config_t trigger_input_conifg = {0};
	trgm_output_t trgm_output_cfg;

	//static uint8_t instr_idx = 0;
	//uint8_t instr_idx_start  = instr_idx;
    drv_data->idx_start = instr_idx;
	
	//set sei as bissc
	sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, false);

    /* [1] tranceiver config */
    tranceiver_config.mode = sei_synchronous_master_mode;
    tranceiver_config.tri_sample = false;
    tranceiver_config.src_clk_freq = clock_get_frequency(drv_data->sei_clock_name);
    tranceiver_config.synchronous_master_config.data_idle_high_z = false;
    tranceiver_config.synchronous_master_config.data_idle_state = sei_idle_high_state;
    tranceiver_config.synchronous_master_config.clock_idle_high_z = false;
    tranceiver_config.synchronous_master_config.clock_idle_state = sei_idle_high_state;
	//set baud rate
    tranceiver_config.synchronous_master_config.baudrate = drv_data->config.BISSC.bd_rate;
    sei_tranceiver_config_init(drv_data->sei_base, drv_data->sei_index, &tranceiver_config);
    sei_set_xcvr_rx_point(drv_data->sei_base, drv_data->sei_index, sei_get_xcvr_ck0_point(drv_data->sei_base, drv_data->sei_index));
    sei_set_xcvr_tx_point(drv_data->sei_base, drv_data->sei_index, sei_get_xcvr_ck1_point(drv_data->sei_base, drv_data->sei_index));

	/* [2] data register config */
    /* data register 2: recv Multi Turn Value */
	if(drv_data->config.BISSC.mt_bits != 0)
	{
	    data_format_config.mode = sei_data_mode;
	    data_format_config.signed_flag = false;
	    data_format_config.bit_order = sei_bit_msb_first;
	    data_format_config.word_order = sei_word_nonreverse;
	    data_format_config.word_len = drv_data->config.BISSC.mt_bits;
	    data_format_config.last_bit  = 0;
	    data_format_config.first_bit = (drv_data->config.BISSC.mt_bits == 0)?0:(drv_data->config.BISSC.mt_bits - 1);
	    data_format_config.max_bit   = (drv_data->config.BISSC.mt_bits == 0)?0:(drv_data->config.BISSC.mt_bits - 1);
	    data_format_config.min_bit   = 0;
	    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA,drv_data->sei_data_mt, &data_format_config);
	}
    /* data register 3: recv Single Turn Value */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_msb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len  = drv_data->config.BISSC.st_bits;
    data_format_config.last_bit  = 0;
    data_format_config.first_bit = drv_data->config.BISSC.st_bits - 1;
    data_format_config.max_bit   = drv_data->config.BISSC.st_bits - 1;
    data_format_config.min_bit   = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_st, &data_format_config);
    /* data register 4: error and warn Value */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_msb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 2;
    data_format_config.last_bit = 0;
    data_format_config.first_bit = 1;
    data_format_config.max_bit = 1;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_ew, &data_format_config);
    /* data register 5: check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_msb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 6;
    data_format_config.crc_invert = true;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 6;
    data_format_config.last_bit = 0;
    data_format_config.first_bit = 5;
    data_format_config.max_bit = 5;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0;
    data_format_config.crc_poly = 3;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_crc, &data_format_config);


    /* [3] sei instructions */
    //instr_idx = 0;
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, SEI_DATA_CONST_0, 1);  /* ACK:0 */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, SEI_DATA_CONST_1, 1);  /* START:1 */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, drv_data->sei_data_ins, 1);   /* CDS */
	if(drv_data->config.BISSC.mt_bits != 0)
	{
		sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_mt, drv_data->config.BISSC.mt_bits);  /* MT */
    }
	sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_st, drv_data->config.BISSC.st_bits);  /* ST */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_ew, 2);   /* Error Warn*/
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, drv_data->sei_data_crc, 6);   /* CRC */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_HIGH, drv_data->sei_data_ins, SEI_DATA_CONST_0, 0);       /* timeout */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_HIGH, drv_data->sei_data_ins, SEI_DATA_CONST_1, 0);
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_HALT, SEI_INSTR_M_CK_LOW, drv_data->sei_data_ins, drv_data->sei_data_ins, 0);

#if 0
	/* [4] state transition config */
    /* latch0 */
    state_transition_config.disable_clk_check = false;
    state_transition_config.clk_cfg = sei_state_tran_condition_fall_leave;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_0_1, &state_transition_config);
    state_transition_config.disable_clk_check = false;
    state_transition_config.clk_cfg = sei_state_tran_condition_rise_entry;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_1_2, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_2_3, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = false;
    state_transition_config.instr_ptr_cfg = sei_state_tran_condition_fall_leave;
    state_transition_config.instr_ptr_value = (instr_idx - 2);
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_3_0, &state_transition_config);

    ///* latch1 */
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = false;
    state_transition_config.instr_ptr_cfg = sei_state_tran_condition_fall_leave;
    //state_transition_config.instr_ptr_value = 6;
	state_transition_config.instr_ptr_value = (drv_data->config.BISSC.mt_bits == 0)?(instr_idx_start+5):(instr_idx_start+6);
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_0_1, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_1_2, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_2_3, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_3_0, &state_transition_config);
    
	/* [5] sample config*/
    sample_config.latch_select = drv_data->sei_latch_idx0;
    sei_sample_config_init(drv_data->sei_base, drv_data->sei_index, &sample_config);

    /* [6] update config*/
    update_config.pos_data_idx = drv_data->sei_data_st;
    update_config.rev_data_idx = drv_data->sei_data_mt;
    update_config.pos_data_use_rx = true;
    update_config.rev_data_use_rx = true;
    update_config.update_on_err = false;
    update_config.latch_select = drv_data->sei_latch_idx1;
    update_config.data_register_select = (1 << drv_data->sei_data_mt) |  (1 << drv_data->sei_data_st);    /* MT, ST */
    sei_update_config_init(drv_data->sei_base, drv_data->sei_index, &update_config);

	/* [7] interrupt config */
	//non-interruption

    /* [8] enbale sync timer timestamp */
    synt_enable_timestamp(HPM_SYNT, true);

	/* [9] start engine and latch modules */
    state_transition_latch_config.enable = true;
    state_transition_latch_config.output_select = SEI_CTRL_LATCH_TRAN_1_2;
    state_transition_latch_config.delay = 0;
    sei_state_transition_latch_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, &state_transition_latch_config);

    state_transition_latch_config.enable = true;
    state_transition_latch_config.output_select = SEI_CTRL_LATCH_TRAN_0_1;
    state_transition_latch_config.delay = 0;
    sei_state_transition_latch_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, &state_transition_latch_config);
#endif

	/* [9] engine config */
    engine_config.arming_mode = sei_arming_wait_trigger;
    engine_config.data_cdm_idx   = 0;
    engine_config.data_base_idx  = 0;
    engine_config.init_instr_idx = drv_data->idx_start;
    engine_config.wdg_enable = false;
    sei_engine_config_init(drv_data->sei_base, drv_data->sei_index, &engine_config);
    sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, true);



	/* [10] trigger config */
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_same_as_input;
	trgm_output_cfg.input  = drv_data->sei_input0;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output0,&trgm_output_cfg);

	trgm_output_cfg.input  = drv_data->sei_input1;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output1,&trgm_output_cfg);
	
    trigger_input_conifg.trig_period_arming_mode = sei_arming_wait_trigger;
    trigger_input_conifg.trig_period_sync_enable = false;

	trigger_input_conifg.trig_in0_enable = true;
	trigger_input_conifg.trig_in0_select = drv_data->sei_output0;

	trigger_input_conifg.trig_in1_enable = true;
	trigger_input_conifg.trig_in1_select = drv_data->sei_output1;
    sei_trigger_input_config_init(drv_data->sei_base, drv_data->sei_index, &trigger_input_conifg);

	return rtn;
}

static int16_t _config_endata2x(drv_encdata_t *drv_data)
{
	int16_t rtn = SERVO_OK;
	sei_tranceiver_config_t tranceiver_config = {0};
	sei_data_format_config_t data_format_config = {0};
	sei_engine_config_t engine_config = {0};

	sei_trigger_input_config_t trigger_input_conifg = {0};
	trgm_output_t trgm_output_cfg;


    drv_data->idx_start = instr_idx;
	
	//set sei as bissc
	sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, false);

    /* [1] tranceiver config */
    tranceiver_config.mode = sei_synchronous_master_mode;
    tranceiver_config.tri_sample = false;
    tranceiver_config.src_clk_freq = clock_get_frequency(drv_data->sei_clock_name);
    tranceiver_config.synchronous_master_config.data_idle_high_z = false;
    tranceiver_config.synchronous_master_config.data_idle_state = sei_idle_low_state;
    tranceiver_config.synchronous_master_config.clock_idle_high_z = false;
    tranceiver_config.synchronous_master_config.clock_idle_state = sei_idle_high_state;
	//set baud rate
    tranceiver_config.synchronous_master_config.baudrate = drv_data->config.BISSC.bd_rate;
    sei_tranceiver_config_init(drv_data->sei_base, drv_data->sei_index, &tranceiver_config);
    sei_set_xcvr_rx_point(drv_data->sei_base, drv_data->sei_index, sei_get_xcvr_ck0_point(drv_data->sei_base, drv_data->sei_index));
    sei_set_xcvr_tx_point(drv_data->sei_base, drv_data->sei_index, sei_get_xcvr_ck1_point(drv_data->sei_base, drv_data->sei_index));

	/* [2] data register config */
    /* cmd register: mode command */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_msb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 10;
    data_format_config.last_bit = 0;
    data_format_config.first_bit = 9;
    data_format_config.max_bit = 9;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA,drv_data->sei_data_renid, &data_format_config);
    sei_set_data_value(drv_data->sei_base,drv_data->sei_data_renid, ENDATA_CMD);

    /* data register 0: error */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len  = 1;
    data_format_config.last_bit  = 0;
    data_format_config.first_bit = 0;
    data_format_config.max_bit   = 0;
    data_format_config.min_bit   = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_ew, &data_format_config);

    /* data register 1: recv Single Turn Value */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len  = drv_data->config.BISSC.st_bits;
    data_format_config.last_bit  = drv_data->config.BISSC.st_bits - 1;
    data_format_config.first_bit = 0;
    data_format_config.max_bit   = drv_data->config.BISSC.st_bits - 1;
    data_format_config.min_bit   = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_st, &data_format_config);

    /* data register 2: recv Multi Turn Value */
	if(drv_data->config.BISSC.mt_bits != 0)
	{
	    data_format_config.mode = sei_data_mode;
	    data_format_config.signed_flag = false;
	    data_format_config.bit_order = sei_bit_lsb_first;
	    data_format_config.word_order = sei_word_nonreverse;
	    data_format_config.word_len = drv_data->config.BISSC.mt_bits;
	    data_format_config.last_bit  = (drv_data->config.BISSC.mt_bits == 0)?0:(drv_data->config.BISSC.mt_bits - 1);
	    data_format_config.first_bit = 0;
	    data_format_config.max_bit   = (drv_data->config.BISSC.mt_bits == 0)?0:(drv_data->config.BISSC.mt_bits - 1);
	    data_format_config.min_bit   = 0;
	    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA,drv_data->sei_data_mt, &data_format_config);
	}

    /* data register 3: check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_msb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 5;
    data_format_config.crc_invert = true;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 5;
    data_format_config.last_bit = 0;
    data_format_config.first_bit = 4;
    data_format_config.max_bit = 4;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0x1F;
    data_format_config.crc_poly =  (BIT0_MASK | BIT1_MASK | BIT4_MASK);
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_crc, &data_format_config);


    /* [3] sei instructions */
    //sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, drv_data->sei_data_ins, 1);   /* recv: 1 bit */
    //sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, drv_data->sei_data_ins, 1);   /* recv: 1 bit */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_SEND, SEI_INSTR_M_CK_RISE_FALL, drv_data->sei_data_ins, drv_data->sei_data_renid, 10); /* send: mode cmd */
    //sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, drv_data->sei_data_ins, 1);   /* recv: 1 bit */
    //sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, drv_data->sei_data_ins, 1);   /* recv: 1 bit */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_RISE_FALL, drv_data->sei_data_ins, SEI_DATA_CONST_0, 1);  /* wait: 0 */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, SEI_DATA_CONST_1, 1);  /* wait: 1 start */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_ew, 1);   /* error: 1 bit*/
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_st, drv_data->config.BISSC.st_bits);  /* recv: ST*/
    if(drv_data->config.BISSC.mt_bits != 0)
	{
		sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_mt, drv_data->config.BISSC.mt_bits);  /* MT */
    }
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, drv_data->sei_data_crc, 5);   /* CRC */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_HIGH, drv_data->sei_data_ins, SEI_DATA_CONST_0, 0);       /* timeout */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_HALT, SEI_INSTR_M_CK_LOW, drv_data->sei_data_ins, drv_data->sei_data_ins, 0);

	/* [9] engine config */
    engine_config.arming_mode = sei_arming_wait_trigger;
    engine_config.data_cdm_idx   = 0;
    engine_config.data_base_idx  = 0;
    engine_config.init_instr_idx = drv_data->idx_start;
    engine_config.wdg_enable = false;
    sei_engine_config_init(drv_data->sei_base, drv_data->sei_index, &engine_config);
    sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, true);

	/* [10] trigger config */
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_same_as_input;
	trgm_output_cfg.input  = drv_data->sei_input0;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output0,&trgm_output_cfg);

	trgm_output_cfg.input  = drv_data->sei_input1;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output1,&trgm_output_cfg);
	
    trigger_input_conifg.trig_period_arming_mode = sei_arming_wait_trigger;
    trigger_input_conifg.trig_period_sync_enable = false;

	trigger_input_conifg.trig_in0_enable = true;
	trigger_input_conifg.trig_in0_select = drv_data->sei_output0;

	trigger_input_conifg.trig_in1_enable = true;
	trigger_input_conifg.trig_in1_select = drv_data->sei_output1;
    sei_trigger_input_config_init(drv_data->sei_base, drv_data->sei_index, &trigger_input_conifg);

	return rtn;
}

static int16_t _config_ssi(drv_encdata_t *drv_data)
{
	int16_t rtn = SERVO_OK;
	sei_tranceiver_config_t tranceiver_config = {0};
	sei_data_format_config_t data_format_config = {0};
	sei_engine_config_t engine_config = {0};
	//sei_state_transition_config_t state_transition_config = {0};
	//sei_state_transition_latch_config_t state_transition_latch_config = {0};
	//sei_sample_config_t sample_config = {0};
	//sei_update_config_t update_config = {0};
	sei_trigger_input_config_t trigger_input_conifg = {0};
	trgm_output_t trgm_output_cfg;

	//static uint8_t instr_idx = 0;
	drv_data->idx_start  = instr_idx;
	

	//set sei as bissc
	sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, false);

    /* [1] tranceiver config */
    tranceiver_config.mode = sei_synchronous_master_mode;
    tranceiver_config.tri_sample = false;
    tranceiver_config.src_clk_freq = clock_get_frequency(drv_data->sei_clock_name);
    tranceiver_config.synchronous_master_config.data_idle_high_z = false;
    tranceiver_config.synchronous_master_config.data_idle_state = sei_idle_high_state;
    tranceiver_config.synchronous_master_config.clock_idle_high_z = false;
    tranceiver_config.synchronous_master_config.clock_idle_state = sei_idle_high_state;
	//set baud rate
    tranceiver_config.synchronous_master_config.baudrate = drv_data->config.BISSC.bd_rate;
    sei_tranceiver_config_init(drv_data->sei_base, drv_data->sei_index, &tranceiver_config);
    sei_set_xcvr_rx_point(drv_data->sei_base, drv_data->sei_index, sei_get_xcvr_ck0_point(drv_data->sei_base, drv_data->sei_index));
    sei_set_xcvr_tx_point(drv_data->sei_base, drv_data->sei_index, sei_get_xcvr_ck1_point(drv_data->sei_base, drv_data->sei_index));

	/* [2] data register config */
    /* data register 2: recv Multi Turn Value */
	if(drv_data->config.BISSC.mt_bits != 0)
	{
	    data_format_config.mode = sei_data_mode;
	    data_format_config.signed_flag = false;
	    data_format_config.bit_order = sei_bit_msb_first;
	    data_format_config.word_order = sei_word_nonreverse;
	    data_format_config.word_len = drv_data->config.BISSC.mt_bits;
	    data_format_config.last_bit  = 0;
	    data_format_config.first_bit = (drv_data->config.BISSC.mt_bits == 0)?0:(drv_data->config.BISSC.mt_bits - 1);
	    data_format_config.max_bit   = (drv_data->config.BISSC.mt_bits == 0)?0:(drv_data->config.BISSC.mt_bits - 1);
	    data_format_config.min_bit   = 0;
	    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA,drv_data->sei_data_mt, &data_format_config);
	}
    /* data register 3: recv Single Turn Value */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_msb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len  = drv_data->config.BISSC.st_bits;
    data_format_config.last_bit  = 0;
    data_format_config.first_bit = drv_data->config.BISSC.st_bits - 1;
    data_format_config.max_bit   = drv_data->config.BISSC.st_bits - 1;
    data_format_config.min_bit   = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_st, &data_format_config);


    /* [3] sei instructions */
    //instr_idx = 0;
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, SEI_DATA_CONST_0, 1);  /* ACK:0 */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_ins, SEI_DATA_CONST_1, 1);  /* START:1 */
	if(drv_data->config.BISSC.mt_bits != 0)
	{
		sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_mt, drv_data->config.BISSC.mt_bits);  /* MT */
    }
	sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_FALL_RISE, drv_data->sei_data_crc, drv_data->sei_data_st, drv_data->config.BISSC.st_bits);  /* ST */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV, SEI_INSTR_M_CK_HIGH, drv_data->sei_data_ins, SEI_DATA_CONST_0, 0);       /* timeout */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_WAIT, SEI_INSTR_M_CK_HIGH, drv_data->sei_data_ins, SEI_DATA_CONST_1, 0);
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_HALT, SEI_INSTR_M_CK_LOW, drv_data->sei_data_ins, drv_data->sei_data_ins, 0);

#if 0 
	/* [4] state transition config */
    /* latch0 */
    state_transition_config.disable_clk_check = false;
    state_transition_config.clk_cfg = sei_state_tran_condition_fall_leave;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_0_1, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_1_2, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_2_3, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = false;
    state_transition_config.instr_ptr_cfg = sei_state_tran_condition_fall_leave;
    state_transition_config.instr_ptr_value = (instr_idx - 2);
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_3_0, &state_transition_config);

    ///* latch1 */
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = false;
    state_transition_config.instr_ptr_cfg = sei_state_tran_condition_fall_leave;
	state_transition_config.instr_ptr_value = (drv_data->config.BISSC.mt_bits == 0)?(instr_idx_start+2):(instr_idx_start+3);
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_0_1, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_1_2, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_2_3, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_3_0, &state_transition_config);
    
	/* [5] sample config*/
    sample_config.latch_select = drv_data->sei_latch_idx0;
    sei_sample_config_init(drv_data->sei_base, drv_data->sei_index, &sample_config);

    /* [6] update config*/
    update_config.pos_data_idx = drv_data->sei_data_st;
    update_config.rev_data_idx = drv_data->sei_data_mt;
    update_config.pos_data_use_rx = true;
    update_config.rev_data_use_rx = true;
    update_config.update_on_err = false;
    update_config.latch_select = drv_data->sei_latch_idx1;
    update_config.data_register_select = (1 << drv_data->sei_data_mt) |  (1 << drv_data->sei_data_st);    /* MT, ST */
    sei_update_config_init(drv_data->sei_base, drv_data->sei_index, &update_config);

	/* [7] interrupt config */
	//non-interruption

    /* [8] enbale sync timer timestamp */
    synt_enable_timestamp(HPM_SYNT, true);

    /* [10] start engine and latch modules */
    state_transition_latch_config.enable = true;
    state_transition_latch_config.output_select = SEI_CTRL_LATCH_TRAN_0_1;
    state_transition_latch_config.delay = 0;
    sei_state_transition_latch_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, &state_transition_latch_config);

    state_transition_latch_config.enable = true;
    state_transition_latch_config.output_select = SEI_CTRL_LATCH_TRAN_0_1;
    state_transition_latch_config.delay = 0;
    sei_state_transition_latch_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, &state_transition_latch_config);
    sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, true);

#endif

	/* [9] engine config */
    engine_config.arming_mode = sei_arming_wait_trigger;
    engine_config.data_cdm_idx   = 0;
    engine_config.data_base_idx  = 0;
    engine_config.init_instr_idx = drv_data->idx_start;
    engine_config.wdg_enable = false;
    sei_engine_config_init(drv_data->sei_base, drv_data->sei_index, &engine_config);



	/* [10] trigger config */
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_same_as_input;
	trgm_output_cfg.input  = drv_data->sei_input0;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output0,&trgm_output_cfg);

	trgm_output_cfg.input  = drv_data->sei_input1;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output1,&trgm_output_cfg);
	
    trigger_input_conifg.trig_period_arming_mode = sei_arming_wait_trigger;
    trigger_input_conifg.trig_period_sync_enable = false;

	trigger_input_conifg.trig_in0_enable = true;
	trigger_input_conifg.trig_in0_select = drv_data->sei_output0;

	trigger_input_conifg.trig_in1_enable = true;
	trigger_input_conifg.trig_in1_select = drv_data->sei_output1;
    sei_trigger_input_config_init(drv_data->sei_base, drv_data->sei_index, &trigger_input_conifg);

	return rtn;
}

static int16_t _config_tamagawa(drv_encdata_t *drv_data)
{

	int16_t rtn = SERVO_OK;
	sei_tranceiver_config_t tranceiver_config = {0};
	sei_data_format_config_t data_format_config = {0};
	sei_engine_config_t engine_config = {0};
	//sei_state_transition_config_t state_transition_config = {0};
	//sei_state_transition_latch_config_t state_transition_latch_config = {0};
	//sei_sample_config_t sample_config = {0};
	//sei_update_config_t update_config = {0};
	sei_trigger_input_config_t trigger_input_conifg = {0};
	trgm_output_t trgm_output_cfg;

	//static uint8_t instr_idx = 0;
    drv_data->idx_start = instr_idx;
	
	//set sei as bissc
	sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, false);
    synt_enable_timestamp(HPM_SYNT, true);

    /* [1] tranceiver config */
    tranceiver_config.mode = sei_asynchronous_mode;
    tranceiver_config.tri_sample = false;
    tranceiver_config.src_clk_freq = clock_get_frequency(drv_data->sei_clock_name);
    tranceiver_config.asynchronous_config.wait_len = 0;
    tranceiver_config.asynchronous_config.data_len = 8;
    tranceiver_config.asynchronous_config.parity_enable = false;
    tranceiver_config.asynchronous_config.data_idle_high_z = false;
    tranceiver_config.asynchronous_config.data_idle_state = sei_idle_high_state;
    tranceiver_config.asynchronous_config.baudrate = drv_data->config.TAMAGAWA.bd_rate;
    sei_tranceiver_config_init(drv_data->sei_base, drv_data->sei_index, &tranceiver_config);

    /* [2] data register config */
    /* data register 2: send CF */
    //data_format_config.mode = sei_data_mode;
    //data_format_config.signed_flag = false;
    //data_format_config.bit_order = sei_bit_lsb_first;
    //data_format_config.word_order = sei_word_nonreverse;
    //data_format_config.word_len = 8;
    //data_format_config.last_bit = 7;
    //data_format_config.first_bit = 0;
    //data_format_config.max_bit = 7;
    //data_format_config.min_bit = 0;
    //sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_tcf, &data_format_config);
    //sei_set_data_value(drv_data->sei_base, drv_data->sei_data_tcf, TAMAGAWA_DATA_ID3);    /* Data ID 3 */

    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_CMD, drv_data->sei_index, &data_format_config);


    /* data register 3: recv CF */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcf, &data_format_config);
    /* data register 4: recv SF  */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rsf, &data_format_config);
    /* data register 5: recv ABS0 ABS1 ABS2 */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 24;
    data_format_config.last_bit = 23;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 23;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rabs, &data_format_config);
    /* data register 6: recv ENID */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_renid, &data_format_config);
    /* data register 7: recv ABM0 ABM1 ABM2 */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 24;
    data_format_config.last_bit = 23;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 23;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rabm, &data_format_config);
    /* data register 8: recv ALMC */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_ralmc, &data_format_config);
    /* data register 9: check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.crc_invert = false;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0;
    data_format_config.crc_poly = 1;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcrc, &data_format_config);

    /* [3] instructions */
    //instr_idx = 0;
    //sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_non, drv_data->sei_data_tcf, 8);  /* Send CF */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_non, drv_data->sei_cmd, 8);  /* Send CF */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rcf, 8);  /* CF */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rsf, 8);  /* SF */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rabs, 24); /* ST(POS) */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_renid, 8);  /* ENID:0x17 */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rabm, 24); /* MT */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_ralmc, 8);  /* ALMC */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_non, drv_data->sei_data_rcrc, 8);  /* CRC */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_HALT, 0, drv_data->sei_data_non, drv_data->sei_data_non, 0);

#if 0
    /* [4] sample config*/
    sample_config.latch_select = drv_data->sei_latch_idx0;
    sei_sample_config_init(drv_data->sei_base, drv_data->sei_index, &sample_config);

    /* [5] update config*/
    update_config.pos_data_idx = drv_data->sei_data_rabs;
    update_config.rev_data_idx = drv_data->sei_data_rabm;
    update_config.pos_data_use_rx = true;
    update_config.rev_data_use_rx = true;
    update_config.update_on_err = false;
    update_config.latch_select = drv_data->sei_latch_idx1;
    update_config.data_register_select = (1 << drv_data->sei_data_rabs) | (1 << drv_data->sei_data_rabm);    /* SEI_DAT_5, SEI_DAT_7 */
    sei_update_config_init(drv_data->sei_base, drv_data->sei_index, &update_config);

    /* [6] state transition config */
    /* latch0 */
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = false;
    state_transition_config.instr_ptr_cfg = sei_state_tran_condition_fall_leave;
    state_transition_config.instr_ptr_value = 0;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_0_1, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_1_2, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_2_3, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, SEI_CTRL_LATCH_TRAN_3_0, &state_transition_config);

    state_transition_latch_config.enable = true;
    state_transition_latch_config.output_select = SEI_CTRL_LATCH_TRAN_0_1;
    state_transition_latch_config.delay = (48 * (clock_get_frequency(clock_mot0) / 1000000)) / 100;    /*  unit: 1us, 0.48us */
    sei_state_transition_latch_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx0, &state_transition_latch_config);



    /* latch1 */
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = false;
    state_transition_config.instr_ptr_cfg = sei_state_tran_condition_fall_leave;
    state_transition_config.instr_ptr_value = (instr_idx - 2);
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_0_1, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_1_2, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_2_3, &state_transition_config);
    state_transition_config.disable_clk_check = true;
    state_transition_config.disable_txd_check = true;
    state_transition_config.disable_rxd_check = true;
    state_transition_config.disable_timeout_check = true;
    state_transition_config.disable_instr_ptr_check = true;
    sei_state_transition_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, SEI_CTRL_LATCH_TRAN_3_0, &state_transition_config);

    state_transition_latch_config.enable = true;
    state_transition_latch_config.output_select = SEI_CTRL_LATCH_TRAN_0_1;
    state_transition_latch_config.delay = 0;
    sei_state_transition_latch_config_init(drv_data->sei_base, drv_data->sei_index, drv_data->sei_latch_idx1, &state_transition_latch_config);
#endif

    /* [7] engine config */
    engine_config.arming_mode = sei_arming_wait_trigger;
    engine_config.data_cdm_idx = 0;
    engine_config.data_base_idx = 0;
    engine_config.init_instr_idx = drv_data->idx_start;
    engine_config.wdg_enable = true;
    engine_config.wdg_action = sei_wdg_exec_exception_instr;
    engine_config.wdg_instr_idx = (instr_idx - 1);
    engine_config.wdg_time = 1000;    /* 1000 bits time */
    sei_engine_config_init(drv_data->sei_base, drv_data->sei_index, &engine_config);
    sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, true);


    sei_set_trig_input_command_value(drv_data->sei_base, drv_data->sei_index, sei_trig_in0, TAMAGAWA_DATA_ID3);
    sei_set_trig_input_command_value(drv_data->sei_base, drv_data->sei_index, sei_trig_in1, TAMAGAWA_DATA_ID3);

	/* [10] trigger config */
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_same_as_input;
	trgm_output_cfg.input  = drv_data->sei_input0;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output0,&trgm_output_cfg);

	trgm_output_cfg.input  = drv_data->sei_input1;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output1,&trgm_output_cfg);
	
    trigger_input_conifg.trig_period_arming_mode = sei_arming_wait_trigger;
    trigger_input_conifg.trig_period_sync_enable = false;

	trigger_input_conifg.trig_in0_enable = true;
	trigger_input_conifg.trig_in0_select = drv_data->sei_output0;

	trigger_input_conifg.trig_in1_enable = true;
	trigger_input_conifg.trig_in1_select = drv_data->sei_output1;
    sei_trigger_input_config_init(drv_data->sei_base, drv_data->sei_index, &trigger_input_conifg);


    return rtn;
}


static int16_t _config_tamagawa_reset(drv_encdata_t *drv_data,uint8_t tamagawa_id)
{

	int16_t rtn = SERVO_OK;
	sei_tranceiver_config_t tranceiver_config = {0};
	sei_data_format_config_t data_format_config = {0};
	sei_engine_config_t engine_config = {0};

	//static uint8_t instr_idx = 0;
    uint8_t instr_idx_start  = drv_data->idx_start;
	
	//set sei as bissc
	sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, false);

    /* [1] tranceiver config */
    tranceiver_config.mode = sei_asynchronous_mode;
    tranceiver_config.tri_sample = false;
    tranceiver_config.src_clk_freq = clock_get_frequency(drv_data->sei_clock_name);
    tranceiver_config.asynchronous_config.wait_len = 0;
    tranceiver_config.asynchronous_config.data_len = 8;
    tranceiver_config.asynchronous_config.parity_enable = false;
    tranceiver_config.asynchronous_config.data_idle_high_z = false;
    tranceiver_config.asynchronous_config.data_idle_state = sei_idle_high_state;
    tranceiver_config.asynchronous_config.baudrate = drv_data->config.TAMAGAWA.bd_rate;
    sei_tranceiver_config_init(drv_data->sei_base, drv_data->sei_index, &tranceiver_config);

    /* [2] data register config */
    /* data register 2: send CF */
    //data_format_config.mode = sei_data_mode;
    //data_format_config.signed_flag = false;
    //data_format_config.bit_order = sei_bit_lsb_first;
    //data_format_config.word_order = sei_word_nonreverse;
    //data_format_config.word_len = 8;
    //data_format_config.last_bit = 7;
    //data_format_config.first_bit = 0;
    //data_format_config.max_bit = 7;
    //data_format_config.min_bit = 0;
    //sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_tcf, &data_format_config);
    //sei_set_data_value(drv_data->sei_base, drv_data->sei_data_tcf, tamagawa_id);    /* Data ID */

    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_CMD, drv_data->sei_cmd, &data_format_config);

    /* data register 3: recv CF */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcf, &data_format_config);
    /* data register 4: recv SF  */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rsf, &data_format_config);
    /* data register 5: recv ABS0 ABS1 ABS2 */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 24;
    data_format_config.last_bit = 23;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 23;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_ralmc, &data_format_config);
    /* data register 9: check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.crc_invert = false;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0;
    data_format_config.crc_poly = 1;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcrc, &data_format_config);

    /* [3] instructions */
    //instr_idx = 0;
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_non, drv_data->sei_cmd, 8);  /* Send CF */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rcf, 8);  /* CF */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rsf, 8);  /* SF */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_non, drv_data->sei_data_rcrc, 8);  /* CRC */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_HALT, 0, drv_data->sei_data_non, drv_data->sei_data_non, 0);


    /* [7] engine config */
    engine_config.arming_mode = sei_arming_wait_trigger;
    engine_config.data_cdm_idx = 0;
    engine_config.data_base_idx = 0;
    engine_config.init_instr_idx = drv_data->idx_start;
    engine_config.wdg_enable = true;
    engine_config.wdg_action = sei_wdg_exec_exception_instr;
    engine_config.wdg_instr_idx = (instr_idx - 1);
    engine_config.wdg_time = 1000;    /* 1000 bits time */
    sei_engine_config_init(drv_data->sei_base, drv_data->sei_index, &engine_config);
    sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, true);


    sei_set_trig_input_command_value(drv_data->sei_base, drv_data->sei_index, sei_trig_in_soft, tamagawa_id);

    //reset idx
    instr_idx = drv_data->idx_start;


    return rtn;
}




static int16_t _config_nikon(drv_encdata_t *drv_data)
{

	int16_t rtn = SERVO_OK;
	sei_tranceiver_config_t tranceiver_config = {0};
	sei_data_format_config_t data_format_config = {0};
	sei_engine_config_t engine_config = {0};
	sei_trigger_input_config_t trigger_input_conifg = {0};
	trgm_output_t trgm_output_cfg;

    drv_data->idx_start = instr_idx;
	
	//set sei as bissc
	sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, false);
    synt_enable_timestamp(HPM_SYNT, true);

    /* [1] tranceiver config */
    tranceiver_config.mode = sei_asynchronous_mode;
    tranceiver_config.tri_sample = false;
    tranceiver_config.src_clk_freq = clock_get_frequency(drv_data->sei_clock_name);
    tranceiver_config.asynchronous_config.wait_len = 0;
    tranceiver_config.asynchronous_config.data_len = 16;
    tranceiver_config.asynchronous_config.parity_enable = false;
    tranceiver_config.asynchronous_config.data_idle_high_z = false;
    tranceiver_config.asynchronous_config.data_idle_state = sei_idle_high_state;
    tranceiver_config.asynchronous_config.baudrate = drv_data->config.TAMAGAWA.bd_rate;
    sei_tranceiver_config_init(drv_data->sei_base, drv_data->sei_index, &tranceiver_config);


    /* [2] data register config */
    /* data register 2: send Sink Code */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 3;
    data_format_config.last_bit = 2;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 2;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_tcf, &data_format_config);
    sei_set_data_value(drv_data->sei_base, drv_data->sei_data_tcf, NIKON_SEND_SINK_CODE);

    /* CMD register: send CDF0 */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 10;
    data_format_config.last_bit = 9;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 9;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_CMD, drv_data->sei_index, &data_format_config);

    /* data register 3: CDF check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 3;
    data_format_config.crc_invert = false;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 3;
    data_format_config.last_bit = 2;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 2;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0;
    data_format_config.crc_poly = (BIT0_MASK | BIT1_MASK);
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcf, &data_format_config);

    /* data register 4: recv IF.EAX */
    data_format_config.mode = sei_check_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 6;
    data_format_config.last_bit = 5;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 5;
    data_format_config.min_bit = 0;
    data_format_config.gold_value = NIKON_REV_SINK_CODE;    /* checked value */
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rsf, &data_format_config);

    /* data register 5: recv IF.CC */
    data_format_config.mode = sei_check_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 6;
    data_format_config.last_bit = 5;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 5;
    data_format_config.min_bit = 0;
    data_format_config.gold_value = NIKON_CDF0;    /* checked value */
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_renid, &data_format_config);

    /* data register 6: recv IF.ES */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 4;
    data_format_config.last_bit = 3;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 3;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_ralmc, &data_format_config);

    /* data register 7: recv ST */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 24;
    data_format_config.last_bit = 23;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 23;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rabs, &data_format_config);

    /* data register 8: recv MT */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 16;
    data_format_config.last_bit = 15;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 15;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rabm, &data_format_config);


    /* data register 9: check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.crc_invert = false;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0;
    data_format_config.crc_poly = (BIT0_MASK | BIT2_MASK | BIT3_MASK | BIT4_MASK);
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcrc, &data_format_config);

    /* [3] instructions */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_non, drv_data->sei_data_tcf, 3);            /* Send Sink Code */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_rcf, drv_data->sei_cmd, 10);                /* Send CDF0 */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_non, drv_data->sei_data_rcf, 3);            /* Send CRC */

    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rsf,   6);       /* Recv IF.EAX*/
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_renid, 6);     /* Recv IF.CC*/
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_ralmc, 4);     /* Recv IF.ES*/
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rabs, 24);     /* Recv ST */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rabm, 16);     /* Recv MT */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_non ,  drv_data->sei_data_rcrc, 8);       /* Recv CRC */
    sei_set_instr(drv_data->sei_base, instr_idx++, SEI_INSTR_OP_HALT,     0, drv_data->sei_data_non , drv_data->sei_data_non,   0);


    /* [7] engine config */
    engine_config.arming_mode = sei_arming_wait_trigger;
    engine_config.data_cdm_idx = 0;
    engine_config.data_base_idx = 0;
    engine_config.init_instr_idx = drv_data->idx_start;
    engine_config.wdg_enable = true;
    engine_config.wdg_action = sei_wdg_exec_exception_instr;
    engine_config.wdg_instr_idx = (instr_idx - 1);
    engine_config.wdg_time = 1000;    /* 1000 bits time */
    sei_engine_config_init(drv_data->sei_base, drv_data->sei_index, &engine_config);
    sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, true);


    //config command
    sei_set_trig_input_command_value(drv_data->sei_base, drv_data->sei_index, sei_trig_in0, NIKON_CDF0);
    sei_set_trig_input_command_value(drv_data->sei_base, drv_data->sei_index, sei_trig_in1, NIKON_CDF0);

	/* [10] trigger config */
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_same_as_input;
	trgm_output_cfg.input  = drv_data->sei_input0;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output0,&trgm_output_cfg);

	trgm_output_cfg.input  = drv_data->sei_input1;
	trgm_output_config(drv_data->trgm_base,drv_data->sei_output1,&trgm_output_cfg);
	
    trigger_input_conifg.trig_period_arming_mode = sei_arming_wait_trigger;
    trigger_input_conifg.trig_period_sync_enable = false;

	trigger_input_conifg.trig_in0_enable = true;
	trigger_input_conifg.trig_in0_select = drv_data->sei_output0;

	trigger_input_conifg.trig_in1_enable = true;
	trigger_input_conifg.trig_in1_select = drv_data->sei_output1;
    sei_trigger_input_config_init(drv_data->sei_base, drv_data->sei_index, &trigger_input_conifg);


    return rtn;
}

static int16_t _config_nikon_reset(drv_encdata_t *drv_data,uint16_t idf)
{

	int16_t rtn = SERVO_OK;
	sei_tranceiver_config_t tranceiver_config = {0};
	sei_data_format_config_t data_format_config = {0};
	sei_engine_config_t engine_config = {0};
	//sei_trigger_input_config_t trigger_input_conifg = {0};
	//trgm_output_t trgm_output_cfg;

    uint8_t instr_idx_start  = drv_data->idx_start;
	
	//set sei as bissc
	sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, false);
    synt_enable_timestamp(HPM_SYNT, true);

    /* [1] tranceiver config */
    tranceiver_config.mode = sei_asynchronous_mode;
    tranceiver_config.tri_sample = false;
    tranceiver_config.src_clk_freq = clock_get_frequency(drv_data->sei_clock_name);
    tranceiver_config.asynchronous_config.wait_len = 0;
    tranceiver_config.asynchronous_config.data_len = 16;
    tranceiver_config.asynchronous_config.parity_enable = false;
    tranceiver_config.asynchronous_config.data_idle_high_z = false;
    tranceiver_config.asynchronous_config.data_idle_state = sei_idle_high_state;
    tranceiver_config.asynchronous_config.baudrate = drv_data->config.TAMAGAWA.bd_rate;
    sei_tranceiver_config_init(drv_data->sei_base, drv_data->sei_index, &tranceiver_config);


    /* [2] data register config */
    /* data register 2: send Sink Code */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 3;
    data_format_config.last_bit = 2;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 2;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_tcf, &data_format_config);
    sei_set_data_value(drv_data->sei_base, drv_data->sei_data_tcf, NIKON_SEND_SINK_CODE);

    /* CMD register: send CDF0 */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 10;
    data_format_config.last_bit = 9;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 9;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_CMD, drv_data->sei_index, &data_format_config);
    //sei_set_command_value(drv_data->sei_base, drv_data->sei_index, idf);

    /* data register 3: CDF check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 3;
    data_format_config.crc_invert = false;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 3;
    data_format_config.last_bit = 2;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 2;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0;
    data_format_config.crc_poly = (BIT0_MASK | BIT1_MASK);
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcf, &data_format_config);

    /* data register 4: recv IF.EAX */
    data_format_config.mode = sei_check_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 6;
    data_format_config.last_bit = 5;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 5;
    data_format_config.min_bit = 0;
    data_format_config.gold_value = NIKON_REV_SINK_CODE;    /* checked value */
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rsf, &data_format_config);

    /* data register 5: recv IF.CC */
    data_format_config.mode = sei_check_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 6;
    data_format_config.last_bit = 5;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 5;
    data_format_config.min_bit = 0;
    data_format_config.gold_value = idf;    /* checked value */
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_renid, &data_format_config);

    /* data register 6: recv IF.ES */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 4;
    data_format_config.last_bit = 3;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 3;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_ralmc, &data_format_config);

    /* data register 7: recv ST */
    data_format_config.mode = sei_data_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 24;
    data_format_config.last_bit = 23;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 23;
    data_format_config.min_bit = 0;
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rabs, &data_format_config);


    /* data register 9: check crc */
    data_format_config.mode = sei_crc_mode;
    data_format_config.signed_flag = false;
    data_format_config.bit_order = sei_bit_lsb_first;
    data_format_config.word_order = sei_word_nonreverse;
    data_format_config.word_len = 8;
    data_format_config.crc_invert = false;
    data_format_config.crc_shift_mode = false;
    data_format_config.crc_len = 8;
    data_format_config.last_bit = 7;
    data_format_config.first_bit = 0;
    data_format_config.max_bit = 7;
    data_format_config.min_bit = 0;
    data_format_config.crc_init_value = 0;
    data_format_config.crc_poly = (BIT0_MASK | BIT2_MASK | BIT3_MASK | BIT4_MASK);
    sei_cmd_data_format_config_init(drv_data->sei_base, SEI_SELECT_DATA, drv_data->sei_data_rcrc, &data_format_config);

    /* [3] instructions */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_non, drv_data->sei_data_tcf, 3);            /* Send Sink Code */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_rcf, drv_data->sei_cmd, 10);                /* Send CDF0 */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_SEND, 0, drv_data->sei_data_non, drv_data->sei_data_rcf, 3);            /* Send CRC */

    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rsf,   6);       /* Recv IF.EAX*/
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_renid, 6);     /* Recv IF.CC*/
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_ralmc, 4);     /* Recv IF.ES*/
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_rcrc, drv_data->sei_data_rabs, 24);     /* Recv ST */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_RECV_WDG, 0, drv_data->sei_data_non ,  drv_data->sei_data_rcrc, 8);       /* Recv CRC */
    sei_set_instr(drv_data->sei_base, instr_idx_start++, SEI_INSTR_OP_HALT,     0, drv_data->sei_data_non , drv_data->sei_data_non,   0);


    /* [7] engine config */
    engine_config.arming_mode = sei_arming_wait_trigger;
    engine_config.data_cdm_idx = 0;
    engine_config.data_base_idx = 0;
    engine_config.init_instr_idx = instr_idx_start;
    engine_config.wdg_enable = true;
    engine_config.wdg_action = sei_wdg_exec_exception_instr;
    engine_config.wdg_instr_idx = (instr_idx_start - 1);
    engine_config.wdg_time = 1000;    /* 1000 bits time */
    sei_engine_config_init(drv_data->sei_base, drv_data->sei_index, &engine_config);
    sei_set_engine_enable(drv_data->sei_base, drv_data->sei_index, true);
    

    sei_set_trig_input_command_value(drv_data->sei_base, drv_data->sei_index, sei_trig_in_soft, idf);
    //reset idx
    instr_idx = drv_data->idx_start;

    return rtn;
}



static int16_t _config(hal_encoder_t * const me,hal_encoder_config_t *cfg)
{
	int16_t rtn = SERVO_OK;
	drv_encdata_t *drv_data = (drv_encdata_t *)me->base.driver_data;

	memcpy(&drv_data->config, cfg,sizeof(drv_data->config));
	
	switch (drv_data->config.enc_type) 
	{
		case HAL_ENC_TYPE_ABZ:

            rtn = _set_enc_channel_dir(drv_data,DRV_ENC_CHN_A,DRV_ENC_DIR_INPUT);
            rtn = _set_enc_channel_dir(drv_data,DRV_ENC_CHN_B,DRV_ENC_DIR_INPUT);
			rtn = _config_abz(drv_data);

		break;
		case HAL_ENC_TYPE_BISSC:
            rtn = _config_sei_pin(drv_data);
			rtn = _config_bissc(drv_data);
		break;
        case HAL_ENC_TYPE_TAMAGAWA:
            rtn = _config_sei_pin(drv_data);
            rtn = _config_tamagawa(drv_data);
        break;
        case HAL_ENC_TYPE_SSI:
            rtn = _config_sei_pin(drv_data);
            rtn = _config_ssi(drv_data);
        break;
        case HAL_ENC_TYPE_NIKON:
            rtn = _config_sei_pin(drv_data);
            rtn = _config_nikon(drv_data);
        break;
        case HAL_ENC_TYPE_ENDATA2X:
            rtn = _config_sei_pin(drv_data);
			rtn = _config_endata2x(drv_data);
		break;
		default:
			rtn = SERVO_NG;
		break;
	}


	return rtn;
}


static int16_t _get_multi_pos(hal_encoder_t * const me,uint32_t *pos)
{
	int16_t rtn = SERVO_OK;
	drv_encdata_t *drv_data = (drv_encdata_t *)me->base.driver_data;


	switch (drv_data->config.enc_type) 
	{
		case HAL_ENC_TYPE_ABZ:
			*pos = 0;
		break;
        case HAL_ENC_TYPE_ENDATA2X:
		case HAL_ENC_TYPE_BISSC:
			*pos = (drv_data->config.BISSC.mt_bits == 0)?0:sei_get_data_value(drv_data->sei_base, drv_data->sei_data_mt);
		break;
        case HAL_ENC_TYPE_TAMAGAWA:
            if(drv_data->config.TAMAGAWA.st_bits <= 24)
            {
                *pos = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rabm);
            }
            else 
            {
                *pos = (sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rabm) & 0xFFFF); 
            }
		break;
		case HAL_ENC_TYPE_SSI:
			*pos = (drv_data->config.BISSC.mt_bits == 0)?0:sei_get_data_value(drv_data->sei_base, drv_data->sei_data_mt);
		break;
        case HAL_ENC_TYPE_NIKON:
			*pos = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rabm);
		break;
		default:
			*pos = 0;
			return SERVO_NG;
		break;
	}

	return rtn;
}


static int16_t _get_single_pos(hal_encoder_t * const me,uint32_t *pos)
{

	int16_t rtn = SERVO_OK;
	drv_encdata_t *drv_data = (drv_encdata_t *)me->base.driver_data;


	switch (drv_data->config.enc_type) 
	{
		case HAL_ENC_TYPE_ABZ:
			*pos = QEIV2_COUNT_PH_PHCNT_GET(qeiv2_get_count_on_snap0_event(drv_data->qei_base,qeiv2_counter_type_phase));
		break;

        case HAL_ENC_TYPE_ENDATA2X:
		case HAL_ENC_TYPE_BISSC:
			*pos = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_st);
		break;

        case HAL_ENC_TYPE_TAMAGAWA:
            if(drv_data->config.TAMAGAWA.st_bits <= 24)
            {
                *pos = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rabs);
            }
            else 
            {
                *pos = (sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rabs) | ((sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rabm) & 0xFFFF) << 8));
            }
        break;
		case HAL_ENC_TYPE_SSI:
			*pos = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_st);
		break;
        case HAL_ENC_TYPE_NIKON:
			*pos = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rabs);
        break;
		default:
			*pos = 0;
			return SERVO_NG;
		break;
	}

	return rtn;
}


static int16_t _set_pos(hal_encoder_t * const me,uint32_t *pos)
{
	int16_t rtn = SERVO_OK;
	drv_encdata_t *drv_data = (drv_encdata_t *)me->base.driver_data;
	uint32_t pos_tmp;
	switch (drv_data->config.enc_type) 
	{
		case HAL_ENC_TYPE_ABZ:
			pos_tmp = *pos;
			qeiv2_set_phase_cnt(drv_data->qei_base, pos_tmp);
		break;

		case HAL_ENC_TYPE_BISSC:
        case HAL_ENC_TYPE_TAMAGAWA:
        case HAL_ENC_TYPE_SSI:
        case HAL_ENC_TYPE_NIKON:
        case HAL_ENC_TYPE_ENDATA2X:
		default:
			return SERVO_NG;
		break;
	}

	return rtn;
}


static int16_t _get_status(hal_encoder_t * const me,hal_enc_status_t *m_status)
{

	int16_t rtn = SERVO_OK;
	uint32_t data;
	drv_encdata_t *drv_data = (drv_encdata_t *)me->base.driver_data;
	uint8_t pin_status = 1;


	switch (drv_data->config.enc_type) 
	{
		case HAL_ENC_TYPE_ABZ:

            pin_status = gpio_read_pin(drv_data->gpio_base, drv_data->gpio_index,drv_data->pin);
			if(pin_status == 0)
            {
                m_status->sts.bits.ERR = 1;
            }

            //get z signal
            uint32_t ltmp = qeiv2_get_status(drv_data->qei_base);
            if(ltmp & QEIV2_EVENT_Z_PHASE_FLAG_MASK)
            {
                m_status->sts.bits.ZCAP = 1;
            }
            
		break;

		case HAL_ENC_TYPE_BISSC:
			data = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_ew);
	
            m_status->sts.bits.ALM = (data & 0x01) ? 0 : 1;
            m_status->sts.bits.ERR = (data & 0x02) ? 0 : 1;
		
		break;

        case HAL_ENC_TYPE_TAMAGAWA:

            data = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_rsf);

            m_status->sts.bits.ALM = (data & 0x01) ? 0 : 1;
            m_status->sts.bits.ALM = (data & 0x02) ? 0 : 1;
            m_status->sts.bits.ERR = (data & 0x04) ? 0 : 1;
            m_status->sts.bits.ERR = (data & 0x08) ? 0 : 1;

            if(m_status->sts.bits.ERR || m_status->sts.bits.ALM)
            {
                data = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_ralmc);
                m_status->err.bits.OS   = data & 0x01;
                m_status->err.bits.FAS  = data & 0x02;
                m_status->err.bits.COUT = data & 0x04;
                m_status->err.bits.OF   = data & 0x08;


                m_status->err.bits.OT        = data & 0x10;
                m_status->err.bits.MTUD      = data & 0x20;
                m_status->err.bits.BAT_ERR   = data & 0x40;
                m_status->err.bits.BAT_ALM   = data & 0x80;
            }
        break;

        case HAL_ENC_TYPE_NIKON:
            data = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_ralmc);

            if((drv_data->sei_data_ralmc & 0xE) != 0)
            {
                m_status->sts.bits.ERR = 1;
                m_status->err.bits.BAT_ERR   = data & 0x2;
                m_status->err.bits.OS        = data & 0x4;
                m_status->err.bits.OT        = data & 0x4;
            }
         break;
        case HAL_ENC_TYPE_ENDATA2X:

			data = sei_get_data_value(drv_data->sei_base, drv_data->sei_data_ew);
            m_status->sts.bits.ERR = (data & 0x01) ? 0 : 1;
		
		break;
        case HAL_ENC_TYPE_SSI:
		default:
			m_status->err.all = 0;
            m_status->sts.all = 0;
			return SERVO_NG;
		break;
	}
	


	return rtn;
}

static int16_t _clear_status(hal_encoder_t * const me,hal_enc_status_t *m_status)
{

	int16_t rtn = SERVO_OK;
	//uint32_t data;
	drv_encdata_t *drv_data = (drv_encdata_t *)me->base.driver_data;


	switch (drv_data->config.enc_type) 
	{
		case HAL_ENC_TYPE_ABZ:
			if(m_status->sts.bits.ZCAP == 1)
            {
                qeiv2_clear_status(drv_data->qei_base,QEIV2_EVENT_Z_PHASE_FLAG_MASK);
            }
		break;

		case HAL_ENC_TYPE_BISSC:
			
		
		break;

        case HAL_ENC_TYPE_TAMAGAWA:
            
        break;
		
		default:
			m_status->err.all = 0;
            m_status->sts.all = 0;
			return SERVO_NG;
		break;
	}
	


	return rtn;
}

static int16_t _set_enc_channel_dir(drv_encdata_t *m_drv,uint8_t m_channel,uint8_t m_dir)
{   
    int16_t rtn = SERVO_OK;
    uint8_t level;

    switch (m_channel) 
    {
        case DRV_ENC_CHN_A:
            
            level = (m_dir == DRV_ENC_DIR_INPUT)?0:1;
            gpio_write_pin(m_drv->gpio_base, m_drv->dea_gpio_index,m_drv->dea_pin,level);
        break;

        case DRV_ENC_CHN_B:
            level = (m_dir == DRV_ENC_DIR_INPUT)?0:1;
            gpio_write_pin(m_drv->gpio_base, m_drv->deb_gpio_index,m_drv->deb_pin,level);
        break;

        default:
            rtn = SERVO_NG;

        break;

    
    }

    return rtn;
}