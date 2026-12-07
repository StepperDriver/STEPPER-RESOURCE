/*
 * Copyright (c) 2023 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __HPM_OTA_H
#define __HPM_OTA_H

#include <stdbool.h>
#include <stdint.h>
#include "image_parse.h"

/**
 * @brief HPM OTA API;ota接口
 * @addtogroup Hpm_OTA_API
 * @{
 *
 */

/***********************************************************************************************************************
 *
 * Definitions
 *
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif


typedef struct
{

    uint32_t current_addr;
    uint32_t current_erase;
    uint32_t pack_offset;

} hpm_ota_handle_t;


/* Parameter table structure*/
typedef struct
{
  
    uint32_t src_addr;   ///< The source address of the executable program.
    uint32_t size;       ///< Execution program size.
    uint32_t dest_addr;  ///< The destination address of the executable program.
    uint32_t entry_addr; ///< The entry address of the executable program.

	int16_t  iDCheckCode;//file crc
    int16_t  iHCheckCode;//head crc
} param_info_t;



int hpm_ota_auto_write_of_hbin(uint32_t addr, void const *src, uint32_t len);
void hpm_app_jump_hbin(uint32_t addr_jump);
int boot_writefile_addr(unsigned int addr, unsigned char* data, int len);
retcode_t load_user_app(uint32_t *p_addr , uint32_t core0_addr_store ,uint32_t core0_addr_run,uint32_t core1_addr_store ,uint32_t core1_addr_run);
retcode_t get_app_information(param_info_t *p_params , void *p_src);


#ifdef __cplusplus
}
#endif

/** @} */

#endif //__HPM_OTA_H