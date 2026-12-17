#ifndef __HAL_INTERFACE
#define __HAL_INTERFACE

#include "hal_adc.h"
#include "hal_brake.h"
#include "hal_encoder.h"
#include "hal_fram.h"
#include "hal_pin.h"
#include "hal_predrive.h"
#include "hal_pwm.h"
#include "hal_sflash.h"
#include "hal_sysctl.h"
#include "hal_usb.h"
#include "hal_timer.h"
#include "hal_core_com.h"
#include "hal_chip_temp.h"

#include "hal_device.h"


#ifdef __cplusplus
extern "C" {
#endif



typedef struct hal_device_ptr
{
	//system control 
	hal_device_t *p_stsctrl;

	//pin device group
	hal_device_t *p_led0;
	hal_device_t *p_led1;
	hal_device_t *p_led2;
	hal_device_t *p_led3;
	hal_device_t *p_led4;
	//hal_device_t *p_led5;

	hal_device_t *p_int1;
	hal_device_t *p_int2;

	hal_device_t *p_wdt;

	hal_device_t *p_do0;
	hal_device_t *p_do1;
	hal_device_t *p_di0;
	hal_device_t *p_di1;
    hal_device_t *p_sto;

	//adc device group
	hal_device_t *p_adc_ain0;
	hal_device_t *p_adc_mon0;
	hal_device_t *p_adc_ain1;
	hal_device_t *p_adc_mon1;
	
	//usb device
	hal_device_t *p_usb;

	//pwm device
	hal_device_t *p_pwm;

	//predriver
	hal_device_t *p_predrv;

	//external brake
	hal_device_t *p_brake;

	//encoder group
	hal_device_t *p_enc_mot;
	hal_device_t *p_enc_til;

	//flash
	hal_device_t *p_flash;

	//timer
	hal_device_t *p_timer_1ms;

	//fram
	hal_device_t *p_fram;
	
	//core communcation
	hal_device_t *p_core;

	//chip temprature
	hal_device_t *p_ctemp;

}hal_device_ptr_t;



extern hal_device_ptr_t gdev_group;
int16_t hal_device_init(hal_device_ptr_t *m_device_group);

void feed_watch_dog(void);



#ifdef __cplusplus
}
#endif



#endif
