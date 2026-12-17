/***************************************************************************************************************
//* File:        drv_pwm.h
//* Summary:     pwm driver file
//* Autor:       zhang.dechong
//* Date:        2024/8/28
//* Amendment record:
//*
//* |--------|                :pwm frequency
//* |---|                     :current interrupt frequency(1/2 *pwm frequency)
//*       |--|                :position interrupt offset time(can be set)
//*     |-|                   :remain time between current interrupt and position interrupt
//*         /|       /|       /|       /|       /|       /|       /|       /|       /|
//*        / |      / |      / |      / |      / |      / |      / |      / |      / |
//*       /^ |     /  |     /  |     /  |     /  |     /  |     /  |     /  |     /  |
//*      / | |    /   |    /   |    /   |    /   |    /   |    /   |    /   |    /   |
//*     /^ | |   /    |   /    |   /    |   /    |   /    |   /    |   /    |   /    |   
//*    / | | |  /     |  /     |  /     |  /     |  /     |  /     |  /     |  /     |
//*   /  | | | /      | /      | /      | /      | /      | /      | /      | /      |  
//*  /   | | |/       |/       |/       |/       |/       |/       |/       |/       |
//*  ^   | |
//*  |	| |
//*  |   | for position interrupt(pwm counts are equal to compare will trigger a interruot)
//*  |	for current second interrupt(adc convert groupB event and trigger interrupt after convert complete)
//*  for current first interrupt(adc convert groupA event and trigger interrupt after convert complete)
*************************************************************************************************************/
#ifndef __DRV_PWM_H
#define __DRV_PWM_H

#include "hpm_soc.h"
#include "hpm_pwmv2_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ADC_CONVERT_COUNT	(84)

#define PWM_IRQn	 IRQn_PWM1
#define PWM_IRQ_BASE HPM_PWM1

#define PWM_CLOCK_NAME clock_pwm1
#define PWM_INVERT_BASE HPM_PWM1

#define PWM_CMP_FIRST_UPDATE    PWMV2_CMP_INDEX(16)
#define PWM_CMP_SECOND_UPDATE   PWMV2_CMP_INDEX(17)
#define PWM_CMP_POSITION_UPDATE	PWMV2_CMP_INDEX(18)
#define PWM_CMP_QEI_TRGI0		PWMV2_CMP_INDEX(19)
#define PWM_CMP_QEI_TRGI1		PWMV2_CMP_INDEX(20)


#define PWM_TRIG_OUT0           (0)
#define PWM_TRIG_OUT1           (1)
#define PWM_TRIG_OUT2           (2)
#define PWM_TRIG_OUT3           (3)

typedef struct drv_pwm_data
{
  PWMV2_Type *base;           //pwm base address

  uint8_t shadow_reload;      //shadow index for reload
  uint8_t shadow_start;       //shadow index for first interrupt
  uint8_t shadow_half;        //shadow index for second inetrrupt
  uint8_t shadow_pos;	      //shadow index for postion inetrrupt
  
  uint8_t count;              //pwm counter
  uint8_t channel;            //pwm output channel
  uint8_t dac;                //dac input channel

  int32_t pwm_clock;		  //pwm clock
  int32_t frequency;          //[unit:Hz]
  int32_t dead_time;          //[unit:us]
  int32_t offset;			  //[unit:us]

  uint32_t reload;             //[unit:count]
  uint32_t dead_cnt;           //[unit:count]
  uint32_t offset_cnt;		  //[unit:count]

  bool pair;                  //pwm output in pair
  bool flag;                  //true:three pair |false:single
  bool status;                //pwm output status

}drv_pwm_data_t;




int16_t drv_pwm_init(void);

#ifdef __cplusplus
}
#endif


#endif
