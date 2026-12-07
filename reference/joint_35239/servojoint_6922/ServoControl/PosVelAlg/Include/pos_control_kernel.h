#ifndef __POS_CONTROL_KERNEL
#define __POS_CONTROL_KERNEL

#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG



/*----------------------------[Feedforward Control Section]----------------------------*/
typedef union ffdctrl_mask
{
    uint16_t all;
    struct
    {
        uint16_t FFV  : 1;      //velocity feedforward mask flag
        uint16_t FFA  : 1;      //torque feedforward mask flag
        uint16_t LPV  : 1;      //velocity feedforward low pass filter mask flag
        uint16_t LPA  : 1;      //torque feedforward low pass filter mask flag
        uint16_t MAFA : 1;      //torque feedforward moving average filter mask flag
        uint16_t VCMD : 1;      //0:from position loop 1:from input

        uint16_t RSVD : 10;
    }bit;
    
}ffdctrl_mask_t;

typedef struct ffdctrl_param
{
    ffdctrl_mask_t mask;
	int32_t ts;					// 0.1us
    int16_t ffgv;               //velocity feedforward gain [unit : 100%]
    int16_t ffga;               //torque feedforward gain [unit : 100%]

    int32_t kv;                 //delta position to speed
    int32_t ka;                 //delta velocity to torque

    int16_t un_sel;
    int32_t tfv;                // time constant for velocity feed-forward | unit[us/ns]
    int32_t tfa;                // time constant for accelerated feed-forward | unit[us/ns]
    int32_t kfv;                // low pass filter coefficent
    int32_t kfa;                // low pass filter coefficent

    int16_t maf_num;


}ffdctrl_param_t;

typedef struct ffdctrl
{
//parameters-----------------------------------------------------------------------------
    ffdctrl_param_t param;
//variables------------------------------------------------------------------------------
    int32_t spdff;              //speed feedforward
    int32_t spdff_filo;         //speed feedforward filter output
    int32_t spd_lst;            //last speed reference
    int32_t trqff_filo;         //torque feedforward filter output
    int32_t trqff;              //torque feedforward integral

    int32_t acc_trq;            //accumulation torque feedforward
    int32_t trq_buf[SERVO_TRQFFD_ACC_NUM]; //torque feedforward store buffer
    int16_t maf_cnt;            //number of moving average filter


//functions------------------------------------------------------------------------------
    struct
    {
            
        int16_t (*fp_ffd_module_init)(struct ffdctrl *m_ffd,void *m_pos,void *m_curr,int16_t m_axis);
        int16_t (*fp_ffd_var_init)(struct ffdctrl *m_ffd);
        int16_t (*fp_ffd_ctrl)(struct ffdctrl *m_ffd,\
                                int32_t *m_dpos ,int32_t *m_vcmd,\
                                int32_t *m_spdff,int32_t *m_trqff);
                                
    }func;


}ffdctrl_t;




/*-----------------------------[Position Control Section]------------------------------*/


typedef union pos_cfg_mask
{
    uint32_t all;
    struct
    {
        uint32_t KVI_SW     : 3;   // 0:normal mode 1:kv switch
        uint32_t KVI_SW_MD  : 3;   //kv switch mode 0:mode1 1:mode2 2:io control
        uint32_t PD_MODE    : 2;   //MODE 0 P 1 PD
    }bits;


}pos_cfg_mask_t;


typedef struct pos_ctrl_param
{
    pos_cfg_mask_t cfg;     //position mode config

    int32_t TS;            //velocity close loop sample time    |[unit : 0.1us]
    int16_t fbw;           //position loop frequency band width |[unit : 0.1Hz]
    int16_t fbw_sec;       //position loop frequency band width |[unit : 0.1Hz]

    int16_t diff_coff;     //0.001
    int32_t pulse_to_pu;
    int32_t kdiff;          //d gan
    int32_t kp;             //P control gain
    int32_t kp_sec;         //P control gain
    int32_t alpha;          //acceleration limitation

    //kd lpf
    int32_t fre;            //lpf2 filter frequency             [unit:0.1Hz]
    int32_t zeta;           //lpf2 filter zeta default 0.707    [unit:0.001 ]
    int32_t kd[3];          //difference & lpf2 filter parameters

    int32_t po_ulim;        // position control output upper limit
    int32_t po_llim;        // position control output lower limit

    int16_t abs_rat;        // max vel limit rate    | unit[Q12 -->100%]
    int16_t pos_rat;        // positive limit rate   | unit[Q12 -->100%]
    int16_t neg_rat;        // negative limit rate   | unit[Q12 -->100%]

    int16_t kp_sm_time;       // position control loop PI parameter switch times | unit [ms]
    int16_t kp_wa_time;       // position control loop PI parameter switch times | unit [peroid cnt]
    int32_t kp_sw_spd_ulim;   // position control loop PI parameter switch upper speed limit | 2^24/Nos
    int32_t kp_sw_spd_llim;   // position control loop PI parameter switch lower speed limit | 2^24/Nos


}pos_ctrl_param_t;

typedef struct pos_ctrl
{
    pos_ctrl_param_t param;

    
    int64_t perro;
    int32_t pos_ref;
    int32_t pos_fb;
	int64_t pos_ref_acc;
	int64_t pos_fb_acc;
    int32_t pos_err;
    

	int64_t mot_pos;        //the current period motor position
	int64_t mot_pos_lst;    //the last period motor position
	int32_t mot_dpos;       //the position increament in the one period

    int32_t kp_delta;
    int32_t diff_pos_ref;
    int32_t dout[3];        //output of difference

    int32_t kp_out;
    int32_t kd_out;
    int32_t spdr;

    int32_t spd_diff;
    int32_t spd_pu;
    int32_t kp_act;             //P control gain
    int32_t kp_lst;
    int16_t kp_cnt;
    int16_t kp_sw_flag;
    int16_t kp_sw_ex;

    
    

    struct
    {
        int16_t (*fp_pos_loop_module_init)(struct pos_ctrl *m_ctrl , void *m_curr,int16_t m_axis);
        int16_t (*fp_pos_loop_var_init)(struct pos_ctrl *m_ctrl , void *m_curr);
        int16_t (*fp_pos_close_loop)(struct pos_ctrl *m_ctrl , int32_t *m_posr,int32_t *m_posf,\
                                    int32_t *m_spdrff,int32_t *m_spdr);
		int16_t (*fp_pos_delta_feedback)(struct pos_ctrl *m_ctrl,void *m_cur,int32_t *m_posfb);
    }func;
    
}pos_ctrl_t;


/*-----------------------------[Electronic Gear Section]------------------------------*/

typedef enum pos_egear_sel
{
	ELE_EGEAR_FIRST  = 0,
	ELE_EGEAR_SECOND = 1,
	ELE_EGEAR_THIRD  = 2,

	ELE_EGEAR_RSVD	 = 0x8000, 
}pos_egear_sel_t;
//Egear = B/A
//pcmd_in * B/A = pcmd_out
typedef struct pos_egear_param
{
	pos_egear_sel_t  anu_sel;
	int32_t anu[3];	//Numerator three

	int32_t A;		//molecule 1<= A <= 2^30
	int32_t B;		//denominator 1<= B <= 2^30
	int32_t k1;		//Q0  Electronic gear gain: b/a top bit
	int32_t k2;		//Q31 Electronic gear gain: b/a low bit
	int32_t g1;		//Q0  Electronic gear gain: a/b top bit
	int32_t g2;		//Q31 Electronic gear gain: a/b low bit

}pos_egear_param_t;

typedef	struct	pos_egear_perra
{		
		
	int32_t	pfbkb;		//feedback	
	int32_t	pfbkrem;	//feedback remainder about electronic gear
	int32_t	per64[2];	//position error cache 
	int64_t perr64;     //position error cache 
	int32_t	per32s;		//position error pcmda - pfbkb (round-off)
	int32_t	per32a;		//abs(per32s)
	int32_t	per32sx;	//Round up
	int32_t	per32ax;	//abs(per32ax)
	int32_t	per32mx;	//round-up  and 0 if per32s == 0
		
}pos_egear_perra_t;

typedef struct pos_egear
{

	pos_egear_param_t param;

	int32_t pcmda;		// delta position command in source side
	int32_t pcmdb;		// delta position command in second side

	int32_t vcmda;		// delta velocity command in source side
	int32_t vcmdb;		// delta velocity command in second side

	int32_t plsin;		//pulse in
	int32_t plsout;		//pulse out

	int32_t vfbin;		//vel feedback in
	int32_t vfbout;		//vel feedback out
	
	int32_t vcmd_rem;	//Velocity command remainder about electronic gear
	int32_t pcmd_rem;	//Position command remainder about electronic gear
	int32_t pls_rem;	//Inverse transform remainder about electronic gear
	int32_t vfb_rem;	//Inverse transform remainder about electronic gear
		
	int32_t perrb;		//
	int32_t perb64[2];

	pos_egear_perra_t perra;

	struct
	{
		int16_t (*fp_egear_init)(struct pos_egear *m_egear,void *m_obj,int16_t m_axis);
		int16_t (*fp_egear_var_init)(struct pos_egear *m_egear);
		int16_t (*fp_pcmd_egear)(struct pos_egear *m_egear,int32_t *m_pcmda,int32_t *m_pcmdb);
		int16_t (*fp_vcmd_egear)(struct pos_egear *m_egear,int32_t *m_vcmda,int32_t *m_vcmdb);
		int16_t (*fp_vfb_rvscnv)(struct pos_egear *m_egear,int32_t *m_vfbin,int32_t *m_vfbout);
		int16_t (*fp_egear_rvscnv)(struct pos_egear *m_egear,int32_t *m_plsin,int32_t *m_plsout);
		int16_t (*fp_egear_perrocala)(struct pos_egear *m_egear,int32_t *m_pcmda,int32_t *m_pfbka);
		int16_t (*fp_egear_perrocalx)(struct pos_egear *m_egear,int32_t *m_pcmdx,int32_t *m_pfbkx);
	}func;

}pos_egear_t;




/*----------------------------[Feedforward Control Section]----------------------------*/
int16_t pos_ffd_module_init(struct ffdctrl *m_ffd,void *m_pos,void *m_curr,int16_t m_axis);
int16_t pos_ffd_var_init(struct ffdctrl *m_ffd);
int16_t pos_ffd_ctrl(struct ffdctrl *m_ffd,\
                            int32_t *m_dpos ,int32_t *m_vcmd,\
                            int32_t *m_spdff,int32_t *m_trqff);

/*-----------------------------[POSITION CONTROL SECTION]------------------------------*/

int16_t pos_loop_module_init(struct pos_ctrl *m_ctrl , void *m_curr,int16_t m_axis);
int16_t pos_loop_var_init(struct pos_ctrl *m_ctrl , void *m_curr);
int16_t pos_close_loop(struct pos_ctrl *m_ctrl , int32_t *m_posr,int32_t *m_posf,\
                                    int32_t *m_spdrff,int32_t *m_spdr);
int16_t pos_delta_feedback(struct pos_ctrl *m_ctrl,void *m_cur,int32_t *m_posfb);

/*-----------------------------[Electronic Gear Section]------------------------------*/
int16_t pos_egear_init(struct pos_egear *m_egear,void *m_obj,int16_t m_axis);
int16_t pos_egear_param_cal(struct pos_egear *m_egear);
int16_t pos_egear_var_init(struct pos_egear *m_egear);
int16_t pos_pcmd_egear(struct pos_egear *m_egear,int32_t *m_pcmda,int32_t *m_pcmdb);
int16_t pos_vcmd_egear(struct pos_egear *m_egear,int32_t *m_vcmda,int32_t *m_vcmdb);
int16_t pos_vfb_rvscnv(struct pos_egear *m_egear,int32_t *m_vfbin,int32_t *m_vfbout);
int16_t pos_egear_rvscnv(struct pos_egear *m_egear,int32_t *m_plsin,int32_t *m_plsout);
int16_t pos_egear_perrocala(struct pos_egear *m_egear,int32_t *m_pcmda,int32_t *m_pfbka);
int16_t pos_egear_perrocalx(struct pos_egear *m_egear,int32_t *m_pcmdx,int32_t *m_pfbkx);


#ifdef __cplusplus
}
#endif // DEBUG

#endif // !__EX_CONTROL_KERNEL