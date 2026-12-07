#include "hal_pulse_input.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_PULIN");





int16_t hal_pulin_register(hal_pulse_input_t * const me, const char *name,
                        const hal_pulin_ops_t *ops, void *driver_data)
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





int16_t hal_pulin_config(hal_device_t *m_device, hal_pulin_cfg_t *m_cfg)
{
   	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_cfg != NULL); 


    hal_pulse_input_t *m_pulin = (hal_pulse_input_t *)m_device;

    if(m_pulin->ops->config != NULL)
    {

        return m_pulin->ops->config(m_pulin,m_cfg);
    }
    else 
    {
        return SERVO_NG;
    }

}

int16_t hal_pulin_set_pulse(hal_device_t *m_device,uint32_t *m_pul)
{
   	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_pul != NULL); 


    hal_pulse_input_t *m_pulin = (hal_pulse_input_t *)m_device;

    if(m_pulin->ops->set_pulse != NULL)
    {

        return m_pulin->ops->set_pulse(m_pulin,m_pul);
    }
    else 
    {
        return SERVO_NG;
    }

}


int16_t hal_pulin_get_delta_pulse(hal_device_t *m_device,int32_t *m_pul)
{
   	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_pul != NULL); 


    hal_pulse_input_t *m_pulin = (hal_pulse_input_t *)m_device;

    if(m_pulin->ops->get_delta_pulse != NULL)
    {

        return m_pulin->ops->get_delta_pulse(m_pulin,m_pul);
    }
    else 
    {
        return SERVO_NG;
    }

}


int16_t hal_pulin_get_pulse(hal_device_t *m_device,uint32_t *m_pul)
{
   	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_pul != NULL); 


    hal_pulse_input_t *m_pulin = (hal_pulse_input_t *)m_device;

    if(m_pulin->ops->get_pulse != NULL)
    {

        return m_pulin->ops->get_pulse(m_pulin,m_pul);
    }
    else 
    {
        return SERVO_NG;
    }


}

int16_t hal_pulin_get_status(hal_device_t *m_device,uint8_t *m_status)
{
   	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(m_status != NULL); 


    hal_pulse_input_t *m_pulin = (hal_pulse_input_t *)m_device;

    if(m_pulin->ops->get_status != NULL)
    {

        return m_pulin->ops->get_status(m_pulin,m_status);
    }
    else 
    {
        return SERVO_NG;
    }

}


