#include "hal_interface.h"
#include "inter_master.h"

#include "ecat_def.h"
#include "ecatappl.h"
#include "ecatslv.h"
#include "applInterface.h"
#include "hpm_ecat_hw.h"
#include "cia402appl.h"
#include "GoogolJoint.h"
#include "emcy.h"
#include "modbus_slave.h"
#include "drv_canopen.h"

#define MODBUS_ADDRESS_INDEX			(0x201E)
#define MODBUS_ADDRESS_SUB				(0x10)

extern hal_device_ptr_t gdev_group;
extern inter_master_data_t ginter_master;
extern modbus_slave_t g_modbus_slave;

static void _set_servo_cmdsrc_as_canopen(void)
{
	inter_master_write_two_bytes(&ginter_master, 0x201B,0x02,0x02,0);
}

static void _set_servo_cmdsrc_as_pulse(void)
{
	inter_master_write_two_bytes(&ginter_master, 0x201B,0x02,0x05,0);
}

static void _set_servo_runmode_as_csp(void)
{
	inter_master_write_one_bytes(&ginter_master, 0x201B,0x01,0x08,0);
}

static void _set_servo_mode_as_user(void)
{

	inter_master_write_two_bytes(&ginter_master, 0x3000,0x03,0xDC00,0);

}



static void canopen_node_init(void)
{
	uint32_t data = 0;
	
	//get slave id from core0
	inter_master_read_bytes(&ginter_master, CANOPEN_ID_INDEX,CANOPEN_ID_SUB, &data,0);
    Can_id = data;                                  //从站ID
    setNodeId(&GoogolJoint_Data, Can_id);
    setState(&GoogolJoint_Data, Initialisation);            //节点初始化
    setState(&GoogolJoint_Data, Stopped);                   //节点停止
    setState(&GoogolJoint_Data, Initialisation);            //节点初始化

    //open led
    hal_pin_write(gdev_group.p_led0, 0);

}

static void modbus_address_init(void)
{
	uint32_t data = 0;
	uint8_t addr = 0;
	int16_t rtn = SERVO_NG;
	
	//get slave id from core0
	rtn = inter_master_read_bytes(&ginter_master, MODBUS_ADDRESS_INDEX,MODBUS_ADDRESS_SUB, &data,0);
	if(rtn != SERVO_NG)
	{
	    addr = data & 0xFF;                                  //从站ID
		modbus_slave_set_address(&g_modbus_slave,addr);
	}
	else 
	{
		;
	}

}


int main(void)
{

    //initial and get all device
    hal_device_init(&gdev_group);
	
	//interactive master
	inter_master_init();

#if (defined(COMM_CAN_BUS) || defined (COMM_ECAT_BUS))
	//set the command src as canopen
	_set_servo_cmdsrc_as_canopen();

#elif (defined(COMM_PUL_BUS))
    _set_servo_cmdsrc_as_pulse();
    _set_servo_runmode_as_csp();

#endif

	//set servo into usermode
	_set_servo_mode_as_user();

	//must be called by user if MISC_DEFAULT_CLOSE_INTERRUPT == 1
	hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);

#ifdef  COMM_CAN_BUS
	//canopen node init
	 canopen_node_init();
     Message process_msg;
     
#endif

#ifdef COMM_MODBUS

	modbus_address_init();

#endif

	while(1)
	{

#if   (defined (COMM_ECAT_BUS))  
		//Ecat while
		MainLoop();

#elif (defined (COMM_CAN_BUS))

        while (fifo_pop_in_main(&process_msg)) 
        {
            canDispatch(&GoogolJoint_Data, &process_msg);
        }
		//canopen send emgency
		if(hal_core_fault_happened(gdev_group.p_core))
		{
			//DONE:get error code
			uint8_t data[5] = {0};
			inter_master_read_bytes(&ginter_master,0x3004, 0x03,(uint32_t*)&data[1],0);
			sendEMCY(&GoogolJoint_Data, 0xFFDC, 0x81, data);
		}
#elif (defined (COMM_MODBUS))

		modbus_slave_process_loop(&g_modbus_slave);
#elif (defined(COMM_PUL_BUS))


#endif

	}
	
	CiA402_DeallocateAxis();

	return 0;
}

