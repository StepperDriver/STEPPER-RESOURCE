#ifndef __DRV_BRAKE_H
#define __DRV_BRAKE_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_clock_drv.h"

#ifdef __cplusplus
extern "C" {
#endif



typedef struct drv_brake_data
{
	//pwm base address
	PWMV2_Type * pwm_base;
	uint8_t      pwm_channel;
	uint8_t      clock_index;
	clock_name_t clock_name;
	uint32_t     pwm_fre;
	uint32_t     reload;
	uint32_t      duty_1st;
	uint32_t      duty_2nd;


	//
	uint32_t delay_time;		//[unit:ms]
	uint32_t ticks_per_us;		
	uint64_t delay_ticks;

	uint64_t last_ticks;
	uint64_t now_ticks;
	
	bool first;
	bool status;
	
}drv_brake_data_t;






int16_t drv_brake_init(void);

#ifdef __cplusplus
}
#endif

#endif
