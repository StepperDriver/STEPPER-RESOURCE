#include "hal_brake.h"
#include "misc_assert.h"


MISC_DEFINE_THIS_MODULE("HAL_BRAKE")

int16_t hal_brake_register(hal_brake_t * const me, const char *name,
                        const hal_brake_ops_t *ops, void *driver_data)
{
	MISC_ASSERT(me   != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops  != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_BRAKE,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;

}

int16_t hal_brake_activate(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);
	hal_brake_t *m_brake = (hal_brake_t *)m_device;
	
	if(m_brake->ops->brake_control != NULL)
	{
		return m_brake->ops->brake_control(m_brake,true);
	}
	
	return SERVO_NG;
}


int16_t hal_brake_deactivate(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);
	hal_brake_t *m_brake = (hal_brake_t *)m_device;

	if(m_brake->ops->brake_control != NULL)
	{
		return m_brake->ops->brake_control(m_brake,false);
	}
	
	return SERVO_NG;
}

int16_t hal_brake_status(hal_device_t *m_device , bool *status)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(status   != NULL);
	hal_brake_t *m_brake = (hal_brake_t *)m_device;
	
	if(m_brake->ops->brake_status != NULL)
	{
		return m_brake->ops->brake_status(m_brake,status);
	}


	return SERVO_NG;
}

int16_t hal_brake_config(hal_device_t *m_device ,uint32_t duty_1st,uint32_t duty_2nd,uint32_t delay)
{

	MISC_ASSERT(m_device != NULL);
    MISC_ASSERT(duty_1st != 0);
    MISC_ASSERT(duty_2nd != 0);

	hal_brake_t *m_brake = (hal_brake_t *)m_device;
	
	if(m_brake->ops->brake_config != NULL)
	{
		return m_brake->ops->brake_config(m_brake,duty_1st,duty_2nd,delay);
	}

    return SERVO_NG;

}

