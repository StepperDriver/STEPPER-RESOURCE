/**************************************************************************************************
File:        qspi_flash.h
Summary:     qspi flash operation function
Autor:       zhang.dechong
Date:        2023/5/23
Amendment record:

    all function passed simple test but I donot know why I cannot disable quad spi mode.
    although this we can also operation flash through these function 
        
**************************************************************************************************/


#ifndef __QSPI_FLASH_H
#define __QSPI_FLASH_H


#ifdef __cplusplus
extern "C"{
#endif

#include "driver_qspi.h"
  
  /*spi flash size define ---------------------------------------*/

// W25Q32JV array is organized into 16,384 programmable pages of 256-bytes each(4MB)
//RZ/T2M 64bytes 
#define FLASH_SIZE_PAGE                         (0x40U)
  
//Up to 256 bytes can be programmed at a time
#define FLASH_SIZE_PERWRITE_PAGE                (0x40U)
  
#define FLASH_DEVICE_START_ADDRESS              (0x60000000)
  
#define FLASH_WORD_ACCESS_SIZE                  (0x04U)
#define FLASH_HALF_WORD_ACCESS_SIZE             (0x02U)
  
  
 /*spi flash id define   --------------------------------------*/
#define FLASH_ID_W25Q32JV                       (0xEF4016)



 /*standard spi commond define   --------------------------------------*/

#define FLASH_CMD_WRITE_ENABLE                  (0X06U)
#define FLASH_CMD_WRITE_DISABLE                 (0X04U)
#define FLASH_CMD_VOLATILE_ENABLE               (0x50U)

#define FLASH_CMD_RELEASE_POWER_DOWN            (0XABU)
#define FLASH_CMD_MANUFACTURER_DEVICE_ID        (0x90U)
#define FLASH_CMD_JEDEC_ID                      (0X9FU)
#define FLASH_CMD_READ_UNIQUE_ID                (0X4BU)
 
#define FLASH_CMD_READ_DATA                     (0x03U)
#define FLASH_CMD_FAST_READ_DATA                (0X0BU)

#define FLASH_CMD_PAGE_PROGRAM                  (0X02U)
  
#define FLASH_CMD_SECTOR_ERASE_4KB              (0X20U)
#define FLASH_CMD_BLOCK_ERASE_32KB              (0X52U)
#define FLASH_CMD_BLOCK_ERASE_64KB              (0XD8U)
#define FLASH_CMD_CHIP_ERASE                    (0XC7U)
  
#define FLASH_CMD_READ_STATUS_REGISTER_1        (0X05U)
#define FLASH_CMD_WRITE_STATUS_REGISTER_1       (0X01U)
#define FLASH_CMD_READ_STATUS_REGISTER_2        (0X35U)
#define FLASH_CMD_WRITE_STATUS_REGISTER_2       (0X31U)
#define FLASH_CMD_READ_STATUS_REGISTER_3        (0X15U)
#define FLASH_CMD_WRITE_STATUS_REGISTER_3       (0X11U)
  
#define FLASH_CMD_READ_SFDP_REGISTER            (0X5AU)
#define FLASH_CMD_ERASE_SECURITY_REGISTER       (0X44U)
#define FLASH_CMD_PROGRAM_SECURITY_REGISTER     (0X42U)
#define FLASH_CMD_READ_SECURITY_REGISTER        (0X48U)
  
#define FLASH_CMD_GLOBAL_BLOCK_LOCK             (0X7EU)
#define FLASH_CMD_GLOBAL_BLOCK_UNLOCK           (0X98U)
#define FLASH_CMD_READ_BLOCK_LOCK               (0X3DU)
#define FLASH_CMD_INDIVIDUAL_BLOCK_LOCK         (0X36U)
#define FLASH_CMD_INDIVIDUAL_BLOCK_UNLOCK       (0X39U)
  
#define FLASH_CMD_ERASE_SUSPEND                 (0X75U)
#define FLASH_CMD_PROGRAM_SUSPEND               (0X75U)
#define FLASH_CMD_ERASE_RESUME                  (0X7AU)
#define FLASH_CMD_PROGRAM_RESUME                (0X7AU)
#define FLASH_CMD_POWER_DOWN                    (0XB9U)
  
#define FLASH_CMD_ENABLE_RESET                  (0X66U)
#define FLASH_CMD_RESET_DEVICE                  (0x99U)
  
  
 /*dual/quad spi commond define   --------------------------------------*/
#define FLASH_CMD_FAST_READ_DUAL_OUTPUT         (0X3BU)
#define FLASH_CMD_FAST_READ_DUAL_IO             (0XBBU)
#define FLASH_CMD_DEVICE_ID_DUAL_IO             (0X92U)
#define FLASH_CMD_QUAD_INPUT_PAGE_PROGRAM       (0X32U)
#define FLASh_CMD_FAST_READ_QUAD_OUTPUT         (0X6BU)
#define FLASH_CMD_DEVICE_ID_QUAD_IO             (0X94U)
#define FLASH_CMD_FAST_READ_QUAD_IO             (0XEBU)
#define FALSH_CMD_SET_BURST_WITH_WRAP           (0X77U)
  
/* public function define ---------------------------------------------*/
  
 void qspi_flash_init(void);

 void qspi_flash_standard_cmd(uint8_t standard_cmd);
 uint32_t qspi_flash_read_jedec_id(void);
 fsp_err_t qspi_flash_wait_write_end(void);

 void qspi_flash_chip_erase(void);
 int16_t qspi_flash_erase(uint16_t erase_cmd,uint32_t addr);
 uint8_t qspi_flash_status_read(uint16_t cmd);
 int16_t qspi_flash_erase_non_blocking(uint16_t erase_cmd,uint32_t addr);

 int16_t qspi_flash_buffer_write(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes);
 int16_t qspi_flash_buffer_read(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes);

 int16_t qspi_flash_sector_erase(uint32_t addr , uint8_t sectornum);


//public flash operation function define


#ifdef __cplusplus
}
#endif

#endif
