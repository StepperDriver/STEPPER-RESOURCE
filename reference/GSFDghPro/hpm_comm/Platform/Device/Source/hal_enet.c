/*****************************************************************
 * File:        hal_enet.c
 * Summary:     Implementation of Ethernet Abstraction Layer
 *****************************************************************/

#include "hal_enet.h"
#include "misc_assert.h"

/* Define local module for error logging */
MISC_DEFINE_THIS_MODULE("HAL_ENET")

/**
 * @brief Register an Ethernet/Network device into the system
 */
int16_t hal_enet_register(hal_enet_t * const me, const char *name,
                          const hal_enet_ops_t *ops, void *driver_data)
{
    MISC_ASSERT(me != NULL);
    MISC_ASSERT(name != NULL);
    MISC_ASSERT(ops != NULL);

    hal_device_attr_t attr =
    {
        .name = (char *)name,
        .type = HAL_DEVICE_ENET, 
    };

    /* Register to the base device manager */
    int16_t rtn = hal_device_register(&me->base, &attr, driver_data);
    me->ops = ops;

    return rtn;
}

int32_t hal_enet_receive_data(hal_device_t *m_device, uint8_t *data, uint32_t max_len)
{
    //MISC_ASSERT(m_device != NULL);
    if(m_device==NULL)
      return SERVO_NG;

    hal_enet_t *m_enet = (hal_enet_t *)m_device;

    if (m_enet->ops && m_enet->ops->receive_data)
    {
        return m_enet->ops->receive_data(m_enet, data, max_len);
    }
    return SERVO_NG;
}

int16_t hal_enet_send_data(hal_device_t *m_device, uint8_t *data, uint32_t len)
{
    //MISC_ASSERT(m_device != NULL);
    if(m_device==NULL)
      return SERVO_NG;

    hal_enet_t *m_enet = (hal_enet_t *)m_device;

    if (m_enet->ops && m_enet->ops->send_data)
    {
        return m_enet->ops->send_data(m_enet, data, len);
    }
    return SERVO_NG;
}

int16_t hal_enet_set_config(hal_device_t *m_device, const char *ip, const char *netmask, const char *gw, uint16_t port)
{
    MISC_ASSERT(m_device != NULL);
    hal_enet_t *m_enet = (hal_enet_t *)m_device;

    if (m_enet->ops && m_enet->ops->set_config)
    {
        return m_enet->ops->set_config(m_enet, ip, netmask, gw, port);
    }
    return SERVO_NG;
}

int16_t hal_enet_set_config_u32(hal_device_t *m_device, uint32_t ip, uint32_t netmask, uint32_t gw, uint16_t port)
{
    MISC_ASSERT(m_device != NULL);
    hal_enet_t *m_enet = (hal_enet_t *)m_device;

    if (m_enet->ops && m_enet->ops->set_config_u32)
    {
        return m_enet->ops->set_config_u32(m_enet, ip, netmask, gw, port);
    }
    return SERVO_NG;
}
