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

#include "hal_device.h"
#include "inter_master.h"
#include "app_modbus_slaves.h"
#include "hal_enet.h"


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
	hal_device_t *p_link;

	hal_device_t *p_do0;
	hal_device_t *p_do1;
	hal_device_t *p_di0;
	hal_device_t *p_di1;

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

	//flash
	hal_device_t *p_flash;

	//timer
	hal_device_t *p_timer_1ms;

	//fram
	hal_device_t *p_fram;
	
	//core communcation
	hal_device_t *p_core;

    //uart 485
    hal_device_t *p_485;

    //enent
    hal_device_t *p_udp;
    hal_device_t *p_tcp;

}hal_device_ptr_t;



extern hal_device_ptr_t gdev_group;
int16_t hal_device_init(hal_device_ptr_t *m_device_group);

/*-----------------------------------------------------------------------------
 * 硬件能力查询
 *
 * 主循环不应该再自己去读 FPGA 寄存器判断板子形态。
 * 这个标志在 hal_device_init() 里确定，且只有 enet_init() 真正成功才置 1，
 * 比原来直接用 comm_type == 1 更安全。
 *---------------------------------------------------------------------------*/
uint8_t hal_enet_is_ready(void);


#ifdef __cplusplus
}
#endif



#endif
