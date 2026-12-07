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

#ifndef DEV_NAME_ADC_U_CUR
#define DEV_NAME_ADC_U_CUR		"adc_u"
#endif

#ifndef DEV_NAME_ADC_V_CUR
#define DEV_NAME_ADC_V_CUR		"adc_v"
#endif

#ifndef DEV_NAME_ADC_W_CUR
#define DEV_NAME_ADC_W_CUR		"adc_w"
#endif

#ifndef DEV_NAME_ADC_MISC
#define DEV_NAME_ADC_MISC       "adc_misc"
#endif

#ifndef DEV_NAME_ADC_AIN
#define DEV_NAME_ADC_AIN		"adc_ain"
#endif

#ifndef DEV_NAME_ADC_VBUS
#define DEV_NAME_ADC_VBUS		"adc_vbus"
#endif


#ifndef DEV_NAME_USB
#define DEV_NAME_USB			"usb_com"
#endif

#ifndef DEV_NAME_PWM_INVERT
#define DEV_NAME_PWM_INVERT		"pwm_invert"
#endif

#ifndef DEV_NAME_TIMER_1MS
#define DEV_NAME_TIMER_1MS		"timer_1ms"
#endif

#ifndef DEV_NAME_TIMER_ALARM
#define DEV_NAME_TIMER_ALARM	"timer_alarm"
#endif

#ifndef DEV_NAME_PRE_DRIVE
#define DEV_NAME_PRE_DRIVE		"pre_drive"
#endif

#ifndef DEV_NAME_BRAKE
#define DEV_NAME_BRAKE			"external_brake"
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

#ifndef DEV_NAME_PIN_LED4
#define DEV_NAME_PIN_LED4		"pin_led4"
#endif

#ifndef DEV_NAME_PIN_LED5
#define DEV_NAME_PIN_LED5		"pin_led5"
#endif

#ifndef DEV_NAME_PIN_DO0
#define DEV_NAME_PIN_DO0		"pin_do0"
#endif

#ifndef DEV_NAME_PIN_DO1
#define DEV_NAME_PIN_DO1		"pin_do1"
#endif

#ifndef DEV_NAME_PIN_DO2
#define DEV_NAME_PIN_DO2		"pin_do2"
#endif

#ifndef DEV_NAME_PIN_DO3
#define DEV_NAME_PIN_DO3		"pin_do3"
#endif

#ifndef DEV_NAME_PIN_DO4
#define DEV_NAME_PIN_DO4		"pin_do4_laoc"
#endif

#ifndef DEV_NAME_PIN_DI0
#define DEV_NAME_PIN_DI0		"pin_di0"
#endif

#ifndef DEV_NAME_PIN_DI1
#define DEV_NAME_PIN_DI1		"pin_di1"
#endif

#ifndef DEV_NAME_PIN_DI2
#define DEV_NAME_PIN_DI2		"pin_di2"
#endif

#ifndef DEV_NAME_PIN_DI3
#define DEV_NAME_PIN_DI3		"pin_di3"
#endif

#ifndef DEV_NAME_PIN_DI4
#define DEV_NAME_PIN_DI4		"pin_oc"
#endif

#ifndef DEV_NAME_PIN_STO
#define DEV_NAME_PIN_STO		"pin_sto"
#endif

#ifndef DEV_NAME_PIN_MODE
#define DEV_NAME_PIN_MODE		"pin_mode"
#endif

#ifndef DEV_NAME_ENCODER_MOTOR
#define DEV_NAME_ENCODER_MOTOR	"enc_mot"
#endif

#ifndef DEV_NAME_ENCODER_TAIL
#define DEV_NAME_ENCODER_TAIL	"enc_tail"
#endif

#ifndef DEV_NAME_ENCODER_COMP
#define DEV_NAME_ENCODER_COMP	"enc_comp"
#endif

#ifndef DEV_NAME_PULOUT_FIRST
#define DEV_NAME_PULOUT_FIRST	"pulout_1st"
#endif

#ifndef DEV_NAME_PULIN_FIRST
#define DEV_NAME_PULIN_FIRST	"pulin_1st"
#endif

#ifndef DEV_NAME_SERIAL_FLASH
#define DEV_NAME_SERIAL_FLASH	"serial_flash"
#endif

#ifndef DEV_NAME_FRAM
#define DEV_NAME_FRAM			"fram"
#endif

#ifndef DEV_NAME_EEPROM
#define DEV_NAME_EEPROM			"eeprom"
#endif


#ifndef DEV_NAME_CORE_COM
#define DEV_NAME_CORE_COM		"core_com"
#endif

#ifndef DEV_NAME_CHIP_TEMP
#define DEV_NAME_CHIP_TEMP		"ctemp"
#endif

/*-------------------[flash]-----------------*/
#define FLASH_SECTOR_SIZE        (0x1000)  


#define FLASH_ADDR_BASE          (0x80000000)
#define FLASH_START_ADDR         (0)

#define FLASH_MAX_SIZE           (0x400000)//4M

#define FLASH_EXIP_INFO_ADDR     (FLASH_START_ADDR)
#define FLASH_EXIP_INFO_SIZE     (0x400)

#define FLASH_NORCFG_OPTION_ADDR (FLASH_EXIP_INFO_ADDR + FLASH_EXIP_INFO_SIZE)
#define FLASH_NORCFG_OPTION_SIZE (0xC00)

#define FLASH_BOOT_HEADER_ADDR   (FLASH_NORCFG_OPTION_ADDR + FLASH_NORCFG_OPTION_SIZE)
#define FLASH_BOOT_HEADER_SIZE   (0x2000)

#define FLASH_BOOT_USER_ADDR     (FLASH_BOOT_HEADER_ADDR + FLASH_BOOT_HEADER_SIZE) 
#define FLASH_BOOT_USER_SIZE     (0x10000)

#define FLASH_USER_APP0_ADDR     (FLASH_BOOT_USER_ADDR + FLASH_BOOT_USER_SIZE)
#define FLASH_USER_APP0_SIZE     (0x100000)

#define FLASH_USER_APP0_BK_ADDR  (FLASH_USER_APP0_ADDR + FLASH_USER_APP0_SIZE)
#define FLASH_USER_APP0_BKSIZE   (0x080000)

#define FLASH_USER_APP1_ADDR     (FLASH_USER_APP0_BK_ADDR + FLASH_USER_APP0_BKSIZE)
#define FLASH_USER_APP1_SIZE     (0x100000)

#define FLASH_USER_APP1_BK_ADDR  (FLASH_USER_APP1_ADDR + FLASH_USER_APP1_SIZE)
#define FLASH_USER_APP1_BKSIZE   (0x080000)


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

//ADC channel define
#ifndef HAL_ADC_U_CUR_CHANNEL
#define HAL_ADC_U_CUR_CHANNEL (0)
#endif

#ifndef HAL_ADC_V_CUR_CHANNEL
#define HAL_ADC_V_CUR_CHANNEL (0)
#endif

#ifndef HAL_ADC_W_CUR_CHANNEL
#define HAL_ADC_W_CUR_CHANNEL (0)
#endif

#ifndef HAL_ADC_AIN1_CHANNEL
#define HAL_ADC_AIN1_CHANNEL  (0)
#endif

#ifndef HAL_ADC_VBUS_CHANNEL
#define HAL_ADC_VBUS_CHANNEL  (1)
#endif

#ifndef HAL_ADC_VBAT_CHANNEL
#define HAL_ADC_VBAT_CHANNEL  (2)
#endif

#ifndef HAL_ADC_PRE_CHANNEL
#define HAL_ADC_PRE_CHANNEL   (2)
#endif


#ifndef HAL_ADC_TEMP_CHANNEL
#define HAL_ADC_TEMP_CHANNEL  (3)
#endif


/*------------------[APP]---------------------*/
#define MAX_ALARM_ENTRY		(5)

#define APP_VIRTUAL_ADDRESS_MAX_BLOCK (256)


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
#define SERVO_SOFTWARE_MINI_VERSION (15)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

#ifndef SERVO_SOFTWARE_TINY_VERSION
#define SERVO_SOFTWARE_TINY_VERSION (12)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

//the type of AC machinery 
#define    PMSM       (0)
#define    PMLM       (1)
#define    IM         (2)
#define    BLDC       (3)



#ifndef SERVO_AC_MACHINE_TYPE
#define SERVO_AC_MACHINE_TYPE PMSM
#endif

#ifndef  SERVO_JOINT_TYPE
#define  SERVO_JOINT_TYPE (20)
#endif


#ifndef SERVO_FLOAT
#define SERVO_FLOAT
#endif // !SERVO_FLOAT


#ifndef SERVO_AXIS_NUM
#define SERVO_AXIS_NUM (1)
#endif // !SERVO_AXIS_NUM

#ifndef SERVO_AXIS_MAX_NUM
#define SERVO_AXIS_MAX_NUM (2)
#endif // !SERVO_AXIS_MAX_NUM

#ifndef SERVO_AXIS_HARDWARE_PARAM_SIZE
#define SERVO_AXIS_HARDWARE_PARAM_SIZE (0x80)
#endif // !SERVO_AXIS_HARDWARE_PARAM_SIZE

#ifndef SERVO_AXIS_FRAM_PARAM_START
#define SERVO_AXIS_FRAM_PARAM_START (0x80)
#endif // !SERVO_AXIS_FRAM_PARAM_START

#ifndef SERVO_AXIS_FRAM_TABLE_START
#define SERVO_AXIS_FRAM_TABLE_START (0x4080)
#endif // !SERVO_AXIS_FRAM_TABLE_START


#ifndef SERVO_AXIS_FRAM_PARAM_SIZE
#define SERVO_AXIS_FRAM_PARAM_SIZE (0x4000)
#endif // !SERVO_AXIS_NUM

#ifndef SERVO_AXIS_FRAM_TABLE_SIZE
#define SERVO_AXIS_FRAM_TABLE_SIZE (0x4000 - 0x40)
#endif // !SERVO_AXIS_NUM

#ifndef SERVO_AXIS_FRAM_CHUNK_SIZE
#define SERVO_AXIS_FRAM_CHUNK_SIZE (SERVO_AXIS_FRAM_PARAM_SIZE + SERVO_AXIS_FRAM_TABLE_SIZE)
#endif // !SERVO_AXIS_FRAM_CHUNK_SIZE


//the source of servo parameters resource
#ifndef SERVO_PARAMS_EX_MEM_EN
#define SERVO_PARAMS_EX_MEM_EN SERVO_ENABLE
#endif

//the moving filter for encoder
#ifndef SERVO_RESV_ACC_NUM
#define SERVO_RESV_ACC_NUM  32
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

//pred
#ifndef SERVO_PD_TASK_NUM
#define SERVO_PD_TASK_NUM 8
#endif

//position command filter levels
#ifndef SERVO_PCMD_MAF_NUM
#define SERVO_PCMD_MAF_NUM 4096
#define SERVO_PCMD_SHIF_NUM 12
#endif

//fft simple num limitation
#ifndef STD_FFT_MAX_SAMPLE_NUM
#define STD_FFT_MAX_SAMPLE_NUM  (1024)
#define STD_FFT_MAX_SAMPLE_DTH  (10)
#endif

//encoder error compensation length
#ifndef SERVO_ERR_CMP_LEN
#define SERVO_ERR_CMP_LEN 4096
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


