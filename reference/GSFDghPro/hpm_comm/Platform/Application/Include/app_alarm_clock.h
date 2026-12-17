/**
 * @file    app_alarm_clock.h
 * @brief   appication for timer----alarm clock
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-10-4
 * 
 * @attention
 * All rights reserved.</center></h2>
 *
 */

#ifndef __APP_ALARM_CLOCK
#define __APP_ALARM_CLOCK

#include "misc_basic.h"
#include "hal_device.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG


/*--------------------------[Public define for alarm clock]----------------------------*/
//#define TIMEVAL uint32_t

#define TIMEVAL_MAX (0xFFFFFFFF)

#define MS_TO_TIMEVAL(ms) ((ms)*1000)
#define US_TO_TIMEVAL(us) (us)


//types and constants definitions
#define TIMER_FREE			0
#define TIMER_ARMED			1
#define TIMER_TRIG			2
#define TIMER_TRIG_PERIOD	3
#define TIMER_NONE			-1


typedef void (*app_alarm_clock_task_t)(void* m_ptr);

typedef struct app_alarm_entry
{
	uint8_t      state;
	app_alarm_clock_task_t callback;
	void         *ptr;
	uint32_t     val;
	uint32_t     inerval;

}app_alarm_entry_t;




typedef struct app_alarm_clock
{
	hal_device_t *p_timer;			//the timer device
	uint32_t     total_sleep_time;	//
	uint32_t     last_time_set;
	int16_t      last_row;

	//struct app_alarm_ops *ops;

	app_alarm_entry_t entry[MAX_ALARM_ENTRY];

}app_alarm_clock_t;


//typedef struct app_alarm_ops
//{
//	uint32_t (*get_elapsed_time)(app_alarm_clock_t *me);
//	void     (*set_timer)(app_alarm_clock_t *me , uint32_t value);

//}app_alarm_ops_t;

int16_t app_alarm_clock_init(app_alarm_clock_t *m_alarm);
int16_t app_set_alarm(app_alarm_clock_t *m_alarm,void *m_ptr,\
						app_alarm_clock_task_t callback,\
						uint32_t value,uint32_t period);

int16_t app_del_alarm(app_alarm_clock_t *m_alarm,int16_t row);

int16_t app_alarm_dispatch(app_alarm_clock_t *m_alarm);

#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__AUX_OBJECT_OPERATION_FUNC_H
