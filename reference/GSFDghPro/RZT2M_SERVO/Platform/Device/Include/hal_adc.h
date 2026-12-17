/*****************************************************************
File:        hal_adc.h
Summary:     adc peripheral abstraction layer
Autor:       zhang.dechong
Date:        2023/5/8
Amendment record:
*****************************************************************/
#ifndef __HAL_ADC_H
#define __HAL_ADC_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif
  
  
typedef struct hal_adc
{
    hal_device_t base;
    
    const struct hal_adc_ops *ops;
  
}hal_adc_t;
  
typedef struct hal_adc_ops
{

    int16_t(*read)(hal_adc_t * const me,uint32_t channel,int32_t *data);
  
}hal_adc_ops_t;


int16_t hal_adc_register(hal_adc_t * const me, const char *name,
                        const hal_adc_ops_t *ops, void *driver_data);

int16_t hal_adc_read(hal_device_t *m_device,uint32_t channel,int32_t*data);


#ifdef __cplusplus
}
#endif

#endif
