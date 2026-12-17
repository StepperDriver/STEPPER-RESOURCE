#include "hal_sysctl.h"
#include "misc_assert.h"
#include "misc_config.h"

MISC_DEFINE_THIS_MODULE("HAL_SYS");

int16_t hal_sysctl_register(hal_sysctl_t * const me, const char *name,
                        const hal_sysctl_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);

	int16_t rtn;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_SYS,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;

#if (MISC_DEFAULT_CLOSE_INTERRUPT == 1)

	//disable interrupt default
	if(me->ops->disable_interrupt != NULL)
	{
		me->ops->disable_interrupt(me);
	}

#endif
   
  return rtn;

}

/**
 * @brief This function enable mcu global inetrrupt
 *
 * @param systemm device
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_sysctl_enable_interrupt(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);

	int16_t rtn = SERVO_OK;
	hal_sysctl_t *m_sys = (hal_sysctl_t *)m_device;

	if(m_sys->ops->enable_interrupt != NULL)
	{
		rtn = m_sys->ops->enable_interrupt(m_sys);
	}
	else 
	{
		return SERVO_NG;
	}
  
  return rtn;
}

/**
 * @brief This function disable mcu global inetrrupt
 *
 * @param systemm device
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_sysctl_disable_interrupt(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);

	int16_t rtn = SERVO_OK;
	hal_sysctl_t *m_sys = (hal_sysctl_t *)m_device;

	if(m_sys->ops->disable_interrupt != NULL)
	{
		rtn = m_sys->ops->disable_interrupt(m_sys);
	}
	else 
	{
		return SERVO_NG;
	}
  
  return rtn;
}

/**
 * @brief This function reset mcu core
 *
 * @param systemm device
 * @param which core
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_sysctl_reset(hal_device_t *m_device,int8_t core)
{

	MISC_ASSERT(m_device != NULL);

	int16_t rtn = SERVO_OK;
	hal_sysctl_t *m_sys = (hal_sysctl_t *)m_device;

	if(m_sys->ops->reset != NULL)
	{
		rtn = m_sys->ops->reset(m_sys,core);
	}
	else 
	{
		return SERVO_NG;
	}

	return rtn;
}

/**
 * @brief This function release mcu core from reset status
 *
 * @param systemm device
 * @param which core
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_sysctl_release(hal_device_t *m_device,int8_t core)
{

	MISC_ASSERT(m_device != NULL);

	int16_t rtn = SERVO_OK;
	hal_sysctl_t *m_sys = (hal_sysctl_t *)m_device;

	if(m_sys->ops->release != NULL)
	{
		rtn = m_sys->ops->release(m_sys,core);
	}
	else 
	{
		return SERVO_NG;
	}

	return rtn;
}

/**
 * @brief This function release mcu core from reset status
 *
 * @param systemm device
 * @param jump entry addr
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_sysctl_jump(hal_device_t *m_device,uint32_t addr)
{
	MISC_ASSERT(m_device != NULL);

	int16_t rtn = SERVO_OK;
	hal_sysctl_t *m_sys = (hal_sysctl_t *)m_device;

	if(m_sys->ops->jump != NULL)
	{
		rtn = m_sys->ops->jump(m_sys,addr);
	}
	else 
	{
		return SERVO_NG;
	}

	return rtn;
}
