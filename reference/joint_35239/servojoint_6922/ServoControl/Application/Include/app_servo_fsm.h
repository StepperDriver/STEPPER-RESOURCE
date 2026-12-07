#ifndef __APP_SERVO_FSM_H
#define __APP_SERVO_FSM_H

#include "misc_fsm.h"

#ifdef __cplusplus
extern "C" {
#endif


/*------------------[servo command define from control word]----------------------*/
 #define SERVO_CMD_SHUT_DOWN0            0x06
 #define SERVO_CMD_SHUT_DOWN1            0x0E

 #define SERVO_CMD_SWITCH_ON0            0x07
 #define SERVO_CMD_SWITCH_ON1            0x0F

 #define SERVO_CMD_DISABLE_VOLTAGE0      0x00
 #define SERVO_CMD_DISABLE_VOLTAGE1      0x01
 #define SERVO_CMD_DISABLE_VOLTAGE2      0x04
 #define SERVO_CMD_DISABLE_VOLTAGE3      0x08
 #define SERVO_CMD_DISABLE_VOLTAGE4      0x05
 #define SERVO_CMD_DISABLE_VOLTAGE5      0x09
 #define SERVO_CMD_DISABLE_VOLTAGE6      0x0C
 #define SERVO_CMD_DISABLE_VOLTAGE7      0x0D

 #define SERVO_CMD_QUICK_STOP0           0x02
 #define SERVO_CMD_QUICK_STOP1           0x03
 #define SERVO_CMD_QUICK_STOP2           0x0A
 #define SERVO_CMD_QUICK_STOP3           0x0B

 #define SERVO_CMD_DISABLE_OPERATION     0x07
 #define SERVO_CMD_ENABLE_OPENRATION     0x0F

 #define SERVO_CMD_FAULT_RESET           0x10

 #define SERVO_CMD_HALT_MASK             0x100
 #define SERVO_CMD_MASK					 0x0F

 //#define SERVO_STATUS_SERVO_MASK		(0x006F)

 //#define SERVO_STATUS_SERVO_IDLE		(0x0040)
 //#define SERVO_STATUS_SERVO_READY		(0x0021)
 //#define SERVO_STATUS_SERVO_ON			(0x0023)
 //#define SERVO_STATUS_SERVO_OP			(0x0027)
 //#define SERVO_STATUS_SERVO_QS			(0x0007)
 //#define SERVO_STATUS_SERVO_FRA			(0x000F)
 //#define SERVO_STATUS_SERVO_FAULT		(0x0008)

 #define SERVO_STATUS_SERVO_MASK		(0x02FF)
 #define SERVO_STATUS_SERVO_IDLE		(0x0270)
 #define SERVO_STATUS_SERVO_READY		(0x0231)
 #define SERVO_STATUS_SERVO_ON			(0x0233)
 #define SERVO_STATUS_SERVO_OP			(0x0237)
 #define SERVO_STATUS_SERVO_QS			(0x0217)
 #define SERVO_STATUS_SERVO_FRA			(0x023F)
 #define SERVO_STATUS_SERVO_FAULT		(0x0238)



//control word for servo system state machine
typedef union app_servo_controlword
{
    struct
    {
        uint16_t so         : 1;	//switch on
        uint16_t ev			: 1;	//enable voltage
        uint16_t qs         : 1;	//quick stop
        uint16_t eo			: 1;	//enable operation
        uint16_t oms		: 3;	//operation mode specific
        uint16_t fr			: 1;	//fault reset
        uint16_t ht         : 1;	// halt
        uint16_t rsvd9              : 1;
        uint16_t rsvd10             : 1;
        uint16_t rsvd11             : 1;
        uint16_t rsvd12             : 1;
        uint16_t rsvd13             : 1;
        uint16_t rsvd14             : 1;
        uint16_t rsvd15             : 1;
    }bits;
    uint16_t all;
    
}app_servo_controlword_t;

//status word for servo system state machine
typedef union app_servo_statusword
{
    struct
    {
        uint16_t rtso       : 1;	//ready to switch on
        uint16_t so			: 1;	//switch on
        uint16_t oe         : 1;	//operation enable
        uint16_t f			: 1;	//fault
        uint16_t ve			: 1;	//voltage enable
        uint16_t qs			: 1;	//quick stop
        uint16_t sod        : 1;	//switch on disable
        uint16_t w          : 1;	//warning
        uint16_t rsvd0      : 1;
        uint16_t rm         : 1;	//remote
        uint16_t oms        : 1;	//operation mode specific
        uint16_t ila        : 1;	//interbal limit active
        uint16_t omsd       : 2;	//operation mode dependent bit
        uint16_t rsvd1      : 2;
    }bits;
    uint16_t all;
    
}app_servo_statusword_t;


enum 
{
	SERVO_EVENT_1 = MISC_FSM_EVENT_USER + 0,
	SERVO_EVENT_2 = MISC_FSM_EVENT_USER + 1,
	SERVO_EVENT_3 = MISC_FSM_EVENT_USER + 2,
	SERVO_EVENT_4 = MISC_FSM_EVENT_USER + 3,
	SERVO_EVENT_5 = MISC_FSM_EVENT_USER + 4,
	SERVO_EVENT_6 = MISC_FSM_EVENT_USER + 5,
	SERVO_EVENT_7 = MISC_FSM_EVENT_USER + 6,
	SERVO_EVENT_8 = MISC_FSM_EVENT_USER + 7,
	SERVO_EVENT_9 = MISC_FSM_EVENT_USER + 8,
	SERVO_EVENT_10 = MISC_FSM_EVENT_USER + 9,
	SERVO_EVENT_11 = MISC_FSM_EVENT_USER + 10,
	SERVO_EVENT_12 = MISC_FSM_EVENT_USER + 11,
	SERVO_EVENT_13 = MISC_FSM_EVENT_USER + 12,
	SERVO_EVENT_14 = MISC_FSM_EVENT_USER + 13,
	SERVO_EVENT_15 = MISC_FSM_EVENT_USER + 14,
	SERVO_EVENT_16 = MISC_FSM_EVENT_USER + 15,

};


typedef struct app_servo_state
{

	//Finite state machine for servo system machine
	
	misc_fsm_t			fsm;
	
	misc_fsm_state_t	nready_state;		//servo not ready to switch on
	misc_fsm_state_t	idle_state;			//servo switch on disable
	misc_fsm_state_t	ready_state;		//ready to switch on
	misc_fsm_state_t	switch_on_state;	//switch on
	misc_fsm_state_t	operation_state;	//operation enable
	misc_fsm_state_t	quick_stop_state;	//quick stop active
	misc_fsm_state_t	fault_state;		//fault state
	misc_fsm_state_t	fault_active_state;	//fault state
	//variables

	//control world
	app_servo_controlword_t control_word;
	app_servo_controlword_t control_word_last;
	app_servo_controlword_t control_word_temp;

	//status eord
	app_servo_statusword_t status_word;

	//internal control for fault
    int16_t soft_on;                //1:power soft start ok 
    int16_t alarm_on;               //1:servo system no alarm
    int16_t servo_ready;            //1:servo ready to run

    //servo task id
	//The higher eight bits are used to indicate user mode or debug mode
	//|-----8 bits:user or debug-----|-------8 bits:mode----------|
	//0XDC select user mode
    uint16_t current_app_id; //current task id
    uint16_t last_app_id;    //last task id
    uint16_t cmd_app_id_tmp; //command task id temporary
    uint16_t cmd_app_id;     //command task id

	//FIXME:need move to another place

    //servo control command cache for debug
    int16_t idr_tmp;        //The d axis current reference cache is used for task calls
    int16_t iqr_tmp;        //The q axis current reference cache is used for task calls

    int32_t spdr_tmp;       //The speed reference cache is used for task calls
    int32_t posr_tmp;       //The position reference cache is used for task calls

    int16_t udr_tmp;        //The d axis voltage reference cache is used for task calls
    int16_t uqr_tmp;        //The d axis voltage reference cache is used for task calls

    int16_t uar_tmp;        //The a axis voltage reference cache is used for task calls
    int16_t ubr_tmp;        //The b axis voltage reference cache is used for task calls
    int16_t ucr_tmp;        //The c axis voltage reference cache is used for task calls

    int16_t pos_adjr_tmp;   //position offset adjust reference cache is used for task calls

	int32_t jrate_ref_tmp;

    int32_t pre_ref_tmp;    //pressure reference cache is used for task calls

	//pcld for planning
	int32_t pos_stop_ref_tmp;				//pos r
	uint32_t vel_stop_ref_tmp;				//pulse/s
	uint32_t vmax_ref_tmp;					//pulse/s
	uint32_t acc_ref_tmp;					//pulse/ss
	uint32_t dec_ref_tmp;					//pulse/ss


	struct
	{
		
		int16_t(*servo_state_machine)(void *m_state,void *m_task,void *m_obj);
		int16_t(*servo_state_machine_reset)(struct app_servo_state *m_fsm);

	}func;

}servo_state_machine_t;

int16_t app_servo_state_init(struct app_servo_state *m_fsm);
int16_t app_servo_state_machine_reset(struct app_servo_state *m_fsm);
int16_t app_servo_state_machine(void *m_state,void *m_task,void *m_obj);
























#ifdef __cplusplus
}
#endif


#endif