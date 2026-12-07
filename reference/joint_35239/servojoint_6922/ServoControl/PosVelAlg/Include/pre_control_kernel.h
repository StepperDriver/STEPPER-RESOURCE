#ifndef __PRESSURE_CONTROL_H
#define __PRESSURE_CONTROL_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG





/*-----------------------------[pressure Control Section]------------------------------*/

typedef union pre_ctrl_maskflag
{
    
    struct
    {

        uint16_t RMP : 1;
        uint16_t LPF : 1;
        uint16_t FDIR : 1;  //feedback direction 1:toggle 0:normal
        uint16_t RDIR : 1;  //reference direction 1:toggle 0:normal

    }bits;
        
    uint16_t all;

}pre_ctrl_maskflag_t;

typedef struct pre_ctrl_param
{

    pre_ctrl_maskflag_t maskflag;
    uint16_t pre_lim;           //limitation for output[Q12]
    uint32_t TS;                //pressure close loop sample time   [unit : 0.1us]

    int32_t kpp;                //Q24
    int32_t kip;                //Q24
    int32_t kdp;                //Q24
    int32_t fre;                //lpf2 filter frequency             [unit:0.1Hz]
    int32_t zeta;               //lpf2 filter zeta default 0.707    [unit:1000 ]
    int32_t kd[3];          //difference & lpf2 filter parameters

    //DONE:lpf
    int32_t cmd_lpf_tf;         //[unit:ms] max:214748
    int32_t klpf_pre_lpf;

    //DONE:ramp
    int32_t cmd_rmp_tf;         //[unit:ms] max:214748
    int32_t ramp_delta;         //

    //lpf output
    int32_t vel_lpf;            //0.1Hz
    int32_t klpf_vel_lpf;

    //lpf for integral
    int32_t acc_lpf_tf;         //[unit:ms] max:214748
    int32_t klpf_acc_lpf;


    int32_t kx_llim;
    int32_t kx_ulim; 

    int32_t err_llim;
    int32_t err_ulim;


}pre_ctrl_param_t;

typedef struct pre_ctrl
{
    
    pre_ctrl_param_t param;

    int32_t pre_ref;
    int32_t pre_fd;
    int32_t pre_err;


    int32_t dout[3];        //output of difference

    reg64_t kp_out;
    reg64_t ki_out;         //integral
    reg64_t kd_out;
    int32_t pre_ctrl_out;
    int32_t vel_out_lpf;

    //lpf for pre ref
    int32_t cmd_lpf_out;
    //ramp for pre ref
    int32_t cmd_rmp_out;

    int32_t ki_llim;
    int32_t ki_ulim; 

    int32_t pos_adv;

    struct
    {
        int16_t(*fp_pre_loop_module_init)(struct pre_ctrl *m_pre,int16_t m_axis);
        int16_t (*fp_pre_loop_var_reset)(struct pre_ctrl *m_pre);
        int16_t (*fp_pre_close_loop)(struct pre_ctrl *m_pre,int32_t *m_pref,int32_t *m_pfb,int32_t *m_spdr);
    }func;


}pre_ctrl_t;





int16_t pre_loop_module_init(pre_ctrl_t *m_pre,int16_t m_axis);
int16_t pre_loop_var_reset(pre_ctrl_t *m_pre);
int16_t pre_close_loop(pre_ctrl_t *m_pre,int32_t *m_pref,int32_t *m_pfb,int32_t *m_spdr);























#ifdef __cplusplus
}
#endif // DEBUG


#endif


