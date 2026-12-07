#include "drv_pwm.h"
#include "hal_pwm.h"
#include "misc_config.h"
#include "misc_export.h"
#include "hpm_pwmv2_drv.h"
#include "hpm_clock_drv.h"
#include "hpm_trgm_drv.h"

static drv_pwm_data_t pwm_driver_data = 
{
	.base      = HPM_PWM1,

	.shadow_reload = PWMV2_SHADOW_INDEX(0),
	.shadow_start  = PWMV2_SHADOW_INDEX(1),
	.shadow_half   = PWMV2_SHADOW_INDEX(2),
	.shadow_pos    = PWMV2_SHADOW_INDEX(3),

	.count         = 0x07,
	.channel       = 0x3F,
	.dac           = 0x07,

	.frequency = 16000,   //16KHz
	.dead_time = 1,       //1us
	.offset    = 12,	  //12us
	.reload    = 0,       //unkonw Init function initlization
	.dead_cnt  = 0,       //unkonw Init function initlization
	.offset_cnt = 0,	  //unkonw Init function initlization

	.pair        = true,      //in pair
	.flag        = true,      //three in pair for pwm invert
	.status      = false,     //pwm count status

};

static const char *pwm_name = DEV_NAME_PWM_INVERT;

static hal_pwm_t pwm_dev;

static int16_t _open(hal_pwm_t *const me);
static int16_t _close(hal_pwm_t *const me);
static int16_t _force(hal_pwm_t *const me,int8_t level,bool flag);
static int16_t _force_side(hal_pwm_t *const me,int8_t side,int8_t level,bool flag);

static bool    _get_status(hal_pwm_t * const me);
static uint32_t _get_frequency(hal_pwm_t * const me);
static uint32_t _get_reload(hal_pwm_t * const me);
static uint32_t _get_death_count(hal_pwm_t *const me);

static int16_t _set_frequency(hal_pwm_t * const me,int32_t frequency,int32_t comp,int32_t offset);
static int16_t _set_death_time(hal_pwm_t *const me , int32_t death_time);
static int16_t _set_duty(hal_pwm_t *const me , uint32_t duty_u,uint32_t duty_v,uint32_t duty_w);

static hal_pwm_ops_t _ops = 
{
	.open  = _open,
	.close = _close,
	.force = _force,
	.force_side = _force_side,

	.get_frequency   = _get_frequency,
	.get_reload      = _get_reload,
	.get_death_count = _get_death_count,
	.get_status      = _get_status,

	.set_frequency   = _set_frequency,
	.set_death_time  = _set_death_time,
	.set_duty        = _set_duty,

};



int16_t drv_pwm_init(void)
{
	int16_t rtn = SERVO_OK;

	//int32_t pwm_clock;
	pwmv2_cmp_config_t cmp_cfg[2];
	pwmv2_pair_config_t pwm_cfg;
	pwmv2_cmp_calculate_cfg_t cal;
	//trgm_output_t trgm_output_cfg;

	//enable pin
    HPM_IOC->PAD[IOC_PAD_PC08].FUNC_CTL = IOC_PC08_FUNC_CTL_PWM1_P_0;
    HPM_IOC->PAD[IOC_PAD_PC09].FUNC_CTL = IOC_PC09_FUNC_CTL_PWM1_P_1;
    HPM_IOC->PAD[IOC_PAD_PC10].FUNC_CTL = IOC_PC10_FUNC_CTL_PWM1_P_2;
    HPM_IOC->PAD[IOC_PAD_PC11].FUNC_CTL = IOC_PC11_FUNC_CTL_PWM1_P_3;
	HPM_IOC->PAD[IOC_PAD_PC12].FUNC_CTL = IOC_PC12_FUNC_CTL_PWM1_P_4;
    HPM_IOC->PAD[IOC_PAD_PC13].FUNC_CTL = IOC_PC13_FUNC_CTL_PWM1_P_5;

	//get the clock frequency of pwm module
	//pwm_clock = clock_get_frequency(PWM_CLOCK_NAME);
	pwm_driver_data.pwm_clock = clock_get_frequency(PWM_CLOCK_NAME);
	pwm_driver_data.reload = pwm_driver_data.pwm_clock / pwm_driver_data.frequency - 1;
	pwm_driver_data.dead_cnt = (pwm_driver_data.pwm_clock / 1000000 * pwm_driver_data.dead_time)/2;
	pwm_driver_data.offset_cnt = pwm_driver_data.pwm_clock / 1000000 * pwm_driver_data.offset;

	//pwm module init
	cmp_cfg[0].cmp = pwm_driver_data.reload;          //setup reload
	cmp_cfg[0].enable_half_cmp = false;
	cmp_cfg[0].enable_hrcmp = true;                  //high resolution
	cmp_cfg[0].cmp_source = cmp_value_from_calculate; 
	cmp_cfg[0].cmp_source_index = PWMV2_CALCULATE_INDEX(0);
	cmp_cfg[0].update_trigger = pwm_shadow_register_update_on_rld_cmp_select0;    //from selection 0 update compare value

	cmp_cfg[1].cmp = pwm_driver_data.reload;
	cmp_cfg[1].enable_half_cmp = false;
	cmp_cfg[1].enable_hrcmp = true;
	cmp_cfg[1].cmp_source = cmp_value_from_calculate;
	cmp_cfg[1].cmp_source_index = PWMV2_CALCULATE_INDEX(1);
	cmp_cfg[1].update_trigger = pwm_shadow_register_update_on_rld_cmp_select1;    //from selection 1 update compare value

	pwm_cfg.pwm[0].enable_output = true;
	pwm_cfg.pwm[0].enable_async_fault = false;
	pwm_cfg.pwm[0].enable_sync_fault = false;
	pwm_cfg.pwm[0].invert_output = false;
	pwm_cfg.pwm[0].enable_four_cmp = false;
	pwm_cfg.pwm[0].update_trigger = pwm_reload_update_on_reload;
	pwm_cfg.pwm[0].dead_zone_in_half_cycle = pwm_driver_data.dead_cnt;

	pwm_cfg.pwm[1].enable_output = true;
	pwm_cfg.pwm[1].enable_async_fault = false;
	pwm_cfg.pwm[1].enable_sync_fault = false;
	pwm_cfg.pwm[1].invert_output = false;
	pwm_cfg.pwm[1].enable_four_cmp = false;
	pwm_cfg.pwm[1].update_trigger = pwm_reload_update_on_reload;
	pwm_cfg.pwm[1].dead_zone_in_half_cycle = pwm_driver_data.dead_cnt;

	//disable and reset pwm counter
	pwmv2_disable_counter(HPM_PWM1, pwm_counter_0);
	pwmv2_reset_counter(HPM_PWM1, pwm_counter_0);

	pwmv2_disable_counter(HPM_PWM1, pwm_counter_1);
	pwmv2_reset_counter(HPM_PWM1, pwm_counter_1);

	pwmv2_disable_counter(HPM_PWM1, pwm_counter_2);
	pwmv2_reset_counter(HPM_PWM1, pwm_counter_2);

	//shadow 0 and shadow 1 and shadow 2
	pwmv2_shadow_register_unlock(HPM_PWM1);
	
	//for reload
	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(0), (pwm_driver_data.reload), 0, false);			//for reload            pwm frequency

	//for adc convert and position interrupt
	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(1), 1, 0, false);									//for start				current first interrupt
	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(2), (pwm_driver_data.reload >> 1), 0, false);		//for half reload		current second interrupt
	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(3), (pwm_driver_data.reload -pwm_driver_data.offset_cnt), 0, false);      //for reload *3 / 4	position interrupt	
	
	//for QEI snap
	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(4), ADC_CONVERT_COUNT + 1, 0, false);										//for start	+ Tadc			for QEI snap
	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(5), ((pwm_driver_data.reload >> 1) + ADC_CONVERT_COUNT), 0, false);		//for half reload	+ Tadc	for QEI snap

	//pwmv2_shadow_register_lock(HPM_PWM1);

	//setup compare update source
	cmp_cfg[0].cmp_source_index = PWMV2_CALCULATE_INDEX(0);
	cmp_cfg[1].cmp_source_index = PWMV2_CALCULATE_INDEX(1);
	pwmv2_setup_waveform_in_pair(HPM_PWM1, pwm_channel_0, &pwm_cfg, PWMV2_CMP_INDEX(0), &cmp_cfg[0], 2);


	cmp_cfg[0].cmp_source_index = PWMV2_CALCULATE_INDEX(2);
	cmp_cfg[1].cmp_source_index = PWMV2_CALCULATE_INDEX(3);
	pwmv2_setup_waveform_in_pair(HPM_PWM1, pwm_channel_2, &pwm_cfg, PWMV2_CMP_INDEX(4), &cmp_cfg[0], 2);

	cmp_cfg[0].cmp_source_index = PWMV2_CALCULATE_INDEX(4);
	cmp_cfg[1].cmp_source_index = PWMV2_CALCULATE_INDEX(5);
	pwmv2_setup_waveform_in_pair(HPM_PWM1, pwm_channel_4, &pwm_cfg, PWMV2_CMP_INDEX(8), &cmp_cfg[0], 2);

	//set compare value
	pwmv2_select_cmp_source(HPM_PWM1, PWM_CMP_FIRST_UPDATE, cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(1));		//start		   current	first interrupt
	pwmv2_select_cmp_source(HPM_PWM1, PWM_CMP_SECOND_UPDATE, cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(2));		//half reload	   current second interrupt
	pwmv2_select_cmp_source(HPM_PWM1, PWM_CMP_POSITION_UPDATE, cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(3));	//offset reload  position interrupt

	pwmv2_select_cmp_source(HPM_PWM1, PWM_CMP_QEI_TRGI0, cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(4));			//start + Tadc
	pwmv2_select_cmp_source(HPM_PWM1, PWM_CMP_QEI_TRGI1, cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(5));			//half reload +Tadc

	//setup counter reload value and update point
	pwmv2_counter_select_data_offset_from_shadow_value(HPM_PWM1, pwm_counter_0, PWMV2_SHADOW_INDEX(0));
	pwmv2_reload_select_compare_point0_index(HPM_PWM1,pwm_counter_0,PWM_CMP_FIRST_UPDATE);
	pwmv2_reload_select_compare_point1_index(HPM_PWM1,pwm_counter_0,PWM_CMP_SECOND_UPDATE);
	pwmv2_counter_burst_disable(HPM_PWM1, pwm_counter_0);
	pwmv2_set_reload_update_time(HPM_PWM1, pwm_counter_0, pwm_reload_update_on_reload);


	pwmv2_counter_select_data_offset_from_shadow_value(HPM_PWM1, pwm_counter_1, PWMV2_SHADOW_INDEX(0));
	pwmv2_reload_select_compare_point0_index(HPM_PWM1,pwm_counter_1,PWM_CMP_FIRST_UPDATE);
	pwmv2_reload_select_compare_point1_index(HPM_PWM1,pwm_counter_1,PWM_CMP_SECOND_UPDATE);
	pwmv2_counter_burst_disable(HPM_PWM1, pwm_counter_1);
	pwmv2_set_reload_update_time(HPM_PWM1, pwm_counter_1, pwm_reload_update_on_reload);


	pwmv2_counter_select_data_offset_from_shadow_value(HPM_PWM1, pwm_counter_2, PWMV2_SHADOW_INDEX(0));
	pwmv2_reload_select_compare_point0_index(HPM_PWM1,pwm_counter_2,PWM_CMP_FIRST_UPDATE);
	pwmv2_reload_select_compare_point1_index(HPM_PWM1,pwm_counter_2,PWM_CMP_SECOND_UPDATE);
	pwmv2_counter_burst_disable(HPM_PWM1, pwm_counter_2);
	pwmv2_set_reload_update_time(HPM_PWM1, pwm_counter_2, pwm_reload_update_on_reload);



	//trigout compare output for adc convert
	pwmv2_set_trigout_cmp_index(HPM_PWM1, PWM_TRIG_OUT0, PWM_CMP_FIRST_UPDATE);
	pwmv2_set_trigout_cmp_index(HPM_PWM1, PWM_TRIG_OUT1, PWM_CMP_SECOND_UPDATE);

	//trigout compare output for qei snap
	pwmv2_set_trigout_cmp_index(HPM_PWM1, PWM_TRIG_OUT2, PWM_CMP_QEI_TRGI0);
	pwmv2_set_trigout_cmp_index(HPM_PWM1, PWM_TRIG_OUT3, PWM_CMP_QEI_TRGI1);
	
	//lock shadow register
	pwmv2_shadow_register_lock(HPM_PWM1);


	//enable dac software 
	pwmv2_enable_software_dac_mode(HPM_PWM1,pwm_dac_channel_0);
	pwmv2_enable_software_dac_mode(HPM_PWM1,pwm_dac_channel_1);
	pwmv2_enable_software_dac_mode(HPM_PWM1,pwm_dac_channel_2);

	//calculate module for center align pwm in pair(three) 
	//value0:reload/2 - dac_in/2
	//value0:reload/2 + dac_in/2
	cal.t_param = 4;
	cal.d_param = -4;
	cal.enbale_low_limit = false;
	cal.enable_up_limit =  false;
	cal.low_limit_offset_index = PWMV2_SHADOW_INDEX(1);
	cal.up_limit_offset_index  = PWMV2_SHADOW_INDEX(1);
	cal.low_limit_param        = 0;
	cal.up_limit_param         = 8;
	cal.counter_index = pwm_counter_0;
	cal.in_index = pwm_dac_channel_0;
	cal.in_offset_index = PWMV2_CAL_SHADOW_OFFSET_ZERO;
	pwmv2_setup_cmp_calculate(HPM_PWM1, PWMV2_CALCULATE_INDEX(0), &cal);
	cal.d_param = 4;
	pwmv2_setup_cmp_calculate(HPM_PWM1, PWMV2_CALCULATE_INDEX(1), &cal);

	cal.counter_index = pwm_counter_1;
	cal.in_index = pwm_dac_channel_1;
	cal.d_param = -4;
	pwmv2_setup_cmp_calculate(HPM_PWM1, PWMV2_CALCULATE_INDEX(2), &cal);
	cal.d_param = 4;
	pwmv2_setup_cmp_calculate(HPM_PWM1, PWMV2_CALCULATE_INDEX(3), &cal);

	cal.counter_index = pwm_counter_2;
	cal.in_index = pwm_dac_channel_2;
	cal.d_param = -4;
	pwmv2_setup_cmp_calculate(HPM_PWM1, PWMV2_CALCULATE_INDEX(4), &cal);
	cal.d_param = 4;
	pwmv2_setup_cmp_calculate(HPM_PWM1, PWMV2_CALCULATE_INDEX(5), &cal);

	//set dac value 0% duty default
	pwmv2_set_dac_value(HPM_PWM1,pwm_dac_channel_0,pwm_driver_data.reload << 8);
	pwmv2_set_dac_value(HPM_PWM1,pwm_dac_channel_1,pwm_driver_data.reload << 8);
	pwmv2_set_dac_value(HPM_PWM1,pwm_dac_channel_2,pwm_driver_data.reload << 8);

	//set pwm compare interrupt
	pwmv2_enable_cmp_irq(HPM_PWM1, PWM_CMP_POSITION_UPDATE);
	intc_m_enable_irq_with_priority(IRQn_PWM1, MISC_POS_IRQ_PRIORITY);
	

	// start counter0,counter1,counter2
	pwmv2_enable_multi_counter_sync(HPM_PWM1, 0x07);
	//FIXME:
	pwmv2_start_pwm_output_sync(HPM_PWM1, 0x07);

	////force 0
	//pwmv2_set_force_update_time(pwm_driver_data.base, 0, pwm_force_immediately);
	//pwmv2_set_force_update_time(pwm_driver_data.base, 1, pwm_force_immediately);
	//pwmv2_set_force_update_time(pwm_driver_data.base, 2, pwm_force_immediately);
	//pwmv2_set_force_update_time(pwm_driver_data.base, 3, pwm_force_immediately);
	//pwmv2_set_force_update_time(pwm_driver_data.base, 4, pwm_force_immediately);
	//pwmv2_set_force_update_time(pwm_driver_data.base, 5, pwm_force_immediately);

	//pwmv2_force_update_time_by_shadow(pwm_driver_data.base, 0, pwm_force_update_shadow_immediately);
	//pwmv2_force_update_time_by_shadow(pwm_driver_data.base, 1, pwm_force_update_shadow_immediately);
	//pwmv2_force_update_time_by_shadow(pwm_driver_data.base, 2, pwm_force_update_shadow_immediately);
	//pwmv2_force_update_time_by_shadow(pwm_driver_data.base, 3, pwm_force_update_shadow_immediately);
	//pwmv2_force_update_time_by_shadow(pwm_driver_data.base, 4, pwm_force_update_shadow_immediately);
	//pwmv2_force_update_time_by_shadow(pwm_driver_data.base, 5, pwm_force_update_shadow_immediately);


	//pwmv2_enable_force_by_software(pwm_driver_data.base, 0);
	//pwmv2_enable_force_by_software(pwm_driver_data.base, 1);
	//pwmv2_enable_force_by_software(pwm_driver_data.base, 2);
	//pwmv2_enable_force_by_software(pwm_driver_data.base, 3);
	//pwmv2_enable_force_by_software(pwm_driver_data.base, 4);
	//pwmv2_enable_force_by_software(pwm_driver_data.base, 5);

	//pwmv2_enable_software_force(pwm_driver_data.base, 0);
	//pwmv2_enable_software_force(pwm_driver_data.base, 1);
	//pwmv2_enable_software_force(pwm_driver_data.base, 2);
	//pwmv2_enable_software_force(pwm_driver_data.base, 3);
	//pwmv2_enable_software_force(pwm_driver_data.base, 4);
	//pwmv2_enable_software_force(pwm_driver_data.base, 5);

	//pwmv2_channel_enable_output(pwm_driver_data.base, 0);
	//pwmv2_channel_enable_output(pwm_driver_data.base, 1);
	//pwmv2_channel_enable_output(pwm_driver_data.base, 2);
	//pwmv2_channel_enable_output(pwm_driver_data.base, 3);
	//pwmv2_channel_enable_output(pwm_driver_data.base, 4);
	//pwmv2_channel_enable_output(pwm_driver_data.base, 5);



	//pwmv2_shadow_register_unlock(pwm_driver_data.base);
	//pwmv2_force_output(pwm_driver_data.base, 0, 0, false);
	//pwmv2_force_output(pwm_driver_data.base, 1, 0, false);
	//pwmv2_force_output(pwm_driver_data.base, 2, 0, false);
	//pwmv2_force_output(pwm_driver_data.base, 3, 0, false);
	//pwmv2_force_output(pwm_driver_data.base, 4, 0, false);
	//pwmv2_force_output(pwm_driver_data.base, 5, 0, false);
	//pwmv2_shadow_register_lock(pwm_driver_data.base);



	//register for APP
	rtn = hal_pwm_register(&pwm_dev, pwm_name, &_ops, &pwm_driver_data);
	
	//force 0
	rtn = _force(&pwm_dev,0,true);

	//use ethercat sync0 capture pwm count.set as trgm input8
	pwmv2_capture_selection_input_source(HPM_PWM1, 0, 1);
	pwmv2_set_capture_counter_index(HPM_PWM1, 0, 0);

	return rtn;

}
MISC_INIT_DEVICE_EXPORT(drv_pwm_init);




static int16_t _open(hal_pwm_t *const me)
{
	int16_t rtn = SERVO_OK;

	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	//pwmv2_enable_multi_counter_sync(m_drv->base, m_drv->count);
	//pwmv2_start_pwm_output_sync(m_drv->base, m_drv->count);
	rtn = _force(me,0,true);
	rtn = _force(me,0,false);

	m_drv->status = true;

	return rtn;
}


static int16_t _close(hal_pwm_t *const me)
{
	int16_t rtn = SERVO_OK;
	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	//FIXME:just close counter now,whether 
	//pwmv2_disable_multi_counter_sync(m_drv->base, m_drv->count);
	rtn = _force(me,0,true);

	m_drv->status = false;

	return rtn;
}

static int16_t _force(hal_pwm_t *const me,int8_t level,bool flag)
{
	int16_t rtn = SERVO_OK;
	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	pwmv2_enable_shadow_lock_feature(m_drv->base);

	for(int16_t i = 0; i < 8;i+=2)
	{
		if(m_drv->channel & ((0x01) << i))
		{
			if(flag)
			{

				pwmv2_set_force_update_time(m_drv->base, i, pwm_force_immediately);
				pwmv2_set_force_update_time(m_drv->base, (i+1), pwm_force_immediately);

				pwmv2_force_update_time_by_shadow(m_drv->base, i, pwm_force_update_shadow_immediately);
				pwmv2_force_update_time_by_shadow(m_drv->base, i+1, pwm_force_update_shadow_immediately);

				pwmv2_enable_force_by_software(m_drv->base, i);
				pwmv2_enable_force_by_software(m_drv->base, i+1);

				pwmv2_enable_software_force(m_drv->base, i);
				pwmv2_enable_software_force(m_drv->base, i+1);

				//pwmv2_channel_enable_output(m_drv->base, i);
				//pwmv2_channel_enable_output(m_drv->base, i+1);

				pwmv2_shadow_register_unlock(m_drv->base);
				pwmv2_force_output(m_drv->base, i, level, false);
				pwmv2_force_output(m_drv->base, i+1, level, false);
				pwmv2_shadow_register_lock(m_drv->base);

			}
			else 
			{
				pwmv2_disable_force_by_software(m_drv->base, i);
				pwmv2_disable_force_by_software(m_drv->base, i+1);
			}

		}

	}

	return rtn;
}

//static int16_t _force(hal_pwm_t *const me,int8_t level,bool flag)
//{
//	int16_t rtn = SERVO_OK;
//	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

//	//pwmv2_enable_shadow_lock_feature(m_drv->base);

//	if(flag)
//	{

//		pwmv2_set_force_update_time(m_drv->base, pwm_channel_0, pwm_force_immediately);
//		pwmv2_set_force_update_time(m_drv->base, pwm_channel_1, pwm_force_immediately);
//		pwmv2_set_force_update_time(m_drv->base, pwm_channel_2, pwm_force_immediately);
//		pwmv2_set_force_update_time(m_drv->base, pwm_channel_3, pwm_force_immediately);
//		pwmv2_set_force_update_time(m_drv->base, pwm_channel_4, pwm_force_immediately);
//		pwmv2_set_force_update_time(m_drv->base, pwm_channel_5, pwm_force_immediately);

//		pwmv2_force_update_time_by_shadow(m_drv->base, pwm_channel_0, pwm_force_update_shadow_immediately);
//		pwmv2_force_update_time_by_shadow(m_drv->base, pwm_channel_1, pwm_force_update_shadow_immediately);
//		pwmv2_force_update_time_by_shadow(m_drv->base, pwm_channel_2, pwm_force_update_shadow_immediately);
//		pwmv2_force_update_time_by_shadow(m_drv->base, pwm_channel_3, pwm_force_update_shadow_immediately);
//		pwmv2_force_update_time_by_shadow(m_drv->base, pwm_channel_4, pwm_force_update_shadow_immediately);
//		pwmv2_force_update_time_by_shadow(m_drv->base, pwm_channel_5, pwm_force_update_shadow_immediately);

//		pwmv2_enable_force_by_software(m_drv->base, pwm_channel_0);
//		pwmv2_enable_force_by_software(m_drv->base, pwm_channel_1);
//		pwmv2_enable_force_by_software(m_drv->base, pwm_channel_2);
//		pwmv2_enable_force_by_software(m_drv->base, pwm_channel_3);
//		pwmv2_enable_force_by_software(m_drv->base, pwm_channel_4);
//		pwmv2_enable_force_by_software(m_drv->base, pwm_channel_5);

//		pwmv2_enable_software_force(m_drv->base, pwm_channel_0);
//		pwmv2_enable_software_force(m_drv->base, pwm_channel_1);
//		pwmv2_enable_software_force(m_drv->base, pwm_channel_2);
//		pwmv2_enable_software_force(m_drv->base, pwm_channel_3);
//		pwmv2_enable_software_force(m_drv->base, pwm_channel_4);
//		pwmv2_enable_software_force(m_drv->base, pwm_channel_5);


//		pwmv2_shadow_register_unlock(m_drv->base);
//		pwmv2_force_output(m_drv->base, pwm_channel_0, level, false);
//		pwmv2_force_output(m_drv->base, pwm_channel_1, level, false);
//		pwmv2_force_output(m_drv->base, pwm_channel_2, level, false);
//		pwmv2_force_output(m_drv->base, pwm_channel_3, level, false);
//		pwmv2_force_output(m_drv->base, pwm_channel_4, level, false);
//		pwmv2_force_output(m_drv->base, pwm_channel_5, level, false);
//		pwmv2_shadow_register_lock(m_drv->base);

//	}
//	else 
//	{
//		pwmv2_disable_force_by_software(m_drv->base, pwm_channel_0);
//		pwmv2_disable_force_by_software(m_drv->base, pwm_channel_1);
//		pwmv2_disable_force_by_software(m_drv->base, pwm_channel_2);
//		pwmv2_disable_force_by_software(m_drv->base, pwm_channel_3);
//		pwmv2_disable_force_by_software(m_drv->base, pwm_channel_4);
//		pwmv2_disable_force_by_software(m_drv->base, pwm_channel_5);
//	}


//	return rtn;
//}

static int16_t _force_side(hal_pwm_t *const me,int8_t side,int8_t level,bool flag)
{
	int16_t rtn = SERVO_OK;
	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	pwmv2_enable_shadow_lock_feature(m_drv->base);

	for(int16_t i = 0; i < 8;i+=2)
	{
		if(m_drv->channel & ((0x01) << i))
		{
			if(flag)
			{
				//high side
				if(side & 0x01)
				{
					pwmv2_set_force_update_time(m_drv->base, i, pwm_force_immediately);
					pwmv2_force_update_time_by_shadow(m_drv->base, i, pwm_force_update_shadow_immediately);
					pwmv2_enable_force_by_software(m_drv->base, i);
					pwmv2_enable_software_force(m_drv->base, i);
					pwmv2_channel_enable_output(m_drv->base, i);
					pwmv2_shadow_register_unlock(m_drv->base);
					pwmv2_force_output(m_drv->base, i, level, false);
					pwmv2_shadow_register_lock(m_drv->base);
				}
				//low side
				if(side & 0x02)
				{

					pwmv2_set_force_update_time(m_drv->base, (i+1), pwm_force_immediately);
					pwmv2_force_update_time_by_shadow(m_drv->base, i+1, pwm_force_update_shadow_immediately);
					pwmv2_enable_force_by_software(m_drv->base, i+1);
					pwmv2_enable_software_force(m_drv->base, i+1);
					pwmv2_channel_enable_output(m_drv->base, i+1);
					pwmv2_shadow_register_unlock(m_drv->base);
					pwmv2_force_output(m_drv->base, i+1, level, false);
					pwmv2_shadow_register_lock(m_drv->base);
				}

			}
			else 
			{
				if(side & 0x01)
				{
					//high side
					pwmv2_disable_force_by_software(m_drv->base, i);

				}

				if(side & 0x02)
				{
					//low side
					pwmv2_disable_force_by_software(m_drv->base, i+1);
				}
				
				
			}

		}

	}

	return rtn;
}


static bool _get_status(hal_pwm_t * const me)
{
	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	return m_drv->status;
}

static uint32_t _get_frequency(hal_pwm_t * const me)
{
	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	return m_drv->frequency;
}



static uint32_t _get_reload(hal_pwm_t * const me)
{

	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	return (m_drv->reload);

}



static uint32_t _get_death_count(hal_pwm_t *const me)
{

	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	return m_drv->dead_cnt;

}


static int16_t _set_frequency(hal_pwm_t * const me,int32_t frequency,int32_t comp,int32_t offset)
{
	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;
	int16_t rtn = SERVO_OK;

	m_drv->frequency = frequency;
	m_drv->offset    = offset;

	m_drv->reload = m_drv->pwm_clock / m_drv->frequency - 1 - comp;
	m_drv->offset_cnt = m_drv->pwm_clock / 1000000 * m_drv->offset;

	//set reload value in shadow
	pwmv2_shadow_register_unlock(m_drv->base);
	if(m_drv->flag)
	{

		pwmv2_set_shadow_val(m_drv->base, m_drv->shadow_reload, (m_drv->reload), 0, false);      //for reload
		pwmv2_set_shadow_val(m_drv->base, m_drv->shadow_start, 0, 0, false);                     //for start         first interrupt
		pwmv2_set_shadow_val(m_drv->base, m_drv->shadow_half, (m_drv->reload >> 1), 0, false);   //for half reload   second interrupt 
		pwmv2_set_shadow_val(m_drv->base, m_drv->shadow_pos, (m_drv->reload -m_drv->offset_cnt), 0, false);      //for reload *3 / 4	position interrupt			
	
	}
	else 
	{
		pwmv2_set_shadow_val(m_drv->base, m_drv->shadow_reload, (m_drv->reload), 0, false);      //for reload
	}
	pwmv2_shadow_register_lock(m_drv->base);

	return rtn;
}


static int16_t _set_death_time(hal_pwm_t *const me , int32_t death_time)
{
	int16_t rtn = SERVO_OK;
	//int32_t pwm_clock;
	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;

	if(m_drv->pair)
	{
		//get the clock frequency of pwm module
		m_drv->dead_time = death_time;
		//pwm_clock = clock_get_frequency(PWM_CLOCK_NAME);
		m_drv->dead_cnt = m_drv->pwm_clock / 1000000 * m_drv->dead_time;

		//set death time both channel all need set
		for(int16_t i = 0; i < 8;i+=2)
		{
			if(m_drv->channel & ((0x01) << i))
			{
				pwmv2_set_dead_area(m_drv->base, i, m_drv->dead_cnt);
				pwmv2_set_dead_area(m_drv->base, i+1, m_drv->dead_cnt);
			}

		}

		return rtn;
	}

	return SERVO_NG;
}


static int16_t _set_duty(hal_pwm_t *const me , uint32_t duty_u,uint32_t duty_v,uint32_t duty_w)
{
	(void)me;
	int16_t rtn = SERVO_OK;

	drv_pwm_data_t *m_drv = (drv_pwm_data_t *)me->base.driver_data;
	uint32_t duty[4] = {(duty_u << 8),(duty_v << 8),(duty_w << 8),0};

	//set dac value
	for (int16_t i = 0;i < 4 ; i++) 
	{

		if(m_drv->dac & (0x01 << i))
		{
			pwmv2_set_dac_value(m_drv->base,i,duty[i]);
		}

	}


	return rtn;
}





