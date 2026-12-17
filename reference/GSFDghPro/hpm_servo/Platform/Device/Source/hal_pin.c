#include "hal_pin.h"
#include "misc_assert.h"


MISC_DEFINE_THIS_MODULE("HAL_PIN")

int16_t hal_pin_register(hal_pin_t * const me, const char *name,
                        const hal_pin_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me   != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops  != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_PIN,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;

}


/**
 * @brief This function get the pin device states
 *
 * @param pin device
 * @param status buffer pointer
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pin_read(hal_device_t *m_device,bool *status)
{

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(status   != NULL);

	hal_pin_t *m_pin = (hal_pin_t *)m_device;

	if(m_pin->ops->read != NULL)
	{
		return m_pin->ops->read(m_pin,status);
	}
	else 
	{
		return SERVO_NG;
	}
}

/**
 * @brief This function set the pin device states
 *
 * @param pin device
 * @param status
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pin_write(hal_device_t *m_device,bool status)
{

	MISC_ASSERT(m_device != NULL);

	hal_pin_t *m_pin = (hal_pin_t *)m_device;

	if(m_pin->ops->write != NULL)
	{
		return m_pin->ops->write(m_pin,status);
	}
	else 
	{
		return SERVO_NG;
	}

}

/**
 * @brief This function toggle the pin device states
 *
 * @param pin device
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_pin_toggle(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_pin_t *m_pin = (hal_pin_t *)m_device;

	if(m_pin->ops->toggle != NULL)
	{
		return m_pin->ops->toggle(m_pin);
	}
	else 
	{
		return SERVO_NG;
	}

}


int16_t hal_di_config(hal_device_t *m_device,di_mode_t m_mode)
{

	MISC_ASSERT(m_device != NULL);

	hal_pin_t *m_pin = (hal_pin_t *)m_device;

	if(m_pin->ops->di_config != NULL)
	{
		return m_pin->ops->di_config(m_pin,m_mode);
	}
	else 
	{
		return SERVO_NG;
	}
}


int16_t hal_pin_check_interrupt(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);

	hal_pin_t *m_pin = (hal_pin_t *)m_device;

	if(m_pin->ops->check_interrupt != NULL)
	{
		return m_pin->ops->check_interrupt(m_pin);
	}
	else 
	{
		return SERVO_NG;
	}
}



int16_t hal_pin_clear_interrupt(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);

	hal_pin_t *m_pin = (hal_pin_t *)m_device;

	if(m_pin->ops->clear_interrupt != NULL)
	{
		return m_pin->ops->clear_interrupt(m_pin);
	}
	else 
	{
		return SERVO_NG;
	}

}
