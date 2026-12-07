#include "hal_pwm.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_PWM")

int16_t hal_pwm_register(hal_pwm_t * const me, const char *name,
                        const hal_pwm_ops_t *ops, void *driver_data)

{
	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);

	int16_t rtn = SERVO_OK;
	struct hal_device_attr attr = 
	{
	.name = name,
	.type = HAL_DEVICE_PWM,
	};

	//register in device list
	rtn = hal_device_register(&me->base, &attr,driver_data);

	//set ops pointer
	me->ops = ops;
  
	return rtn;
}


/**
 * @brief This function open pwm counter and output
 *
 * @param pwm device
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pwm_open(hal_device_t *const me)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->open != NULL)
	{
		return m_pwm->ops->open(m_pwm);
	}

	return SERVO_NG;

}


/**
 * @brief This function will close pwm counter
 *
 * @param pwm device
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pwm_close(hal_device_t *const me)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->close != NULL)
	{
		return m_pwm->ops->close(m_pwm);
	}

	return SERVO_NG;

}

/**
 * @brief This function force pwm output
 *
 * @param pwm device
 * @param output level HAL_PWM_FORCE_OUTPUT_0 | HAL_PWM_FORCE_OUTPUT_1 | HAL_PWM_FORCE_OUTPUT_HZ
 * @param flag(enable(1) | disable(0))
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pwm_force(hal_device_t *const me,int8_t level,bool flag)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->force != NULL)
	{
		return m_pwm->ops->force(m_pwm,level,flag);
	}

	return SERVO_NG;


}


/**
 * @brief This function force pwm output
 *
 * @param pwm device
 * @param side HAL_PWM_HIGH_SIDE | HAL_PWM_LOW_SIDE | HAL_PWM_ALL_SIDE
 * @param output level HAL_PWM_FORCE_OUTPUT_0 | HAL_PWM_FORCE_OUTPUT_1 | HAL_PWM_FORCE_OUTPUT_HZ
 * @param flag(enable(1) | disable(0))
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pwm_force_side(hal_device_t *const me,int8_t side,int8_t level,bool flag)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->force != NULL)
	{
		return m_pwm->ops->force_side(m_pwm,side,level,flag);
	}

	return SERVO_NG;


}

/**
 * @brief This function get pwm status
 *
 * @param pwm device
 * @return true false
 */
bool hal_pwm_get_status(hal_device_t * const me)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->get_status != NULL)
	{
		return m_pwm->ops->get_status(m_pwm);
	}

	return false;

}

/**
 * @brief This function get pwm frequency
 *
 * @param pwm device
 * @return pwm frequency[unit:Hz]
 */
int32_t hal_pwm_get_frequency(hal_device_t * const me)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->get_frequency != NULL)
	{
		return m_pwm->ops->get_frequency(m_pwm);
	}

	return 0;
}

/**
 * @brief This function get pwm reload count
 *
 * @param pwm device
 * @return pwm reload counts->100%
 */
int32_t hal_pwm_get_reload(hal_device_t * const me)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->get_reload != NULL)
	{
		return m_pwm->ops->get_reload(m_pwm);
	}

	return 0;
}

/**
 * @brief This function get pwm deathtime count
 *
 * @param  pwm device
 * @return pwm death counts
 */
int32_t hal_pwm_get_death_count(hal_device_t *const me)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->get_death_count != NULL)
	{
		return m_pwm->ops->get_death_count(m_pwm);
	}

	return 0;
}

/**
 * @brief This function set pwm frequency
 *
 * @param  pwm device
 * @param  pwm fequency[unit:Hz]
 * @param  pwm reload compensate[unit:count]
 * @param  The offset time of the position loop interruption before the current loop interruption [unit:us]
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pwm_set_frequency(hal_device_t * const me,int32_t frequency,int32_t comp,int32_t offset)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->set_frequency != NULL)
	{
		return m_pwm->ops->set_frequency(m_pwm,frequency,comp,offset);
	}

	return SERVO_NG;

}

/**
 * @brief This function set pwm deathtime
 *
 * @param  pwm device
 * @param  death time[unit:us]
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pwm_set_death_time(hal_device_t *const me , int32_t death_time)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->set_death_time != NULL)
	{
		return m_pwm->ops->set_death_time(m_pwm,death_time);
	}

	return SERVO_NG;

}

/**
 * @brief This function set pwm group duty
 *
 * @param  pwm device
 * @param  channel 0 duty[unit:count](reload -->100%)
 * @param  channel 1 duty[unit:count](reload -->100%)
 * @param  channel 2 duty[unit:count](reload -->100%)
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pwm_set_duty(hal_device_t *const me,uint32_t duty_u,uint32_t duty_v,uint32_t duty_w)
{
	MISC_ASSERT(me != NULL);
	hal_pwm_t *m_pwm = (hal_pwm_t *)me;

	if(m_pwm->ops->set_duty != NULL)
	{
		return m_pwm->ops->set_duty(m_pwm,duty_u,duty_v,duty_w);
	}

	return SERVO_NG;

}
