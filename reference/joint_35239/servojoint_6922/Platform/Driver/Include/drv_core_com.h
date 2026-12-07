/*****************************************************************
File:        drv_core_com.h
Summary:     driver of share memory
Autor:       zhang.dechong
Date:        2025/1/20
Amendment record:
*****************************************************************/
#ifndef __DRV_CORE_COM_H
#define __DRV_CORE_COM_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif





typedef struct drv_core_param
{
	uint32_t fault_notice0; //0xDCDC 表示伺服发生错误 0x0000 表示正常运行
	uint32_t fault_notice1; //0xDCDC 表示总线发生错误 0x0000 表示正常运行
	uint32_t sdo_flag_addr;	//标志位地址 0x5A5A5A5A代表SDO_I有新数据，0xA5A5A5A5代表当前SDO帧已经处理
	uint32_t sdo_in_addr;
	uint32_t rpdo_addr;
	uint32_t sdo_out_addr;
	uint32_t tpdo_addr;

}drv_core_param_t;






int16_t drv_core_com_init(void);



#ifdef __cplusplus
}
#endif

#endif


