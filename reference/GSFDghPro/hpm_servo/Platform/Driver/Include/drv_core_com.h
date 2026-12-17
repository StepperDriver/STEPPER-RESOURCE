/*****************************************************************
File:        drv_core_com.h
Summary:     driver of share memory
Autor:       zhang.dechong
Date:        2025/9/15
Amendment record:
*****************************************************************/
#ifndef __DRV_CORE_COM_H
#define __DRV_CORE_COM_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif
  
  
//extern int __noncacheable_start__;
//#define SHARED_MEM_START ((char *)&__noncacheable_start__)

//#define SHARE_MEM_SCRIPTCOM_OFFS        0x00000
//#define SHARE_MEM_SCRIPTCOM_BLOCK       (0x0800)
//#define SHARE_MEM_SCRIPTCOM_REQADDR     (SHARED_MEM_START + SHARE_MEM_SCRIPTCOM_OFFS + 0x0000)
//#define SHARE_MEM_SCRIPTCOM_RESPADDR    (SHARE_MEM_SCRIPTCOM_REQADDR + SHARE_MEM_SCRIPTCOM_BLOCK)

//#define SHARE_MEM_SDO_BLOCK             (0x2000)
//#define SHARE_MEM_SLAVE_START           (SHARE_MEM_SCRIPTCOM_RESPADDR + SHARE_MEM_SCRIPTCOM_BLOCK)


//#define __share_mem0cmd_start__   (SHARE_MEM_SLAVE_START)
//#define __share_mem0cmd_end__     (__share_mem0cmd_start__ + SHARE_MEM_SDO_BLOCK)
//#define __share_mem0data_start__  (__share_mem0cmd_end__)
//#define __share_mem0data_end__    (__share_mem0data_start__+ SHARE_MEM_SDO_BLOCK)
//#define __share_mem1cmd_start__   (__share_mem0data_end__)
//#define __share_mem1cmd_end__     (__share_mem1cmd_start__+ SHARE_MEM_SDO_BLOCK)
//#define __share_mem1data_start__  (__share_mem1cmd_end__)
//#define __share_mem1data_end__    (__share_mem1data_start__+ SHARE_MEM_SDO_BLOCK)
extern uint32_t __share_mem0cmd_start__[];
extern uint32_t __share_mem0cmd_end__[];
extern uint32_t __share_mem0data_start__[];
extern uint32_t __share_mem0data_end__[];
extern uint32_t __share_mem1cmd_start__[];
extern uint32_t __share_mem1cmd_end__[];
extern uint32_t __share_mem1data_start__[];
extern uint32_t __share_mem1data_end__[];
extern uint32_t __share_mem_user_start__[];


typedef struct drv_core_param
{
	uint32_t fault_notice0; //0xDCDC  0x0000 
	uint32_t fault_notice1; //0xDCDC  0x0000 
	uint32_t sdo_flag_addr;	// 0x5A5A5A5ASDO_I0xA5A5A5A5SDO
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
