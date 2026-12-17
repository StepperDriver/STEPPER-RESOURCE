#include "hal_chip_temp.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_CTEMP");

int16_t hal_ctemp_register(hal_ctemp_t * const me, const char *name,
                        const hal_ctemp_ops_t *ops, void *driver_data)
{
	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_CTEMP,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;
}

int16_t hal_ctemp_read(hal_device_t *m_device,int32_t*data)
{

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data     != NULL);

	hal_ctemp_t *m_ctemp = (hal_ctemp_t *)m_device;

	if(m_ctemp->ops->read != NULL)
	{
		return m_ctemp->ops->read(m_ctemp,data);
	}
	else 
	{
		return SERVO_NG;
	}
}
