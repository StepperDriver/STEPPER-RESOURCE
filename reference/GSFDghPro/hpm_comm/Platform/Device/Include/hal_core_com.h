/*****************************************************************
File:        hal_core_com.h
Summary:     dual-core communication
Autor:       zhang.dechong
Date:        2025/1/20
Amendment record:
*****************************************************************/
#ifndef __HAL_CORE_COM_H
#define __HAL_CORE_COM_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum hal_core_ptr_type
{

	HAL_CORE_COM_PTR_SDO_RX = 0x00,
	HAL_CORE_COM_PTR_SDO_TX = 0x01,
	HAL_CORE_COM_PTR_PDO_RX = 0x02,
	HAL_CORE_COM_PTR_PDO_TX = 0x03,
      HAL_CORE_COM_PTR_SCR_TX = 0x04,
      HAL_CORE_COM_PTR_SCR_RX = 0x05,

	HAL_CORE_COM_PTR_RSVD   = 0xFF,

}hal_core_ptr_type;

typedef struct hal_core_com
{
    hal_device_t base;
    
    const struct hal_core_ops *ops;
  
}hal_core_com_t;
  
typedef struct hal_core_ops
{
	
	bool (*data_is_ready)(hal_core_com_t * m_core);
	bool (*fault_happened)(hal_core_com_t * m_core);
	int16_t (*notice_fault)(hal_core_com_t * m_core);
	int16_t (*clear_fault)(hal_core_com_t * m_core);
	int16_t (*get_region_ptr)(hal_core_com_t *m_core,uint8_t **data,uint32_t *len,uint8_t type);
	int16_t (*set_sdo_vaild)(hal_core_com_t *m_core);
	int16_t (*read_data_ptr)(hal_core_com_t *m_core,uint8_t **data,uint32_t *len);
	int16_t (*write_data)(hal_core_com_t *m_core,uint8_t *data,uint32_t len);

}hal_core_ops_t;


int16_t hal_core_register(hal_core_com_t * const me, const char *name,
                        const hal_core_ops_t *ops, void *driver_data);




bool hal_core_data_is_ready(hal_device_t *m_device);
bool hal_core_fault_happened(hal_device_t *m_device);
int16_t hal_core_notice_fault(hal_device_t *m_device);
int16_t hal_core_clear_fault(hal_device_t *m_device);
int16_t hal_core_get_region_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len,uint8_t type);
int16_t hal_core_set_sdo_vaild(hal_device_t *m_device);
int16_t hal_core_read_data_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len);
int16_t hal_core_write_data(hal_device_t *m_device,uint8_t *data,uint32_t len);


#ifdef __cplusplus
}
#endif

#endif
