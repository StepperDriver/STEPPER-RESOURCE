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
	//flash
	hal_device_t *p_flash;
	//core communcation
	hal_device_t *p_core;
	//fram
	hal_device_t *p_fram;

}hal_device_ptr_t;



extern hal_device_ptr_t gdev_group;

//flash burn gate: 1 = firmware area(IS_FIRMWARE_AREA_ADDR) erase/write unlocked by sdo 0x2073:01
extern uint16_t gFlashBurnPermit;

int16_t hal_device_init(hal_device_ptr_t *m_device_group);

void feed_watch_dog(void);

#ifdef __cplusplus
}
#endif



#endif
