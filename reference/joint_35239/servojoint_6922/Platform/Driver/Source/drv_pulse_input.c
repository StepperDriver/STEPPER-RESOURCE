#include "drv_pulse_input.h"
#include "misc_config.h"
#include "hpm_qeiv2_drv.h"
#include "hpm_gpio_drv.h"
#include "hpm_trgm_drv.h"

static drv_pulin_data_t pulin_driver_data[] = 
{
    {
        .index = 0,
        .trgm_base   = HPM_TRGM0,
		.qei_base    = HPM_QEI1,
		.qei_in      = TRGM_TRGOCFG_QEI1_TRIG_IN,
        .plb_out     = HPM_TRGM0_INPUT_SRC_PLB_OUT00,

        //Enable pin
		.gpio_base  = HPM_GPIO0,
		.ioc_index  = IOC_PAD_PC27,
		.gpio_index = GPIO_DO_GPIOC,
		.pin        = 27,

        .pos_lst    = 0,
        .pos_in     = 0,
    },





};



static const char* pul_dev_name[MISC_ARRAY_NUM(pulin_driver_data)] = 
{
	DEV_NAME_PULIN_FIRST,


};




static int16_t _config(struct hal_pulse_input * const me,hal_pulin_cfg_t *m_cfg);
static int16_t _set_pulse(hal_pulse_input_t * const me,uint32_t *m_pul);
static int16_t _get_delta_pulse(hal_pulse_input_t * const me,int32_t *m_pul);
static int16_t _get_pulse(hal_pulse_input_t * const me,uint32_t *m_pul);
static int16_t _get_status(hal_pulse_input_t * const me,uint8_t *m_status);



static hal_pulin_ops_t _ops = 
{

    .config          = _config,
    .set_pulse       = _set_pulse,
    .get_delta_pulse = _get_delta_pulse,
    .get_pulse       = _get_pulse,
    .get_status      = _get_status,

};



static hal_pulse_input_t pulin_dev[MISC_ARRAY_NUM(pulin_driver_data)];





int16_t drv_pulin_init(void)
{

    int16_t rtn = SERVO_OK;

	for (uint16_t i = 0; i < MISC_ARRAY_NUM(pulin_driver_data); i++) 
	{
        rtn = hal_pulin_register(&pulin_dev[i],pul_dev_name[i], &_ops, &pulin_driver_data[i]);
    }

    return rtn;

}







static int16_t _config(struct hal_pulse_input * const me,hal_pulin_cfg_t *m_cfg)
{
    int16_t rtn = SERVO_OK;
    uint32_t pad_ctl;
    qeiv2_mode_config_t mode_config = {0};
    trgm_output_t trgm_output_cfg;

    qeiv2_work_mode_t w_mode = qeiv2_work_mode_abz;

    drv_pulin_data_t *drv_data = (drv_pulin_data_t *)me->base.driver_data;
    memcpy(&drv_data->cfg,m_cfg,sizeof(drv_data->cfg));

    switch (drv_data->index) 
    {
        case 0:
            HPM_IOC->PAD[IOC_PAD_PC31].FUNC_CTL = IOC_PC31_FUNC_CTL_QEI1_B;
            HPM_IOC->PAD[IOC_PAD_PC30].FUNC_CTL = IOC_PC30_FUNC_CTL_QEI1_A;
        break;
    
    }

    switch (drv_data->cfg.type) 
    {
        case HAL_PULIN_TYPE_AB:

            w_mode = qeiv2_work_mode_abz;

        break;
        case HAL_PULIN_TYPE_PD:

            w_mode = qeiv2_work_mode_pd;

        break;
        case HAL_PULIN_TYPE_UD:

            w_mode = qeiv2_work_mode_ud;

        break;

        default:
            rtn = SERVO_NG;
        break;
    
    }

	//fault IO init
	pad_ctl = IOC_PAD_PAD_CTL_PE_SET(0) | IOC_PAD_PAD_CTL_HYS_SET(0);
	HPM_IOC->PAD[drv_data->ioc_index].PAD_CTL = pad_ctl;
	gpio_set_pin_input(drv_data->gpio_base, drv_data->gpio_index,drv_data->pin);

	//TRGM link PLB to QEI
	trgm_output_cfg.invert = false;
	trgm_output_cfg.type   = trgm_output_pulse_at_input_both_edge;
	trgm_output_cfg.input  = drv_data->plb_out;
	trgm_output_config(drv_data->trgm_base,drv_data->qei_in,&trgm_output_cfg);

	
	//QEI configure
    /*  mode config */
    mode_config.work_mode = w_mode;
    mode_config.spd_tmr_content_sel = qeiv2_spd_tmr_as_spd_tm;
    mode_config.z_count_inc_mode = qeiv2_z_count_inc_on_z_input_assert;
    mode_config.phcnt_max = drv_data->cfg.res_line;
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




static int16_t _set_pulse(hal_pulse_input_t * const me,uint32_t *m_pul)
{
	int16_t rtn = SERVO_OK;
	drv_pulin_data_t *drv_data = (drv_pulin_data_t *)me->base.driver_data;
	uint32_t pos_tmp;

    pos_tmp = *m_pul;

    qeiv2_set_phase_cnt(drv_data->qei_base, pos_tmp);

    drv_data->pos_in  = pos_tmp;
    drv_data->pos_lst = pos_tmp;

	return rtn;
}


static int16_t _get_delta_pulse(hal_pulse_input_t * const me,int32_t *m_pul)
{

	int16_t rtn = SERVO_OK;
    int32_t ltemp = 0;
    int64_t lltemp = 0;
	drv_pulin_data_t *drv_data = (drv_pulin_data_t *)me->base.driver_data;


    drv_data->pos_in = QEIV2_COUNT_PH_PHCNT_GET(qeiv2_get_count_on_snap0_event(drv_data->qei_base,qeiv2_counter_type_phase));

    //get motor position delta in sampling period
    lltemp = drv_data->pos_in - drv_data->pos_lst;
    ltemp  = drv_data->cfg.res_line >> 1;

    lltemp = (lltemp > ltemp) ? (lltemp-drv_data->cfg.res_line) :\
             ((lltemp < -ltemp)?(lltemp + drv_data->cfg.res_line):(lltemp));

    *m_pul = (int32_t)lltemp;

    drv_data->pos_lst = drv_data->pos_in;

	return rtn;
}

static int16_t _get_pulse(hal_pulse_input_t * const me,uint32_t *m_pul)
{

	int16_t rtn = SERVO_OK;
	drv_pulin_data_t *drv_data = (drv_pulin_data_t *)me->base.driver_data;


    drv_data->pos_in = QEIV2_COUNT_PH_PHCNT_GET(qeiv2_get_count_on_snap0_event(drv_data->qei_base,qeiv2_counter_type_phase));


    *m_pul = drv_data->pos_in;

    drv_data->pos_lst = drv_data->pos_in;

	return rtn;
}


static int16_t _get_status(hal_pulse_input_t * const me,uint8_t *m_status)
{

	int16_t rtn = SERVO_OK;
	drv_pulin_data_t *drv_data = (drv_pulin_data_t *)me->base.driver_data;
	uint8_t pin_status = 1;


    pin_status = gpio_read_pin(drv_data->gpio_base, drv_data->gpio_index,drv_data->pin);
    if(pin_status == 0)
    {
        *m_status = 1;
    }


	return rtn;
}



