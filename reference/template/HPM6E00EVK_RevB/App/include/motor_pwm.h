/*
 * motor_pwm.h - 3-phase motor PWM output (waveform bring-up)
 *
 * NOTE: not used by main() yet, kept for later motor integration.
 */
#ifndef MOTOR_PWM_H
#define MOTOR_PWM_H

#include <stdint.h>

#define MOTOR_PWM_CH_NUM (6U)

/* Init PWM1 P0~P5 (PE08~PE13), returns the actual PWM frequency. */
float motor_pwm_init(void);

/* Set one channel duty, 0.0f ~ 100.0f (%). */
void motor_pwm_set_duty(uint8_t ch, float duty_percent);

/* Current reload value (debug only). */
uint32_t motor_pwm_get_reload(void);

#endif /* MOTOR_PWM_H */
