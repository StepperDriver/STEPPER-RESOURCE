#include "hal_device.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("HAL_DEVICE")

//Static linked list for peripheral
static hal_device_t *hal_device_list = NULL;



//for driver layer
int16_t hal_device_register(hal_device_t * const me , const hal_device_attr_t *attr,void *driver_data)
{
    MISC_ASSERT(me != NULL);
    MISC_ASSERT(attr != NULL);
    MISC_ASSERT(hal_device_find(attr->name) == NULL);
    
    me->next = hal_device_list;
    hal_device_list = me;
    memcpy(&me->attr , attr , sizeof(hal_device_attr_t));

    me->driver_data = driver_data;
    
    return SERVO_OK;
}



//for user layer
hal_device_t * hal_device_find(const char *name)
{
    MISC_ASSERT(name != NULL);

    hal_device_t * m_device = hal_device_list;

    while(m_device != NULL)
    {
        if(strcmp(m_device->attr.name,name) == 0)
        {
            break;
        }
        m_device = m_device->next;
    }

    return m_device;

}

