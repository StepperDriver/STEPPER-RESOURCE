#include "misc_config.h"
#include "hal_interface.h"
#include "misc_export.h"

#include "drv_sflash.h"
#include "drv_core_com.h"
#include "drv_fram.h"
#include "drv_sysctl.h"
#include "drv_sram.h"

hal_device_ptr_t gdev_group;
uint16_t gFlashBurnPermit = 0;

static int16_t driver_init(void)
{
	int16_t rtn;
#if  (MISC_CFG_AUTO_INIT == 1)
	rtn = misc_auto_init();
#else
    
    rtn = drv_sram_init();
	rtn = drv_sysctl_init();
	rtn = drv_core_com_init();
	rtn = drv_sflash_init();
	rtn = drv_fram_init();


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
	//flash
	m_device_group->p_flash = hal_device_find(DEV_NAME_SERIAL_FLASH);

	//core
	m_device_group->p_core = hal_device_find(DEV_NAME_CORE_COM);

	//fram
	m_device_group->p_fram    = hal_device_find(DEV_NAME_FRAM);

	return rtn;
}


void feed_watch_dog(void)
{

    static bsp_io_level_t level = BSP_IO_LEVEL_LOW;
   
    /* Determine the next state of the wdt */
    if (BSP_IO_LEVEL_LOW == level)
    {
        level = BSP_IO_LEVEL_HIGH;
    }
    else
    {
        level = BSP_IO_LEVEL_LOW;
    }
    /* Update LED on RZ microprocessor RSK board */
    R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_01_PIN_3, level);
}
