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
#include "hal_pulse_output.h"
#include "hal_pulse_input.h"
#include "hal_eeprom.h"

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

	hal_device_t *p_do0;
	hal_device_t *p_do1;
	hal_device_t *p_do2;
	hal_device_t *p_do3;
    hal_device_t *p_hdocc;

	hal_device_t *p_di0;
	hal_device_t *p_di1;
	hal_device_t *p_di2;
	hal_device_t *p_di3;
    hal_device_t *p_hdoc;

    hal_device_t *p_sto;

	//adc device group
	hal_device_t *p_adc_u;
	hal_device_t *p_adc_v;
	hal_device_t *p_adc_x;	//ain in channel0 and vbus in channel1
	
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
	hal_device_t *p_enc_cmp;

    //pulse output
    hal_device_t *p_pulout1;

    //pulse input
    hal_device_t *p_pulin1;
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

    //eeprom
    hal_device_t *p_eeprom;

}hal_device_ptr_t;



extern hal_device_ptr_t gdev_group;
int16_t hal_device_init(hal_device_ptr_t *m_device_group);



#ifdef __cplusplus
}
#endif



#endif