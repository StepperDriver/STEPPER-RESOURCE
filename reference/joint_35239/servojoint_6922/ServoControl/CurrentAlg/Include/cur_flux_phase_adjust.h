#ifndef __CUR_FLUX_PHASE_ADJUST_H
#define __CUR_FLUX_PHASE_ADJUST_H

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG

typedef enum flux_adjust_mode
{
    FLUX_ADJUST_FAST_MODE   =   0x00,       //given d axis current 
    FLUX_ADJUST_SLOW_MODE   =   0x01,       //q -> d -> q -> d
    FLUX_ADJUST_BST_MODE    =   0x02,       //bisection
    FLUX_ADJUST_CLOSE_MODE  =   0x03,       //close pos

	FLUX_ADJUST_RSVD_MODE   =   0x8000,
}flux_adjust_mode_t;

typedef union flux_adjust_maskflag
{
    struct
    {
        uint16_t PBD    : 1;                   //Phase break detection
        uint16_t LR     : 1;                   //L R test
        uint16_t RSVD   : 15;
    }bit;

    uint16_t all;
    
}flux_adjust_maskflag_t;


typedef struct flux_adjust_param
{    
    
    flux_adjust_maskflag_t mask;    //mask flag

    //flux adjust
    flux_adjust_mode_t mode;        //flux adjust mode 
    uint16_t times;                 //flux adjust step times(8000)

    //Phase break detection
    uint16_t pbd_mes_times;     // power output phase break measure unit times (default value  == 8)
    uint16_t pbd_mes_lim;       // current limit for power output phase break measure (default value  == 150)
    uint16_t pbd_ud_ulim;       // power output phase break measure ud upper limit (default value  == 3000)
    uint16_t pbd_delay_tim;     // power output phase break measure delay times (default value  == 4000)
    uint16_t pbd_lim_divs;      // times of phase max current div current limit (default value  == 10)    

    uint32_t kephi_to_pos;
    
    uint16_t lr_fre;            //Excitation signal frequency
    uint16_t lr_amp;            //Amplitude of the excitation signal
    uint32_t lr_delta;          //angle delta -->2*pi*f*32.15us
    uint32_t lr_ki;             //ki[Q24]

    uint32_t klpf_dfpe;         // low pass filter coefficient for differential flux position estimate | unit[Q24]
    int16_t fp_stop_spd_lim;   // speed limit for stop judgment | unit[16384/Nos]
    int16_t dfpe_lim;          // delta flux position limit
    int16_t fp_err_lim;        // flux position estimate error limit
    int16_t fp_delay_time;     // flux position estimate delay time | unit[TS]

    int16_t kpf;                //Q0  Kp
    int16_t kif;                //Q10 Ki
    int16_t kdf;                //Q5  Kd

    int32_t do_fp_lim;          //lim kd
    int32_t dp_fp_lim;          //lim out
    int32_t di_fp_lim;          //lim ki

    
}flux_adjust_param_t;

typedef struct flux_adjust
{
    flux_adjust_param_t param;

    int16_t  cur_ref;
    uint16_t flux_adj_flag;             ///Motor initial phase adjust flag
	uint16_t flux_adj_start;

    uint16_t flux_cnt;                  //Motor initial phase adjust counter
    int16_t  idr_out;                   //d axis current output
    int16_t  iqr_out;                   //q axis current output

	int16_t i_alpha_fd;
	int16_t i_beta_fd;

    uint32_t pos_qp;                    //q axis positive direction position           
    uint32_t pos_qn;                    //q axis negative direction position
    uint32_t pos_dp;                    //d axis positive direction position     
    uint32_t pos_dn;                    //d axis negative direction position 

    uint16_t pbd_adj_flag;              //motor phase break detection 
    uint16_t pbd_hold_flag;             //motor phase break detection hold flag

    uint16_t pbd_cnt;                   //motor phase break detection adjust counter

    uint16_t pbd_ud;                    //given ud; 
    uint16_t pbd_uq;                    //given uq; 

    int16_t  pbd_ia;                    //a phase current
    int16_t  pbd_ib;                    //b phase current
    int16_t  pbd_ic;                    //c phase current

    uint16_t ephi_rt;                   //real time electrical phase
    uint16_t ephi_1st;
    uint16_t ephi_2nd;
    uint16_t ephi_ofst;
    int16_t  rot_pos_delta;
    uint8_t  adj_step;                  //the step for flux adjust
    int8_t   cadj_flag;                 //close mode adjust flag
    uint16_t circle_cnt;
    int32_t  dfpe_spd;                  //unit[16384/Nos]
    int32_t  fperr;
    int32_t  dfpe;
    int32_t  dfpe_o;
    int32_t  ifpe_o;
    int32_t  kfpe_o;
    int32_t  fpe_out;

    uint32_t lr_count;                  //integral time 1-->31.25us
    uint32_t lr_angle;                  //2*pi*f*t
    int16_t  lr_ud;                     //ud reference
    uint8_t  lr_flag;

    int16_t  lr_id;
    int32_t  lr_re;
    int32_t  lr_im;
    int32_t  lr_ui;
    int32_t  lr_id1;
    int32_t  lr_id2;
    int32_t  lr_id3;                     //volt delta t -current
    int16_t  lr_r;
    int16_t  lr_l;
    int32_t  re_kiwrk[2];                //re ki integral work cache
    int32_t  im_kiwrk[2];                //im ki integral work cache
    int32_t  ui_kiwrk[2];

    struct
    {

        int16_t(*fp_flux_pos_adjust_init)(struct flux_adjust *m_fpj,void *m_obj,int16_t m_axis);
        int16_t(*fp_flux_pos_adjust_var_init)(struct flux_adjust *m_fpj ,void *m_obj);
        int16_t(*fp_flux_pos_adjust)(struct flux_adjust *m_fpj , int16_t *m_ref,void *m_obj);
    
    }func;
    

}flux_adjust_t;



int16_t flux_pos_adjust_init(struct flux_adjust *m_fpj,void *m_obj,int16_t m_axis);
int16_t flux_pos_adjust_var_init(struct flux_adjust *m_fpj ,void *m_obj);
int16_t flux_pos_adjust(struct flux_adjust *m_fpj , int16_t *m_ref,void *m_obj);


#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__CUR_MOTOR_PHASE_ADJUST_H