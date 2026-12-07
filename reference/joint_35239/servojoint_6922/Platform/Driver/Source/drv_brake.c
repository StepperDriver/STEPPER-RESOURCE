#include "drv_brake.h"
#include "hal_brake.h"
#include "misc_config.h"
#include "hpm_csr_drv.h"
#include "misc_log.h"
#include "hpm_pwmv2_drv.h"

extern uint32_t hpm_core_clock;

static drv_brake_data_t driver_data[] = 
{
	{
		//FIXME:if the output pin is changed
		.pwm_base = HPM_PWM3,
		.pwm_channel = 0,
		.clock_name = clock_pwm3,
		.clock_index = 0,
		.pwm_fre  = 32000,	//32K
		.reload   = 0,		//calculate in init function
#if     ((SERVO_JOINT_TYPE == 11) ||\
         (SERVO_JOINT_TYPE == 14) ||\
         (SERVO_JOINT_TYPE == 17) ||\
         (SERVO_JOINT_TYPE == 20) ||\
         (SERVO_JOINT_TYPE == 25))
		.duty_1st = 50,	//50%
		.duty_2nd = 50,	//50%
#elif   (SERVO_JOINT_TYPE == 32) ||\
        (SERVO_JOINT_TYPE == 40)
		.duty_1st = 50,	//50%
		.duty_2nd = 15,	//15%
#endif
		.delay_time     = 400,
		.ticks_per_us   = 0,
		.delay_ticks    = 0,
		.status = false,
	},
	
};

static int16_t _brake_control(hal_brake_t *const me,bool enable);
static int16_t _brake_status(hal_brake_t *const me , bool *status);
static int16_t _brake_config(hal_brake_t *const me ,uint32_t duty_1st,uint32_t duty_2nd,uint32_t delay);

static hal_brake_ops_t _ops = 
{
	.brake_control = _brake_control,
	.brake_status  = _brake_status,
    .brake_config  = _brake_config,

};

static hal_brake_t dev_brake[MISC_ARRAY_NUM(driver_data)];

static const char* dev_name[MISC_ARRAY_NUM(driver_data)] = 
{
	DEV_NAME_BRAKE,

};



int16_t drv_brake_init(void)
{
	int16_t rtn = SERVO_OK;

	HPM_IOC->PAD[IOC_PAD_PC24].FUNC_CTL = IOC_PC24_FUNC_CTL_PWM3_P_0;

	//set driver current

	for(uint16_t i = 0; i < MISC_ARRAY_NUM(driver_data);i++)
	{
		//init driver data
		driver_data[i].first  = true;
		driver_data[i].status = false;
		driver_data[i].ticks_per_us = (hpm_core_clock + 1000000 - 1U) / 1000000;
		driver_data[i].delay_ticks = (uint64_t)driver_data[i].ticks_per_us  * 1000UL * driver_data[i].delay_time;
		driver_data[i].last_ticks  = 0;
		driver_data[i].now_ticks   = 0;

		//pwm module init

		//calucate the reload value
		driver_data[i].reload = clock_get_frequency(driver_data[i].clock_name) / driver_data[i].pwm_fre - 1;
	
		//calculte duty value
		driver_data[i].duty_1st = driver_data[i].duty_1st * driver_data[i].reload / 100;
		driver_data[i].duty_2nd = driver_data[i].duty_2nd * driver_data[i].reload / 100;

		//pre
	    pwmv2_disable_counter(driver_data[i].pwm_base, driver_data[i].clock_index);
	    pwmv2_reset_counter(driver_data[i].pwm_base, driver_data[i].clock_index);
	    pwmv2_shadow_register_unlock(driver_data[i].pwm_base);

		//set shadow
	    pwmv2_set_shadow_val(driver_data[i].pwm_base, PWMV2_SHADOW_INDEX(0), driver_data[i].reload , 0, false);

		pwmv2_set_shadow_val(driver_data[i].pwm_base, PWMV2_SHADOW_INDEX(1), driver_data[i].reload + 1 , 0, false);
		pwmv2_set_shadow_val(driver_data[i].pwm_base, PWMV2_SHADOW_INDEX(2), driver_data[i].reload , 0, false);

	    pwmv2_set_shadow_val(driver_data[i].pwm_base, PWMV2_SHADOW_INDEX(3), driver_data[i].reload + 1, 0, false);
	    pwmv2_set_shadow_val(driver_data[i].pwm_base, PWMV2_SHADOW_INDEX(4), driver_data[i].reload , 0, false);

		//set reload
	    pwmv2_counter_select_data_offset_from_shadow_value(driver_data[i].pwm_base, driver_data[i].clock_index, PWMV2_SHADOW_INDEX(0));
	    pwmv2_counter_burst_disable(driver_data[i].pwm_base, driver_data[i].clock_index);
	    pwmv2_set_reload_update_time(driver_data[i].pwm_base, driver_data[i].clock_index, pwm_reload_update_on_reload);
		
		//set compare source
		
		switch (driver_data[i].pwm_channel) 
		{
			case pwm_channel_0:
			case pwm_channel_1:
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(0), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(1));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(1), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(2));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(2), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(3));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(3), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(4));
			break;
			case pwm_channel_2:
			case pwm_channel_3:
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(4), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(1));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(5), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(2));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(6), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(3));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(7), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(4));
			break;
			case pwm_channel_4:
			case pwm_channel_5:
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(8), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(1));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(9), cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(2));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(10),cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(3));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(11),cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(4));
			break;
			case pwm_channel_6:
			case pwm_channel_7:
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(12),cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(1));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(13),cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(2));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(14),cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(3));
				pwmv2_select_cmp_source(driver_data[i].pwm_base, PWMV2_CMP_INDEX(15),cmp_value_from_shadow_val, PWMV2_SHADOW_INDEX(4));
			break;
		
		}


		//lock shadow
		pwmv2_shadow_register_lock(driver_data[i].pwm_base);
	
		//enable pwm
		pwmv2_disable_four_cmp(driver_data[i].pwm_base, driver_data[i].pwm_channel);
		pwmv2_channel_enable_output(driver_data[i].pwm_base, driver_data[i].pwm_channel);
		pwmv2_enable_counter(driver_data[i].pwm_base, driver_data[i].clock_index);
		pwmv2_start_pwm_output(driver_data[i].pwm_base, driver_data[i].clock_index);

		//register
		rtn = hal_brake_register(&dev_brake[i],dev_name[i],&_ops,&driver_data[i]);
	}

	return rtn;
}


static int16_t _brake_control(hal_brake_t *const me,bool enable)
{

	int16_t rtn = SERVO_OK;
	drv_brake_data_t *m_drv = (drv_brake_data_t *)me->base.driver_data;

	if(enable && !m_drv->status)
	{

		//function first in 
		if(m_drv->first)
		{
			m_drv->last_ticks = hpm_csr_get_core_cycle();
			m_drv->first      = false;

			//set 1st
			pwmv2_shadow_register_unlock(m_drv->pwm_base);
			switch (m_drv->pwm_channel & 0x01) 
			{
				case 0:
					pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(1), (m_drv->reload - m_drv->duty_1st) >> 1, 0, false);
					pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(2), (m_drv->reload + m_drv->duty_1st) >> 1, 0, false);
				break;

				case 1:
			        pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(3), (m_drv->reload - m_drv->duty_1st) >> 1, 0, false);
			        pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(4), (m_drv->reload + m_drv->duty_1st) >> 1, 0, false);
				break;
			}
	        pwmv2_shadow_register_lock(m_drv->pwm_base);
			MISC_LOG_DEBUG("set pwm 35 percent.\r\n");

		}

		m_drv->now_ticks = hpm_csr_get_core_cycle();

		if((m_drv->now_ticks - m_drv->last_ticks) >= m_drv->delay_ticks)
		{

			//set 2nd
			pwmv2_shadow_register_unlock(m_drv->pwm_base);

			switch (m_drv->pwm_channel & 0x01) 
			{
				case 0:
					pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(1), (m_drv->reload - m_drv->duty_2nd) >> 1, 0, false);
					pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(2), (m_drv->reload + m_drv->duty_2nd) >> 1, 0, false);
				break;

				case 1:
			        pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(3), (m_drv->reload - m_drv->duty_2nd) >> 1, 0, false);
			        pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(4), (m_drv->reload + m_drv->duty_2nd) >> 1, 0, false);
				break;
			}

	        pwmv2_shadow_register_lock(m_drv->pwm_base);
			
			//reset status
			m_drv->first  = true;
			m_drv->status = true;

			MISC_LOG_DEBUG("set pwm 8 percent.\r\n");
		}

	}
	else if(!enable && m_drv->status)
	{	
		
		//set pwm output always low
		pwmv2_shadow_register_unlock(m_drv->pwm_base);

		switch (m_drv->pwm_channel & 0x01) 
		{
			case 0:
				pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(1), m_drv->reload + 1, 0, false);
				pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(2), m_drv->reload , 0, false);
			break;

			case 1:
				pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(3), m_drv->reload + 1, 0, false);
				pwmv2_set_shadow_val(m_drv->pwm_base, PWMV2_SHADOW_INDEX(4), m_drv->reload , 0, false);
			break;
		}
		pwmv2_shadow_register_lock(m_drv->pwm_base);

		MISC_LOG_DEBUG("set pwm output low.\r\n");
		m_drv->status = false;
	
	}
	else 
	{
		return SERVO_OK;
	}

	
	return rtn;

}

static int16_t _brake_status(hal_brake_t *const me , bool *status)
{

	drv_brake_data_t *m_drv = (drv_brake_data_t *)me->base.driver_data;
	
	*status = m_drv->status;

	return SERVO_OK;
}

static int16_t _brake_config(hal_brake_t *const me ,uint32_t duty_1st,uint32_t duty_2nd,uint32_t delay)
{

    drv_brake_data_t *m_drv = (drv_brake_data_t *)me->base.driver_data;

    m_drv->delay_time = delay;

    m_drv->duty_1st = (uint64_t)duty_1st * m_drv->reload / 100;
    m_drv->duty_2nd = (uint64_t)duty_2nd * m_drv->reload / 100;
    m_drv->delay_ticks = (uint64_t)m_drv->ticks_per_us  * 1000UL * m_drv->delay_time;



    return SERVO_OK;

}
