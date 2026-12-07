/*
 * Copyright (c) 2023 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __HPM_FLASHMAP_H
#define __HPM_FLASHMAP_H

/**
 * @brief HPM FLASH MAP;flash分区
 * @addtogroup Hpm_FLASH_MAP
 * @{
 *
 */

/***********************************************************************************************************************
 *
 * Definitions
 *
 **********************************************************************************************************************/

/**
 * @brief flash sector size
 *        ;切片大小
 */
#define FLASH_SECTOR_SIZE           (0x1000)  


#define FLASH_ADDR_BASE             (0x80000000)
#define FLASH_START_ADDR            (0)

#define FLASH_MAX_SIZE              (0x400000)//4M

#define FLASH_EXIP_INFO_ADDR        (FLASH_START_ADDR)
#define FLASH_EXIP_INFO_SIZE        (0x400)

#define FLASH_NORCFG_OPTION_ADDR    (FLASH_EXIP_INFO_ADDR + FLASH_EXIP_INFO_SIZE)
#define FLASH_NORCFG_OPTION_SIZE    (0xC00)

#define FLASH_BOOT_HEADER_ADDR      (FLASH_NORCFG_OPTION_ADDR + FLASH_NORCFG_OPTION_SIZE)
#define FLASH_BOOT_HEADER_SIZE      (0x2000)

#define FLASH_BOOT_USER_ADDR        (FLASH_BOOT_HEADER_ADDR + FLASH_BOOT_HEADER_SIZE) 
#define FLASH_BOOT_USER_SIZE        (0x10000)

#define FLASH_USER_APP0_RUN_ADDR    (FLASH_BOOT_USER_ADDR + FLASH_BOOT_USER_SIZE)
#define FLASH_USER_APP0_RUN_SIZE    (0x080000)

#define FLASH_USER_APP0_ADDR        (FLASH_USER_APP0_RUN_ADDR + FLASH_USER_APP0_RUN_SIZE)
#define FLASH_USER_APP0_SIZE        (0x080000)

#define FLASH_USER_APP0_BK_ADDR     (FLASH_USER_APP0_ADDR + FLASH_USER_APP0_SIZE)
#define FLASH_USER_APP0_BKSIZE      (0x040000)

#define FLASH_USER_APP1_ADDR        (FLASH_USER_APP0_BK_ADDR + FLASH_USER_APP0_BKSIZE)
#define FLASH_USER_APP1_SIZE        (0x080000)

#define FLASH_USER_APP1_BK_ADDR     (FLASH_USER_APP1_ADDR + FLASH_USER_APP1_SIZE)
#define FLASH_USER_APP1_BKSIZE      (0x040000)

#define FLASH_USER_XML_ADDR         (FLASH_USER_APP1_BK_ADDR + FLASH_USER_APP1_BKSIZE)
#define FLASH_USER_XML_SIZE         (0x040000)


//OTHER

#define FLASH_USER_APP1_RUN_ADDR    (0x01280000)
#define FLASH_USER_APP1_RUN_SIZE    (0x080000)

#if ((FLASH_USER_COMMON_ADDR + FLASH_USER_COMMON_SIZE) > FLASH_MAX_SIZE)
#error ("flash map error!\r\n")
#endif

/** @} */

#endif //__FLASH_MAP_H