#include "hal_timer.h"
#include "misc_assert.h"


MISC_DEFINE_THIS_MODULE("HAL_TIMER")

int16_t hal_timer_register(hal_timer_t * const me, const char *name,
                        const hal_timer_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me   != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops  != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_TIMER,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;

}




int16_t hal_timer_stop(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_timer_t *m_timer = (hal_timer_t *)m_device;

	if(m_timer->ops->stop != NULL)
	{
		return m_timer->ops->stop(m_timer);
	}

	return SERVO_NG;

}





int16_t hal_timer_start(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_timer_t *m_timer = (hal_timer_t *)m_device;

	if(m_timer->ops->start != NULL)
	{
		return m_timer->ops->start(m_timer);
	}

	return SERVO_NG;

}




int16_t hal_timer_reset(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_timer_t *m_timer = (hal_timer_t *)m_device;

	if(m_timer->ops->reset != NULL)
	{
		return m_timer->ops->reset(m_timer);
	}

	return SERVO_NG;

}


int16_t hal_timer_get_cnt(hal_device_t *m_device ,uint32_t *value)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(value    != NULL);

	hal_timer_t *m_timer = (hal_timer_t *)m_device;
	
	if(m_timer->ops->get_cnt != NULL)
	{
		return m_timer->ops->get_cnt(m_timer,value);
	}

	return SERVO_NG;

}

int16_t hal_timer_set_cnt(hal_device_t *m_device ,uint32_t value)
{
	MISC_ASSERT(m_device != NULL);


	hal_timer_t *m_timer = (hal_timer_t *)m_device;
	
	if(m_timer->ops->set_cnt != NULL)
	{
		return m_timer->ops->set_cnt(m_timer,value);
	}

	return SERVO_NG;

}

int16_t hal_timer_set_period(hal_device_t *m_device,uint32_t m_us)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_us != 0);

	hal_timer_t *m_timer = (hal_timer_t *)m_device;

	if(m_timer->ops->set_period != NULL)
	{
		return m_timer->ops->set_period(m_timer,m_us);
	}

	return SERVO_NG;

}



int16_t hal_timer_check_status(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);

	hal_timer_t *m_timer = (hal_timer_t *)m_device;

	if(m_timer->ops->check_status != NULL)
	{
		return m_timer->ops->check_status(m_timer);
	}

	return SERVO_NG;

}


int16_t hal_timer_clear_status(hal_device_t *m_device)
{

	MISC_ASSERT(m_device != NULL);

	hal_timer_t *m_timer = (hal_timer_t *)m_device;

	if(m_timer->ops->clear_status != NULL)
	{
		return m_timer->ops->clear_status(m_timer);
	}

	return SERVO_NG;

}

