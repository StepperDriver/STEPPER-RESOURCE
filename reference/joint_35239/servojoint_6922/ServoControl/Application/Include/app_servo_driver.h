#ifndef __APP_SERVO_DRIVER_H
#define __APP_SERVO_DRIVER_H

#include "app_servo_fsm.h"
#include "app_servo_object.h"
#include "app_servo_schedule.h"
//#include "inter_slave.h"


#ifdef __cplusplus
extern "C" {
#endif


typedef struct app_servo_driver_pointer
{

	servo_state_machine_t           *p_fsm;
    servo_task_t          *p_task;
    servo_object_t        *p_object;

}app_servo_driver_pointer_t;


typedef struct app_servo_driver
{
	//servo control
	servo_state_machine_t	servo_state[SERVO_AXIS_NUM];
    servo_task_t			servo_task[SERVO_AXIS_NUM];
    servo_object_t			servo_object[SERVO_AXIS_NUM];

	//servo interactive

    struct
    {

        int16_t (*fp_servo_driver_init)(struct app_servo_driver *m_servo);
        int16_t (*fp_servo_message_process)(struct app_servo_driver *m_servo);
        int16_t (*fp_servo_task_call_first)(struct app_servo_driver *m_servo);
        int16_t (*fp_servo_task_call_second)(struct app_servo_driver *m_servo);
        int16_t (*fp_servo_sensor_process)(struct app_servo_driver *m_servo);
        int16_t (*fp_servo_alarm_power_manage)(struct app_servo_driver *m_servo);
        int16_t (*fp_servo_background)(struct app_servo_driver *m_servo);
		int16_t (*fp_servo_io_task)(struct app_servo_driver *m_servo);
    }func;


}app_servo_driver_t;


int16_t servo_driver_init(struct app_servo_driver *m_servo);
int16_t servo_message_process(struct app_servo_driver *m_servo);
int16_t servo_task_call_first(struct app_servo_driver *m_servo);
int16_t servo_task_call_second(struct app_servo_driver *m_servo);
int16_t servo_sensor_process(struct app_servo_driver *m_servo);
int16_t servo_alarm_power_manage(struct app_servo_driver *m_servo);
int16_t servo_io_task(struct app_servo_driver *m_servo);
int16_t servo_background(struct app_servo_driver *m_servo);


int16_t servo_hardware_init(hardware_info_t *m_info);


extern app_servo_driver_t gservo_driver;















#ifdef __cplusplus
}
#endif


#endif