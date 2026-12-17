/*
 * Copyright (c) 2024-2025
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Description: Ethernet Driver Layer. 
 * Bridges LwIP RAW API with the Object-Oriented HAL Network Abstraction.
 */

#ifndef __DRV_ENET_H
#define __DRV_ENET_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @brief Initialize the Ethernet driver layer and register TCP/UDP devices to HAL.
 * @return 0 on success, <0 on failure
 */
int16_t drv_enet_init(void);

#ifdef __cplusplus
}
#endif

#endif /* __DRV_ENET_H */
