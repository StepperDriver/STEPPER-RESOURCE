//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system embedded application module     				//
//	file				:	EmbdAppKernel.h 											//
//	Description			:	use for SERVO system embedded application procedure design	//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2022/04/14	|	googoltech		|		2022 - 2032			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef __EMBDAPPKERNEL_H__
#define __EMBDAPPKERNEL_H__

#define     TQR_POS_COMP_TBL_NUM            128
#define     TQR_POS_COMP_TBL_ADR_OFST       23000
//-------------------------------------------------------------------------------------
//                            FORCE-POSITION CONTROL WORK MODE
//-------------------------------------------------------------------------------------
typedef	enum
{
    INIT_STAGE_FPCM                     =   0,                                                              // initialize stage for force-position control work
    READY_PP_STAGE_FPCM                 =   1,                                                              // ready to operation for force-position control work
    FFWD_PP_STAGE_FPCM                  =   2,                                                              // fast forwardstage for force-position control work
    PROB_PV_STAGE_FPCM                  =   3,                                                              // probe stage for force-position control work
    FORCE_PV_STAGE_FPCM                 =   4,                                                              // force hold stage for force-position control work
    RETRA_PP_STAGE_FPCM                 =   5,                                                              // retra stage for force-position control work
    RETRA_PP_DELAY_STAGE_FPCM           =   6,                                                              // retra delay stage for force-position control work
    FORCE_PPRE_STAGE_FPCM               =   7,                                                              // pressure closed control stage for force-position control work
    STOP_PV_STAGE_FPCM                  =   8,                                                              // stop after pressure closed control stage
    CSP_EXM_STAGE_FPCM                  =   9,                                                              // periodic synchronization position control stage
    STOP_EXM_STAGE_FPCM                 =   10,                                                             // stop mode after exteral control stage
    RETRA_PP_RUN_STAGE_FPCM             =   11,                                                             // retra running stage for force-position control work
    REV_STAGE_FPCM                      =	0x8000
}tFrcPosCtlStateMode;


typedef	enum
{
    AUTO_FP_MODE_FPEM                   =   0,                                                              // auto force-position control mode
    CSP_FP_MODE_FPEM                    =   1,                                                              // periodic synchronization position control mode
    REV_FP_MODE_FPEM                    =   0x8000
}tFrcPosExtMode;

//-------------------------------------------------------------------------------------
//						PRESS-FIT CONFIG OPTION BIT STRUCT
//-------------------------------------------------------------------------------------
typedef struct	fpc_art_cfg_bits
{
    Uint16      PMVLIM              : 1;                                                                    // max position move limit enable bit | 0/disable,1/enable
    Uint16      OPESRC              : 1;                                                                    // operation enable source select | 0/by so bit of control word,1/by profile position command
    Uint16      OLORCL              : 1;                                                                    // open loop or closed loop pressure control | 0/open loop control, 1/closed loop control
    Uint16      FPCOMP              : 1;                                                                    // force-position compensation enable bit | 0/disable, 1/enable

    Uint16      HOLDCJD             : 1;                                                                    // current judge for hold state and stop flag output
    Uint16      PREHOLD             : 1;                                                                    // pressure hold judge select | 0/current limit, 1/pressure reach
    Uint16      PREALM              : 1;                                                                    // pressure alarm in closed loop pressure control mode
    Uint16      HDPREST             : 1;                                                                    // the second hold pressure time parameter enable bit | 1/enable, 0/disable

    Uint16      DPMVLIM             : 1;                                                                    // delta position move limit enable bit | 0/disable,1/enable
    Uint16      PCMDOFST            : 1;                                                                    // pressure command offset enable bit | 1/enable, 0/disable
    Uint16      FTCOFST             : 1;                                                                    // force-position compensation ofset enable bit | 1/enable, 0/disable
    Uint16      PRERISE             : 1;                                                                    // pressure rise judgement enable bit | 1/enable, 0/disable

    Uint16      PREOVSHOT           : 1;                                                                    // pressure overshot enable bit |1/enable,0/disable
    Uint16      FASTDETC            : 1;                                                                    // fast detect mode | 1/enable, 0/disable
    Uint16      AUTODETC            : 1;                                                                    // auto detect pressure position | 1/enable, 0/disable
    Uint16      PREREACHWIN         : 1;                                                                    // pressure reach window time enable bit | 1/enable, 0/disable
}FPC_ART_CFG_BITS;


typedef	union
{
    Uint16					all;
    FPC_ART_CFG_BITS		bit;
}tFpcArtCfgOpt;


//-------------------------------------------------------------------------------------
//						PRESS-FIT CONFIG OPTION BIT STRUCT
//-------------------------------------------------------------------------------------
typedef struct	fpc_art_cfg2_bits
{
    Uint16      PCTLKGSWEN              : 1;                                                                    // pressure control gain switch enable bit | 1/enable, 0/disable
    Uint16      PREESTCDIR              : 1;                                                                    // pressure spring force estimate cmp direction | 0/positive, 1/negative
    Uint16      PRERISESEL              : 1;                                                                    // pressure rise judge select | 0/pressure feedback, 1/pressure puls spring estimate compensation value

    Uint16      rsvd                    : 13;                                                                   // rsvd
}FPC_ART_CFG2_BITS;


typedef	union
{
    Uint16					all;
    FPC_ART_CFG2_BITS		bit;
}tFpcArtCfgOpt2;




//-------------------------------------------------------------------------------------
//						FORCE-POSITION CONTROL PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	fpc_art_prm
{
    tFpcArtCfgOpt           cfg_opt;
//-------------------------------------------------------------------------------------
    int16                   tqr_ulim_rat_init;                                                               // real value of torque upper limit rate | unit[Q12]
    int16                   tqr_llim_rat_init;                                                               // real value of torque lower limit rate | unit[Q12]

    int16                   tqr_ulim_rat;                                                                    // positive limit rate | unit[Q12]
    int16                   tqr_llim_rat;                                                                    // negative limit rate | unit[Q12]
//-------------------------------------------------------------------------------------
    int32                   ffwd_pos_cmd;                                                                    // fast forward position command value
    int32                   retra_pos_cmd;                                                                   // retra position command value
    int32                   vcmd_sw_pos_thd;                                                                 // probe position threshold value

    int32                   prof_max_spd;                                                                    // maximum speed for profile position mode
    int32                   prof_acc;                                                                        // accrate of for profile position mode
    int32                   prof_dec;                                                                        // decrate of for profile position mode
//-------------------------------------------------------------------------------------
    int32                   prof_vel_cmd_fst;                                                                // the first velocity command in profile velocity mode | Nos[2^24]
    int32                   prof_vel_cmd_sec;                                                                // the second velocity command in profile velocity mode | Nos[2^24]

    int16                   force_hold_tim;                                                                  // the hold time for force control | unit[ms]
    int16                   stop_jdg_tim;                                                                    // stop judge times | unit[ms]
    int32                   force_stop_vel_ulim;                                                             // the velocity limit for judge stopped | Nos[2^14]

    int32                   pos_mv_lim;                                                                      // the total move limit of position mode
    int32                   en_op_pcmd_lim;                                                                  // threshold for enable operation by profile position
//-------------------------------------------------------------------------------------
    int32                   pres_cmd;                                                                        // pressure command | unit[2^24/PRE MAX]
//-------------------------------------------------------------------------------------
    int32                   k_g_to_tqr;                                                                      // converse coefficient from g to torque(Imax/2^24) | unit[Q3]
    int32                   ftc_pos_intv;                                                                    // the interval of position error correction

    int16                   pre_g_cmd;                                                                       // pressure command with physical significance  | unit[g]
    int16                   ftc_tbl_num;                                                                     // effective data number table for force position compensation
    int16                   ftc_tbl[TQR_POS_COMP_TBL_NUM];                                                   // force position compensation table | unit[Imax/15000]
//-------------------------------------------------------------------------------------
    tFrcPosExtMode          ext_mode;                                                                        // external force position mode
//-------------------------------------------------------------------------------------
    int32                   retra_err_lim;                                                                   // positon control error judge limit in retra state | unit[pulse]
    int32                   pre_reach_lim;                                                                   // pressure reach error limit value | unit[2^24|Pmax]
//-------------------------------------------------------------------------------------
    int16                   force_stop_iqr_lim;                                                              // unit[15000/Imax]
//-------------------------------------------------------------------------------------
    int32                   force_hold_tim2;                                                                 // the second hold time for force control for more long times | unit[ms]
    int32                   delta_pos_mv_lim;                                                                // the delta move limit of position | unit[rot_res]

    int32                   pres_cmd_ofst;                                                                   // pressure command offset | unit[2^24/PRE MAX]

    int32                   ftc_tbl_ofst;                                                                    // force position compensation table offset | unit[coordinate]
//-------------------------------------------------------------------------------------
    int32                   pre_rise_lim;                                                                    // pressure rise limit value for pressure rise judegment | unit[2^24/PRE MAX]
//-------------------------------------------------------------------------------------
    int32                   pre_ovshot_ulim;                                                                 // pressure overshoot upper limit parameter value | unit[2^24/PRE MAX]
    int16                   ovshot_pro_win_tim;                                                              // window time for pressure overshoot judgement | unit[ms]
//-------------------------------------------------------------------------------------
    int32                   pre_hold_delay_tim;                                                              // pressure hold delay time | unit[ms]

    int32                   ffwd_pos_space;                                                                  // fast forward position space
    int32                   vsw_pos_space;                                                                   // velocity switch positon space

    int16                   pre_reach_win_tim;                                                               // pressure reach windows time | unit[ms]
//-------------------------------------------------------------------------------------
    tFpcArtCfgOpt2          cfg_opt2;                                                                        // config option two
//-------------------------------------------------------------------------------------
    int32                   k_pos_to_pre;                                                                    // transform coefficient from acc encoder position to pressure | unit[Q16]
    int32                   pre_obs_ofst;                                                                    // pressure observer ofst | unit[2^24/Pmax]
//-------------------------------------------------------------------------------------
}FPC_ART_PRM;


//-------------------------------------------------------------------------------------
//						FORCE-POSITION CONTROL MODULE STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	fpc_art
{
// parameter define for pressure fit sequence realization
    FPC_ART_PRM             prm;                                                                            // parameter define
// variable define
    tFrcPosCtlStateMode     work_mode;

    int16                   force_hold_cnt;                                                                 // count variable for force holded
    int16                   stop_cnt;                                                                       // count variable for stopped

    int16                   stop_flag;                                                                      // stop flag
    int16                   en_opera_flag;                                                                  // enable operation flag | 1/enable motion,0/disable motion
    int16                   pml_flag;                                                                       // position move limit flag | 1/true, 0/false

    int32                   acc_cood_pos_rt;                                                                // the real time coordinate position
//--------------------------------------------------------------------------------------
    int32                   comp_tqr;                                                                       // the total force position compensation torque output | unit[Imax/2^24]
    int32                   tqr_cmd;                                                                        // the real time force position torque command value | unit[Imax/2^24]

    int16                   iqr_comp_left;                                                                  // left compensation q axis current | unit[Imax/15000]
    int16                   iqr_comp_right;                                                                 // right compensation q axis current | unit[Imax/15000]
//--------------------------------------------------------------------------------------
    int16                   usr_retra_flag;                                                                 // user retra flag | 1/forced turn back, 0/default state
    int16                   pre_reach_flag;                                                                 // pressure reach flag | 1/reached, 0/not reached
//--------------------------------------------------------------------------------------
    int32                   hold_pre_pos;                                                                   // coordinate position of hold pressure
    int32                   force_hold_cnt2;                                                                // the second count variable for force holded

    int16                   dpml_flag;                                                                      // delta position move limit flag | 1/true, 0/false

    int16                   ovshot_pro_cnt;                                                                 // pressure overshoot protect count variable
//--------------------------------------------------------------------------------------
    int16                   pre_hold_flag;                                                                  // pressure hold delay finish flag | 1/true, 1/false
//--------------------------------------------------------------------------------------
    int32                   pre_obs;                                                                        // the observer value pressure | unit[2^24\Pmax]
    int32                   pre_obs_cmp;                                                                    // the pressure observer compensation value | unit[2^24\Pmax]
//--------------------------------------------------------------------------------------
// the end of pre-fit module define
}FPC_ART;


//#####################################################################################
// the advanced point motion application module define
//#####################################################################################
typedef struct	apm_art_cfg_bits
{
    Uint16      LORCS                   : 1;                                                                // Linear or rotating coordinate system | 0/linear coordinate system, 1/rotate coordinate system
    Uint16      ICOSEL                  : 1;                                                                // initialize coordinate selection | 0/Incremental cumulative value, 1/Absolute encoder value of original value
    Uint16      SOMABS                  : 1;                                                                // 0/initialize coordinate system without muti cycle absolute, 1/initialize coordinate system with muti cycle absolute
    Uint16      MVIORA                  : 1;                                                                // move in increment mode or absolute mode | 0/increment, 1/absolute

    Uint16      PREACHDTIM              : 1;                                                                // position reached flag duration time enable bit | 1/enable,0/disable

    Uint16      rsvd                    : 11;                                                               // rsvd
}APM_ART_CFG_BITS;


typedef	union
{
    Uint16					all;
    APM_ART_CFG_BITS		bit;
}tApmArtCfgOpt;


//-------------------------------------------------------------------------------------
//                            ADVANCED POINT MOTION WORK MODE
//-------------------------------------------------------------------------------------
typedef	enum
{
    INIT_STAGE_ADPWM                     =   1,                                                            // initialize work stage for advanced point motion
    READY_STAGE_ADPWM                    =   2,                                                            // ready work stage for advanced point motion
    MOTION_STAGE_ADPWM                   =   3,                                                            // motion work stage for advanced point motion
    REV_STAGE_ADPWM                      =	 0x8000                                                       // reserve advanced point motion mode
}tApmWorkMode;

//-------------------------------------------------------------------------------------
//                   POSITION TARGET SOURCE IN ADVANCED POINT MOTION
//-------------------------------------------------------------------------------------
typedef	enum
{
    PC_SET_ADPTS                         =   1,                                                             // position command set through PC
    IO_POINT_SET_ADPTS                   =   2,                                                             // position command set through IO point
    IO_TASK_SET_ADPTS                    =   3,                                                             // position command set through IO task
    REV_STAGE_ADPTS                      =	 0x8000                                                         // reserve advanced point motion mode
}tApmPosTargSrc;


//-------------------------------------------------------------------------------------
//                   POSITION TARGET SOURCE IN ADVANCED POINT MOTION
//-------------------------------------------------------------------------------------
typedef	enum
{
    CW_DIR_AMDS                          =   0,                                                             // clockwise
    CCW_DIR_AMDS                         =   1,                                                             // counter-clockwise
    SORT_DIR_AMDS                        =   2,                                                             // shortest path
    REV_DIR_AMDS                         =	 0x8000                                                         // reserve advanced point motion mode
}tApmMoveDirSel;


//-------------------------------------------------------------------------------------
//                  ADVANCED POINT MOTION APPLICATION PARAMETER DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	apm_art_prm
{
    tApmArtCfgOpt       cfg_opt;                                                                            // config option
    tApmPosTargSrc      pos_tag_src_sel;                                                                    // position target source
    tApmMoveDirSel      mv_dir_sel;                                                                         // move direction select

    int32               sig_abs_enc_ofst;                                                                   // offset of single turn absolute encoder
    int32               muti_abs_enc_ofst;                                                                  // offset of muti turn absolute encoder

    int32               load_circle_res;                                                                    // circle pulse resolution in load edge | unit[pulse]
    int32               load_trans_cycn;                                                                    // load translation cycles in minimum common divisor
    int32               mot_trans_cycn;                                                                     // motor translation cycles in minimum common divisor

    int16               pos_reach_flag_tim;                                                                 // position reach flag duration time | unit[ms]
//-------------------------------------------------------------------------------------
}APM_ART_PRM;



//-------------------------------------------------------------------------------------
//                  ADVANCED POINT MOTION APPLICATION MODULE DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	apm_art
{
// parameter define for advanced point motion application module define
    APM_ART_PRM         prm;                                                                                // parameter define
// variable define
    tApmWorkMode        work_state;                                                                         // the work state of advanced point motion
    int16               en_motion_flag;                                                                     // enable motion flag

    int32               pcmd_set_tmp;                                                                       // position command set temp variable

    int32               pcmd_set_rt;                                                                        // the current position command setting value
    int32               pcmd_set_rt_lst;                                                                    // the last position command setting value

    int64               init_cood_pos_cmd;                                                                  // the real time coordinate position
    int64               pcmd_set_out;                                                                       // the real position command target
//--------------------------------------------------------------------------------------
// the end of pre-fit module define
}APM_ART;



//#####################################################################################
// the embedded application module define
//#####################################################################################

//-------------------------------------------------------------------------------------
//                              EMBEDDED APP SELECT
//-------------------------------------------------------------------------------------
typedef	enum
{
    EMPTY_APP_EIPM                          =   0,                                                           // empty application module
    FORCE_POS_APP_EIPM                      =	1,                                                           // force position control art function
    ADV_POINT_POS_APP_EIPM                  =   2,                                                           // advance point position control
    REV_SEL_EIPM                            =	0x8000
}tIndArtAppSel;


typedef	enum
{
    PC_CMD_IAACS                            =   0,                                                           // empty application module
    FIELD_BUS_CMD_IAACS                     =	1,                                                           // force position control art function
    IO_CMD_IAACS                            =   2,                                                           // advance point position control
    REV_CMD_IAACS                           =	0x8000
}tIndArtAppCmdSrc;



//-------------------------------------------------------------------------------------
//                         EMBEDDED APPLICATION CONTROL WORK MODE
//-------------------------------------------------------------------------------------
typedef	enum
{
    OFF_STATE_EAPP                          =   0,                                                            // OFF state for embedded application procedure work
    INIT_STATE_EAPP                         =   1,                                                            // INITIALIZE state for embedded application procedure work
    ON_STATE_EAPP                           =   2,                                                            // ON state for embedded application procedure work
    REV_STATE_EAPP                          =	0x8000
}tEmAppState;




//-------------------------------------------------------------------------------------
//				EMBEDDED INDUSTRIAL APPLICATION MODULE PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	embd_indp_prm
{
    tIndArtAppSel               app_sel;                                                                      // industrial application select
    tIndArtAppCmdSrc            app_cmd_src;                                                                  // industrial application command source
    int16                       pos_setting_tim;                                                              // position command setting time | unit[ms]
}EMBD_INDP_PRM;


//-------------------------------------------------------------------------------------
//                  EMBEDDED INDUSTRIAL APPLICATION MODULE STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	embd_indp
{
// parameter define
    EMBD_INDP_PRM               prm;
// variable define
//-------------------------------------------------------------------------------------
    tDrvInsCtlW                 ctl_word;                                                                     // control word of application module
    tDrvInsCtlW                 ctl_word_lst;                                                                 // the last control word of application module
    tDrvInsStsW                 sts_word;                                                                     // the status word of application module
    tEmAppState                 app_state;                                                                    // state of embedded application procedure

    int16                       pcmd_set_cnt;                                                                 // count variable for position command setting
    int16                       pcmd_reach_flag;                                                              // position  command reach flag

    tSeqWorkMode                task_mode_out;                                                                // servo task mode output of application module
    int16                       act_on_out;                                                                   // active on output of application module

    int64                       pos_target;                                                                   // the target position output of application module
    int32                       vel_target;                                                                   // the target velocity output of application module
    int32                       tqr_target;                                                                   // the target torque output of application module
    int32                       pre_target;                                                                   // the target pressure output of application module
//-------------------------------------------------------------------------------------
    FPC_ART                     fpc;                                                                          // the force-position control object
    APM_ART                     apm;                                                                          // the advance point position motion control object
//-------------------------------------------------------------------------------------
// the end of module define
}EMBD_INDP;


// application procedure interface define

// force-position control function interface define
int16   ApiInitForcePosCtlModule(FPC_ART * m_fpc, int16 n_axis);
int16   ApiInitForcePosCtlVar(FPC_ART * m_fpc);
int16   ApiDoForcePosCtl(EMBD_INDP * m_embd, void * m_sev);
int16   ApiPreSpringForceEst(EMBD_INDP * m_embd, void * m_sev);


// advance point position interface define
int16   ApiInitAdvPointPosModule(APM_ART * m_apm, int16 n_axis);
int16   ApiInitAdvPointPosVar(APM_ART * m_apm);
int16   ApiDoAdvPointPosCtl(EMBD_INDP * m_embd, void * m_sev);

// applications scheduling
int16   ApiInitEmbeddedAppModule(EMBD_INDP * m_embd, int16 n_axis);
int16   ApiInitEmbeddedVar(EMBD_INDP * m_embd);
int16   ApiDoEmbeddedApp(EMBD_INDP * m_embd, void * m_sev, void * m_schd);



#endif


////////////////////////////////////////////////// no more //////////////////////////////////////////////////
