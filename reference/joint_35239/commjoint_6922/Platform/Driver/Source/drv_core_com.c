#include "drv_core_com.h"
#include "hal_core_com.h"
#include "misc_config.h"
#include "board.h"

extern uint32_t __share_mem0cmd_start__[];
extern uint32_t __share_mem0cmd_end__[];
extern uint32_t __share_mem0data_start__[];
extern uint32_t __share_mem0data_end__[];
extern uint32_t __share_mem1cmd_start__[];
extern uint32_t __share_mem1cmd_end__[];
extern uint32_t __share_mem1data_start__[];
extern uint32_t __share_mem1data_end__[];

static drv_core_param_t drv_core_data[] = 
{
	{
		//.sdo_flag_addr = (uint32_t)__share_mem0cmd_start__,
		//.sdo_in_addr   = (uint32_t)__share_mem0cmd_start__ + 4,
		//.rpdo_addr     = (uint32_t)__share_mem1data_start__,
		//.sdo_out_addr  = (uint32_t)__share_mem1cmd_start__,
		//.tpdo_addr     = (uint32_t)__share_mem0data_start__,
		
		.fault_notice0	= (uint32_t)__share_mem0cmd_start__,
		.fault_notice1	= (uint32_t)__share_mem0cmd_start__+2,
		//注意这里地址CORE0和CORE1正好相反 PDO相同 SDO相反
		.sdo_flag_addr = (uint32_t)__share_mem0cmd_start__ + 4,
		.sdo_in_addr   = (uint32_t)__share_mem1cmd_start__,
		.rpdo_addr     = (uint32_t)__share_mem1data_start__,
		.sdo_out_addr  = (uint32_t)__share_mem0cmd_start__ + 8,
		.tpdo_addr     = (uint32_t)__share_mem0data_start__,
	}

};


static hal_core_com_t core_dev[MISC_ARRAY_NUM(drv_core_data)];

static const char *core_dev_name[MISC_ARRAY_NUM(drv_core_data)] = 
{
	DEV_NAME_CORE_COM,

};

static bool _data_is_ready(hal_core_com_t * m_core);
static bool _fault_happened(hal_core_com_t * m_core);
static int16_t _notice_fault(hal_core_com_t * m_core);
static int16_t _clear_fault(hal_core_com_t * m_core);
static int16_t _get_region_ptr(hal_core_com_t *m_core,uint8_t **data,uint32_t *len,uint8_t type);
static int16_t _set_sdo_vaild(hal_core_com_t *m_core);
static int16_t _read_data_ptr(hal_core_com_t *m_core,uint8_t **data,uint32_t *len);
static int16_t _write_data(hal_core_com_t *m_core,uint8_t *data,uint32_t len);

static const hal_core_ops_t _core_ops = 
{
	.fault_happened = _fault_happened,
	.notice_fault   = _notice_fault,
	.clear_fault    = _clear_fault,
	.data_is_ready  = _data_is_ready,
	.get_region_ptr = _get_region_ptr,
	.set_sdo_vaild  = _set_sdo_vaild,
	.read_data_ptr  = _read_data_ptr,
	.write_data     = _write_data,

};

int16_t drv_core_com_init(void)
{

	for(uint8_t i = 0; i < MISC_ARRAY_NUM(drv_core_data);i++)
	{
		
		hal_core_register(&core_dev[i],core_dev_name[i],&_core_ops,&drv_core_data[i]);

	}

	
	return SERVO_OK;
}


static bool _fault_happened(hal_core_com_t * m_core)
{
	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;
	
	uint16_t *p_flag = (uint16_t*)p_drv->fault_notice0;

	if((*p_flag) == 0xDCDC)
	{
		*p_flag = 0xCDCD;
		return true;
	}
	else 
	{
		return false;
	}
	
}

//notice core0 communcation bus had fault
static int16_t _notice_fault(hal_core_com_t * m_core)
{

	
	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;
	
	uint16_t *p_flag = (uint16_t*)p_drv->fault_notice1;

	*p_flag = 0xDCDC;
	*p_flag = 0xDCDC;

	return SERVO_OK;
}

//clear the fault
static int16_t _clear_fault(hal_core_com_t * m_core)
{

	
	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;
	
	uint16_t *p_flag = (uint16_t*)p_drv->fault_notice1;

	*p_flag = 0x0000;
	*p_flag = 0x0000;

	return SERVO_OK;
}

static bool _data_is_ready(hal_core_com_t * m_core)
{
	
	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;
	
	uint32_t *p_flag = (uint32_t*)p_drv->sdo_flag_addr;

	if((*p_flag) == 0xA5A5A5A5)
	{
		return true;
	}
	else 
	{
		return false;
	}
	
}


static int16_t _get_region_ptr(hal_core_com_t *m_core,uint8_t **data,uint32_t *len,uint8_t type)
{
	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;

	switch (type) 
	{
		case HAL_CORE_COM_PTR_SDO_RX:
			*data = (uint8_t*)(p_drv->sdo_in_addr + 4);
			*len  = (uint32_t)__share_mem0cmd_end__ - p_drv->sdo_in_addr;
		break;
		case HAL_CORE_COM_PTR_SDO_TX:
			*data = (uint8_t*)(p_drv->sdo_out_addr + 4);
			*len  = (uint32_t)__share_mem1cmd_end__ - p_drv->sdo_out_addr;
		break;
		case HAL_CORE_COM_PTR_PDO_RX:
			*data = (uint8_t*)p_drv->rpdo_addr;
			*len  = (uint32_t)__share_mem1data_end__ - p_drv->rpdo_addr;
		break;
		case HAL_CORE_COM_PTR_PDO_TX:
			*data = (uint8_t*)p_drv->tpdo_addr;
			*len  = (uint32_t)__share_mem0data_end__ - p_drv->tpdo_addr;
		break;
		default:
			*data = NULL;
			return SERVO_NG;
		break;
	
	}
	
	return SERVO_OK;
}


static int16_t _set_sdo_vaild(hal_core_com_t *m_core)
{

	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;
	
	
	uint32_t *p_flag = (uint32_t*)p_drv->sdo_flag_addr;
	
	*p_flag = 0x5A5A5A5A;
	*p_flag = 0x5A5A5A5A;
	*p_flag = 0x5A5A5A5A;

	return SERVO_OK;
}

static int16_t _read_data_ptr(hal_core_com_t *m_core,uint8_t **data,uint32_t *len)
{
	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;
		
	*data = (uint8_t*)(p_drv->sdo_in_addr + 4);
	*len  = *(uint32_t*)p_drv->sdo_in_addr;

	return SERVO_OK;
}


static int16_t _write_data(hal_core_com_t *m_core,uint8_t *data,uint32_t len)
{
	drv_core_param_t *p_drv = (drv_core_param_t *)m_core->base.driver_data;
	
	//memcpy((uint8_t*)(p_drv->sdo_in_addr + 4), data, len);
	*(uint32_t*)((uint32_t)data - 4) = len;

	return  SERVO_OK;
}















