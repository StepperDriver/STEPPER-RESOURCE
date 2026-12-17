/*****************************************************************
File:        hal_usb.h
Summary:     usb peripheral abstraction layer
Autor:       zhang.dechong
Date:        2024/8/23
Amendment record:
*****************************************************************/
#ifndef __HAL_USB_H
#define __HAL_USB_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HAL_USB_BUF_TYPE_PDO	0
#define HAL_USB_BUF_TYPE_SDO	1
#define HAL_USB_BUF_TYPE_DEBUG	2
  
  
typedef struct hal_usb
{
    hal_device_t base;
    
    const struct hal_usb_ops *ops;
  
}hal_usb_t;
  
typedef struct hal_usb_ops
{

    int16_t(*open_read_ep)(hal_usb_t * const me);					//reserved recommend not to used
    bool (*data_is_ready)(hal_usb_t * const me);
    int16_t(*get_write_ptr)(hal_usb_t * const me,uint8_t **data,uint32_t *len,uint8_t type);
    int16_t(*get_read_data_ptr)(hal_usb_t * const me,uint8_t **data,uint32_t *len);
	bool(*get_write_status)(hal_usb_t * const me);
	bool(*get_connect_status)(hal_usb_t * const me);
    int16_t(*write_data)(hal_usb_t * const me,uint8_t *data,uint32_t len);
	//int16_t(*push_data)(hal_usb_t * const me,uint8_t *data,uint32_t len);
	//int16_t(*send)(hal_usb_t * const me);
}hal_usb_ops_t;


int16_t hal_usb_register(hal_usb_t * const me, const char *name,
                        const hal_usb_ops_t *ops, void *driver_data);


bool    hal_usb_data_is_ready(hal_device_t *  m_device);
int16_t hal_usb_read_data_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len);
int16_t hal_usb_get_write_ptr(hal_device_t *m_device,uint8_t **data,uint32_t *len,uint8_t type);
bool    hal_usb_get_write_status(hal_device_t *  m_device);
bool    hal_usb_get_connect_status(hal_device_t *  m_device);
int16_t hal_usb_write_data(hal_device_t *m_device,uint8_t *data,uint32_t len);
int16_t hal_usb_write_frame(hal_device_t *m_device,uint8_t *data,uint32_t len,uint8_t type);
//int16_t hal_usb_push_data(hal_device_t *m_device,uint8_t *data,uint32_t len);
//int16_t hal_usb_send(hal_device_t *m_device);

#ifdef __cplusplus
}
#endif

#endif
