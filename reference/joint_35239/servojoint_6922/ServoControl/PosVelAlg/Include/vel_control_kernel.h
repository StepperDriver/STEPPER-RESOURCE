#ifndef __VEL_CONTROL_KERNEL_H
#define __VEL_CONTROL_KERNEL_H

#ifdef __cplusplus
extern "C" {
#endif // DEBUG

#include "misc_basic.h"
#include "cur_motor_params.h"



/*----------------------------[Mode Switch Select section]-----------------------------*/
enum mode_switch_type
{
    MODE_SW_TRQREF = 0x00,
    MODE_SW_SPDREF = 0x01,
    MODE_SW_ACCREF = 0x02,
    MODE_SW_POSERR = 0x03,


    MODE_SW_NOTUSE = 0x8000,
};

typedef struct mode_switch_param
{
    int32_t mode_sel;

    int32_t trq_level;	//[unit:% Tmax]
    int32_t spd_level;	//[unit:% Vmax]
    int32_t acc_level;	//[unit:% Amax]
    int32_t pos_level;	//[unit:% Pmax]

}mode_switch_param_t;

typedef struct mode_switch
{
//parameters-----------------------------------------------------------------------------
    mode_switch_param_t param;

//variables------------------------------------------------------------------------------
    int8_t flag;

    int32_t trq_ref;
    int32_t spd_ref;
    int32_t acc;
    int32_t pos_err;
//functions------------------------------------------------------------------------------
    struct
    {
        int16_t (*fp_mode_switch_module_init)(struct mode_switch *m_sw,int16_t m_axis);
        int16_t (*fp_mode_switch_var_init)(struct mode_switch *m_sw);
        int16_t (*fp_mode_switch)(struct mode_switch *m_sw,\
                                int32_t *m_trqr,int32_t *m_spdr,\
                                int32_t *m_pos,int32_t *m_acc);

    }func;

}mode_switch_t;



typedef union vel_cfg_mask
{
    uint32_t all;
    struct
    {
        uint32_t KVI_SW     : 3;   // 0:normal mode 1:kv switch
        uint32_t KVI_SW_MD  : 3;   //kv switch mode 0:mode1 1:mode2 2:io control

    }bits;


}vel_cfg_mask_t;



/*-----------------------------[Speed P-PI Control Section]----------------------------*/
typedef struct vel_ctrl_param
{
    vel_cfg_mask_t cfg;     //velocity mode config

    uint32_t TS;            //velocity close loop sample time      |[unit : 0.1us]

//mode switch parameters-----------------------------------------------------------------
    //mode_switch_param_t mod_sw;
    uint16_t  ki_keep;		//SERVO_ENABLE keep | SERVO_DISABLE clear 
    int32_t	 kfil_integral;	//Q24
//velocity controller module parameters--------------------------------------------------
     
    int32_t  fbw;           //velocity frequency band width        |[unit:Hz]
    int32_t  ti;            //integral time constant               |[unit:0.01ms]

    int32_t  fbw_sec;       //velocity frequency band width        |[unit:Hz]
    int32_t  ti_sec;        //integral time constant               |[unit:0.01ms]

    int32_t  kv;            //velocity loop gain
    int32_t  ki;            //velocity integral coefficient
    int32_t  kv_sec;        //velocity loop gain
    int32_t  ki_sec;        //velocity integral coefficient

// torque limit parameter define	
    int16_t abs_rat;      // max torque limit rate | unit[Q12 -->100%]
    int16_t pos_rat;      // positive limit rate   | unit[Q12 -->100%]
    int16_t neg_rat;      // negative limit rate   | unit[Q12 -->100%]

    int32_t  ulim_kv;       //gain output upper limitation 
    int32_t  llim_kv;       //gain output lower limitation
    int32_t  ulim_ki;       //integral output upper limitation
    int32_t  llim_ki;       //integral output lower limitation

    int16_t kvi_sm_time;        // velocity control loop PI parameter switch times | unit [ms]
    int16_t kvi_wa_time;        // velocity control loop PI parameter switch times | unit [peroid cnt]
    int32_t kvi_sw_spd_ulim;   // velocity control loop PI parameter switch upper speed limit | 2^24/Nos
    int32_t kvi_sw_spd_llim;   // velocity control loop PI parameter switch lower speed limit | 2^24/Nos


}vel_ctrl_param_t;

typedef struct vel_ctrl
{
//velocity control loop module parameters------------------------------------------------

    vel_ctrl_param_t param;

//velocity control loop module variable--------------------------------------------------
    int32_t spd_fb;
    int32_t spd_ref;
    int32_t spd_err;

	int8_t  sw_flag;			//SERVO_ENABLE P    | SERVO_DISABLE PI
    int8_t  ki_on;              //TRUE or FALSE
    int8_t  lim_on;            //TRUE or FALSE

    int32_t iu[2];              //integral value
    int32_t ki_out;
    int32_t kp_out;
    int32_t tqr;                //PI control output
    int32_t tqr_out;

    int32_t kv_delta;           // kv switch delta value
    int32_t ki_delta;           // ki switch delta value

    int32_t kv_lst;
    int32_t ki_lst;
    int32_t kv_act;
    int32_t ki_act;
    int32_t kv_cnt;
    int16_t kv_sw_flag;
    int16_t kv_sw_ex;
           
//function pointer-----------------------------------------------------------------------

    struct{
            int16_t (*fp_vel_loop_module_init)(struct vel_ctrl *m_crtl,\
                                                motor_params_t *m_mot,int16_t m_axis);
            int16_t (*fp_vel_loop_var_init)(struct vel_ctrl *m_crtl);

            int16_t (*fp_vel_close_loop)(struct vel_ctrl *m_crtl,\
                                                int32_t *m_spdr,int32_t *m_spdf,\
                                                int32_t *m_tqrp,int32_t *m_tqr);
    }func;

}vel_ctrl_t;

/*----------------------------[Mode Switch Select section]-----------------------------*/
int16_t mode_switch_module_init(struct mode_switch *m_sw,int16_t m_axis);
int16_t mode_switch_var_init(struct mode_switch *m_sw);
int16_t mode_switch(struct mode_switch *m_sw,int32_t *m_trqr,int32_t *m_spdr,\
                    int32_t *m_pos,int32_t *m_acc);

/*-----------------------------[Speed P-PI Control Section]----------------------------*/
int16_t vel_loop_module_init(struct vel_ctrl *m_crtl,motor_params_t *m_mot,\
                                int16_t m_axis);
int16_t vel_loop_var_init(struct vel_ctrl *m_crtl);

int16_t vel_close_loop(struct vel_ctrl *m_crtl,int32_t *m_spdr,int32_t *m_spdf,\
                                                int32_t *m_tqrp,int32_t *m_tqr);






#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__CUR_CONTROL_KERNEL_H
