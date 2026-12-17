#ifndef __MISC_CONFIG_H
#define __MISC_CONFIG_H

//#include "misc_basic.h"


#ifdef __cplusplus
extern "C" {
#endif // DEBUG

/*-----------------[export]------------------*/

#ifndef MISC_CFG_AUTO_INIT
#define MISC_CFG_AUTO_INIT (0)
#endif

  
/*---------------[device name]---------------*/
#ifndef DEV_NAME_SYS
#define DEV_NAME_SYS			"sys_ctl"
#endif

#ifndef DEV_NAME_CORE_COM
#define DEV_NAME_CORE_COM		"core_com"
#endif

#ifndef DEV_NAME_SERIAL_FLASH
#define DEV_NAME_SERIAL_FLASH	"serial_flash"
#endif

#ifndef DEV_NAME_FRAM
#define DEV_NAME_FRAM			"fram"
#endif

//release the define if want to use fast read
//#define SFLASH_USING_FAST_READ

/*-----------------[logger]------------------*/

#ifndef MISC_LOG_FLAG
#define MISC_LOG_FLAG (0)
#endif

#ifndef MISC_LOG_LEVLE_THRESHOLD 
#define MISC_LOG_LEVLE_THRESHOLD (6)
#endif

#ifndef MISC_LOGGER
#define MISC_LOGGER(format,...) printf(format , ##__VA_ARGS__)
#endif // !MISC_LOGGER



/*------------------[assert]-----------------*/

/*
 *@brief : 1: Enbale assert 
 *         0: Disable assert
*/
#ifndef MISC_ASSERT_FLAG
#define MISC_ASSERT_FLAG (1)
#endif




/*----------[interactive protocol]----------*/
#define TPDO_MAX_MAPPINGS    (40)


/*------------------[flash]----------------*/
/*Partition of flash memory area*/
 #define FLASH_START_ADDR                     ((uint32_t)0x60000000UL)
  
#define BOOTLOADER_HEAD_SIZE                 ((uint32_t)0X50UL)                 //80B
#define BOOTLOADER_SIZE                      ((uint32_t)0XEFB0UL)               //60KB - 80B
#define XML_FILE_SIZE                        ((uint32_t)0X40000UL)              //256KB
#define HBIN_HEAD_SIZE                       ((uint32_t)0XB4UL)                 //180B
#define BACKUP_APP_SIZE                      ((uint32_t)0X5FF4CUL)              //384KB-180B
#define OFFICAL_APP_SIZE                     ((uint32_t)0X9FF4CUL)              //680KB-180B
#define RECORD_INFO_SIZE                     ((uint32_t)0x1000UL)               //4K
#define WAVE_RECORD_SIZE                     ((uint32_t)0x40000UL)              //256KB
     
#define BOOTLOADER_HEAD_ADDR                 ((uint32_t)FLASH_START_ADDR)       
#define BOOTLOADER_APP_ADDR                  ((uint32_t)BOOTLOADER_HEAD_ADDR + BOOTLOADER_HEAD_SIZE)
#define XML_FILE_ADDR                        ((uint32_t)BOOTLOADER_APP_ADDR + BOOTLOADER_SIZE)
#define CORE0_BKP_HBIN_ADDR                  ((uint32_t)XML_FILE_ADDR + XML_FILE_SIZE)
#define CORE0_BKP_APP_ADDR                   ((uint32_t)CORE0_BKP_HBIN_ADDR + HBIN_HEAD_SIZE)
#define CORE0_OFFICAL_HBIN_ADDR              ((uint32_t)CORE0_BKP_APP_ADDR + BACKUP_APP_SIZE)
#define CORE0_OFFICAL_APP_ADDR               ((uint32_t)CORE0_OFFICAL_HBIN_ADDR + HBIN_HEAD_SIZE)
#define CORE1_BKP_HBIN_ADDR                  ((uint32_t)CORE0_OFFICAL_APP_ADDR + OFFICAL_APP_SIZE)
#define CORE1_BKP_APP_ADDR                   ((uint32_t)CORE1_BKP_HBIN_ADDR + HBIN_HEAD_SIZE)
#define CORE1_OFFICAL_HBIN_ADDR              ((uint32_t)CORE1_BKP_APP_ADDR + BACKUP_APP_SIZE)
#define CORE1_OFFICAL_APP_ADDR               ((uint32_t)CORE1_OFFICAL_HBIN_ADDR + HBIN_HEAD_SIZE)
#define WAVE_RECORD_INFO_ADDR                ((uint32_t)CORE1_OFFICAL_APP_ADDR + OFFICAL_APP_SIZE)
#define WAVE_RECORD_DATA_ADDR                ((uint32_t)WAVE_RECORD_INFO_ADDR + RECORD_INFO_SIZE)
#define FLASH_RESERVED                       ((uint32_t)WAVE_RECORD_DATA_ADDR + WAVE_RECORD_SIZE)

//firmware area burn gate range(checked together with gFlashBurnPermit):
//bootloader / backup slots / official slots. xml area excluded: xml download
//takes its own path and is not gated by the hwVer check
#define FIRMWARE_AREA_START_ADDR             ((uint32_t)FLASH_START_ADDR)
#define FIRMWARE_AREA_END_ADDR               ((uint32_t)WAVE_RECORD_INFO_ADDR)      //exclusive
#define IS_FIRMWARE_AREA_ADDR(addr)          ((((uint32_t)(addr) >= FIRMWARE_AREA_START_ADDR) && ((uint32_t)(addr) < XML_FILE_ADDR)) || \
                                              (((uint32_t)(addr) >= CORE0_BKP_HBIN_ADDR) && ((uint32_t)(addr) < FIRMWARE_AREA_END_ADDR)))

//device type: common identity of every device(sdo 0x2070:01), also the hbin
//device check code high 16 bits. 0:servo driver, other values per device kind
#define DEVICE_TYPE                          (0U)

//黑匣子存储介质类型(取值宏见 wave_record_flash.h)
#define WAVE_RECORD_STORAGE_TYPE         (WAVE_RECORD_STORAGE_NOR_FLASH)

/*-------------------[fram]-----------------*/
#define WAVE_RECORD_FRAM_STATE_ADDR    (0xF000U)  // FRAM base addr: multi-group record state (2 copies x 14 bytes = 28 bytes)


#define APP_VIRTUAL_ADDRESS_MAX_BLOCK (256)
  
  
#define MISC_DEFAULT_CLOSE_INTERRUPT (1)


#define SERVO_AXIS_MAX_NUM                              (0x08U)
#define SERVO_AXIS_FRAM_CHUNK_SIZE                	    (0x1000U)
#define SERVO_AXIS_FRAM_MAX_ADDR                        (0x10000UL)
#define SERVO_AXIS_FRAM_READ_ERROR_CODE_ID		        21845

#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__MISC_CONFIG_H


