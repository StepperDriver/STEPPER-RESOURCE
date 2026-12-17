//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system press-fit control algorithm     				//
//	file				:	PreFitCtlKernel.h											//
//	Description			:	use for SERVO system press-fit control algorithm design	    //
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2021/11/02	|	googoltech		|		2021 - 2031			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef     __PREFITCTLKERNEL_H__
#define     __PREFITCTLKERNEL_H__

//-------------------------------------------------------------------------------------
//                              PRESS-FIT WORK MODE
//-------------------------------------------------------------------------------------
typedef	enum
{
    INIT_STAGE_ATPF                 =	0,                                                              // initialize stage for pre-fit work
    FAST_FWD_STAGE_ATPF             =   1,                                                              // fast-forward stage for pre-fit work
    FAST_FWD_DELAY_STAGE_ATPF       =   2,                                                              // fast-forward delay stage for pre-fit work
    PROBE_RUN_STAGE_ATPF            =   3,                                                              // probe run stage for pre-fit work
    PROBE_STOP_STAGE_ATPF           =   4,                                                              // probe stop stage for pre-fit work
    PROBE_DELAY_STAGE_ATPF          =   5,                                                              // probe delay stage for pre-fit wirk
    PRELOAD_STAGE_ATPF              =   6,                                                              // preload stage for pre-fit work
    PRELOAD_DELAY_STAGE_ATPF        =   7,                                                              // preload delay stage for pre-fit work
    PRE_TRA_PRECLD_STAGE_ATPF       =   8,                                                              // pre track stage by pressure controlfor pre-fit work
    PRE_TRA_POSCLD_STAGE_ATPF       =   9,                                                              // pre track stage by position control for pre-fit work
    PRE_TRA_DELAY_STAGE_ATPF        =   10,                                                             // pre track stage for pre-fit work
    PRE_HOLD_PRECLD_STAGE_ATPF      =   11,                                                             // pressure hold stage by position control for pre-fit work
    PRE_HOLD_POSCLD_STAGE_ATPF      =   12,                                                             // pressure hold stage by pressure control for pre-fit work
    PRE_HOLD_DELAY_ATPF             =   13,                                                             // pressure hold delay stage for pre-fit work
    RETRA_STAGE_ATPF                =   14,                                                             // position turn back stage for pre-fit work
    RETRA_DELAY_ATPF                =   15,                                                             // position turn back delay stage for pre-fit work
    REV_STAGE_ATPF                  =	0x8000,
}tPreFitStateMode;


//-------------------------------------------------------------------------------------
//                              PRESS-FIT TASK MODE
//-------------------------------------------------------------------------------------
typedef	enum
{
    STOP_VCTL_PFSM                  =	0,                                                              // stop in velocity mode
    JOG_VCTL_PFSM                   =	1,                                                              // open loop velocity control mode (no position control loop)
    FIX_PCTL_PFSM                   =	2,                                                              // fixed position control mode
    PRE_CTL_PFSM                    =	3,                                                              // track pressure control mode
    AUTO_MIX_CTL_PFSM               =   4,                                                              // pre-fit mix control mode
    HOME_VCTL_PFSM                  =   5,                                                              // home velocity control mode
    REV_MODE_PFSM                   =	0x8000
}tPreFitServoMode;



//-------------------------------------------------------------------------------------
//                              PRESS-FIT TASK MODE
//-------------------------------------------------------------------------------------
typedef	enum
{
    POS_CTL_PFITCLD                  =	0,                                                              // position control mode in PFITCLD ID task
    VEL_CTL_PFITCLD                  =	1,                                                              // velocity control mode in PFITCLD ID task
    PRE_CTL_PFITCLD                  =  2,                                                              // pressure control mode in PFITCLD ID task
    REV_PFITCLD_MODE                 =	0x8000
}tSeqPfitCldMode;



//-------------------------------------------------------------------------------------
//						PRESS-FIT CONFIG OPTION BIT STRUCT
//-------------------------------------------------------------------------------------
typedef struct	pre_fit_cfg_bits
{
    Uint16      FAFD        : 1;                                                                        // fast forward function enable bit | 0/disable,1/enable
    Uint16      PROB        : 1;                                                                        // probe function enable bit | 0/disable, 1/enable
    Uint16      PPRE        : 1;                                                                        // preloading pressure function enable bit | 0/disable, 1/enable
    Uint16      PREFM       : 2;                                                                        // press fit mode select bit | 0/disable,1/position control mode,2/pressure contol mode

    Uint16      PREPRO      : 1;                                                                        // over pressure protect function | 1/enable,0/disable
    Uint16      MVPRO       : 1;                                                                        // position move protect function | 1/enable,0/disable
    Uint16      PREHD       : 2;                                                                        // pressure hold mode select | 0/no use,1/time mode,1/pressure control mode
    Uint16      RETRA       : 1;                                                                        // return trip function enable bit |0/disable,1/enable

    Uint16      CPDEC       : 1;                                                                        // contact position detection enable bit |0/disable, 1/enable
    Uint16      IPDEC       : 1;                                                                        // inflection point position detection enable bit | 0/disable,1/enable
    Uint16      TPRED       : 1;                                                                        // termination pressure detection enable bit | 0/disable, 1/enable
    Uint16      TPOSD       : 1;                                                                        // termination position detection enable bit | 0/disable,1/enable
    Uint16      PFSD        : 1;                                                                        // press fit stroke detection enable bit | 0/disable, 1/enable
    Uint16      CODIR       : 1;                                                                        // position coordinate direction bit | 0/positive direction, 1/negative direction
}PRE_FIT_CFG_BITS;


typedef	union
{
    Uint16					all;
    PRE_FIT_CFG_BITS		bit;
}tPreFitCfgOpt;


//-------------------------------------------------------------------------------------
//				PRESS-FIT QUALITY INSPECTION OPTION SELECT STRUCT
//-------------------------------------------------------------------------------------
typedef struct	pre_qua_sel_bits
{
    Uint16      QJDG        : 1;                                                                         // Quality judgment enable bit | 1/enable, 0/disable
    Uint16      QISP1       : 2;                                                                         // group one quality inspection mode select bit | 0/disable, 1/position control mode, 2/pressure control mode
    Uint16      QISP2       : 2;                                                                         // group two quality inspection mode select bit | 0/disable, 1/position control mode, 2/pressure control mode
    Uint16      QISP3       : 2;                                                                         // group three quality inspection mode select bit | 0/disable, 1/position control mode, 2/pressure control mode
    Uint16      QISP4       : 2;                                                                         // group four quality inspection mode select bit | 0/disable, 1/position control mode, 2/pressure control mode
    Uint16      QISP5       : 2;                                                                         // group five quality inspection mode select bit | 0/disable, 1/position control mode, 2/pressure control mode

    Uint16      ATOM        : 1;                                                                         // auto run start mode select | 0/both IO left and IO right , 1/IO left or IO right
    Uint16      rsvd        : 4;                                                                         // reserve bit
}PRE_QUA_SEL_BITS;


typedef	union
{
    Uint16					all;
    PRE_QUA_SEL_BITS		bit;
}tPreQuaInspSel;


//-------------------------------------------------------------------------------------
//                            PRESS-FIT QUALITY STATUS STRUCT
//-------------------------------------------------------------------------------------
typedef struct	pre_fit_sts_bits
{
    Uint16      QJDSTOA     : 1;                                                                        // the total quality judg bit | 0/OK,1/NG
    Uint16      QJDS1       : 1;                                                                        // quality judg state 1 | 0/OK,1/NG
    Uint16      QJDS2       : 1;                                                                        // quality judg state 2 | 0/OK,1/NG
    Uint16      QJDS3       : 1;                                                                        // quality judg state 3 | 0/OK,1/NG
    Uint16      QJDS4       : 1;                                                                        // quality judg state 4 | 0/OK,1/NG
    Uint16      QJDS5       : 1;                                                                        // quality judg state 5 | 0/OK,1/NG

    Uint16      QCTCPOS     : 1;                                                                        // contact positon quality judge status | 0/OK,1/NG
    Uint16      QIFCPOS     : 1;                                                                        // inflection position quality judge status | 0/OK,1/NG
    Uint16      QTEMPRE     : 1;                                                                        // terminal pressure quality judge status | 0/OK,1/NG
    Uint16      QTEMPOS     : 1;                                                                        // terminal position quality judge status | 0/OK,1/NG
    Uint16      QPFPOS      : 1;                                                                        // pre-fit position quality judge status | 0/OK,1/NG

    Uint16      OVPOS       : 1;                                                                        // over position protect status | 0/OK, 1/NG
    Uint16      OVPRE       : 1;                                                                        // over pressure protect status | 0/OK, 1/NG
    Uint16      rsvd        : 3;                                                                        // reserve bit
}PRE_FIT_STS_BITS;


typedef	union
{
    Uint16					all;
    PRE_FIT_STS_BITS		bit;
}tPreFitSts;


//-------------------------------------------------------------------------------------
//				PRESS-FIT QUALITY INSPECTION DATA STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	qua_insp_req
{
    int32               set_value;
    int32               upper_lim;
    int32               lower_lim;
}QUA_INSP_REQ;


//-------------------------------------------------------------------------------------
//                            PRESS-FIT QUALITY JUDGED STATUS STRUCT
//-------------------------------------------------------------------------------------
typedef struct	pre_fit_sec_sts_bits
{
    Uint16      QJD1ED       : 1;                                                                        // quality judged status 1
    Uint16      QJD2ED       : 1;                                                                        // quality judged status 2
    Uint16      QJD3ED       : 1;                                                                        // quality judged status 3
    Uint16      QJD4ED       : 1;                                                                        // quality judged status 4
    Uint16      QJD5ED       : 1;                                                                        // quality judged status 5

    Uint16      PFIPED       : 1;                                                                        // press fit in placed
    Uint16      FBCPED       : 1;                                                                        // fallback complete

    Uint16      rsvd         : 9;                                                                        // reserve bit
}PRE_FIT_SEC_STS_BITS;


typedef	union
{
    Uint16					all;
    PRE_FIT_SEC_STS_BITS	bit;
}tPreFitStsSec;


//-------------------------------------------------------------------------------------
//                            PRESS-FIT QUALITY JUDGED STATUS STRUCT
//-------------------------------------------------------------------------------------
typedef struct	pre_fit_io_out_bits
{
    Uint16      REDIO           : 1;                                                                    // red LED io output flag
    Uint16      GREIO           : 1;                                                                    // green LED io output flag
    Uint16      YEWIO           : 1;                                                                    // yellow LED io output flag
    Uint16      FBIPIO          : 1;                                                                    // fallback in place io output flag

    Uint16      HOME            : 1;                                                                    // home command
    Uint16      CLEAR           : 1;                                                                    // clear state status
    Uint16      ATMOD           : 1;                                                                    // 1/auto run mode,0/handle mode
    Uint16      SEVEN           : 1;                                                                    // 1/servo on enable,0/disable
    
    Uint16      LFBUT           : 1;                                                                    // left button | 1/enable, 0/disable
    Uint16      RTBUT           : 1;                                                                    // right button | 1/enable, 0/disable
    Uint16      RETRAEN         : 1;                                                                    // retra enable flag from digit IO input | 1/enable, 0/disable

    Uint16      rsvd            : 5;                                                                    // reserve bit
}PRE_FIT_IO_OUT_STS_BITS;


typedef	union
{
    Uint16                      all;
    PRE_FIT_IO_OUT_STS_BITS     bit;
}tPreFitOutputIO;



//-------------------------------------------------------------------------------------
//						PRESS-FIT CONTROL PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	pre_fit_prm
{
    Uint16              pre_max;                                                                        // maximum pressure Unitary sample | unit[0.01kN]
    tPreFitCfgOpt       cfg_opt;                                                                        // config option parameter
    tPreQuaInspSel      qua_insp_opt;                                                                   // quality inspection select parameter
    QUA_INSP_REQ        qua_insp_cfg[5];                                                                // quality inspection config parameter

    int32               prob_pre_lim;                                                                   // contact pressure probe upper value
    int32               pre_trace_cmd;                                                                  // target pressure command
    int32               pre_pro_lim;                                                                    // protect limit value of pressure
    int32               pmv_pro_lim;                                                                    // protect limit value of position move

    int32               pre_hold_cmd;                                                                   // hold pressure command
    int32               pre_hold_tim;                                                                   // hold pressure time | unit[ms]

    int32               prob_pos_max;                                                                   // maximum value of probe position
    int32               prob_pos_min;                                                                   // minimum value of probe position

    int32               ifc_pos_max;                                                                    // maximum value of inflection point position
    int32               ifc_pos_min;                                                                    // minimum value of inflection point position

    int32               term_pre_max;                                                                   // maximum value of termination pressure
    int32               term_pre_min;                                                                   // minimum value of termination pressure

    int32               term_pos_max;                                                                   // maximum value of termination position
    int32               term_pos_min;                                                                   // minimum value of termination position

    int32               pfit_pos_max;                                                                   // maximum value of position in pre-fit mode
    int32               pfit_pos_min;                                                                   // minimum value of position in pre-fit mode

    int32               pre_err_lim;                                                                    // pressure control error limit | 2^24/Pmax
}PRE_FIT_PRM;


//-------------------------------------------------------------------------------------
//						PRESS-FIT CONTROL MODULE STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	pre_ftp
{
// parameter define for pressure fit sequence realization
    PRE_FIT_PRM             prm;                                                                        // parameter define
// variable define for pressure sequence control
    tPreFitStateMode        auto_mode;                                                                  // pre-fit auto work mode
    tPreFitServoMode        pfit_sev_mode;                                                              // servo mode in pre-fit work task
    tPreFitServoMode        pfit_sev_mode_tmp;                                                          // servo mode temp in pre-fit work task
    tSeqPfitCldMode         pvp_mode;                                                                   // mode switch between position or pressure or velocity control mode

    tPreFitSts              pfit_sts;                                                                   // pre-fit status variable
    tPreFitStsSec           pfit_sts_sec;                                                               // pre-fit second status

    int32                   acc_pos_cood;                                                               // accumulate position for pre-fit cooridinate vairalbe
    int32                   acc_pos_cood_lst;                                                           // the last accumulate postition cooridinate
    int32                   pre_fb_lst;                                                                 // the last pressure feedback

    int32                   pre_cmd_in;                                                                 // the input pressure command

    int32                   qua_insp_data[5];                                                           // quality inspection capture data array

    int32                   prob_pos;                                                                   // contact position of quality inspection capture value
    int32                   ifc_pos;                                                                    // inflection position of quality inspection capture value
    int32                   term_pos;                                                                   // termination position of quality inspection capture value
    int32                   term_pre;                                                                   // termination pressure of quality inspection capture value
    int32                   pfit_pos;                                                                   // pri-fit position of quality inspection capture value

    int64                   auto_mode_cnt;                                                              // count variable in auto mode
//--------------------------------------------------------------------------------------
    int16                   auto_run_en_flag;                                                           // auto run enable flag of pre-fit | 0/disable, 1/enable
    int16                   qua_ng_flag;                                                                // quality no good flag
    int16                   qua_ok_flag;                                                                // quality ok flag
    tPreFitOutputIO         io_out_sts;                                                                 // io output status
    tPreFitOutputIO         io_out_sts_lst;                                                             // the last IO output status
//--------------------------------------------------------------------------------------
// the end of pre-fit module define
}PRE_FTP;



// pre-fit control function interface define
int16   KpiInitPreFitCtlModule(PRE_FTP * m_ctl, int16 n_axis);                                          // initialization of pre-fit control module
int16   KpiInitPreFitCtlVar(PRE_FTP * m_ctl);                                                           // initialization the variable of pre-fit control
int16   KpiPreFitSeqCtlIsr(PRE_FTP * m_ctl, void * m_sev, void * m_task);                               // interrupt funciton for pre-fit control
int16   KpiPreFitQuaInspTreat(PRE_FTP * m_ctl, void * m_sev);                                           // for pre-fit quality inspection treatment

#endif
/////////////////////////////////////////////// no more //////////////////////////////////////////////////////
