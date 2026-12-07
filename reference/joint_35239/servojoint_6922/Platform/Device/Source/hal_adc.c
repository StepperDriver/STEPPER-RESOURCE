#include "hal_adc.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_ADC");

int16_t hal_adc_register(hal_adc_t * const me, const char *name,
                        const hal_adc_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_ADC,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;

}

/**
 * @brief This function read adc convert value from driver
 *
 * @param adc device
 * @param which channel
 * @param the data pointer
 * @return SERVO_OK / SERVO_NG
 */
int16_t hal_adc_read(hal_device_t *m_device,uint32_t channel,int32_t*data)
{

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data     != NULL);

	//int16_t rtn = SERVO_OK;
	hal_adc_t *m_adc = (hal_adc_t *)m_device;

	if(m_adc->ops->read != NULL)
	{
		return m_adc->ops->read(m_adc,channel,data);
	}
	else 
	{
		return SERVO_NG;
	}
  
  //return rtn;
}



