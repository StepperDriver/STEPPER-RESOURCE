/*****************************************************************
File:        HalPwm.h
Summary:     pwm peripheral abstraction layer
Autor:       zhang.dechong
Date:        2023
Amendment record:
            Three-pair pwm

*****************************************************************/
#ifndef __HAL_PWM_H
#define __HAL_PWM_H

#include "hal_device.h"

#ifdef __cplusplus
extern "C" {
#endif

//for pwm force output

#define HAL_PWM_FORCE_OUTPUT_0  (0)		//low
#define HAL_PWM_FORCE_OUTPUT_1  (1)		//high
#define HAL_PWM_FORCE_OUTPUT_HZ (2)		//high resistance

#define HAL_PWM_HIGH_SIDE		(0x01) //0b0001
#define HAL_PWM_LOW_SIDE		(0x02) //0b0010
#define HAL_PWM_ALL_SIDE		(0x03) //0b0011


typedef struct hal_pwm
{

	hal_device_t base;

	const struct hal_pwm_ops *ops;


}hal_pwm_t;

typedef struct hal_pwm_ops
{

	int16_t(*open)(hal_pwm_t *const me);
	int16_t(*close)(hal_pwm_t *const me);

	int16_t(*force)(hal_pwm_t *const me,int8_t level,bool flag);
	int16_t(*force_side)(hal_pwm_t *const me,int8_t side,int8_t level,bool flag);

	bool(*get_status)(hal_pwm_t * const me);
	uint32_t(*get_frequency)(hal_pwm_t * const me);
	uint32_t(*get_reload)(hal_pwm_t * const me);
	uint32_t(*get_death_count)(hal_pwm_t *const me);

	int16_t(*set_frequency)(hal_pwm_t * const me,int32_t frequency,int32_t comp,int32_t offset);
	int16_t(*set_death_time)(hal_pwm_t *const me , int32_t death_time);
	int16_t(*set_duty)(hal_pwm_t *const me , uint32_t duty_u,uint32_t duty_v,uint32_t duty_w);

}hal_pwm_ops_t;



int16_t hal_pwm_register(hal_pwm_t * const me, const char *name,
                        const hal_pwm_ops_t *ops, void *driver_data);


int16_t hal_pwm_open(hal_device_t *const me);
int16_t hal_pwm_close(hal_device_t *const me);
int16_t hal_pwm_force(hal_device_t *const me,int8_t level,bool flag);
int16_t hal_pwm_force_side(hal_device_t *const me,int8_t side,int8_t level,bool flag);

bool hal_pwm_get_status(hal_device_t * const me);
int32_t hal_pwm_get_frequency(hal_device_t * const me);
int32_t hal_pwm_get_reload(hal_device_t * const me);
int32_t hal_pwm_get_death_count(hal_device_t *const me);
int16_t hal_pwm_set_frequency(hal_device_t * const me,int32_t frequency,int32_t comp,int32_t offset);
int16_t hal_pwm_set_death_time(hal_device_t *const me , int32_t death_time);
int16_t hal_pwm_set_duty(hal_device_t *const me,uint32_t duty_u,uint32_t duty_v,uint32_t duty_w);




#ifdef __cplusplus
}
#endif


#endif
