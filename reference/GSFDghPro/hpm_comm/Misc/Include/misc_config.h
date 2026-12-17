#ifndef __MISC_CONFIG_H
#define __MISC_CONFIG_H

#include "misc_basic.h"


#ifdef __cplusplus
extern "C" {
#endif // DEBUG

/*-----------[COMMUNCATION BUS]--------------*/


//#define COMM_CAN_BUS
//#define COMM_MODBUS
//#define COMM_ECAT_BUS
//#define COMM_PUL_BUS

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

#ifndef DEV_NAME_ADC_AIN_VBUS
#define DEV_NAME_ADC_AIN_VBUS	"adc_ain_vbus"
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

#ifndef DEV_NAME_PIN_LINK
#define DEV_NAME_PIN_LINK		"pin_link"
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

#ifndef DEV_NAME_PIN_DI0
#define DEV_NAME_PIN_DI0		"pin_di0"
#endif

#ifndef DEV_NAME_PIN_DI1
#define DEV_NAME_PIN_DI1		"pin_di1"
#endif

#ifndef DEV_NAME_ENCODER_MOTOR
#define DEV_NAME_ENCODER_MOTOR	"enc_mot"
#endif

#ifndef DEV_NAME_ENCODER_TAIL
#define DEV_NAME_ENCODER_TAIL	"enc_tail"
#endif

#ifndef DEV_NAME_SERIAL_FLASH
#define DEV_NAME_SERIAL_FLASH	"serial_flash"
#endif

#ifndef DEV_NAME_FRAM
#define DEV_NAME_FRAM			"fram"
#endif

#ifndef DEV_NAME_CORE_COM
#define DEV_NAME_CORE_COM		"core_com"
#endif

#ifndef DEV_NAME_UART_485
#define DEV_NAME_UART_485		"uart_485"
#endif

#ifndef DEV_NAME_ENET_UDP
#define DEV_NAME_ENET_UDP		"enet_udp"
#endif

#ifndef DEV_NAME_ENET_TCP
#define DEV_NAME_ENET_TCP		"enet_tcp"
#endif

/*-------------------[hal]-------------------*/
#ifndef MISC_DEFAULT_CLOSE_INTERRUPT
#define MISC_DEFAULT_CLOSE_INTERRUPT (1)        //Global interrupt is disabled by default
#endif

#ifndef MISC_HAL_FRAM_NON_BLOCKING_WRITE
#define MISC_HAL_FRAM_NON_BLOCKING_WRITE (1)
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
#define MODBUS_HOLDING_REGISTER_END_ADDR 2
#endif // !MODBUS_HOLDING_REGISTER_END_ADDR

/*----------[interactive protocol]----------*/
#define TPDO_MAX_MAPPINGS    (10)


/*---------------[Servo System]---------------*/

#ifndef SERVO_SOFTWARE_MAIN_VERSION
#define SERVO_SOFTWARE_MAIN_VERSION (1)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

#ifndef SERVO_SOFTWARE_MINI_VERSION
#define SERVO_SOFTWARE_MINI_VERSION (0)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

#ifndef SERVO_SOFTWARE_TINY_VERSION
#define SERVO_SOFTWARE_TINY_VERSION (1)
#endif // !SERVO_SOFTWARE_MAIN_VERSION

//the type of AC machinery
#define    PMSM       (0)
#define    IM         (1)
#define    BLDC       (2)
#define    PMLM       (3)


#ifndef SERVO_AC_MACHINE_TYPE
#define SERVO_AC_MACHINE_TYPE PMSM
#endif

#ifndef SERVO_FLOAT
#define SERVO_FLOAT
#endif // !SERVO_FLOAT


#ifndef SERVO_AXIS_NUM
#define SERVO_AXIS_NUM (1)
#endif // !SERVO_AXIS_NUM

#ifndef SERVO_AXIS_FRAM_CHUNK_SIZE
#define SERVO_AXIS_FRAM_CHUNK_SIZE (0x1000)
#endif // !SERVO_AXIS_NUM


//the source of servo parameters resource
#ifndef SERVO_PARAMS_EX_MEM_EN
#define SERVO_PARAMS_EX_MEM_EN SERVO_ENABLE
#endif

//the moving filter for encoder
#ifndef SERVO_RESV_ACC_NUM
#define SERVO_RESV_ACC_NUM  4
#endif // !SERVO_RESV_ACC_NUM

//the moving filter for trque feedforward
#ifndef SERVO_TRQFFD_ACC_NUM
#define SERVO_TRQFFD_ACC_NUM  16
#define SERVO_TRQFFD_SHIF_NUM 4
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
#define SERVO_PCMD_MAF_NUM 1024
#define SERVO_PCMD_SHIF_NUM 10
#endif



#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__MISC_CONFIG_H


