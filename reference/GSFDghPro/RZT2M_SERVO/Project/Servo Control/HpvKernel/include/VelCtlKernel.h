//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system Velocity control Kernel algorithm design		//
//	file				:	VelCtlKernel.h												//
//	Description			:	use for SERVO system Kernel servies							//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2016/02/25	|	googoltech		|		2016 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__VELCTLKERNEL_H__
#define		__VELCTLKERNEL_H__

typedef	enum
{
	KVI_FST				=	0,
	KVI_SEC				=	1,
	SEV_VEL_KVI_SEL		=	0x8000
}tVelKviSel;

// velocity control module mask parameter define
typedef struct	vel_ctl_opt_bits
{
    Uint16      KVISW       : 1;                                                        // kv&ki two stages switch condition select | 0/switch by vffd,1/switch by input sw flag
    Uint16      SWBYFORR    : 1;                                                        // kv&ki switch by speed feedback or speed reference | 0/feedback,1/reference
    Uint16		rsvd        : 14;                                                       // rsvd
}VEL_CTL_OPT_BITS;


typedef	union
{
    Uint16					all;
    VEL_CTL_OPT_BITS		bit;
}tVelCtlCfgOpt;


// Nolinear control module mask parameter define
typedef struct	nlc_mask_bits
{
    Uint16      ANTV    : 1;                                                            // anti-vibration function mask flag | 0/enable anti-vibration function, 1/mask anti-vibration function
    Uint16      KUSW    : 1;                                                            // ku two stages switch condition select | 0/switch by vffd,1/switch by input sw flag
    Uint16		rsvd	: 14;                                                           // rsvd
}NLC_MASK_BITS;


typedef	union
{
    Uint16					all;
    NLC_MASK_BITS			bit;
}tNlcMaskFlag;

// control parameter switch mode define
typedef	enum
{
    ONE_SECTION_PRM             =	0,
    TWO_SECTION_PRM				=	1,
    THREE_SECTION_PRM           =   2,
    REV_CTL_PRM_SW_MODE         =	0x8000
}tCtlPrmSwMode;


//-------------------------------------------------------------------------------------
//						VELOCITY CONTROL PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	vel_ctl_prm
{
// velocity control module parameter define	
    tVelKviSel      kvi_sel;                                                            // kv & ki parameter select
    int16           fn_fst_5;                                                           // velocity loop gain band width | unit[Hz]
    Uint16          ti_fst_5;                                                           // velocity loop integral time constant | unit[0.01ms]
    int16           fn_sec_5;                                                           // the second velocity loop gain bandwidth | unit[Hz]
    Uint16          ti_sec_5;                                                           // the second velocity loop integral time constant | unit[0.01ms]
    Uint16          ts;                                                                 // velocity loop sample times | unit[us]
// torque limit parameter define	
    int16           abs_rat_5;                                                          // max torque limit rate | unit[Q12]
    int16           pos_rat_5;                                                          // positive limit rate | unit[Q12]
    int16           neg_rat_5;                                                          // negative limit rate | unit[Q12]
// velocity control kv & ki parameter
    int32           kv_fst;                                                             // the first velocity loop proportional coefficient
    int32           ki_fst;                                                             // the first velocity loop integral coefficient
    int32           kv_sec;                                                             // the second velocity loop proportional coefficient
    int32           ki_sec;                                                             // the second velocity loop integral coefficient

    int32           kv;                                                                 // velocity loop proportional coefficient
    int32           ki;                                                                 // the second velocity loop integral coefficient
// actual limit parameter
    int32           vo_ulim;                                                            // velocity control output upper limit
    int32           vo_llim;                                                            // velocity control output lower limit
    int32           vi_ulim;                                                            // velocity control integral output upper limit
    int32           vi_llim;                                                            // velocity control integral output lower limit
// velocity control parameter smooth switch
    int16           kvi_sw_en;                                                          // velocity control loop PI parameter real time switch enable prm | 0/disable,1/two segment parameter switch,2/three segment parameter switch, 3/linear three segment parameter switch
    int16           kvi_sw_tim;                                                         // velocity control loop PI parameter switch times | unit [velocity loop scan period]
    int32           kvi_sw_spd_ulim;                                                    // velocity control loop PI parameter switch upper speed limit | 2^24/Nos
    int32           kvi_sw_spd_llim;                                                    // velocity control loop PI parameter switch lower speed limit | 2^24/Nos
// config option of velocity control
    tVelCtlCfgOpt   cfg_opt;                                                            // config option of velcoty control module
// three stage control parameter define
    int16           fn_thd_5;                                                           // the third velocity loop band width | unit[Hz]
    Uint16          ti_thd_5;                                                           // the third veloctiy loop integral time constant | unit[0.01ms]

    int32           kv_thd;                                                             // the third velocity loop proportional coefficient
    int32           ki_thd;                                                             // the third velocity loop integral coefficient
    int32           kvi_sw_dt_spd;                                                      // dead time speed interval for third stage speed switch | unit[2^24/Nos]
// no more
}VEL_CTL_PRM;


typedef		struct	vel_ctl
{
// velocity control module parameter define	
	VEL_CTL_PRM		prm;
// velocity control module variable define	
    int32			spd_fb;                                                             // motor speed feedback
    int32			spd_ref;                                                            // motor speed reference
	int32			spd_err;

	int32			iu[2];
	int32			xwkp;
	int32			xwki;
	int32			tqr;

    int32			kv_lst;                                                             // temper variable to storage the last kv parameter value
// kv and ki parameter switch variable
    int32			kv_deta;                                                            // kv switch delta value
    int32			ki_deta;                                                            // ki switch delta value
    int32			kv_cmd;                                                             // kv switch command value
    int32			ki_cmd;                                                             // ki switch command value

    int16           kvi_sw_flag;                                                        // flag for kv&ki switch | 0/the first group parameter, 1/the second group parameter

    int16           iqr_abs;                                                            // absolute value of q axis current for velocity limit function
// velocity control function pointer declare
	int16	(* pfInitVelLoopModule)(struct vel_ctl * m_ctl, \
                            void * m_mot, int16 n_axis);                                // Initialize the parameter of velocity control loop
	
    int16	(* pfInitVelLoopVar)(struct vel_ctl * m_ctl);                               // Initialize the variable of velocity control loop
	int16	(* pfVelCloseLoopCtrl)(struct vel_ctl * m_ctl, int32 * m_spdr, \
                    int32 * m_spdf, int32 *m_tqrp, int32 * m_tqr);                      // pointer to velocity loop IP control function
}VEL_CTL;


// function declare
int16	KpiInitVelLoopModule(VEL_CTL * m_ctl, void * m_mot, int16 n_axis);              // Initialize the parameter of velocity control module
int16	KpiInitVelLoopVar(VEL_CTL * m_ctl);                                             // initialize the velocity control variable
int16	KpiVelCloseLoopCtrl(VEL_CTL * m_ctl, int32 * m_spdr, \
                    int32 * m_spdf, int32 *m_tqrp, int32 * m_tqr);                      // velocity close loop control function

int16	KpiVelCloseLoopLim(VEL_CTL * m_ctl, int32 * m_spd, \
                           int32 * m_spd_lim, int16 * m_tqr);                           // velocity close loop control function





//#########################################################################################################
//#########################################################################################################

//-------------------------------------------------------------------------------------
//						NONLINEARITY CONTROL MODULE
//-------------------------------------------------------------------------------------

// Nonlinear control module parameter define
typedef		struct	nol_ctl_prm
{
// nolinear control module parameter define
    Uint16          fgd;                                                                // differential gain bandwidth | unit[rad/s]
    Uint16          fgn;                                                                // nonlinear gain bandwidth | unit[rad/s]
    Uint16          fgp;                                                                // proportional gain bandwidth | unit[rad/s]
    Uint16          fgi;                                                                // integral gain bandwidth | unit[rad/s]
    tNlcMaskFlag    mask_flag;                                                          // nonlinear control mask flag
    Uint16          ts;                                                                 // nonlinear control loop sample times | unit[us]
// torque limit parameter define
    int16           abs_rat;                                                            // max torque limit rate | unit[Q12]
    int16           pos_rat;                                                            // positive limit rate | unit[Q12]
    int16           neg_rat;                                                            // negative limit rate | unit[Q12]
// actual nolinear control parameter
    int32           ku_fst;                                                             // the first global gain coefficient | unit[Q20]
    int32           ku_sec;                                                             // the second global gain coefficient | unit[Q20]

    int32           kd;                                                                 // differential gain coefficient
    int32           kn;                                                                 // nonlinear gain coefficient
    int32           kp;                                                                 // proportional gain coefficient
    int32           ki;                                                                 // integral gain coefficient
// actual torque reference limit parameter
    int32           xo_ulim;                                                            // nonlinear control output upper limit
    int32           xo_llim;                                                            // nonlinear control output lower limit
    int32           xi_ulim;                                                            // nonlinear control integral output upper limit
    int32           xi_llim;                                                            // nonlinear control integral output lower limit
// nolinear control parameter smooth switch
    tCtlPrmSwMode   ku_sw_mode;                                                         // nonlinear control grobal gain real time switch enable prm | 0/disable,1/two segment parameter switch,2/three segment parameter switch
    int16           ku_sw_tim;                                                          // nonlinear control grobal gain parameter switch times | unit [velocity loop scan period]
    int32           ku_sw_spd_ulim;                                                     // nonlinear control grobal gain parameter switch upper speed limit | 2^24/Nos
    int32           ku_sw_spd_llim;                                                     // nonlinear control grobal gain parameter switch lower speed limit | 2^24/Nos
// transform coefficient
    int32           kdpe_to_ve;                                                         // transform coefficient from delta position error to velocity error
// anti-vibration control parameter define
    int32           fn_bp;                                                              // band pass filter core frequency | unit[0.1Hz]
    int32           qx_bp;                                                              // band pass filter Attenuation coefficient | unit[0.001]
    int32           kn_bp;                                                              // band pass filter depth | unit [0.001]
    int32           kav_to_perr;                                                        // transform coefficient from anti-vibration output to position error compensation | [Q16]
    int16           un_sel;                                                             // input select(0x0ZYX) | [X:tf/fn select锛孻锛歶s/ns select,Z:Qx/Dx select]
}NOL_CTL_PRM;


// Nonlinear control module object struct define
typedef		struct	nol_ctl
{
// Nonlinear control module parameter define
    NOL_CTL_PRM		prm;
// Nonlinear control module variable define
    int32           pos_err;                                                            // position follow error
    int32           pos_err_lst;                                                        // the last position error

    int32			spd_err;                                                            // velocity follow error

    int32           piu[2];                                                             // positon error integral temper variable
    int32			iu[2];                                                              // velocity error integral temper variable

    int32			xwkd;                                                               // differential gain coefficient
    int32			xwkn;                                                               // nonlinear gain coefficient
    int32           xwkp;                                                               // proportional gain coefficient
    int32           xwki;                                                               // integral gain coefficient
    int32           xwku;                                                               // nonlinear controler output befor grobal gain
// control parameter switch variable
    int32           ku;                                                                 // the current ku parameter value | unit[Q20]
    int32			ku_lst;                                                             // temper variable to storage the last ku parameter value | unit[Q20]
    int32			ku_deta;                                                            // ku switch delta value | unit[Q20]
    int32			ku_cmd;                                                             // ku switch command value | unit[Q20]
// nonlinear controler output variable
    int32			tqr;                                                                // torque reference output
// anti-vibration controller variable
    int32           kf_bp[3];                                                           // band pass filter coefficient buffer variable
    int32           av_pos_err;                                                         // position error after anti-vibraiton compensation
    int32           av_pos_err_lst;                                                     // the last position error after anti-vibration compensation

    int32           bp_out;                                                             // vibration signal output after bandpass filter
    int32           av_comp;                                                            // anti-vibration compensation variabl
    int32           xbps[3];                                                            // buffer variable for bandpass filter design

    int16           ku_sw_flag;                                                         // flag for ku switch | 0/the first group parameter, 1/the second group parameter
// Nonlinear control function pointer declare
    int16	(* pfInitNolLoopModule)(struct nol_ctl * m_ctl, \
                            void * m_mot, int16 n_axis);                                // Initialize the parameter of nonlinear control loop

    int16	(* pfInitNolLoopVar)(struct nol_ctl * m_ctl);                               // Initialize the variable of nonlinear control loop
    int16	(* pfNolCloseLoopCtrl)(struct nol_ctl * m_ctl, int32 * m_pcmd, \
                            int32 * m_pfb, int32 * m_spdf, int32 * m_tqrp, \
                            int32 * m_tqr);                                             // pointer to nonlinear control  function
    int16	(* pfAntiVibraCompensate)(struct nol_ctl * m_ctl, int16 * m_iqr);           // pointer to anti-vibration compensation function
}NOL_CTL;




// function declare
int16	KpiInitNolLoopModule(NOL_CTL * m_ctl, void * m_mot, int16 n_axis);              // Initialize the parameter of nonlinear control module
int16	KpiInitNolLoopVar(NOL_CTL * m_ctl);                                             // initialize the nonlinear control variable
int16	KpiNolCloseLoopCtrl(NOL_CTL * m_ctl, int32 * m_pcmd, \
                            int32 * m_pfb, int32 * m_spdf, int32 * m_tqrp, \
                            int32 * m_tqr);                                             // nonlinear close loop control function
int16	KpiAntiVibraCompensate(NOL_CTL * m_ctl, int16 * m_iqr);                         // anti-vibration compensation function



//#########################################################################################################
//#########################################################################################################
//-------------------------------------------------------------------------------------
//                   NONLINEAR CONTROL PARAMETER AUTO TUNNING MODULE
//-------------------------------------------------------------------------------------


typedef	enum
{
    READY_TO_MOV_AUT            =   0,                                                  // ready to move mode
    FORWARD_MOV_AUT 			=	1,                                                  // forward direction move in Reciprocating motion mode
    F2B_WAIT_AUT				=	2,                                                  // stop and wait for next move between the forward move to backward move
    BACKWARD_MOV_AUT			=	3,                                                  // backward direction move in Reciprocating motion mode
    B2F_WAIT_AUT				=	4,                                                  // stop and wait for next move between the backward move to forward move
    REV_MOV_AUT                 =	0x8000
}tAutoTugMoveState;


typedef	enum
{
    READY_TO_UPD_ATP            =   0,                                                  // ready to move mode
    FGD_PRM_UPD_ATP 			=	1,                                                  // forward direction move in Reciprocating motion mode
    FGP_PRM_UPD_ATP				=	2,                                                  // stop and wait for next move between the forward move to backward move
    FGN_PRM_UPD_ATP             =	3,                                                  // backward direction move in Reciprocating motion mode
    FGI_PRM_UPD_ATP				=	4,                                                  // stop and wait for next move between the backward move to forward move
    END_PRM_UPD_ATP             =   5,                                                  // end of parameter update procedure
    REV_PRM_UPD_ATP             =	0x8000
}tAutPrmUpdState;


typedef	enum
{
    READY_POS_CTL_ATS            =   0,                                                 // ready state
    STEADY_POS_CTL_ATS           =   1,                                                 // steady state
    DYNAMIC_POS_CTL_ATS          =	 2,                                                 // dynamic state
    REV_POS_CTL_ATS              =	 0x8000
}tAutoTugPctlState;

typedef	enum
{
    READY_TO_VUPD_ATP            =  0,                                                  // ready to move mode
    WN_PRM_UP_VUPD_ATP           =	1,                                                  // wn parameter promote mode
    WN_PRM_DOWN_VUPD_ATP         =	2,                                                  // wn parameter reduce mode
    END_PRM_VUPD_ATP             =  3,                                                  // end of parameter update procedure
    IDLE_PRM_VUPD_ATP            =	4,                                                  // stop of parameter update procedure
    REV_PRM_VUPD_ATP             =	0x8000
}tVctlPrmUpdState;


typedef	enum
{
    READY_TO_IDF_JM_ATP          =  0,                                                  // ready to do jm identify
    A_MOV_IDF_JM_ATP             =	1,                                                  // A stage of Jm identify
    B_MEAS_IDF_JM_ATP            =	2,                                                  // B stage of Jm identify
    C_STOP_IDF_JM_ATP            =  3,                                                  // C stage of Jm identify
    END_OF_IDF_JM_ATP            =	4,                                                  // stop of parameter update procedure
    REV_PRM_IDF_JM_ATP           =	0x8000
}tJmJrateIdfState;




// Nolinear control module mask parameter define
typedef struct	autg_flag_bits
{
    Uint16      USTB    : 1;                                                            // un-stable state flag | 0/stable, 1/un-stable
    Uint16      PCHG    : 1;                                                            // parameter have be updated flag | 0/not be updated, 1/updated

    Uint16		rsvd	: 14;                                                           // rsvd
}AUTG_FLAG_BITS;


typedef	union
{
    Uint16					all;
    AUTG_FLAG_BITS			bit;
}tAutgStateFlag;

//-------------------------------------------------------------------------------------
//					   		sequence module mask option
//-------------------------------------------------------------------------------------
typedef struct	aut_tng_cfg_bits
{
    Uint16		AMODE	: 3;                                                            // auto tunning mode select | 0/nol parameter autotunning, 1/velocity control loop parameter autotunning, 2/Jm identification
    Uint16		JIDT	: 1;                                                            // inertia ratio identification mask bit | 0/do inertia ratio identification after velocity control loop parameter autotunning, 1/not do inertia ratio identification
    Uint16      JIDTDIR : 1;                                                            // inertia ratio identification direction select | 0/positive direction, 1/negative direction

    Uint16		rsvd	: 11;                                                           // rsvd
}AUT_TNG_CFG_BITS;


typedef	union
{
    Uint16					all;
    AUT_TNG_CFG_BITS		bit;
}tAutTngCfgFlag;


//-------------------------------------------------------------------------------------
//						AUTO TUNNING MODULE PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	auto_tng_prm
{
// move parameter define
    int16           start_delay_tim;                                                    // wait time befor motor to move
    int16           rest_tim;                                                           // rest time between move | [unit] position loop calculate period
    int16           deter_tim;                                                          // determine time | [unit] position loop calculate period
// nonlinear control parameter
    Uint16          fgd_stp;                                                            // differential gain bandwidth | unit[rad/s]
    Uint16          fgn_stp;                                                            // nonlinear gain bandwidth | unit[rad/s]
    Uint16          fgp_stp;                                                            // proportional gain bandwidth | unit[rad/s]
    Uint16          fgi_stp;                                                            // integral gain bandwidth | unit[rad/s]

    Uint16          fgd_ulim;                                                           // differential gain bandwidth | unit[rad/s]
    Uint16          fgn_ulim;                                                           // nonlinear gain bandwidth | unit[rad/s]
    Uint16          fgp_ulim;                                                           // proportional gain bandwidth | unit[rad/s]
    Uint16          fgi_ulim;                                                           // integral gain bandwidth | unit[rad/s]

    Uint16          adj_rate;                                                           // parameter adjust rate| unit[Q12]
    Uint16          stab_rate;                                                          // parameter stability margin | unit[Q12]
// high pass filter parameter
    Uint16          ts;                                                                 // auto-tunning procedure sample times | unit[us]
    int16           un_sel;                                                             // input select(0x0ZYX) | [X:tf/fn select锛孻锛歶s/ns select,Z:Qx/Dx select]
    int32           fn2;                                                                // second high pass filter corner frequency | unit[0.1Hz]
    int32           qx2;                                                                // second high pass filter Attenuation coefficient | unit[0.001]
// undulate determine condition
    int16           std_iq_amp_lim;                                                     // steady-state iq undulate limit value | unit[15000/Imax]
    int16           dyn_iq_amp_lim;                                                     // dynamic-state iq undulate limit value | unit[15000/Imax]
// additional parameter define
    tAutTngCfgFlag  cfg_flag;                                                           // autotunning function config flag
    int16           mov_tim;                                                            // move time in single direction movement | unit/velocity loop calculate period
    int16           judg_delay_tim;                                                     // judge delay time | unit/velocity control loop calculate period
    int16           un_stab_tim;                                                        // instable count times | unit/velocity control loop count time
    int32           spd_cmd_amp;                                                        // velocity command amplitude for autotunning and Jm identification
// Jm identify parameter define
    int16           idf_mov_tim;                                                        // move period time of system identification
    int32           kiq_to_jm;                                                          // gain coefficient from q axis current accumulate value to Jm
    int32           velr_rmp_step;                                                      // velocity reference ramp step for Jm identification
}AUTO_TNG_PRM;




typedef		struct	auto_tng
{
// auto tunning module parameter define
    AUTO_TNG_PRM        prm;
// auto tunning module variable define
    int32               kf2[2];                                                         // second order high pass filter coefficient
    int32               xhpf2[3];                                                       // high pass filter buffer variable                                             //
    int32               iqr_hpf_out;                                                    // current variable high pass filter output

    int32               mov_delay_cnt;                                                  // move delay count variable
    int32               rt_pcmd;                                                        // real-time position command
    int32               dpcmd;                                                          // delta position command

    tAutoTugMoveState   forb_state;                                                     // move state
    tAutPrmUpdState     upd_state;                                                      // parameter update state
    tAutoTugPctlState   sord_state;                                                     // steay of dynamic run state

    Uint16              fgd;                                                            // adaptive variable
    Uint16              fgn;                                                            // adaptive variable
    Uint16              fgp;                                                            // adaptive variable
    Uint16              fgi;                                                            // adaptive variable

    int16               finish_flag;                                                    // auto-tunning finished flag | 0/on tunning, 1/tunning finished
    int16               judg_flag;                                                      // judge flag | 0/do not judge this time, 1/ can be judged
    int16               upd_flag;                                                       // update parameter flag | 0/not ready to update parameter,1/ready to update parameter
    tAutgStateFlag      un_stab_flag;                                                   // in-stability flag | 0/stablity,1/unstability
// velocity control loop parameter autotunning variable define
    tVctlPrmUpdState    fnv_upd_state;                                                  // velocity loop gain update state
    int16               fnv_rt;                                                         // velocity control loop realtime gain | unit[HZ]
    int16               un_stab_cnt;                                                    // unstability count variable

    int32               spd_cmd;                                                        // current speed command | NOS[2^24]
// variable define for Jm identification
    tJmJrateIdfState    jm_idf_state;                                                   // Jm identification state
    int16               jm_idf_finish_flag;                                             // Jm identification finish flag
    int16               delay_cnt;                                                      // delay count variable
    int32               spd_rmp_out;                                                    // speed ramp output

    Uint16              jrate;                                                          // Inertia ratio 100 * ((Jtotal - Jmot)/Jmot) | unit[%]
    Uint32              jall;                                                           // all inertia of load rotary inertia of motor | unit[10^-6 kg.m^2]
    int32				iq_sum;                                                         // iq accumulate for inertia detect
// auto tunning function pointer declare
    int16	(* pfInitAutoTunningModule)(struct auto_tng * m_tng, \
                                            void * v_obj, int16 n_axis);                // Initialize the parameter of velocity control loop
    int16	(* pfInitAutoTunningVar)(struct auto_tng * m_tng, void * v_obj);            // Initialize the variable of velocity control loop
    int16   (* pfNolPrmAutoTunning)(struct auto_tng * m_tng, void * v_obj, \
                                            int32 * m_pcmd, int16 * m_iqr);             // Nonlinear control module parameter autotunning funciton
}AUTO_TNG;


// function declare
int16   KpiInitAutoTunningModule(AUTO_TNG * m_tng, void * v_obj, int16 n_axis);
int16   KpiInitAutoTunningVar(AUTO_TNG * m_tng, void * v_obj);
int16   KpiNolPrmAutoTunning(AUTO_TNG * m_tng, void * v_obj, \
                                    int32 * m_pcmd, int16 * m_iqr);                     // auto-tunning procedure

int16   KpiVctlPrmAutoTunning(AUTO_TNG * m_tng, void * v_obj, int16 * m_iqr);           // velocity control parameter autotunning
int16   KpiJmJrateIdentify(AUTO_TNG * m_tng, void * v_obj, int16 * m_iqr);              // Jm and Jrate parameter identification

#endif



///////////////////////////////////////////////// no more //////////////////////////////////////////////////
