/*****************************************************************
File:        hal_sysctl.h
Summary:     system control peripheral abstraction layer
Autor:       zhang.dechong
Date:        2024/8/20
Amendment record:
*****************************************************************/
#ifndef __HAL_SYSCTL_H
#define __HAL_SYSCTL_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif
  
  
typedef struct hal_sysctl
{
    hal_device_t base;
    
    const struct hal_sysctl_ops *ops;

  
}hal_sysctl_t;
  
typedef struct hal_sysctl_ops
{

    int16_t(*enable_interrupt)(hal_sysctl_t *const me);
    int16_t(*disable_interrupt)(hal_sysctl_t *const me);
    int16_t(*reset)(hal_sysctl_t *const me,int8_t core);
    int16_t(*release)(hal_sysctl_t *const me,int8_t core);
	int16_t(*jump)(hal_sysctl_t *const me,uint32_t addr);
}hal_sysctl_ops_t;


int16_t hal_sysctl_register(hal_sysctl_t * const me, const char *name,
                        const hal_sysctl_ops_t *ops, void *driver_data);

int16_t hal_sysctl_enable_interrupt(hal_device_t *m_device);
int16_t hal_sysctl_disable_interrupt(hal_device_t *m_device);
int16_t hal_sysctl_reset(hal_device_t *m_device,int8_t core);
int16_t hal_sysctl_release(hal_device_t *m_device,int8_t core);
int16_t hal_sysctl_jump(hal_device_t *m_device,uint32_t addr);

#ifdef __cplusplus
}
#endif

#endif
