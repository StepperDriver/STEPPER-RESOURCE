/*****************************************************************
File:        hal_predrive.h
Summary:     predrive peripheral abstraction layer
Autor:       zhang.dechong
Date:        2024/9/12
Attention:	 
Amendment record:
*****************************************************************/
#ifndef __HAL_PREDRIVE_H
#define __HAL_PREDRIVE_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif
  

/*
 * all defined supported address
 */
typedef enum hal_predrv_addr
{

	PREDRV_ADDR_FAULT_STATUS	= 0x00,
	PREDRV_ADDR_VGS_STATUS		= 0x01,
	PREDRV_ADDR_DRIVER_CONTROL	= 0x02,
	PREDRV_ADDR_GATE_DRIVE_HS	= 0x03,
	PREDRV_ADDR_GATE_DRIVE_LS   = 0x04,
	PREDRV_ADDR_OCP_CONTROL     = 0x05,
	
	
	PREDRV_ADDR_MAX

}hal_predrv_addr_t;

#if 0
#ifndef PREDRV_ADDR_FAULT_STATUS
#define PREDRV_ADDR_FAULT_STATUS		(0x00)
#endif

#ifndef PREDRV_ADDR_VGS_STATUS
#define PREDRV_ADDR_VGS_STATUS			(0x01)
#endif

#ifndef PREDRV_ADDR_DRIVER_CONTROL
#define PREDRV_ADDR_DRIVER_CONTROL		(0x02)
#endif

#ifndef PREDRV_ADDR_GATE_DRIVE_HS
#define PREDRV_ADDR_GATE_DRIVE_HS		(0x03)
#endif

#ifndef PREDRV_ADDR_GATE_DRIVE_LS
#define PREDRV_ADDR_GATE_DRIVE_LS		(0x04)
#endif

#ifndef PREDRV_ADDR_OCP_CONTROL
#define PREDRV_ADDR_OCP_CONTROL			(0x05)
#endif

#ifndef PREDRV_ADDR_MAX
#define PREDRV_ADDR_MAX					(0x06)
#endif

#endif

#ifndef PREDRV_ADDR_MASK
#define PREDRV_ADDR_MASK				(0x0F)
#endif

#ifndef PREDRV_DATA_MASK
#define PREDRV_DATA_MASK				(0x7FF)
#endif

#ifndef  PREDRV_WR_BIT_SHIFT
#define  PREDRV_WR_BIT_SHIFT			(15)
#endif

#ifndef  PREDRV_ADDR_SHIFT
#define  PREDRV_ADDR_SHIFT				(11)
#endif

typedef struct hal_predrive
{
    hal_device_t base;
    
    const struct hal_predrive_ops *ops;
  
}hal_predrive_t;
  
typedef struct hal_predrive_ops
{
   int16_t(*cs)(hal_predrive_t *const me,bool level);
   int16_t(*wr)(hal_predrive_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
   int16_t(*enable)(hal_predrive_t *const me,bool enable);

}hal_predrive_ops_t;


int16_t hal_predrive_register(hal_predrive_t * const me, const char *name,
                        const hal_predrive_ops_t *ops, void *driver_data);

int16_t hal_predrive_enable(hal_device_t *m_device , bool enable);
int16_t hal_predrive_read_reg(hal_device_t *m_device , uint8_t addr,uint16_t* data);
int16_t hal_predrive_write_reg(hal_device_t *m_device , uint8_t addr,uint16_t* data);


#ifdef __cplusplus
}
#endif

#endif