#include "hal_pulse_output.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_PULOUT");





int16_t hal_pulout_register(hal_pulse_output_t * const me, const char *name,
                        const hal_pulout_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_PULOUT,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);

	me->ops = ops;


	return rtn;

}





int16_t hal_pulout_config(hal_device_t *m_device,hal_pulout_cfg_t *m_cfg)
{
   	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_cfg != NULL); 


    hal_pulse_output_t *m_pul = (hal_pulse_output_t *)m_device;

    if(m_pul->ops->config != NULL)
    {

        return m_pul->ops->config(m_pul,m_cfg);
    }
    else 
    {
        return SERVO_NG;
    }

}







