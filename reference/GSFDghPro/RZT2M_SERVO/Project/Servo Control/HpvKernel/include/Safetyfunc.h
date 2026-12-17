//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system safety function module                         //
//	file				:	SafetyFunc.h                                                //
//	Description			:	use for SERVO system safety funciton procedure design       //
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2026/09/04	|	googoltech		|		2026 - 2036			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////


#ifndef __SAFETYFUNC__H__
#define __SAFETYFUNC__H__


//-----------------------------------------------------------------------------------------
//                            SAFETY FUNCTION STATE
//-----------------------------------------------------------------------------------------
typedef	enum
{
    INIT_STAGE_SFS                      =   0,                                                              // initialize stage for safe function module
    READY_STAGE_SFS                     =   1,                                                              // ready stage for safe function module
    STO_STAGE_SFS                       =   2,                                                              // STO stage for safe function module
    SS1_STAGE_SFS                       =   3,                                                              // ss1 stage for safe function module
    SS2_STAGE_SFS                       =   4,                                                              // ss2 stage for safe function module
    SLS_STAGE_SFS                       =   5,                                                              // sls stage for safe function module
    SOS_STAGE_SFS                       =   6,                                                              // sos stage for safe function module
    REV_STAGE_SFS                       =	0x8000
}tSafeFuncState;


//-----------------------------------------------------------------------------------------
//                              STO WORK STATE
//-----------------------------------------------------------------------------------------
typedef	enum
{
    READY_STO_SWS                       =   1,                                                              // ready stage for STO
    ACTION_STO_SWS                      =   2,                                                              // action stage for STO
    RECOVE_STO_SWS                      =   3,                                                              // recove stage for STO
    REV_STO_SWS                         =	0x8000
}tSTOWorkState;


//-----------------------------------------------------------------------------------------
//                              SS1 WORK STATE
//-----------------------------------------------------------------------------------------
typedef	enum
{
    READY_SS1_SWS                       =   1,                                                              // ready stage for SS1
    SLD_SS1_SWS                         =   2,                                                              // slow down stage for SS1
    STOP_SS1_SWS                        =   3,                                                              // stop stage for SS1
    REV_SS1_SWS                         =	0x8000
}tSS1WorkState;


//-----------------------------------------------------------------------------------------
//                              SS2 WORK STATE
//-----------------------------------------------------------------------------------------
typedef	enum
{
    READY_SS2_SWS                       =   1,                                                              // ready stage for SS2
    SLD_SS2_SWS                         =   2,                                                              // slow dowm stage stage for SS2
    STOP_SS2_SWS                        =   3,                                                              // stop stage for SS2
    REV_SS2_SWS                         =	0x8000
}tSS2WorkState;


//-----------------------------------------------------------------------------------------
//                              SOS WORK STATE
//-----------------------------------------------------------------------------------------
typedef	enum
{
    READY_SOS_SWS                       =   1,                                                              // ready stage for SOS
    MONIT_SOS_SWS                       =   2,                                                              // Monitor speed changes for SOS
    STOP_SOS_SWS                        =   3,                                                              // stop stage for SOS
    REV_SOS_SWS                         =	0x8000
}tSOSWorkState;



//-----------------------------------------------------------------------------------------
//                              SLS WORK STATE
//-----------------------------------------------------------------------------------------
typedef	enum
{
    READY_SLS_SWS                       =   1,                                                              // ready stage for SLS
    SPDLIM_SLS_SWS                      =   2,                                                              // Monitor speed changes for SLS
    STOP_SLS_SWS                        =   3,                                                              // stop stage for SLS
    REV_SLS_SWS                         =	0x8000
}tSLSWorkState;



//-------------------------------------------------------------------------------------
//					  define the type of safety protection mask structure
//-------------------------------------------------------------------------------------
typedef	struct	safe_proc_bits
{
    Uint16		STOERR      : 1;                                                                            // sto error protect mask bit
    Uint16		SS1ERR		: 1;                                                                            // ss1 error protect mask bit
    Uint16		SS2ERR		: 1;                                                                            // ss2 error protect mask bit
    Uint16		SOSERR		: 1;                                                                            // sos error protect mask bit

    Uint16		SLS1ERR     : 1;                                                                            // sls1 protect mask bit
    Uint16		SLS2ERR		: 1;                                                                            // sls2 load protect mask bit
    Uint16		SLS3ERR		: 1;                                                                            // sls3 protect mask bit
    Uint16		SLS4ERR     : 1;                                                                            // sls4 protect mask bit

    Uint16		rsvd		: 8;                                                                           // regen protect mask bit
}SAFE_PROC_BITS;

typedef	union
{
    Uint16          all;
    SAFE_PROC_BITS	bit;
}tSafeProcFlag;

//-------------------------------------------------------------------------------------
//						SAFETY FUNCTION SLS BIT STRUCT
//-------------------------------------------------------------------------------------
typedef struct	safe_func_SLS_bits
{
    Uint16      SLS1        : 1;                                                                            // SLS1
    Uint16      SLS2        : 1;                                                                            // SLS2
    Uint16      SLS3        : 1;                                                                            // SLS3
    Uint16      SLS4        : 1;                                                                            // SLS4

    Uint16      rsvd        : 12;                                                                           // Reserved bits
}SAFE_FUNC_SLS_BITS;


typedef	union
{
    Uint16					all;
    SAFE_FUNC_SLS_BITS		bit;
}tSafeFuncSLS;


//-------------------------------------------------------------------------------------
//						SAFETY FUNCTION CONFIG OPTION BIT STRUCT
//-------------------------------------------------------------------------------------
typedef struct	safe_func_cfg_bits
{
    Uint16      SS1MODE                 : 1;                                                                // SS1 Monitor mode | 0\SS1-t, 1\SS1-r
    Uint16      SS2MODE                 : 1;                                                                // SS2 Monitor mode | 0\SS2-t, 1\SS2-r
    Uint16      SLSFALTMODE             : 1;                                                                // SLS fault handle mode |0\SS1-t, 1\STO
    Uint16      ACKEN                   : 1;                                                                // ACK input reset enable bit |1/need ACK, 0/no need ACK

    Uint16      rsvd                    : 12;                                                               // Reserved bits
}SAFE_FUNC_CFG_BITS;


typedef	union
{
    Uint16					all;
    SAFE_FUNC_CFG_BITS		bit;
}tSafeFuncCfgOpt;


//-------------------------------------------------------------------------------------
//						SAFETY FUNCTION SLS BIT STRUCT
//-------------------------------------------------------------------------------------
typedef struct	safe_func_cmd_bits
{
    Uint16      STO         : 1;                                                                            // STO signal input from external input
    Uint16      SS1         : 1;                                                                            // SS1 signal input from external input
    Uint16      SS2         : 1;                                                                            // SS2 signal input from external input
    Uint16      SLS1        : 1;                                                                            // SLS1 signal input from external input
    Uint16      SLS2        : 1;                                                                            // SLS2 signal input from external input
    Uint16      SLS3        : 1;                                                                            // SLS3 signal input from external input
    Uint16      SLS4        : 1;                                                                            // SLS4 signal input from external input
    Uint16      ACK         : 1;                                                                            // ACK signal input for reset

    Uint16      rsvd        : 8;                                                                            // Reserved bits
}SAFE_FUNC_CMD_BITS;


typedef	union
{
    Uint16					all;
    SAFE_FUNC_CMD_BITS		bit;
}tSafeFuncCmdIn;


//-------------------------------------------------------------------------------------
//						FORCE-POSITION CONTROL PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	safe_func_prm
{
//-------------------------------------------------------------------------------------
    tSafeFuncCfgOpt         cfg_opt;
    Uint16                  ss_to_sto_tim;                                                                  // delay time form SS1 to STO (SS2 to SOS) | unit[ms]
    Uint16                  ss_zspd_lim;                                                                    // zero speed limit value for SS1&SS2 judge | unit[Nos\16384]
    Uint16                  ss_zspd_win_tim;                                                                // zero speed window time for SS1&SS2 | unit[ms]

    Uint16                  ss_delay_tim;                                                                   // SS1&SS2 active delay time | unit[ms]
    Uint16                  ss_rmp_alm_tim;                                                                 // duration from SS1/SS2 to ramp alarm time | unit[ms]
    Uint16                  ss_rmp_spd_err_lim;                                                             // speed error limit in ramp monitor mode | unit[Nos\16384]

    Uint16                  sos_spd_chg_lim;                                                                // speed change limit value in SOS state | unit[Nos\16384]
    Uint32                  sos_pos_chg_lim;                                                                // position change limit value in SOS state | unit[pulse]
    Uint16                  sos_alm_win_tim;                                                                // the windows time for SOS alarm | unit[ms]

    Uint16                  sls_delay_tim;                                                                  // SLS active delay time | unit[ms]
    Uint16                  sls_filt_tim;                                                                   // SLS low speed monitor duration time | unit[ms]

    Uint16                  sls1_spd_lim;                                                                   // speed limit for SLS1 | unit[Nos\16384]
    Uint16                  sls2_spd_lim;                                                                   // speed limit for SLS2 | unit[Nos\16384]
    Uint16                  sls3_spd_lim;                                                                   // speed limit for SLS3 | unit[Nos\16384]
    Uint16                  sls4_spd_lim;                                                                   // speed limit for SLS4 | unit[Nos\16384]
//-------------------------------------------------------------------------------------
}SAFE_FUNC_PRM;


//-------------------------------------------------------------------------------------
//						FORCE-POSITION CONTROL STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	safe_func
{
//-------------------------------------------------------------------------------------
// parameter define
    SAFE_FUNC_PRM           prm;
// variable define
    tSafeProcFlag           safe_alm_code;
    tSafeFuncState          safe_func_state;

    tSTOWorkState           sto_state;
    tSS1WorkState           ss1_state;
    tSS2WorkState           ss2_state;
    tSOSWorkState           sos_state;
    tSLSWorkState           sls_state;
//-------------------------------------------------------------------------------------
    int16                   sto_cmd;
    int16                   ss1_cmd;
    int16                   ss2_cmd;
    tSafeFuncSLS            sls_cmd;

    int16                   sto_sts;
    int16                   ss1_sts;
    int16                   ss2_sts;
    int16                   sos_sts;
    tSafeFuncSLS            sls_sts;

    int16                   cnt;
    int16                   delay_cnt;
    int16                   hold_cnt;
    int16                   sls3_cnt;
    int16                   sls4_cnt;
//-------------------------------------------------------------------------------------
    tSeqWorkMode            task_cmd_in;
    tSeqWorkMode            task_cmd_out;
    int16                   act_on_in;
    int16                   act_on_out;

    int32                   sos_pos_err;
    int64                   sos_pos_fb;

    tSafeFuncCmdIn          cmd_in;
//-------------------------------------------------------------------------------------
}SAFE_FUNC;

//-------------------------------------------------------------------------------------


// safety function interface define
int16   KpiInitSafeFuncModule(SAFE_FUNC * m_safe, int16 n_axis);
int16   KpiInitSafeFuncVar(SAFE_FUNC * m_safe);
int16   KpiDoSafeFuncCtl(SAFE_FUNC * m_safe, void * m_sev);





#endif // SAFETYFUNC

////////////////////////////////////////////////// no more //////////////////////////////////////////////////
