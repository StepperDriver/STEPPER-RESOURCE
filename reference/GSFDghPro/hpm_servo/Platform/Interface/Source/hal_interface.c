#include "misc_config.h"
#include "hal_interface.h"
#include "drv_sysctl.h"
#include "drv_pin.h"
#include "drv_fram.h"
#include "drv_sflash.h"
#include "drv_timer.h"
#include "drv_adc.h"
#include "drv_sram.h"
#include "drv_core_com.h"

hal_device_ptr_t gdev_group;

static int16_t driver_init(void)
{
	int16_t rtn;
#if  (MISC_CFG_AUTO_INIT == 1)
	rtn = misc_auto_init();
#else
    
	rtn = drv_sysctl_init();
    
    //call first
    rtn = drv_sram_init();

    rtn = drv_pin_init();
    rtn = drv_fram_init();
    rtn = drv_sflash_init();
    rtn = drv_timer_init();
    rtn = drv_adc_init();
    rtn = drv_core_com_init();


#endif


	return rtn;
}


int16_t hal_device_init(hal_device_ptr_t *m_device_group)
{

	int16_t rtn = SERVO_OK;
	//init all driver
	rtn = driver_init();
	
	//sys
	m_device_group->p_stsctrl   = hal_device_find(DEV_NAME_SYS);

    m_device_group->p_led0      = hal_device_find(DEV_NAME_PIN_LED0);
    m_device_group->p_led1      = hal_device_find(DEV_NAME_PIN_LED1);
    m_device_group->p_led2      = hal_device_find(DEV_NAME_PIN_LED2);
    m_device_group->p_led3      = hal_device_find(DEV_NAME_PIN_LED3);

    m_device_group->p_int1      = hal_device_find(DEV_NAME_PIN_INT1);
    m_device_group->p_int2      = hal_device_find(DEV_NAME_PIN_INT2);
    m_device_group->p_wdt       = hal_device_find(DEV_NAME_PIN_WDT);

    m_device_group->p_fram      = hal_device_find(DEV_NAME_FRAM);

    m_device_group->p_flash     = hal_device_find(DEV_NAME_SERIAL_FLASH);

    m_device_group->p_timer_1ms = hal_device_find(DEV_NAME_TIMER_1MS);

    m_device_group->p_adc_ain0     = hal_device_find(DEV_NAME_ADC_AIN0);
    m_device_group->p_adc_mon0     = hal_device_find(DEV_NAME_ADC_MON0);
    m_device_group->p_adc_ain1    = hal_device_find(DEV_NAME_ADC_AIN1);
    m_device_group->p_adc_mon1    = hal_device_find(DEV_NAME_ADC_MON1);




	return rtn;
}

void feed_watch_dog(void)
{
    hal_pin_toggle(gdev_group.p_wdt);
}
