/*****************************************************************
File:        hal_pulse_input.h
Summary:     pulse in peripheral abstraction layer
Autor:       zhang.dechong
Date:        2025/10/20
Amendment record:
*****************************************************************/
#ifndef __HAL_PULSE_INPUT_H
#define __HAL_PULSE_INPUT_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum pulin_type
{
    HAL_PULIN_TYPE_NONE = 0,
    HAL_PULIN_TYPE_AB   = 1,
	HAL_PULIN_TYPE_PD   = 2,
	HAL_PULIN_TYPE_UD   = 3,

	HAL_PULIN_TYPE_RSVD  = 0x8000,

}pulin_type_t;

typedef struct hal_pulin_cfg
{
    
    pulin_type_t type;  //the type of output

    uint32_t res_line;  //resolution_lines


}hal_pulin_cfg_t;
  
  
typedef struct hal_pulse_input
{
    hal_device_t base;
    
    const struct hal_pulin_ops *ops;
  
}hal_pulse_input_t;
  
typedef struct hal_pulin_ops
{

    int16_t(*config)(struct hal_pulse_input * const me,hal_pulin_cfg_t *m_cfg);
    int16_t (*set_pulse)(hal_pulse_input_t * const me,uint32_t *m_pul);
    int16_t (*get_delta_pulse)(hal_pulse_input_t * const me,int32_t *m_pul);
    int16_t (*get_pulse)(hal_pulse_input_t * const me,uint32_t *m_pul);
    int16_t (*get_status)(hal_pulse_input_t * const me,uint8_t *m_status);
  
}hal_pulin_ops_t;


int16_t hal_pulin_register(hal_pulse_input_t * const me, const char *name,
                        const hal_pulin_ops_t *ops, void *driver_data);


int16_t hal_pulin_config(hal_device_t *m_device, hal_pulin_cfg_t *m_cfg);
int16_t hal_pulin_set_pulse(hal_device_t *m_device,uint32_t *m_pul);
int16_t hal_pulin_get_delta_pulse(hal_device_t *m_device,int32_t *m_pul);
int16_t hal_pulin_get_pulse(hal_device_t *m_device,uint32_t *m_pul);
int16_t hal_pulin_get_status(hal_device_t *m_device,uint8_t *m_status);



#ifdef __cplusplus
}
#endif

#endif

