#include "hal_core_com.h"
#include "misc_assert.h"
MISC_DEFINE_THIS_MODULE("HAL_CORECOM");


int16_t hal_core_register(hal_core_com_t * const me, const char *name,
                        const hal_core_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);

	int16_t rtn;

	hal_device_attr_t attr =
	{
		.name = (char *)name,
		.type = HAL_DEVICE_CORECOM,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;

	return rtn;
	
}

/**
 * @brief This function detects whether SDO data exists.
 *
 * @param share memory device
 * @return true/false
 */
bool hal_core_data_is_ready(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;

	if(m_core->ops->data_is_ready != NULL)
	{
		return m_core->ops->data_is_ready(m_core);
	}
	
	return false;
}


bool hal_core_fault_happened(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;

	if(m_core->ops->fault_happened != NULL)
	{
		return m_core->ops->fault_happened(m_core);
	}
	
	return false;
}

int16_t hal_core_notice_fault(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;

	if(m_core->ops->notice_fault != NULL)
	{
		return m_core->ops->notice_fault(m_core);
	}
	
	return false;
}

int16_t hal_core_clear_fault(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;

	if(m_core->ops->clear_fault != NULL)
	{
		return m_core->ops->clear_fault(m_core);
	}
	
	return false;
}

int16_t hal_core_get_region_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len,uint8_t type)
{

	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;

	if(m_core->ops->get_region_ptr != NULL)
	{
		return m_core->ops->get_region_ptr(m_core,data,len,type);
	}
	
	return SERVO_NG;

}


int16_t hal_core_set_sdo_vaild(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;

	if(m_core->ops->set_sdo_vaild != NULL)
	{
		return m_core->ops->set_sdo_vaild(m_core);
	}
	
	return SERVO_NG;

}


int16_t hal_core_read_data_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len)
{
	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;
	if(m_core->ops->read_data_ptr != NULL)
	{
		return m_core->ops->read_data_ptr(m_core,data,len);
	}

	return SERVO_NG;
}


int16_t hal_core_write_data(hal_device_t *m_device,uint8_t *data,uint32_t len)
{
	MISC_ASSERT(m_device != NULL);

	hal_core_com_t *m_core = (hal_core_com_t *)m_device;
	if(m_core->ops->write_data != NULL)
	{
		return m_core->ops->write_data(m_core,data,len);
	}

	return SERVO_NG;

}
