/*****************************************************************
File:        hal_brake.h
Summary:     external brake peripheral abstraction layer
Autor:       zhang.dechong
Date:        2024/9/14
Amendment record:
*****************************************************************/
#ifndef __HAL_BRAKE_H
#define __HAL_BRAKE_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif
  


 

typedef struct hal_brake
{
    hal_device_t base;
    
    const struct hal_brake_ops *ops;
  
}hal_brake_t;
  
typedef struct hal_brake_ops
{

    int16_t (*brake_control)(hal_brake_t *const me,bool enable);
	int16_t (*brake_status)(hal_brake_t *const me , bool *status);


}hal_brake_ops_t;


int16_t hal_brake_register(hal_brake_t * const me, const char *name,
                        const hal_brake_ops_t *ops, void *driver_data);

int16_t hal_brake_activate(hal_device_t *m_device);
int16_t hal_brake_deactivate(hal_device_t *m_device);
int16_t hal_brake_status(hal_device_t *m_device , bool *status);

#ifdef __cplusplus
}
#endif

#endif
