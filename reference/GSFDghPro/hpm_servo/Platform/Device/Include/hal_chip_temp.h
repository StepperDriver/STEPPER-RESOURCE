/*****************************************************************
File:        hal_chip_temp.h
Summary:     chip temperature abstraction layer
Autor:       zhang.dechong
Date:        2025/4/27
Amendment record:
*****************************************************************/
#ifndef __HAL_ACHIP_TEMP_H
#define __HAL_ACHIP_TEMP_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif
  
typedef struct hal_ctemp
{
    hal_device_t base;
    
    const struct hal_ctemp_ops *ops;
  
}hal_ctemp_t;
  
typedef struct hal_ctemp_ops
{

    int16_t(*read)(hal_ctemp_t * const me,int32_t *data);
  
}hal_ctemp_ops_t;


int16_t hal_ctemp_register(hal_ctemp_t * const me, const char *name,
                        const hal_ctemp_ops_t *ops, void *driver_data);

int16_t hal_ctemp_read(hal_device_t *m_device,int32_t*data);





#ifdef __cplusplus
}
#endif

#endif

