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
#include "drv_canopen.h"
#include "drv_ethercat.h"
#include "drv_modbus.h"

hal_device_ptr_t gdev_group;

static int16_t driver_init(void)
{
	int16_t rtn;

#if  (MISC_CFG_AUTO_INIT == 1)
	rtn = misc_auto_init();
#else
	rtn = drv_sysctl_init();


	rtn = drv_core_com_init();



#if   (defined (COMM_CAN_BUS))

	rtn = drv_canopen_init();

#elif (defined (COMM_MODBUS))

#elif (defined (COMM_ECAT_BUS))
  
	rtn = drv_ethercat_init();

#endif//Communcation

#endif//MISC_CFG_AUTO_INIT


	return rtn;
}


int16_t hal_device_init(hal_device_ptr_t *m_device_group)
{

	int16_t rtn = SERVO_OK;
	//init all driver
	//rtn = driver_init();

#if  (MISC_CFG_AUTO_INIT == 1)
	rtn = misc_auto_init();
#else

	//system
	rtn = drv_sysctl_init();
	m_device_group->p_stsctrl = hal_device_find(DEV_NAME_SYS);
	

	//core
	rtn = drv_core_com_init();
	m_device_group->p_core = hal_device_find(DEV_NAME_CORE_COM);


    //pin
    rtn  = drv_pin_init();
    m_device_group->p_led0 = hal_device_find(DEV_NAME_PIN_LED0);


#if   (defined (COMM_CAN_BUS))

	rtn = drv_canopen_init();

#elif (defined (COMM_MODBUS))
  
	rtn = drv_modbus_init();

#elif (defined (COMM_ECAT_BUS))
  
	rtn = drv_ethercat_init();

#endif//Communcation

#endif//MISC_CFG_AUTO_INIT
	



	return rtn;
}