#ifndef __APP_SERVO_OBJECT_H
#define __APP_SERVO_OBJECT_H

#ifdef __cplusplus
extern "C"{
#endif // DEBUG


#include "misc_basic.h"
#include "cur_control_kernel.h"
#include "vel_control_kernel.h"
#include "pos_control_kernel.h"
#include "aux_hardware.h"
#include "aux_alarm_management.h"
#include "cur_flux_phase_adjust.h"
#include "aux_observer.h"
#include "aux_if_control.h"
#include "trajectory_planning.h"
#include "aux_jrate_offline.h"
#include "app_servo_user.h"
#include "ex_control_kernel.h"
#include "app_servo_iotask.h"
#include "model_control.h"
#include "pre_control_kernel.h"
/*----------------------[current close loop control section]---------------------------*/

typedef union curctrl_object_mask
{
    uint32_t all;

    struct
    {
        uint32_t DVCP : 1;                  //decoupling voltage compensation mask bit
        uint32_t DTCP : 1;                  //dead time compensation mask bit
		uint32_t FWK  : 1;					//0 open
        uint32_t IQLM : 1;                  //IQ max limitation

        uint32_t IOBS : 1;                  //dq current observer
        uint32_t DOBS : 1;                  //disturbe observer
        uint32_t VOBS : 1;                  //velocity observer
        uint32_t AVIB : 1;                  //A type vibration observer

        uint32_t RSVD : 24;
    }bit;
    

}curctrl_object_mask_t;


typedef struct curctrl_object_param
{
//maskflag-------------------------------------------------------------------------------
    curctrl_object_mask_t maskflag;

//parameters-----------------------------------------------------------------------------
    int16_t axis_num;


}curctrl_object_param_t;

typedef struct curctrl_object
{

//parameters-----------------------------------------------------------------------------
    curctrl_object_param_t param;

//variables------------------------------------------------------------------------------
    int16_t ud;
    int16_t uq;

    int16_t id_fil;
    int16_t iq_fil;

//module---------------------------------------------------------------------------------
//motor model 
    motor_params_t  mot;                //motor parameters define

//hardware
    hardware_config_t hc;               //hardware config
    adc_measure_t   adc;                //driver adc sampling
    resv_enc_t      rsv;                //driver resolver 

    driver_output_t drv;                //driver output(pwm fan relay)
    aux_alarm_t     alm;                //alarm
    aux_power_management_t pwr;         //power management
	aux_dynamic_brake_t db;

//current control kernel module
    idqr_filter_t   lpf;                //id iq current low pass filter
    cur_ctrl_t      ctrl;               //current closed pi control
    dq_trans_t      dqtr;               //dq transform object
    svpwm_t         svpwm;              //svpwm
    dcp_cop_t       dcop;               //decoupling voltage
    dead_zone_cmp_t dtcp;               //dead time compensation
    fw_cmp_t        fwk;                //field weaken
    cur_obs_t       cobs;               //current observer

//functions------------------------------------------------------------------------------
    struct
    {
        int16_t (*fp_curctrl_object_init)(struct curctrl_object *m_obj,int16_t m_axis);
        int16_t (*fp_curctrl_object_reset)(struct curctrl_object *m_obj);
        int16_t (*fp_curctrl_object)(struct curctrl_object *m_obj,\
                                    int16_t *m_idr,int16_t *m_iqr);
        
    }func;
    

}curctrl_object_t;

/*----------------------[velocity close loop control section]--------------------------*/

typedef struct velctrl_object
{
//module---------------------------------------------------------------------------------
    vel_ctrl_t    ctrl;
    mode_switch_t sw;
    velr_filter_t vfil;
    trqr_filter_t tfil;

    disturb_observer_t dob;
    velocity_observer_t vob;
    atype_vibobs_t      avob;


//function-------------------------------------------------------------------------------
    struct
    {
        int16_t (*fp_velctrl_object_init)(struct velctrl_object *m_obj,\
                                        void *m_sev,int16_t m_axis);
        int16_t (*fp_velctrl_object_reset)(struct velctrl_object *m_obj);


    }func;
    

}velctrl_object_t;

/*----------------------[position close loop control section]--------------------------*/
typedef union pos_ctrl_mask
{
    uint16_t all;
    struct
    {	
		uint16_t FULL_CLOSE : 1;	//1: full close control mode 
                					//0: semi-clode control mode
        uint16_t MFC        : 1;    //model follow control

        uint16_t RSVD : 15;
    }bit;
    
}pos_ctrl_mask_t;

typedef struct posctrl_object_param
{
	  pos_ctrl_mask_t mask;

}posctrl_object_param_t;

typedef struct posctrl_object
{

//parameters-----------------------------------------------------------------------------
	posctrl_object_param_t param;
//module---------------------------------------------------------------------------------
    pos_ctrl_t    ctrl;
	posr_filter_t filter;
    ffdctrl_t     ffd;
	pos_egear_t   egear_in;	//for full close control
	pos_egear_t   egear_ex;

	//traj_trapezoidal_t traj;
	traj_plan_t   traj;
    model_control_t mfc;

//function-------------------------------------------------------------------------------
    struct
    {
        int16_t(*fp_posctrl_object_init)(struct posctrl_object *m_obj,\
                                            void *m_sev,int16_t m_axis);
        int16_t(*fp_posctrl_object_reset)(struct posctrl_object *m_obj,void *m_sev);
    }func;

}posctrl_object_t;



/*------------------------------[servo control section]--------------------------------*/

typedef struct servo_object
{
    curctrl_object_t cur;           //current control object
    velctrl_object_t vel;           //velocity control object
    posctrl_object_t pos;           //position control object
    flux_adjust_t    fpj;           //flux phase adjust object
	jrate_offline_t  jrat;			//J-rate offline calculate object
    ifctrl_t         ift;           //if control       
	app_user_seq_t   seq;			//sequence control object
	app_io_config_t  io;			//io task object
    pre_ctrl_t       pre;           //pressure control

    struct
    {
        int16_t (*fp_servo_object_module_init)(struct servo_object *m_obj,int16_t m_axis);
        int16_t (*fp_servo_object_var_reset)(struct servo_object *m_obj);

    }func;
    
}servo_object_t;


/*----------------------[CURRENT CLOSE LOOP CONTROL SECTION]---------------------------*/

int16_t curctrl_object_init(struct curctrl_object *m_obj,int16_t m_axis);
int16_t curctrl_object_reset(struct curctrl_object *m_obj);
int16_t curctrl_object(struct curctrl_object *m_obj,\
                                    int16_t *m_idr,int16_t *m_iqr);
/*-----------------------[VELOCITY CLOSE LOOP CONTROL SECTION]-------------------------*/
int16_t velctrl_object_init(struct velctrl_object *m_obj,\
                                        void *m_sev,int16_t m_axis);
int16_t velctrl_object_reset(struct velctrl_object *m_obj);

/*-----------------------[POSITION CLOSE LOOP CONTROL SECTION]-------------------------*/
int16_t posctrl_object_init(struct posctrl_object *m_obj,\
                                            void *m_sev,int16_t m_axis);
int16_t posctrl_object_reset(struct posctrl_object *m_obj,void *m_sev);

/*------------------------------[SERVO CONTROL SECTION]--------------------------------*/
int16_t servo_object_module_init(struct servo_object *m_obj,int16_t m_axis);
int16_t servo_object_var_reset(struct servo_object *m_obj);

#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__APP_SERVO_OBJECT_H
