#include "hal_usb.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_USB")

int16_t hal_usb_register(hal_usb_t * const me, const char *name,
                        const hal_usb_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);

	int16_t rtn;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_USB,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;
}



/**
 * @brief This function detects whether data exists.
 *
 * @param USB device
 * @return true/false
 */
bool hal_usb_data_is_ready(hal_device_t *  m_device)
{
	MISC_ASSERT(m_device != NULL);
	hal_usb_t *m_usb = (hal_usb_t *)m_device;
	if(m_usb->ops->data_is_ready != NULL)
	{
		return m_usb->ops->data_is_ready(m_usb);
	}
	else 
	{
		return false;
	}

}




/**
 * @brief This function read command from usb
 *
 * @param USB device
 * @param the command buffer pointer
 * @param the command length
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_usb_read_data_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len)
{

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data != NULL);

	hal_usb_t *m_usb = (hal_usb_t *)m_device;

	if(m_usb->ops->get_read_data_ptr != NULL)
	{
		return m_usb->ops->get_read_data_ptr(m_usb , data , len);
	}

	return SERVO_NG;

}




/**
 * @brief This function get writer buffer pointer from driver
 *
 * @param USB device
 * @param the command write buffer pointer
 * @param the buffer length
 * @param the type of data pointer
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_usb_get_write_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len,uint8_t type)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data != NULL);
	MISC_ASSERT(len != NULL);

	hal_usb_t *m_usb = (hal_usb_t *)m_device;

	if(m_usb->ops->get_write_ptr != NULL)
	{
		return m_usb->ops->get_write_ptr(m_usb,data,len,type);
	}

	return SERVO_NG;

}




/**
 * @brief This function get usb write status
 *
 * @param USB device
 * @return true -->is writing/ false -->idle
 */
bool    hal_usb_get_write_status(hal_device_t *  m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_usb_t *m_usb = (hal_usb_t *)m_device;

	if(m_usb->ops->get_write_status != NULL)
	{
		return m_usb->ops->get_write_status(m_usb);
	}

	return false;
}

/**
 * @brief This function get usb connect status
 *
 * @param USB device
 * @return true -->is writing/ false -->idle
 */
bool    hal_usb_get_connect_status(hal_device_t *  m_device)
{
	MISC_ASSERT(m_device != NULL);

	hal_usb_t *m_usb = (hal_usb_t *)m_device;

	if(m_usb->ops->get_connect_status != NULL)
	{
		return m_usb->ops->get_connect_status(m_usb);
	}

	return false;
}

/**
 * @brief This function send data through usb
 *
 * @param USB device
 * @param the write buffer pointer
 * @param the buffer length
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_usb_write_data(hal_device_t *m_device,uint8_t *data,uint32_t len)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data != NULL);

	hal_usb_t *m_usb = (hal_usb_t *)m_device;

	if(m_usb->ops->write_data != NULL)
	{
		return m_usb->ops->write_data(m_usb , data , len);
	}

	return SERVO_NG;


}

/**
 * @brief This function send data through usb
 *
 * @param USB device
 * @param the write buffer pointer
 * @param the buffer length
 * @param the type of data pointer
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_usb_write_frame(hal_device_t *m_device,uint8_t *data,uint32_t len,uint8_t type)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data != NULL);
	
	//check the data length
	if(len == 0)
	{
		return SERVO_OK;
	}

	hal_usb_t *m_usb = (hal_usb_t *)m_device;
	uint8_t *wptr;
	uint32_t wlen;


	if(m_usb->ops->write_data	 != NULL &&\
	   m_usb->ops->get_write_ptr != NULL)
	{

		m_usb->ops->get_write_ptr(m_usb,&wptr,&wlen,type);

		if(wlen < len || wptr == NULL)
		{
			return SERVO_NG;
		}
		memcpy(wptr, data, len);
		return m_usb->ops->write_data(m_usb , wptr , len);
	}

	return SERVO_NG;


}

