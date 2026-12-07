#ifndef __CUR_CONTROL_KERNEL_H
#define __CUR_CONTROL_KERNEL_H

#ifdef __cplusplus
extern "C" {
#endif // DEBUG

#include "misc_basic.h"
#include "cur_motor_params.h"
#include "aux_hardware.h"

/*----------------------[current PI controller section]--------------------------------*/

typedef struct cur_ctrl_param
{

//flag for delay link compensation-------------------------------------------------------
    uint16_t delay_cop;           //1: compensation 0 :no
    //beta = omega * Td
    //factor = beta * (sqrt(sin(beta)^2 + 1) -sin(beta))
    int32_t factor;             //  compensation factor           
//current controller module parameters---------------------------------------------------
    int32_t Ti_d;               //d(M) axis intergral time constant [unit: us]
    int32_t Ti_q;               //q(T) axis intergral time constant [unit: us]
    int16_t fbw_d;              //d(M) axis band width              [unit: Hz]
    int16_t fbw_q;              //q(T) axis band width              [unit: Hz]

    int16_t kp_d;               //kp of d axis PI controller        [unit: Q9]
    int16_t kp_q;               //kp of q axis PI controller        [unit: Q9]
    int16_t ki_d;               //ki of d axis PI controller        [unit: Q13]
    int16_t ki_q;               //ki of q axis PI controller        [unit: Q13]

    int32_t ulim_ki_d;          // d axis integral upper limit
    int32_t llim_ki_d;          // d axis integral lower limit
    int32_t ulim_ki_q;          // q axis integral upper limit
    int32_t llim_ki_q;          // q axis integral lower limit

    int16_t ulim_do;            // d axis control output upper limit
    int16_t llim_do;            // d axis control output lower limit
    int16_t ulim_qo;            // q axis control output upper limit
    int16_t llim_qo;            // q axis control output lower limit

}cur_ctrl_param_t;

typedef struct cur_ctrl
{
//current control loop module parameters--------------------------------------------------------

    cur_ctrl_param_t param;

//current control loop module variable----------------------------------------------------------

    int16_t id_fed;               // d axis current feedback
    int16_t iq_fed;               // q axis current feedback
    int16_t id_ref;               // d axis current reference
    int16_t iq_ref;               // q axis current reference
    int16_t ud;                   // d axis voltage output gothrough low pass filter
    int16_t uq;                   // q axis voltage output gothrough low pass filter
    

    int32_t d_kpout;              // d axis proportional output
    int32_t q_kpout;              // q axis proportional output
    reg32_t d_intgl;              // d axis integral output
    reg32_t q_intgl;              // q axis integral output


//function pointer------------------------------------------------------------------------------

    struct{

        int16_t (*fp_curctl_module_init)(struct cur_ctrl *m_ctrl ,\
                                        motor_params_t *m_mot ,void *m_curr,\
                                        int16_t m_axis);

        int16_t (*fp_curctl_vars_init)(struct cur_ctrl *m_ctrl);

        int16_t (*fp_curctl_close_loop)(struct cur_ctrl *m_ctrl ,\
                            int16_t *m_id , int16_t *m_iq ,\
                            int16_t *m_idr, int16_t *m_iqr,\
                            int16_t *m_udc , int16_t *m_uqc,\
                            int16_t *m_ud , int16_t *m_uq);

    }func;

}cur_ctrl_t;



/*-------------------------[reference frame transform]---------------------------------*/

typedef struct dq_trans_param
{

    uint16_t Kc;        //transformation coefficient [unit:Q13]

}dq_trans_param_t;

typedef struct dq_trans
{
//coefficient------------------------------------------------------------------
    dq_trans_param_t param;

//variable---------------------------------------------------------------------

    uint16_t mech_phase;        //mechanical angle  || stator
    uint16_t elec_phase;        //electrical angle
    
    int16_t sin_phase;          //sin(phase)
    int16_t cos_phase;          //cos(phase)
    
    int16_t sin_phase2;         //sin(phase + pi * 2 / 3)
    int16_t cos_phase2;         //cos(phase + pi * 2 / 3)
    
    int16_t sin_phase4;         //sin(phase - pi * 2 / 3) or  sin(phase + pi * 4 / 3)
    int16_t cos_phase4;         //cos(phase - pi * 2 / 3) or  cos(phase + pi * 4 / 3)

//function-------------------------------------------------------------------------------------------
    struct
    {

        int16_t (*fp_dq_trans_module_init)(struct dq_trans *m_trans , int16_t m_axis);

        int16_t (*fp_uvw_trans_dq)(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_d , int16_t *m_q);

        int16_t (*fp_dq_trans_uvw)(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_d , int16_t *m_q);

        int16_t (*fp_uvw_trans_alpbeta)(struct dq_trans *m_trans ,\
                                     int16_t *m_u , int16_t *m_v , int16_t *m_w ,\
                                     int16_t *m_alpha , int16_t *m_beta);

        int16_t (*fp_alpbeta_trans_uvw)(struct dq_trans *m_trans ,\
                                    int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                                    int16_t *m_alpha , int16_t *m_beta);

        int16_t (*fp_alpbeta_trans_dq)(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                    int16_t *m_alpha ,int16_t *m_beta ,\
                                    int16_t *m_d , int16_t *m_q);

        int16_t (*fp_dq_trans_alpbeta)(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                    int16_t *m_alpha ,int16_t *m_beta ,\
                                    int16_t *m_d , int16_t *m_q);
    }func;

    
}dq_trans_t;


/*------------------------[Non-interference compensator]-------------------------------*/

typedef union dcp_cop_mask
{
//current selection flag-----------------------------------------------------------------

    uint16_t all;       //true: current commond false: current feedback

    struct 
    {
        
        uint16_t CUR_SEL : 1;    //0:idq_feedback  1:idq_reference
        uint16_t EQU_SEL : 1;    //0:complement the voltage equation 1:no complement
        uint16_t RSVD    : 14;    //reserved

    }bit;
    

}dcp_cop_mask_t;

typedef struct dcp_cop_param
{
	dcp_cop_mask_t mask_flag;
    uint16_t Tfil;             //filter coefficient [Q14] Ts / (Ts+ Tf)
	
}dcp_cop_param_t;

typedef struct dcp_cop
{
//decoupling compensation parameters-----------------------------------------------------  
    dcp_cop_param_t param;
//decoupling compensation variable-------------------------------------------------------

    int16_t vd_we;      //we *Ls *iq
    int16_t vq_we;      //we *Ls *id

    int16_t v_flux;     //We *flux

    int16_t vd_r;       //R *Id
    int16_t vq_r;       //R *Iq

    int16_t vd_l;       //Ld * di/dt
    int16_t vq_l;       //Lq * di/dt

    reg32_t id_fil;     //Lowpass Id
    reg32_t iq_fil;     //Lowpass Iq
    int16_t id_pre;     //Lowpass Id previous
    int16_t iq_pre;     //Lowpass Iq previous

//function-------------------------------------------------------------------------------
    struct
    {
        
        int16_t(*fp_decoup_voltage_comp_init)(struct dcp_cop *m_dcop , int16_t m_axis);
        int16_t(*fp_decoup_voltage_var_init)(struct dcp_cop *m_dcop);
        int16_t(*fp_decoup_voltage_comp)(struct dcp_cop *m_dcop ,motor_params_t* m_mot ,\
                                        cur_ctrl_t *m_curctl ,resv_enc_t *m_resv ,\
                                        int16_t *m_udc ,int16_t *m_uqc);

    }func;

}dcp_cop_t;


/*----------------------[Space-Vector-Pules-Width-Modulation]--------------------------*/

typedef union svpwm_mask_flag
{
    uint16_t all;
    struct 
    {
        uint16_t PWM_TYPE : 1;        //1:svpwm   0:dpwm
        uint16_t CNT_TYPE : 1;        //1:up-down 0:down-up
        uint16_t RSVD     : 6;        //reserved
    }bit;
    
}svpwm_mask_flag_t;


//TAG:pay attention to the cnt UP, the turn-on time up
typedef struct svpwm_param
{

	svpwm_mask_flag_t mask_flag;

    uint32_t ksvpwm;            //Wave coefficient sqrt(3)*Ubase    [unit: Q10]

    uint16_t dead_time;         //dead time of pwm [unit :count]
    uint16_t svpwm_clk;         //the clock frequency of pwm module [unit: MHz]
    uint16_t svpwm_fre;         //the frequency of pwm carrier wave [unit: KHz]
    uint32_t svpwm_cnt;         //100% duty --> carrier wave count (up and down)
    uint32_t svpwm_cnt_half;    //50%  duty --> count


    int16_t  vol_ulim;          //upper limit of over voltage modulate
    int16_t  vol_llim;          //low limit of over voltage modulate

    uint32_t  svpwm_ulim;        //upper limit of SVPWM output
    uint32_t  svpwm_llim;        //lower limit of SVPWM output


}svpwm_param_t;


typedef struct svpwm
{
//Space-Vector-PWM parameters------------------------------------------------------------  
    svpwm_param_t param;
 
//Space-Vector-PWM variable--------------------------------------------------------------  
    
    uint8_t sec_num;            //the sector number
    uint32_t ta;                //the duty for a axis --> compare count
    uint32_t tb;                //the duty for b axis --> compare count
    uint32_t tc;                //the duty for c axis --> compare count

	int16_t v_alpha;			//voltage alpha phase
	int16_t v_beta;				//voltage beta phase

//Space-Vector-PWM Function--------------------------------------------------------------  
    struct 
    {
        int16_t (*fp_svpwm_module_init)(struct svpwm *m_svpwm,motor_params_t *m_mot,\
                                        driver_output_t* m_drv, int16_t m_axis);
        int16_t (*fp_svpwm_var_init)(struct svpwm *m_svpwm);
        int16_t (*fp_svpwm)(struct svpwm *m_svpwm,dq_trans_t *m_trans,int16_t*m_vbus,\
                            int16_t *m_ud , int16_t *m_uq);
    }func;
    

}svpwm_t;


/*------------------------[dead-time voltage compensation]-----------------------------*/
typedef struct dead_zone_param
{

    uint16_t i_sw;          //presentage of current select [unit:%]
    uint16_t i_sp;          //the presentage of trapezoidal slope   [unit:0.1%]

    uint16_t od_lvl;        //the current switch level abs [15000->Imax]
    uint32_t slope;         //the trapezoidal slope
    uint32_t comp;          //on delay compensation

    uint32_t dt_ulim;        // duty time upper limit
    uint32_t dt_llim;        // duty time low limit

}dead_zone_param_t;

typedef struct dead_zone_cmp
{
//parameters-----------------------------------------------------------------------------
    dead_zone_param_t param;

//variables------------------------------------------------------------------------------

    int32_t dcu;    // u bridge dead zone compensation value
    int32_t dcv;    // v bridge dead zone compensation value
    int32_t dcw;    // w bridge dead zone compensation value

	////FIXME:
	uint32_t d_ta;
	uint32_t d_tb;
	uint32_t d_tc;

//Function-------------------------------------------------------------------------------
    struct
    {

        int16_t (*fp_dead_zone_module_init)(struct dead_zone_cmp *m_dead,\
                                            svpwm_t *m_svpwm , int16_t m_axis);
        
        int16_t (*fp_dead_zone_comp)(struct dead_zone_cmp *m_dead,\
                                    dq_trans_t *m_tran ,svpwm_t *m_svpwm,\
                                    cur_ctrl_t*m_ctrl, adc_measure_t *m_adc,\
                                    uint32_t *m_da,uint32_t *m_db,uint32_t *m_dc);      
        
    }func;
    
  
}dead_zone_cmp_t;

/*-----------------------[current reference low pass filter]---------------------------*/
typedef union idqr_filter_mask_flag
{
    uint16_t all;
    struct
    {
        uint16_t DLPF : 1;
        uint16_t QLPF : 1;

        uint16_t RSVD : 14;
    }bit;

}idqr_filter_mask_flag_t;

typedef struct idqr_filter_param
{
    idqr_filter_mask_flag_t maskflag;
    int16_t tfd;        //low pass filter time constant | unit[us]
    int16_t tfq;        //low pass filter time constant | unit[us]

    int16_t kfd;        //low pass filter coefficient   | unit[Q14]  
    int16_t kfq;        //low pass filter coefficient   | unit[Q14]  
}idqr_filter_param_t;

typedef struct idqr_filter
{
//parameters-----------------------------------------------------------------------------
    idqr_filter_param_t param;

//variables------------------------------------------------------------------------------

    reg32_t dout;
    reg32_t qout;

	int16_t id_in;	//d axis current command input
	int16_t iq_in;	//q axis current command input

	int16_t id_out;	//d axis current command output
	int16_t iq_out;	//q axis current command output

//function-------------------------------------------------------------------------------
    struct
    {
        int16_t (*fp_dqr_filter_module_init)(struct idqr_filter *m_filter ,\
                                            motor_params_t *m_mot , int16_t m_axis);
        int16_t (*fp_dqr_filter_var_init)(struct idqr_filter *m_filter);
        int16_t (*fp_dqr_filter)(struct idqr_filter *m_filter,\
                                int16_t *m_din , int16_t *m_qin,\
                                int16_t *m_dout , int16_t *m_qout);
    }func;
    

}idqr_filter_t;


/*-------------------------------[Field-Weakening]-------------------------------------*/
//voltage
typedef struct fw_cmp_param
{
    int16_t kv;         //field-weakening band width [Hz]
    int16_t tv;        //field-weakening intergral time constant [unit: us]

	int16_t	fwo_ulim;   //field-weakening compensation output upper limit	0
	int16_t	fwo_llim;   //field-weakening compensation output low limit	-flux/Ld

    int32_t	fwi_ulim;   //field-weakening compensation	integrate upper limit
    int32_t	fwi_llim;   //field-weakening compensation integrate low limit

	
	int16_t	v_sat;      //saturate voltage vector reference Vdc/sqrt(3)/Vmax_mot * 16384 *[fac-->0.95]
    int16_t v_fac;      //1/(Vmax * sqrt3) Q14
    
    int16_t klpf;       //d and q axis voltage low pass filter coefficient|	unit[Q15]
    int16_t kl_iqr;     // low pass filter for iq reference limit         | unit[Q15]
    
	
	int32_t kpb;        //PI control Kp before div wm
    int32_t kib;        //PI control Ki before div wm

}fw_cmp_param_t;

typedef struct fw_cmp
{
    fw_cmp_param_t param;
    
    int32_t kp;             //PI control Kp after div wm
    int32_t ki;             //PI control Ki after div wm

    reg32_t ud;             //d axis voltage temporary
	reg32_t uq;             //q axis voltage temporary

    int16_t v_max;          //the max voltage can give [0 16384]
    int16_t v_root;         //square root of vmax^2 - vd^2

    int16_t verr;          // the voltage error 
    int32_t kpout;          //proportional output
    reg32_t kiout;          //integral output

    int16_t idc;            //Id output [15000 -> Imax]

    int16_t	iqr_max;        // maximum value of q axis current limit
    reg32_t	iqc_tmp;        // integral maximum value of d axis current limit
    int16_t iqr_max_out;    // maximum value of q axis current limit after low pass filter

    struct
	{

		int16_t (*fp_fw_cmp_module_init)(struct fw_cmp *m_fwk,motor_params_t *m_mot,int16_t m_axis);
		int16_t (*fp_fw_cmp_var_reset)(struct fw_cmp *m_fwk);
		int16_t (*fp_fw_cmp_control)(struct fw_cmp *m_fwk,int32_t* m_spd,int16_t*m_vbus,\
                                        int16_t *m_ud,int16_t *m_uq,int16_t *m_idr,int16_t *m_iqr);

	}func;

}fw_cmp_t;


/*-------------------------------[Current observer]------------------------------------*/

typedef struct cur_obs_param
{
    
	int16_t TsPerL;         //Q8
	int16_t Gobs;           //Q8
	int16_t RLTs;           //Q8
	int16_t FilObsGain;     //Q14
    int16_t Gain;           //Q0

}cur_ob_param_t;

typedef struct cur_obs
{
    
    cur_ob_param_t param;

    int16_t id_in;
    int16_t id_obs;
    reg32_t idobs_lpf;
    reg32_t idobs_hpf;
    int16_t idobs_fre;
    int16_t id_out;

    int16_t iq_in;
    int16_t iq_obs;
    reg32_t iqobs_lpf;
    reg32_t iqobs_hpf;
    int16_t iqobs_fre;
    int16_t iq_out;

    struct
    {
        int16_t(*fp_cur_obs_module_init)(struct cur_obs *m_obs,cur_ctrl_t *m_ctrl,\
                                            motor_params_t *m_mot,int16_t m_axis);
        int16_t(*fp_cur_obs_var_reset)(struct cur_obs *m_obs);

        int16_t(*fp_cur_observer)(struct cur_obs *m_obs,int16_t*m_ud,int16_t*m_uq,\
                                            int16_t*m_id,int16_t*m_iq);

    }func;

}cur_obs_t;


/*------------------------[CURRENT CONTROL FUNCITON DECALRE]---------------------------*/

int16_t curctl_module_init(struct cur_ctrl *m_ctrl ,\
                                        motor_params_t *m_mot ,void *m_curr,\
                                        int16_t m_axis);

int16_t curctl_vars_init(struct cur_ctrl *m_ctrl);

int16_t curctl_close_loop(struct cur_ctrl *m_ctrl ,\
                            int16_t *m_id , int16_t *m_iq ,\
                            int16_t *m_idr, int16_t *m_iqr,\
                            int16_t *m_udc , int16_t *m_uqc,\
                            int16_t *m_ud , int16_t *m_uq);


/*------------------[REFERENCE FRAME TRANSFORM FUNCITON DECALRE]-----------------------*/
int16_t dq_trans_module_init(struct dq_trans *m_trans , int16_t m_axis);

int16_t uvw_trans_dq(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_d , int16_t *m_q);

int16_t dq_trans_uvw(struct dq_trans *m_trans , uint16_t * m_phase ,\
                            int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                            int16_t *m_d , int16_t *m_q);

int16_t uvw_trans_alpbeta(struct dq_trans *m_trans ,\
                                int16_t *m_u , int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_alpha , int16_t *m_beta);

int16_t alpbeta_trans_uvw(struct dq_trans *m_trans ,\
                                int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_alpha , int16_t *m_beta);

int16_t alpbeta_trans_dq(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_alpha ,int16_t *m_beta ,\
                                int16_t *m_d , int16_t *m_q);

int16_t dq_trans_alpbeta(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_alpha ,int16_t *m_beta ,\
                                int16_t *m_d , int16_t *m_q);


/*--------------[VOLTAGE NON-INTERFERENCE COMPENsator FUNCITON DECALRE]-----------------*/

int16_t decoup_voltage_comp_init(struct dcp_cop *m_dcop , int16_t m_axis);
int16_t decoup_voltage_var_init(struct dcp_cop *m_dcop);
int16_t decoup_voltage_comp(struct dcp_cop *m_dcop ,motor_params_t* m_mot ,\
                                        cur_ctrl_t *m_curctl ,resv_enc_t *m_resv ,\
                                        int16_t *m_udc ,int16_t *m_uqc);

/*----------------------[SPACE VECTORY PULES WIDTH MODULATION]--------------------------*/

int16_t svpwm_module_init(struct svpwm *m_svpwm,motor_params_t *m_mot,\
                        driver_output_t* m_drv, int16_t m_axis);
int16_t svpwm_var_init(struct svpwm *m_svpwm);
int16_t svpwm(struct svpwm *m_svpwm,dq_trans_t *m_trans,int16_t*m_vbus,\
                            int16_t *m_ud , int16_t *m_uq);



/*-------------------------[DEAD-TIME VOLTAGE COMPENSATION]----------------------------*/

int16_t dead_zone_module_init(struct dead_zone_cmp *m_dead,\
                                            svpwm_t *m_svpwm , int16_t m_axis);
        
int16_t dead_zone_comp(struct dead_zone_cmp *m_dead,\
                                    dq_trans_t *m_tran ,svpwm_t *m_svpwm,\
                                    cur_ctrl_t*m_ctrl, adc_measure_t *m_adc,\
                                    uint32_t *m_da,uint32_t *m_db,uint32_t *m_dc);      
   
/*-----------------------[CURRENT REFERENCE LOW PASS FILTER]---------------------------*/


int16_t dqr_filter_module_init(struct idqr_filter *m_filter ,\
                                            motor_params_t *m_mot , int16_t m_axis);
int16_t dqr_filter_var_init(struct idqr_filter *m_filter);
int16_t dqr_filter(struct idqr_filter *m_filter,\
                                int16_t *m_din , int16_t *m_qin,\
                                int16_t *m_dout , int16_t *m_qout);

/*----------------------------[FIELD WEAKENING CONTROL]--------------------------------*/
//new
int16_t fw_cmp_module_init(struct fw_cmp *m_fwk,motor_params_t *m_mot,int16_t m_axis);
int16_t fw_cmp_var_reset(struct fw_cmp *m_fwk);
int16_t fw_cmp_control(struct fw_cmp *m_fwk,int32_t* m_spd,int16_t*m_vbus,\
                                        int16_t *m_ud,int16_t *m_uq,int16_t *m_idr,int16_t *m_iqr);

/*-------------------------------[CURRENT ONSERVER]-------------------------------------*/
int16_t cur_obs_module_init(struct cur_obs *m_obs,cur_ctrl_t *m_ctrl,\
                                            motor_params_t *m_mot,int16_t m_axis);
int16_t cur_obs_var_reset(struct cur_obs *m_obs);
int16_t cur_observer(struct cur_obs *m_obs,int16_t*m_ud,int16_t*m_uq,\
                                            int16_t*m_id,int16_t*m_iq);

#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__CUR_CONTROL_KERNEL_H
