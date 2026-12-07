#ifndef __APP_SERVO_SCHEDULE_H
#define __APP_SERVO_SCHEDULE_H

#include "app_servo_object.h"
#include "app_servo_fsm.h"

/*-------------------------------[servo task id]---------------------------------------*/
#define SERVO_IDLE_TASK_ID 0            //servo idle task id
#define SERVO_AOA_TASK_ID  1            //servo adc offset adjust task id
#define SERVO_MIPA_TASK_ID 2            //servo motor initialize phase adjust task id
#define SERVO_VOLD_TASK_ID 3            //servo current open loop control task id
#define SERVO_CCLD_TASK_ID 4            //servo current close loop control task id
#define SERVO_VCLD_TASK_ID 5            //servo velocity close loop control task id
#define SERVO_PCLD_TASK_ID 6            //servo position close loop control task id
#define SERVO_STOP_TASK_ID 7            //servo stop control task id
#define SERVO_IF_TASK_ID  8             //servo IF control
#define SERVO_JRAT_TASK_ID 9            //servo jrate offline
#define SERVO_PREC_TASK_ID 10            //servo jrate offline
#define SERVO_MAX_TASK_NUM 11           //max numners of servo system tasks
#define SERVO_USER_TASK_ID (0xDC00)

//servo task id
typedef enum app_servo_task_id
{
    SERVO_APP_IDLE                  =   0,      //servo idle task
    SERVO_APP_AOA                   =   1,      //servo adc offset adjust task
    SERVO_APP_MIPA                  =   2,      //servo motor initialize phase adjust
    SERVO_APP_VOLD                  =   3,      //servo voltage open loop drive
    SERVO_APP_CCLD                  =   4,      //servo current close loop drive
    SERVO_APP_VCLD                  =   5,      //servo velocity close loop drive
    SERVO_APP_PCLD                  =   6,      //servo position close loop drive
    SERVO_APP_STOP                  =   7,      //servo stop
    SERVO_APP_IF                    =   8,      //servo frequency domain identification
	SERVO_APP_JRAT                  =   9,		//servo jrate offline
    SERVO_APP_PREC                  =   10,		//servo pressure close loop
	SERVO_APP_USER,


    SERVO_APP_RSVD                  =   0x8000, //reserved

}app_servo_task_id_t;



//servo voltage open loop mode
//voltage open loop tuning mode type define			
typedef	enum vol_open_mode										
{
	VOL_UQ_FORCE_OUT		=	1,
	VOL_UD_FORCE_OUT		=	2,
	VOL_UABC_FORCE_OUT		=	3,

	RES_VOL_MODE		    =	0x8000
}vol_open_mode_t;

//servo task function pointer type define
typedef	void (* fp_two_void_t)(void *, void *);	
typedef	void (* fp_three_void_t)(void *, void *,void *);	

typedef union servo_task_mask
{
    struct
    {
        uint16_t UQRAMP : 1;        //Uq ramp mask flag
        uint16_t SPDLIM : 1;        //speed limitaion maskbit for current close loop 
		uint16_t FFSRC  : 1;		//1: from traj 0: from calculate
		uint16_t RPC    : 1;		//Go back and forth

		uint16_t RSVD   : 12;
    }bit;
    
    uint16_t all;
}servo_task_mask_t;



typedef struct servo_task_param
{

//maskflag-------------------------------------------------------------------------------
    servo_task_mask_t maskflag;

    vol_open_mode_t vol_mode;               //voltage open mode select
    int32_t         spd_stop_lim;           //motor speed value upper limitation
    int16_t         uq_delta;               //uq ramp delta

    int32_t         ccld_spd_ulim;          //current close loop speed upper limitation
    int32_t         ccld_spd_llim;          //current close loop speed lower limitation
	int32_t			rpc_interval;			//the interval for Position reciprocating motion

}servo_task_param_t;

typedef struct servo_task
{

//param----------------------------------------------------------------------------------
    servo_task_param_t param;
    
//variables------------------------------------------------------------------------------

    //servo control command
    int16_t id_ref;         //The d axis current reference  is used for task calls
    int16_t iq_ref;         //The q axis current reference  is used for task calls
    int16_t iq_com;         //q axis current reference compensatoin
    int32_t trq_acc;        //the torque actually set

    int32_t spd_ref;        //speed reference is used for task calls[unit:NOS/Q24]
    int32_t pre_ref;        //pressure reference[unit:MAX/Q24]

	int32_t jrate_ref;		//jrate offline speed reference

	int16_t pos_update;		//position reference update
    int32_t pos_ref;        //position reference is used for task calls
	int64_t pos_ref_acc;	//abs
	int64_t pos_ref_last;	//abs
	
	//ffd
	int64_t trq_ff_traj;	//traj
	int64_t vel_ff_traj;	//traj

	int32_t vel_ff_cal;		//cal
	int32_t trq_ff_cal;		//cal

	int32_t trq_ff;			//final
	int32_t vel_ff;			//final

	//pcld for planning
	int32_t pos_stop_ref;		//[unit:pulse    ]
	uint32_t vel_stop_ref;		//[unit:pulse/s  ]
	uint32_t vmax_ref;			//[unit:pulse/s  ]
	uint32_t acc_ref;			//[unit:pulse/ss ]
	uint32_t dec_ref;			//[unit:pulse/ss ]


    int16_t ud_ref;         //d axis voltage reference is used for task calls
    int16_t uq_ref;         //q axis voltage reference is used for task calls
    int32_t uq_acc;         //q axis voltage reference is used for ramp module

    int16_t ua_ref;         //a axis voltage reference is used for task calls
    int16_t ub_ref;         //b axis voltage reference is used for task calls
    int16_t uc_ref;         //c axis voltage reference is used for task calls

    int16_t pos_adj_ref;    //position offset adjust reference is used for task calls

    int16_t clr_alarm;      // clear protect state status
    uint64_t idle_cnt;      //counter for idle loop

	int32_t rpc_cnt;
	bool rpc_flag;

	int8_t stop_flag;

    //task container
	app_servo_task_id_t task_id_lst;					//last task id
    fp_three_void_t servo_task[3][SERVO_MAX_TASK_NUM + 1];

//functions------------------------------------------------------------------------------
    struct
    {
        int16_t(*fp_servo_task_init)(struct servo_task *m_task , int16_t m_axis);
        int16_t(*fp_servo_task_var_init)(struct servo_task *m_task);
    }func;
    
}servo_task_t;


int16_t servo_task_init(struct servo_task *m_task , int16_t m_axis);
int16_t servo_task_var_init(struct servo_task *m_task);

void servo_app_idle_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_idle_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_idle_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_aoa_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_aoa_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_mipa_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_mipa_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_vold_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_vold_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_ccld_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_ccld_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_ccld_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_vcld_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_vcld_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_vcld_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_pcld_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_pcld_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_pcld_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_stop_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_stop_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_stop_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_if_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_if_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_if_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_jrat_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_jrat_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_jrat_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);

void servo_app_prec_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_prec_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_prec_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);


void servo_app_user_task_init(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_user_task_isr0(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);
void servo_app_user_task_isr1(servo_task_t *m_task , servo_object_t *m_obj ,servo_state_machine_t *m_state);



#endif // !__APP_SERVO_SCHEDULE_H



