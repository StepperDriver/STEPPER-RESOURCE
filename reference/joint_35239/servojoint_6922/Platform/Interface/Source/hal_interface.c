#include "misc_config.h"
#include "hal_interface.h"
#include "misc_export.h"
#include "drv_sysctl.h"
#include "drv_pin.h"
#include "drv_adc.h"
#include "drv_pwm.h"
//#include "drv_enc_icmu.h"
#include "drv_sflash.h"
#include "drv_8350R.h"
#include "drv_brake.h"
#include "drv_cdc_acm.h"
#include "drv_timer.h"
#include "drv_fram.h"
//#include "hpm_debug_console.h"
#include "drv_encoder.h"
#include "drv_core_com.h"
#include "drv_tsns.h"
#include "drv_pulse_output.h"
#include "drv_pulse_input.h"

#include "drv_eeprom.h"

hal_device_ptr_t gdev_group;

static int16_t driver_init(void)
{
	int16_t rtn;
#if  (MISC_CFG_AUTO_INIT == 1)
	rtn = misc_auto_init();
#else

	rtn = drv_sysctl_init();
	rtn = drv_pin_init();
	rtn = drv_adc_init();
	rtn = drv_pwm_init();
	////rtn = drv_enc_init();
	rtn = drv_encoder_init();
	rtn = drv_sflash_init();
	rtn = drv_8350s_init();
	rtn = drv_brake_init();
	rtn = drv_timer_init();
	rtn = drv_usb_init();
	rtn = drv_fram_init();
	rtn = drv_core_com_init();
	rtn = drv_tsns_init();
    //rtn = drv_pulout_init();
    //rtn = drv_pulin_init();

	//rtn = app_console_init();

    //rtn = drv_eeprom_init();

#endif


	return rtn;
}


int16_t hal_device_init(hal_device_ptr_t *m_device_group)
{

	int16_t rtn = SERVO_OK;
	//init all driver
	rtn = driver_init();
	
	//find all device pointer
	//sys
	m_device_group->p_stsctrl = hal_device_find(DEV_NAME_SYS);
	
	//pin
	m_device_group->p_led0 = hal_device_find(DEV_NAME_PIN_LED0);
	m_device_group->p_led1 = hal_device_find(DEV_NAME_PIN_LED1);
    m_device_group->p_led2 = hal_device_find(DEV_NAME_PIN_LED2);


	m_device_group->p_do0  = hal_device_find(DEV_NAME_PIN_DO0);
	m_device_group->p_do1  = hal_device_find(DEV_NAME_PIN_DO1);
	//m_device_group->p_do2  = hal_device_find(DEV_NAME_PIN_DO2);
	//m_device_group->p_do3  = hal_device_find(DEV_NAME_PIN_DO3);


	m_device_group->p_di0  = hal_device_find(DEV_NAME_PIN_DI0);
	m_device_group->p_di1  = hal_device_find(DEV_NAME_PIN_DI1);
	//m_device_group->p_di2  = hal_device_find(DEV_NAME_PIN_DI2);
	//m_device_group->p_di3  = hal_device_find(DEV_NAME_PIN_DI3);


    m_device_group->p_hdocc = hal_device_find(DEV_NAME_PIN_DO4);
    m_device_group->p_hdoc  = hal_device_find(DEV_NAME_PIN_DI4);

    m_device_group->p_sto  = hal_device_find(DEV_NAME_PIN_STO);
	
	//adc
	m_device_group->p_adc_u = hal_device_find(DEV_NAME_ADC_U_CUR);
	m_device_group->p_adc_v = hal_device_find(DEV_NAME_ADC_V_CUR);
	m_device_group->p_adc_x = hal_device_find(DEV_NAME_ADC_MISC);

	//pwm
	m_device_group->p_pwm = hal_device_find(DEV_NAME_PWM_INVERT);

	//timer
	m_device_group->p_timer_1ms = hal_device_find(DEV_NAME_TIMER_1MS);

	//enc
	m_device_group->p_enc_mot = hal_device_find(DEV_NAME_ENCODER_MOTOR);
	m_device_group->p_enc_til = hal_device_find(DEV_NAME_ENCODER_TAIL);
	m_device_group->p_enc_cmp = hal_device_find(DEV_NAME_ENCODER_COMP);


    //pul out
    //m_device_group->p_pulout1 = hal_device_find(DEV_NAME_PULOUT_FIRST);

    //pul in
    //m_device_group->p_pulin1 = hal_device_find(DEV_NAME_PULIN_FIRST);

	//flash
	m_device_group->p_flash = hal_device_find(DEV_NAME_SERIAL_FLASH);

	//predrive
	m_device_group->p_predrv = hal_device_find(DEV_NAME_PRE_DRIVE);

	//brake
	m_device_group->p_brake = hal_device_find(DEV_NAME_BRAKE);

	//usb
	m_device_group->p_usb = hal_device_find(DEV_NAME_USB);

	//fram
	m_device_group->p_fram = hal_device_find(DEV_NAME_FRAM);

	//core
	m_device_group->p_core = hal_device_find(DEV_NAME_CORE_COM);

	//chip temp
	m_device_group->p_ctemp = hal_device_find(DEV_NAME_CHIP_TEMP);

    //eeprom
    //m_device_group->p_eeprom = hal_device_find(DEV_NAME_EEPROM);


	return rtn;
}



