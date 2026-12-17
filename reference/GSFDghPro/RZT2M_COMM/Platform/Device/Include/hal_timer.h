/*****************************************************************
File:        hal_timer.h
Summary:     timer peripheral abstraction layer
Author:      zhang.dechong
Date:        2024
Amendment record:
*****************************************************************/
#ifndef __HAL_TIMER_H
#define __HAL_TIMER_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif




typedef struct hal_timer
{
    hal_device_t base;
    
    const struct hal_timer_ops *ops;
  
}hal_timer_t;
  
typedef struct hal_timer_ops
{

	int16_t(*start)(hal_timer_t * const me);
	int16_t(*stop)(hal_timer_t * const me);
	int16_t(*reset)(hal_timer_t * const me);
	int16_t(*get_cnt)(hal_timer_t * const me ,uint32_t *value);
	int16_t(*set_cnt)(hal_timer_t * const me ,uint32_t value);
	int16_t(*set_period)(hal_timer_t * const me,uint32_t m_us);

    int16_t (*check_status)(hal_timer_t * const me);
    int16_t (*clear_status)(hal_timer_t * const me);

}hal_timer_ops_t;





int16_t hal_timer_register(hal_timer_t * const me, const char *name,
                        const hal_timer_ops_t *ops, void *driver_data);



int16_t hal_timer_stop(hal_device_t *m_device);
int16_t hal_timer_start(hal_device_t *m_device);
int16_t hal_timer_reset(hal_device_t *m_device);
int16_t hal_timer_get_cnt(hal_device_t *m_device ,uint32_t *value);
int16_t hal_timer_set_cnt(hal_device_t *m_device ,uint32_t value);
int16_t hal_timer_set_period(hal_device_t *m_device,uint32_t m_us);

int16_t hal_timer_check_status(hal_device_t *m_device);
int16_t hal_timer_clear_status(hal_device_t *m_device);


#ifdef __cplusplus
}
#endif

#endif
