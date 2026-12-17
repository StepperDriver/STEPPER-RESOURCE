#include "misc_config.h"
#include "hal_interface.h"
#include "drv_sysctl.h"


#include "drv_core_com.h"
#include "drv_pin.h"
#include "drv_ethercat.h"
#include "drv_serial.h"
#include "drv_enet.h"

#include "common.h"
#include "lwip/init.h"
#include "netconf.h"

#include "fpga_probe_reg_if.h"

hal_device_ptr_t gdev_group;

#if 0
static int16_t driver_init(void)
{
	int16_t rtn;

#if  (MISC_CFG_AUTO_INIT == 1)
	rtn = misc_auto_init();
#else
	rtn = drv_sysctl_init();


	rtn = drv_core_com_init();

    rtn = drv_serial_init();

	rtn = drv_ethercat_init();

#if   (defined (COMM_CAN_BUS))

	rtn = drv_canopen_init();

#elif (defined (COMM_MODBUS))

#elif (defined (COMM_ECAT_BUS))
  


#endif//Communcation

#endif//MISC_CFG_AUTO_INIT


	return rtn;
}

#endif

/*  enet  enet_init()  1 */
static uint8_t s_enet_ready = 0u;

uint8_t hal_enet_is_ready(void)
{
    return s_enet_ready;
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
	
    rtn = drv_pin_init();
    m_device_group->p_link = hal_device_find(DEV_NAME_PIN_LINK);

	//core
	rtn = drv_core_com_init();
	m_device_group->p_core = hal_device_find(DEV_NAME_CORE_COM);

    //485
    rtn = drv_serial_init();
    m_device_group->p_485 = hal_device_find(DEV_NAME_UART_485);

    uint16_t comm_type =  *pFPGA_FIELDBUS_TYPY;

    if(comm_type == 1)
    {

        //ethercat
        rtn = drv_ethercat_init();

        //enet init
        if (enet_init(ENET) == 0) 
        {
            //
            lwip_init();
            /* Initialize network interface */
            //netif_config(&gnetif);
            netif_config_mul(&gnetif);
            //app_udp_init();
            rtn = drv_enet_init();

            s_enet_ready = 1u;
        }
  
        m_device_group->p_udp = hal_device_find(DEV_NAME_ENET_UDP);
        m_device_group->p_tcp = hal_device_find(DEV_NAME_ENET_TCP);


        app_modbus_tcp_init((hal_device_t *)gdev_group.p_tcp, 1);
    }

    app_modbus_rtu_init((hal_device_t *)gdev_group.p_485, 1);

    inter_master_init();

#if   (defined (COMM_CAN_BUS))

	//rtn = drv_canopen_init();

#elif (defined (COMM_MODBUS))
  
	rtn = drv_modbus_init();

#elif (defined (COMM_ECAT_BUS))
  
	rtn = drv_ethercat_init();

#endif//Communcation

#endif//MISC_CFG_AUTO_INIT
	



	return rtn;
}
