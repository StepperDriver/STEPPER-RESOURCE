/*****************************************************************
File:        hal_pulse_output.h
Summary:     pulse output peripheral abstraction layer
Autor:       zhang.dechong
Date:        2025/10/17
Amendment record:
*****************************************************************/
#ifndef __HAL_PULSE_OUTPUT_H
#define __HAL_PULSE_OUTPUT_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum pulout_type
{
    HAL_PULOUT_TYPE_NONE  = 0,
	HAL_PULOUT_TYPE_ABZ   = 1,
	HAL_PULOUT_TYPE_UVW   = 2,

	HAL_PULOUT_TYPE_RSVD  = 0x8000,

}pulout_type_t;

typedef struct hal_pulout_cfg
{
    
    pulout_type_t type;      //the type of output
    void* src_sel;          //pointer of the soruce encoder device

    struct
    {
        uint32_t fre;       //the max frequency
        uint32_t res_line;  //resolution_lines

    }ABZ;


}hal_pulout_cfg_t;
  
  
typedef struct hal_pulse_output
{
    hal_device_t base;
    
    const struct hal_pulout_ops *ops;
  
}hal_pulse_output_t;
  
typedef struct hal_pulout_ops
{

    int16_t(*config)(struct hal_pulse_output * const me,hal_pulout_cfg_t *m_cfg);
  
}hal_pulout_ops_t;


int16_t hal_pulout_register(hal_pulse_output_t * const me, const char *name,
                        const hal_pulout_ops_t *ops, void *driver_data);


int16_t hal_pulout_config(hal_device_t *m_device, hal_pulout_cfg_t *m_cfg);

#ifdef __cplusplus
}
#endif

#endif

