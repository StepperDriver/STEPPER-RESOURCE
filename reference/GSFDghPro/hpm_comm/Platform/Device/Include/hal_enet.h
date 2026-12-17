/*****************************************************************
 * File:        hal_enet.h
 * Summary:     Hardware Abstraction Layer for Ethernet/Network
 * Description: Defines the interface for network data transfer
 * and configuration.
 * Author:      Gemini
 * Date:        2026/04/13
 *****************************************************************/

#ifndef __HAL_ENET_H
#define __HAL_ENET_H

#include "hal_device.h"
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Forward declaration */
typedef struct hal_enet hal_enet_t;

/**
 * @brief Network abstraction layer operation function table
 */
typedef struct hal_enet_ops
{
    /** Receive data: returns actual length, 0 or -1 if no data */
    int32_t (*receive_data)(hal_enet_t * const me, uint8_t *data, uint32_t max_len);
    
    /** Send data: returns 0 on success, <0 on failure */
    int16_t (*send_data)(hal_enet_t * const me, uint8_t *data, uint32_t len);
    
    /** Configure network using strings (IP, Mask, GW, Port) */
    int16_t (*set_config)(hal_enet_t * const me, const char *ip, const char *netmask, const char *gw, uint16_t port);
    
    /** Configure network using uint32_t (Standard for Modbus registers) */
    int16_t (*set_config_u32)(hal_enet_t * const me, uint32_t ip, uint32_t netmask, uint32_t gw, uint16_t port);
} hal_enet_ops_t;

/**
 * @brief Ethernet device structure
 */
struct hal_enet
{
    hal_device_t base;           /**< Inherit from base device */
    const hal_enet_ops_t *ops;   /**< Pointer to operation functions */
};

/**
 * @brief Register an Ethernet device instance
 */
int16_t hal_enet_register(hal_enet_t * const me, const char *name,
                          const hal_enet_ops_t *ops, void *driver_data);

/* --- User APIs (Called by Application Layer) --- */

int32_t hal_enet_receive_data(hal_device_t *m_device, uint8_t *data, uint32_t max_len);
int16_t hal_enet_send_data(hal_device_t *m_device, uint8_t *data, uint32_t len);
int16_t hal_enet_set_config(hal_device_t *m_device, const char *ip, const char *netmask, const char *gw, uint16_t port);
int16_t hal_enet_set_config_u32(hal_device_t *m_device, uint32_t ip, uint32_t netmask, uint32_t gw, uint16_t port);

#ifdef __cplusplus
}
#endif

#endif /* __HAL_ENET_H */
