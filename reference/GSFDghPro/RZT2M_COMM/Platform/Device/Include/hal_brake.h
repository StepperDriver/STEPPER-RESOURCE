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
  
typedef enum brake_type
{
    HAL_BRAKE_TYPE_NORMAL = 0,
    HAL_BRAKE_TYPE_REDUCE = 1,

	HAL_BRAKE_TYPE_RSVD   = 0x8000,

}brake_type_t;


typedef struct hal_brake
{
    hal_device_t base;
    
    const struct hal_brake_ops *ops;
  
}hal_brake_t;
  
typedef struct hal_brake_ops
{

    int16_t (*brake_control)(hal_brake_t *const me,bool enable);
	int16_t (*brake_status)(hal_brake_t *const me , bool *status);
    int16_t (*brake_config)(hal_brake_t *const me ,uint32_t duty_1st,uint32_t duty_2nd,uint32_t delay);


}hal_brake_ops_t;


int16_t hal_brake_register(hal_brake_t * const me, const char *name,
                        const hal_brake_ops_t *ops, void *driver_data);

int16_t hal_brake_activate(hal_device_t *m_device);
int16_t hal_brake_deactivate(hal_device_t *m_device);
int16_t hal_brake_status(hal_device_t *m_device , bool *status);
int16_t hal_brake_config(hal_device_t *m_device ,uint32_t duty_1st,uint32_t duty_2nd,uint32_t delay);

#ifdef __cplusplus
}
#endif

#endif
