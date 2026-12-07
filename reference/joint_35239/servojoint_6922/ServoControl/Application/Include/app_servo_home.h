#ifndef __APP_SERVO_HOME_H
#define __APP_SERVO_HOME_H

#include "misc_basic.h"
#include "misc_fsm.h"
#include "trajectory_planning.h"

#ifdef __cplusplus
extern "C"{
#endif


enum 
{
    //idle-->ready
	SEARCH_HOME_EVENT_1 = MISC_FSM_EVENT_USER + 0,

	SEARCH_HOME_EVENT_2 = MISC_FSM_EVENT_USER + 1,

	SEARCH_HOME_EVENT_3 = MISC_FSM_EVENT_USER + 2,

	SEARCH_HOME_EVENT_4 = MISC_FSM_EVENT_USER + 3,

    SEARCH_HOME_EVENT_5 = MISC_FSM_EVENT_USER + 4,
    
    SEARCH_HOME_EVENT_6 = MISC_FSM_EVENT_USER + 5,

    //SEARCH_HOME_EVENT_7 = MISC_FSM_EVENT_USER + 6,

};

typedef struct app_servo_home_param
{
    int16_t home_delay_tim; // home delay time | unit[scan of velocity loop]
    
    //101 102
    int16_t stall_trq_rat;  //Q12-->Tmax
    int16_t stall_jdg_tim;  // stop judge times | unit[scan of velocity loop]
    int32_t stall_spd_lim;  //Q24-->NOS


}app_servo_home_param_t;


typedef struct app_servo_home_var
{

    //switch status
    int8_t pos_lim_sw_io_sts;
    int8_t pos_lim_sw_io_sts_lst;
    int8_t neg_lim_sw_io_sts;
    int8_t neg_lim_sw_io_sts_lst;
    int8_t home_sw_io_sts;
    int8_t home_sw_io_sts_lst;
    int8_t home_finish;           //home flag
    int8_t ready_flag;            //planning flag
    int8_t switch_flag;           //switch flag  
    int8_t index_flag;            //index flag   
    int8_t done_flag;      
    int8_t get_index_flag;        //really get index flag
    int8_t first_flag;

    int16_t home_search_cnt;

    //planning
    int32_t home_dpos_out;
    
    //home position
    int64_t home_acc_offset;
	int32_t hm_enc_mul;			//home encoder multiple-value
	int32_t hm_enc_sig;			//home encoder single-value

    //traj
    double home_pos_start_ref;
    double home_pos_stop_ref;
    double home_vel_start_ref;
    double home_vel_stop_ref;
    double home_vel_max_ref;
    double home_acc_ref;
    double home_dec_ref;

    int64_t home_index_pos_ref;
    int64_t home_pos_acc_ref;
    int64_t home_pos_acc_ref_lst;
    int64_t home_traj_vel;
    int64_t home_traj_acc;


}app_servo_home_var_t;


typedef struct app_servo_home_fsm
{
    misc_fsm_t			fsm;
    //search home fsm
    misc_fsm_state_t idle_state;            //idle state
    misc_fsm_state_t ready_search_state;    //ready to search home
    misc_fsm_state_t search_switch_state;   //search switch
    misc_fsm_state_t search_index_state;    //search index signal
    misc_fsm_state_t search_done_state;     //search home done

}app_servo_home_fsm_t;


typedef struct app_servo_home
{
    app_servo_home_param_t param;
    app_servo_home_var_t var;   //variables
    app_servo_home_fsm_t fsm;   //FSM(finite-state machine)
    traj_plan_t          traj;  //trajectory planning

    struct
    {
        int16_t (*fp_servo_home_init)(struct app_servo_home *m_home,void *m_obj,int16_t m_axis);
        int16_t (*fp_servo_search_home)(struct app_servo_home *m_home,void *m_servo,int32_t *m_dpos);
        int16_t (*fp_servo_home_reset)(struct app_servo_home *m_home);
    }func;


}app_servo_home_t;






int16_t app_servo_home_init(struct app_servo_home *m_home,void *m_obj,int16_t m_axis);
int16_t app_servo_search_home(struct app_servo_home *m_home,void *m_servo,int32_t *m_dpos);
int16_t app_servo_home_reset(struct app_servo_home *m_home);






#ifdef __cplusplus
}
#endif



#endif

