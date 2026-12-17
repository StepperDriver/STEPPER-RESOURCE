#ifndef __DRIVER_SPI_H
#define __DRIVER_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stdio.h"
#include "stdint.h"
#include "hal_data.h"
  


//宏定义 片选信号拉高拉低
#define MR25H10_CS_HIGH()		(g_spi3_ctrl.p_regs->SSLP_b.SSL0P = 1)				 
#define MR25H10_CS_LOW()	        (g_spi3_ctrl.p_regs->SSLP_b.SSL0P = 0)        		 



#define MR25_FLASH_PAGE_SIZE                 (0x100U)
#define MR25_FLASH_SECTOR_SIZE               (0x1000U)
#define MR25_FLASH_MAX_ADDR                  (0x10000UL)
#define MR25_FLASH_DUMMY_BYTE_VALUE          (0xffU)

#define AXIS_CHUNK_MAX_NUM                   (0x08U)
#define AXIS_CHUNK_SIZE                	     (0x1000U)

#define MR25_FLASH_INSTR_WRITE_ENABLE        (0x06U)
#define MR25_FLASH_INSTR_WRITE_DISABLE       (0x04U)
#define MR25_FLASH_INSTR_WRITE_DATA          (0x02U)
#define MR25_FLASH_INSTR_READ_DATA           (0x03U)
#define MR25_FLASH_INSTR_ERASE_4KB_SECTOR    (0x20U)
#define MR25_FLASH_INSTR_READ_SR1            (0x05U)
#define MR25_FLASH_READ_MANUFACTURER_ID      (0x90U)

#define MR25_FLASH_ENTER_SLEEP_MODE			 (0XB9U)


#define MR25_FLASH_READ_ERROR_CODE_ID		 21845
//基础&测试函数

void MR25_Init(void);
uint8_t MR25_Read_Status(void);
void MR25_Enter_Sleep(void);
void MR25_Exit_Sleep(void);
void MR25_Write_Enable(void);
void MR25_Write_Disable(void);
void MR25_Write8(uint32_t addr, uint8_t *value);
void MR25_Read8(uint32_t addr , uint8_t *data);

extern void spi_init(void);
extern uint8_t spi_readwrite_byte(uint8_t data);


#ifdef __cplusplus
}
#endif

#endif
