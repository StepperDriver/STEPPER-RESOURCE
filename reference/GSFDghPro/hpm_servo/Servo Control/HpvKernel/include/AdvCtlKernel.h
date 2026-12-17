//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system advanced control algorithm     				//
//	file				:	AdvCtlKernel.h  											//
//	Description			:	use for SERVO system advanced control algorithm design	    //
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2019/11/29	|	googoltech		|		2020 - 2030			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef     __ADVCTLKERNEL_H__
#define     __ADVCTLKERNEL_H__


//-------------------------------------------------------------------------------------
//					   		sequence module mask option
//-------------------------------------------------------------------------------------
typedef struct	gty_mask_bits
{
    Uint16		YAW     : 1;                                                                        // yaw controller enalbe bit | 1/mask yaw controller, 0/enable
    Uint16      MECDIR  : 1;                                                                        // master encoder error correct direction | 0/positive direction, 1/negative direction
    Uint16      SECDIR  : 1;                                                                        // slave encoder error correct direction | 0/positive direction, 1/negative direction
    Uint16      VELSEL  : 1;                                                                        // gantry control velocity select | 0/position difference, 1/motor speed calculate

    Uint16      ENDENC  : 1;                                                                        // gantry control end encoder mode | 0/with master&slave two end encoder | 1/only with master end encoder

    Uint16		rsvd	: 11;                                                                       // rsvd
}GTY_mask_bits;


typedef	union
{
    Uint16					all;
    GTY_mask_bits			bit;
}tGtyMaskFlag;


//-------------------------------------------------------------------------------------
//							GANTRY CONTROL PARAMETER DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	gty_ctl_prm
{
// parameter define for gantry control
    tGtyMaskFlag            mask_flag;                                                              // gantry controller mask flag
// yaw controller parameter define
    int16                   yaw_vel_abs_rat;                                                        // the absolute limit rate of abs velocity reference | [Q12]
    int16                   yaw_tqr_abs_rat;                                                        // the absolute limit rate of abs torque reference | [Q12]

    int32                   kdpos_to_spd;                                                           // transfor coefficient from delta position to speed
//-------------------------------------------------------------------------------------
    int32                   yaw_po_ulim;                                                            // position control output upper limit of yaw controller
    int32                   yaw_po_llim;                                                            // position control output lower limit of yaw controller

    int32                   yaw_vo_ulim;                                                            // velocity control output upper limit of yaw controller
    int32                   yaw_vo_llim;                                                            // velocity control output lower limit of yaw controller
    int32                   yaw_vi_ulim;                                                            // velocity control integral output upper limit of yaw controller
    int32                   yaw_vi_llim;                                                            // velocity control integral output lower limit of yaw controller
//-------------------------------------------------------------------------------------
    tDrvInsCtlW             slv_ctl_word;                                                           // the slave control word for gantry slave axis control
    tDrvInsStsW             slv_sts_word;                                                           // slave status state of gantry slave axis
//-------------------------------------------------------------------------------------
}GTY_CTL_PRM;



//-------------------------------------------------------------------------------------
//							GANTRY CONTROL MODULE DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	gty_ctl
{
// parameter define for gantry control
    GTY_CTL_PRM            prm;
// variable define for gantry control
    int32                  cent_spd;                                                                // speed of center of mass
    int32                  yaw_spd;                                                                 // speed of yaw
// variable define for center control
    int32                  cent_pos_err;                                                            // the control error of center of mass
// varialbe define for yaw angle control
    int32                  yaw_pos_err;                                                             // yaw angle error
    int32                  yaw_xwkp;                                                                // position proportional output
    int32                  yaw_spdr;                                                                // velocity reference
    int32                  yaw_spd_err;                                                             // yaw velicity control error

    int32                  yaw_iu[2];                                                               // intergal state variable
    int32                  yaw_xwkv;                                                                // yaw velocity controller proportional output
    int32                  yaw_xwki;                                                                // yaw velocity controller intergnal output
    int32                  yaw_tqr;                                                                 // yaw controller torque output
// slave position relevant
    int32                  slv_pos;                                                                 // slave position
    int32                  slv_pos_lst;                                                             // the last slave position
    int32                  delta_slv_pos;                                                           // the delta slave position
// control output variable
    int32                  tqrm;                                                                    // the master torque output
    int32                  tqrs;                                                                    // the slave torque output
// accumulate variable define
    int64                  acc_pos_mst;                                                             // the accmulate positon of master axis
    int64                  acc_pos_slv;                                                             // the accmulate position of slave axis
// velocity variable define
    int32                  mst_spd;                                                                 // master motor speed | unit[Nos\2^24]
    int32                  slv_spd;                                                                 // slave motor speed | unit[Nos\2^24]
}GTY_CTL;




int16	KpiInitGantryCtlModule(GTY_CTL * m_ctl, void * v_obj, int16 n_axis);                        // initialize position loop module
int16	KpiInitGantryCtlVar(GTY_CTL * m_ctl, void * v_obj);                                         // initialize position loop variable
int16	KpiGantryCloseLoopCtrl(GTY_CTL * m_ctl, void * v_obj, int32 * dpcmd, int32 * dpfbm, \
                            int32 * dpfbs, int32 * spdr_pre, int32 * m_tqrp, \
                               int32 * m_tqrm, int32 * m_tqrs);                                     // position close loop control


int16   KpiGetGantrySlavePos(GTY_CTL * m_ctl, void * v_obj, int32 * dpfs);                          // get gantry slave axis encoder position
int16   KpiGantrySlaveCmdStsUpd(GTY_CTL * m_ctl);




typedef struct	enco_mask_bits
{
    Uint16		ABZ     : 1;                                                                        // abz output enable bit | 1/enable.0/disable
    Uint16		GEAR	: 1;                                                                        // gear enable bit | 1/enalbe, 0/disable
    Uint16      DIR     : 1;                                                                        // encoder feedback direction | 0/positive direction ,1/negative direction

    Uint16      rsvd    : 13;                                                                       // reserve bits
}ENCO_MASK_BITS;


typedef	union
{
    Uint16					all;
    ENCO_MASK_BITS			bit;
}tEncOutMaskFlag;




typedef struct	enc_out_bits
{
    Uint32		EDGCNT      : 16;                                                                   // edg count variable
    Uint32		PDCNT       : 16;                                                                   // position difference count variable
}ENC_OUT_BITS;


typedef	union
{
    Uint32					all;
    ENC_OUT_BITS			bit;
}tEncOutData;


//-------------------------------------------------------------------------------------
//					   		encoder output module
//-------------------------------------------------------------------------------------
typedef		struct	enc_out_prm
{
// parameter define for encoder output module
    tEncOutMaskFlag     mask_flag;

    int32               a;                                                                          // electronic gear A
    int32               b;                                                                          // electronic gear B
    int32               k1;                                                                         // Electronic gear gain: b/a top bit
    int32               k2;                                                                         // Electronic gear gain: b/a low bit
//-------------------------------------------------------------------------------------
}ENC_OUT_PRM;


typedef		struct	enc_out
{
    ENC_OUT_PRM         prm;
// electronic gear module variable define
    int32               pcmda;                                                                      // delta position command in source side
    int32               pcmdb;                                                                      // delta position command in second side
    int32               pcmd_rem;                                                                   // Position command remainder about electronic gear

    int32               enc_cnt_out;                                                                // encoder count output
    int64               enc_cnt_in;                                                                 // encoder count output

    int32               delta_enc_in;                                                               // delta encoder input
    int32               delta_enc_out;                                                              // delta encoder output

    tEncOutData         enc_out_data;                                                               // encoder output data
}ENC_OUT;


int16   KpiInitEncOutputElecGearModule(ENC_OUT * m_enco, int16 n_axis);                             // encoder output module initialization
int16   KpiInitEncOutputElecGearVar(ENC_OUT * m_enco);                                              // initialize encoder output variable
int16   KpiEncOutputElecGear(ENC_OUT * m_gear, int32 * pcmda, int32 * pcmdb);                       // encoder electronic gear

int16   KpiEncOutputCalculate(ENC_OUT * m_enco, int64 * m_enc_in, int32 * m_enc_out);               // encoder output calculate

//#####################################################################################
// PRESSURE CLOSE CONTROL MODULE
//#####################################################################################

typedef struct	pre_mask_bits
{
    Uint16		RMP     : 1;                                                                        // pressure control module ramp masks bit | 0/enable,1/mask
    Uint16		LPF     : 1;                                                                        // low pass filter mask bit | 0/enalbe, 1/mask
    Uint16      DIR     : 1;                                                                        // direction of pressure command | 0/positive direction, 1/negative  direction
    Uint16      KPQ15   : 1;                                                                        // proportional coefficient select | 0/Q10, 1/Q15

    Uint16      KGSW    : 1;                                                                        // global gain switch enable bit | 0/disable, 1/enable
    Uint16      rsvd    : 11;                                                                       // reserve bits
}PRE_MASK_BITS;


typedef	union
{
    Uint16					all;
    PRE_MASK_BITS			bit;
}tPreCtlMaskFlag;



//-------------------------------------------------------------------------------------
//                          pressure control module parameter define
//-------------------------------------------------------------------------------------
typedef     struct pre_ctl_prm
{
    tPreCtlMaskFlag     mask_flag;                                                                  // mask flag of pressure control module
    Uint16              abs_lim_rat;                                                                // absolute limit rate of pressure loop output | unit[Q12]

    int32               kpp;                                                                        // proportional coefficient of pressure control | unit[Q10]
    int32               kip;                                                                        // intergral coefficient of pressure control | unit[Q24]
    int32               klpf_pre_ref;                                                               // low pass filter coefficient of pressure reference
    int32               tf_rmp;                                                                     // total ramp time | unit [ms]

    int32               po_ulim;                                                                    // pressure control output upper limit of proportional coefficient
    int32               po_llim;                                                                    // pressure control output lower limit of proportional coefficient

    int64               pi_ulim;                                                                    // pressure control output upper limit of intergral coefficient
    int64               pi_llim;                                                                    // pressure control output lower limit of intergral coefficient

    int32               delt_rmp;                                                                   // ramp step
    int32               kpp_lst;                                                                    // the last kpp parameter
//-------------------------------------------------------------------------------------
// differential control parameter define
    int32               kdp;                                                                        // differential coefficient for pressure control | unit[Q15]
    int32               klpf_dpo;                                                                   // low pass filter coefficient for pressure control differential output | unit[Q24]
//-------------------------------------------------------------------------------------
// global gain parameter define
    int32               kg_fst;                                                                     // the first global gain coefficient | unit[Q20]
    int32               kg_sec;                                                                     // the second global gain coefficient | unit[Q20]

    int16               kg_sw_tim;                                                                  // pressure control grobal gain parameter switch times | unit [velocity loop scan period]
    int32               kg_sw_perr_ulim;                                                            // pressure control grobal gain parameter switch upper pressure error limit | 2^24/pre max
    int32               kg_sw_perr_llim;                                                            // pressure control grobal gain parameter switch lower pressure error limit | 2^24/pre max
//-------------------------------------------------------------------------------------
}PRE_CTL_PRM;


//-------------------------------------------------------------------------------------
//                          pressure control module define
//-------------------------------------------------------------------------------------
typedef		struct	pre_ctl
{
// parameter define for gantry control
    PRE_CTL_PRM         prm;
// variable define for pressure control
    int32               pre_ref;                                                                    // reference of pressure
    int32               pre_fb;                                                                     // feeedback of pressure
    int32               pre_err;                                                                    // error of pressure control

    int32               po_x;                                                                       // output of proportional part
    int64               pi_x;                                                                       // output of integral part
    int32               pre_ctl_out;                                                                // output of pressure control

    int32               pre_cmd;                                                                    // pressure command value
    int32               pre_cmd_rmp;                                                                // pressure command ramp output value
    int32               pre_cmd_lpf;                                                                // pressure command low pass filter output value
//-------------------------------------------------------------------------------------
// differential control variable define
    int32               pd_x;                                                                       // output of differential control part
    int32               pre_err_lst;                                                                // the last pressure error
    int32               dpre_err;                                                                   // delta pressure error

    int32               pre_err_rt;                                                                 // the real time pressure error

    int32               kg_cmd;                                                                     // the kg command | unit[Q20]
    int32               kg_rt;                                                                      // the kg real time value | unit[Q20]
    int32               kg_deta;                                                                    // the delta gain value | unit[Q20]
}PRE_CTL;

// pressure control function interface define
int16   KpiInitPreLoopModule(PRE_CTL * m_ctl, int16 n_axis);                                        // initialization of pressure loop module
int16   KpiInitPreLoopVar(PRE_CTL * m_ctl, void * m_curr);                                          // initialization of pressure loop variable
int16   KpiPreCloseLoopCtl(PRE_CTL * m_ctl, int32 * m_pref, int32 * m_pfb, int32 * m_spdr);         // pressure loop control




#endif

////////////////////////////////////////////////////////////// no more ////////////////////////////////////////////////////////////
