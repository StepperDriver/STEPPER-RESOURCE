#ifndef __MISC_CONFIG_H
#define __MISC_CONFIG_H

#include "misc_basic.h"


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

#ifndef DEV_NAME_ADC_AIN0
#define DEV_NAME_ADC_AIN0       "adc_ain0"
#endif
#ifndef DEV_NAME_ADC_MON0
#define DEV_NAME_ADC_MON0       "adc_mon0"
#endif
#ifndef DEV_NAME_ADC_AIN1
#define DEV_NAME_ADC_AIN1       "adc_ain1"
#endif
#ifndef DEV_NAME_ADC_MON1
#define DEV_NAME_ADC_MON1       "adc_mon1"
#endif

#ifndef DEV_NAME_TIMER_1MS
#define DEV_NAME_TIMER_1MS		"timer_1ms"
#endif

#ifndef DEV_NAME_PIN_LED0
#define DEV_NAME_PIN_LED0		"pin_led0"
#endif

#ifndef DEV_NAME_PIN_LED1
#define DEV_NAME_PIN_LED1		"pin_led1"
#endif

#ifndef DEV_NAME_PIN_LED2
#define DEV_NAME_PIN_LED2		"pin_led2"
#endif

#ifndef DEV_NAME_PIN_LED3
#define DEV_NAME_PIN_LED3		"pin_led3"
#endif


#ifndef DEV_NAME_PIN_INT1
#define DEV_NAME_PIN_INT1		"pin_int1"
#endif

#ifndef DEV_NAME_PIN_INT2
#define DEV_NAME_PIN_INT2		"pin_int2"
#endif

#ifndef DEV_NAME_PIN_WDT
#define DEV_NAME_PIN_WDT		"pin_wdt"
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



/*-------------------[flash]-----------------*/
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

#define WAVE_RECORD_INFO_ADDR    ((uint32_t)FLASH_USER_XML_ADDR + FLASH_USER_XML_SIZE)
#define RECORD_INFO_SIZE         ((uint32_t)0x1000UL)               //4K

#define WAVE_RECORD_DATA_ADDR    ((uint32_t)WAVE_RECORD_INFO_ADDR + RECORD_INFO_SIZE)
#define WAVE_RECORD_SIZE         ((uint32_t)0x40000UL)              //256KB

#define FLASH_RESERVED           ((uint32_t)WAVE_RECORD_DATA_ADDR + WAVE_RECORD_SIZE)

//黑匣子存储介质类型(取值宏见 wave_record_flash.h)
#define WAVE_RECORD_STORAGE_TYPE         (WAVE_RECORD_STORAGE_NOR_FLASH)
 
/*-------------------[fram]-----------------*/
#define WAVE_RECORD_FRAM_STATE_ADDR    (0xF000U)  // FRAM base addr: multi-group record state (2 copies x 14 bytes = 28 bytes)

#define APP_VIRTUAL_ADDRESS_MAX_BLOCK (256)


/*-------------------[hal]-------------------*/

#ifndef MISC_DEFAULT_CLOSE_INTERRUPT
#define MISC_DEFAULT_CLOSE_INTERRUPT (1)        //Global interrupt is disabled by default
#endif

#ifndef MISC_HAL_FRAM_NON_BLOCKING_WRITE
#define MISC_HAL_FRAM_NON_BLOCKING_WRITE (0)
#endif

//hpm:0~7 7 is the highest
#ifndef MISC_CUR_IRQ_PRIORITY
#define MISC_CUR_IRQ_PRIORITY (7)
#endif

#ifndef MISC_POS_IRQ_PRIORITY
#define MISC_POS_IRQ_PRIORITY (6)
#endif

#ifndef MISC_TIMER_IRQ_PRIORITY
#define MISC_TIMER_IRQ_PRIORITY (5)
#endif

#ifndef MISC_ALARM_IRQ_PRIORITY
#define MISC_ALARM_IRQ_PRIORITY (2)
#endif


#ifndef MISC_USB_IRQ_PRIORITY
#define MISC_USB_IRQ_PRIORITY (4)
#endif

//ADC pmt queue slot define
#ifndef HAL_ADC_AIN1_SLOT
#define HAL_ADC_AIN1_SLOT  (0)
#endif

#ifndef HAL_ADC_AIN2_SLOT
#define HAL_ADC_AIN2_SLOT  (1)
#endif

#ifndef HAL_ADC_VDC_SLOT
#define HAL_ADC_VDC_SLOT   (0)
#endif

#ifndef HAL_ADC_NTC_SLOT
#define HAL_ADC_NTC_SLOT   (1)
#endif

#ifndef HAL_ADC_TTC_SLOT
#define HAL_ADC_TTC_SLOT   (2)
#endif

/*------------------[APP]---------------------*/
#define MAX_ALARM_ENTRY		(5)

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


/*----------[Communication protocol]----------*/

#ifndef MODBUS_PROTOCOL_USING_RTU
#define MODBUS_PROTOCOL_USING_RTU 1
#endif // !MODBUS_PROTOCOL_USING_RTU

#ifndef MODBUS_HOLDING_REGISTER_END_ADDR
#define MODBUS_HOLDING_REGISTER_END_ADDR 10
#endif // !MODBUS_HOLDING_REGISTER_END_ADDR

/*----------[interactive protocol]----------*/
#define TPDO_MAX_MAPPINGS    (10)


/*---------------[Servo System]---------------*/

#ifndef SERVO_SOFTWARE_MAIN_VERSION
#define SERVO_SOFTWARE_MAIN_VERSION (1000)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

#ifndef SERVO_SOFTWARE_MINI_VERSION
#define SERVO_SOFTWARE_MINI_VERSION (01)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

#ifndef SERVO_SOFTWARE_TINY_VERSION
#define SERVO_SOFTWARE_TINY_VERSION (01)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

//the type of AC machinery 
#define    PMSM       (0)
#define    IM         (1)
#define    BLDC       (2)
#define    PMLM       (3)


#ifndef SERVO_AC_MACHINE_TYPE
#define SERVO_AC_MACHINE_TYPE PMSM
#endif

#ifndef  SERVO_JOINT_TYPE
#define  SERVO_JOINT_TYPE (14)
#endif


#ifndef SERVO_FLOAT
#define SERVO_FLOAT
#endif // !SERVO_FLOAT


#ifndef SERVO_AXIS_NUM
#define SERVO_AXIS_NUM (8)
#endif // !SERVO_AXIS_NUM

#ifndef SERVO_AXIS_FRAM_CHUNK_SIZE
#define SERVO_AXIS_FRAM_CHUNK_SIZE (0x1000)
#endif // !SERVO_AXIS_NUM

//the source of servo parameters resource
#ifndef SERVO_PARAMS_EX_MEM_EN
#define SERVO_PARAMS_EX_MEM_EN SERVO_DISABLE
#endif

//the moving filter for encoder
#ifndef SERVO_RESV_ACC_NUM
#define SERVO_RESV_ACC_NUM  4
#endif // !SERVO_RESV_ACC_NUM

//the moving filter for trque feedforward
#ifndef SERVO_TRQFFD_ACC_NUM
#define SERVO_TRQFFD_ACC_NUM  256
#define SERVO_TRQFFD_SHIF_NUM 8
#endif // !SERVO_RESV_ACC_NUM

//torque command filter levels
#ifndef SERVO_TCMD_FILTER_LEVELS
#define SERVO_TCMD_FILTER_LEVELS 6
#endif

//speed command filter levels
#ifndef SERVO_VCMD_FILTER_LEVELS
#define SERVO_VCMD_FILTER_LEVELS 2
#endif

//position command filter levels
#ifndef SERVO_PCMD_FILTER_LEVELS
#define SERVO_PCMD_FILTER_LEVELS 3
#endif

//position command filter levels
#ifndef SERVO_PCMD_MAF_NUM
#define SERVO_PCMD_MAF_NUM 4096
#define SERVO_PCMD_SHIF_NUM 12
#endif

//The maximum limit on the number of digital output ports
#ifndef SERVO_DIGITAL_OUTPUT_MAX
#define SERVO_DIGITAL_OUTPUT_MAX  (32)
#endif

#ifndef SERVO_ERR_CODE_UPDATE_DELAY
#define SERVO_ERR_CODE_UPDATE_DELAY (500)
#endif

#ifndef SERVO_LED_CODE_UPDATE_DELAY
#define SERVO_LED_CODE_UPDATE_DELAY (15000)
#endif

#ifndef SERVO_LED_TOGGLE_DELAY
#define SERVO_LED_TOGGLE_DELAY (200)
#endif

#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__MISC_CONFIG_H


