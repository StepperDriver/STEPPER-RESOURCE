#ifndef __AUX_OBSERVER_H
#define __AUX_OBSERVER_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C"{
#endif



//disturbance observer
typedef struct dob_param
{
    uint16_t dobbw;     //Disturbance observer bandwidth [unit:0.1Hz]
    uint16_t dobgn;     //Percentage of speed observer   [unit:%]
    uint16_t dobjgn;    //Percentage of speed observer   [unit:%]
    uint16_t dtrqgn;    //Percentage of torque observer   [unit:%]
    uint16_t dlpf;      //lpf freqency [unit:0.1Hz]

    int32_t Ks;         //Wn *Ts
    int32_t Kj;         //1/J
    int32_t Ksj;        //Wn*J
    int32_t Kd;
    int32_t Klpf;       

}dob_param_t;


typedef struct disturb_observer
{

    dob_param_t param;

    int32_t spd_err;
    int32_t spd_obs;
    int32_t spd_ivar[2];

    int32_t dis_trq;
    int32_t dtrq_lpf;
    int32_t dtrq_cmp;

    struct
    {

        int16_t(*fp_dob_init)(struct disturb_observer *m_dob,void *m_spdctrl, void *m_cur,int16_t m_axis);
        int16_t(*fp_dob_reset)(struct disturb_observer *m_dob);
        int16_t(*fp_dob_calculate)(struct disturb_observer *m_dob,int32_t *m_spd,int32_t *m_trq);

    }func;

}disturb_observer_t;



int16_t aux_dob_init(struct disturb_observer *m_dob,void *m_spdctrl, void *m_cur,int16_t m_axis);
int16_t aux_dob_reset(struct disturb_observer *m_dob);
int16_t aux_dob_calculate(struct disturb_observer *m_dob,int32_t *m_spd,int32_t *m_trq);

#define AUXVOBSTFULIM 2
//velocity observer
typedef struct vob_param
{
    
    uint16_t vobbw;     //velocity observer bandwidth [unit:Hz]
    uint16_t vobjgn;    //Percentage of speed observer   [unit:%]
    uint16_t vlpf;      //lpf freqency [unit:0.01ms]

    int32_t  K1;
    int32_t  K2;
    int32_t  K3;

    int32_t  Kj;        //1/J
    int32_t  Kf;
    int32_t  Tf;
    int32_t  Kf_trq;

}vob_param_t;


typedef struct velocity_observer
{
    vob_param_t param;

    int32_t trq_fil;
    int32_t spd_err;
    int32_t spd_obs;

    int32_t wk1;
    int32_t wk2;
    int32_t acc_sum;
    int32_t iu[2];
    
    struct
    {
        int16_t(*fp_vob_init)(struct velocity_observer *m_vob,void *m_spd, void *m_cur,int16_t m_axis);
        int16_t(*fp_vob_reset)(struct velocity_observer *m_vob);
        int16_t(*fp_vob_calculate)(struct velocity_observer *m_vob,int32_t *m_spd,int32_t *m_trq);

    }func;

}velocity_observer_t;

int16_t aux_vob_init(struct velocity_observer *m_vob,void *m_spd, void *m_cur,int16_t m_axis);
int16_t aux_vob_reset(struct velocity_observer *m_vob);
int16_t aux_vob_calculate(struct velocity_observer *m_vob,int32_t *m_spd,int32_t *m_trq);


typedef struct avibobs_param
{
    uint16_t bw;     //a type vibration observer bandwidth  [unit:0.1Hz]
    uint16_t jgn;    //Percentage of speed observer         [unit:%]
    uint16_t damp;   //vibration gain                       [%]
    uint16_t fil1;   //lpf freqency                         [unit:0.01ms]
    uint16_t fil2;   //lpf freqency                         [unit:0.01ms]
    uint16_t damp2;  //vibration gain                       [%]
    uint16_t bw2;    //a type vibration observer bandwidth  [unit:0.1Hz]

    int32_t Ks; 
    int32_t Kj;
    int32_t Knd;
    int32_t Klpf;
    int32_t Khpf;
    int32_t Khpf1;
    int32_t Knd1;

}avibobs_param_t;


typedef struct atype_vibobs
{
    avibobs_param_t param;

    int32_t spd_err;
    int32_t spd_obs;
    
    int32_t spde_hpf;
    int32_t spde_lpf;
    int32_t spde_hpf2;
    int32_t spd_cmp;


    struct
    {
        int16_t(*fp_avib_init)(struct atype_vibobs *m_avib,void *m_spd, void *m_cur,int16_t m_axis);
        int16_t(*fp_avib_reset)(struct atype_vibobs *m_avib);
        int16_t(*fp_avib_calculate)(struct atype_vibobs *m_avib,int32_t *m_spd,int32_t *m_trq);

    }func;
}atype_vibobs_t;



int16_t aux_avib_init(struct atype_vibobs *m_avib,void *m_spd, void *m_cur,int16_t m_axis);
int16_t aux_avib_reset(struct atype_vibobs *m_avib);
int16_t aux_avib_calculate(struct atype_vibobs *m_avib,int32_t *m_spd,int32_t *m_trq);



#ifdef __cplusplus
}
#endif

#endif
