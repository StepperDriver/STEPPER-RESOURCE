//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	sequence control Kernel algorithm design					//
//	file				:	SeqCtlKernel.h												//
//	Description			:	use for servo system sequence control						//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2016/03/17	|	googoltech		|		2016 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef	__SEQCTLKERNEL_H__
#define	__SEQCTLKERNEL_H__

//-------------------------------------------------------------------------------------
//								SEQUENCE CONTROL DESIGN
//-------------------------------------------------------------------------------------
#define             VEL_CMD_SET_NUM         8
#define             POS_CMD_SET_NUM         256

#define             IO_POINT_POS_TASK_NUM   4                                       // IO point position task number
// instruction work mode define use for general controller instruction input
#define 			IDLE_INS_MODE			0										// idle work mode in control word instruction
#define				HOME_INS_MODE			1										// homing work mode in control word instruction
#define				INTEP_POS_INS_MODE		2										// interpolated position work mode in control word instruction
#define				PROF_VEL_INS_MODE		3										// Profile velocity work mode in control word instruction
#define				PROF_TQR_INS_MODE		4										// Profile torque work mode in control word instruction
#define				SYN_POS_INS_MODE		5										// Cyclic synchronous position work mode in control instruction															
#define				SYN_VEL_INS_MODE		6										// Cyclic synchronous velocity work mode in control instruction
#define				SYN_TQR_INS_MODE		7										// Cyclic synchronous torque work mode in control instruction
#define				QUIK_STOP_INS_MODE		8										// quick stop work mode in control word instruction	

// driver instruction input source select
#define				DRV_CMD_DEFAULT_SRC             0
#define				DRV_CMD_GLINK2_SRC              1
#define				DRV_CMD_PULSE_ADC_SRC           2
#define             DRV_CMD_IO_PLUS_PC_PFIT_SRC     3
#define             DRV_CMD_EMBEDED_APP_SRC         4
#define             DRV_CMD_SENLES_PMSM_SRC         5
#define             DRV_CMD_IM_DRV_SRC              6

// user mode specified source select
#define				USR_MODE_FROM_CMD			0
#define				USR_MODE_FROM_FIXED_PRM		1

// error correct max number define
#define				ERR_CORECT_TBL_NUM_MAX		2048

#define             SLAVE_ERR_TAB_START_INX     2048                                // use for high resolution gantry control

// home type enum declare
#define             HOME_TYPE_NUM_35_DS402      35
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// parameter & mode define for task schedule in background procedure 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// user define sequence work mode
typedef	enum
{
	IDLE_SEQ_WORK			=	0,													// idle work mode in sequence control | IDLE_TASK_ID
	AOA_SEQ_WORK			=	1,													// adc offset adjust work mode in sequence control | AOA_TASK_ID
	MIPA_SEQ_WORK			=	2,													// motor initialize phase adjust work mode in sequence control | MIPA_TASK_ID
	MPSA_SEQ_WORK			=	3,													// motor parameter self acquire in sequence control | MPSA_TASK_ID
	COLD_SEQ_WORK			=	4,													// current open loop control work mode in sequence control | COLD_TASK_ID
	CCLD_SEQ_WORK			=	5,													// current closed loop control work mode in sequence control | CCLD_TASK_ID
	VCLD_SEQ_WORK			=	6,													// velocity closed loop control work mode in sequence control | VCLD_TASK_ID
	OPEN_VCTL_SEQ_WORK		=	7,													// open velocity control work mode in sequence control | POSCLD_TASK_ID
	CLOSED_VCTL_SEQ_WORK	=	8,													// close velocity control work mode in sequence control	| POSCLD_TASK_ID	
	FIX_PCTL_SEQ_WORK		=	9,			   										// fixed position control work mode in sequence control | POSCLD_TASK_ID
	TRA_PCTL_SEQ_WORK		=	10,													// track position control work mode in sequence control | POSCLD_TASK_ID
	STOP_VCTL_SEQ_WORK		=	11,													// stop velocity control work mode in sequence control | POSCLD_TASK_ID
	TQR_DISCHARGE_SEQ_WORK	=	12,													// motor torque discharge work mode in sequence control | POSCLD_TASK_ID
    AUTO_TUNNING_SEQ_WORK   =   13,                                                 // parameter auto-tunning for nonlinear controller in sequence control | ATUNG_TASK_ID
    ZPCAP_SEQ_WORK          =   14,                                                 // mechanic zero position capture word mode in sequence control | ZPCAP_TASK_ID
    FRSID_SEQ_WORK          =   15,                                                 // frequency response system identificationwork mode in sequence control | FRSID_TASK_ID
    HOME_SEQ_WORK           =   16,                                                 // mechanic home search and fix mode in sequence control | POSCLD_TASK_ID
    PAUSE_SEQ_WORK          =   17,                                                 // pause work mode in sequence control | POSCLD_TASK_ID
    STOP_VCTL_PFP_WORK      =   18,                                                 // stop velocity control work mode in press fitting process task | PFITCLD_TASK_ID
    JOG_VCTL_PFP_WORK       =   19,                                                 // open velocity control work mode in prepress fitting processfit task | PFITCLD_TASK_ID
    PRECLD_TRA_PFP_WORK     =   20,                                                 // pressure close loop control mode in press fitting process-fit task | PFITCLD_TASK_ID
    MIX_AUTO_PFP_WORK       =   21,                                                 // auto control mode in press fitting process task | PFITCLD_TASK_ID
    HOME_PFP_WORK           =   22,                                                 // home work mode in press fitting process task | PFITCLD_TASK_ID
    PRES_FCTL_SEQ_WORK      =   23,                                                 // pressure closed loop control mode in in sequence control | POSCLD_TASK_ID
    SENS_LESS_SEQ_WORK      =   24,                                                 // sensor less pmsm work mode in sequence control | SLSCLD_TASK_ID
    STOP_SENS_LESS_SEQ_WORK =   25,                                                 // sensor less stop work mode in sequence control | SLSCLD_TASK_ID
    PROF_VCTL_IM_SEQ_WORK   =   26,                                                 // profile velocity mode for induction motor sequence control |IMDRV_TASK_ID
    STOP_VCTL_IM_SEQ_WORK   =   27,                                                 // stop velocity mode for induction motor sequence control |IMDRV_TASK_ID
    REV_SEQ_WORK_MODE		=	0x8000
}tSeqWorkMode;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// parameter & mode define be advantage to real time task mode switch in interrupt 
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// position & velocity(POSCLD) control task mode define
typedef	enum
{
	STOP_VCTL_SERVO			=	0,													// stop in velocity mode 
	OPEN_VCTL_SERVO			=	1,													// open loop velocity control mode (no position control loop)
	CLOSED_VCTL_SERVO		=	2,													// closed loop velocity control mode (with position control in outside controller)
	FIX_PCTL_SERVO			=	3,													// fixed position control mode
	TRA_PCTL_SERVO			=	4,													// track position control mode
	TQR_DISCHG_SERVO		=	5,													// torque discharge control mode
    HOME_VCTL_SERVO         =   6,                                                  // home velocity control mode
    PAUSE_PCTL_SERVO        =   7,                                                  // pause position control mode
    PRES_FCTL_SERVO         =   8,                                                  // pressure closed loop control mode
    REV_SERVO_MODE			=	0x8000
}tSeqServoMode;

typedef	enum
{
	POS_CTL_POSCLD			=	0,													// position control mode in POSCLD ID task
	VEL_CTL_POSCLD			=	1,													// velocity control mode in POSCLD ID task
	CURR_CTL_POSCLD			=	2,													// current control mode in POSCLD ID task
    NOL_CTL_POSCLD          =   3,                                                  // nonlinear servo control mode in POSCLD ID task
    GTY_CTL_POSCLD          =   4,                                                  // gantry master&slave servo driver control
    PRE_CTL_POSCLD          =   5,                                                  // pressure control mode in POSCLD ID task
	REV_POSCLD_MODE			=	0x8000
}tSeqPoscldMode;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// position command input source select
typedef	enum
{
    EMBED_APP_PCMD			=	0,													// position command come from app in PC
    DSP_MAKER_PCMD			=	1,													// position command come from position command maker in DSP
	LINK_NET_PCMD			=	2,													// position command come from bus network
    PULSE_DIR_PCMD			=	3,													// position command come from pulse direction
    PT_INTERP_PCMD          =   4,                                                  // position command come from pt generator
    IO_POINT_SET_PCMD       =   5,                                                  // position command come from io point position set
    IO_TASK_SET_PCMD        =   6,                                                  // position command come from io task position command
    PC_POINT_SET_PCMD       =   7,                                                  // position command come from PC & CTRL by net
    NET_SYNC_INTERP_PCMD    =   8,                                                  // position command come from sync interpolation mode
    PROF_POS_NET_SET_PCMD   =   9,                                                  // position command come from ethercat net interface
    EXCI_SIG_PCMD           =   10,                                                 // position command come from exitation signal source module
	REV_PCMD_SEL			=	0x8000
}tSeqPcmdSel;
// position command direction select
typedef	enum
{
	POSITIVE_DIR_PCMD		=	0,													// positive direction with position command	
	NEGATIVE_DIR_PCMD		=	1,													// negative direction with position command
	REV_PCMD_DIR			=	0x8000
}tSeqPcmdDir;

// position Reciprocating motion state define
typedef	enum
{
	FORWARD_DIR_PREC			=	0,												// forward direction move in Reciprocating motion mode
	F2B_WAIT_PREC				=	1,												// stop and wait for next move between the forward move to backward move
	BACKWARD_DIR_PREC			=	2,												// backward direction move in Reciprocating motion mode
	B2F_WAIT_PREC				=	3,												// stop and wait for next move between the backward move to forward move	
	REV_MOVE_PREC				=	0x8000
}tPRecMoveState;
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// velocity command input source select
typedef	enum
{
    PC_USER_VCMD			=	0,													// velocity command come from app in PC
    DSP_SET_VCMD			=	1,													// velocity command come from velocity command set value in DSP
    LINK_NET_VCMD			=	2,													// velocity command come from bus network
    ANALOG_VCMD				=	3,													// velocity command come from analog signal input
    EMBED_APP_VCMD          =   4,                                                  // velocity command come from embedded application output
    PROF_VEL_NET_SET_VCMD   =   5,                                                  // velocity command come from thercat net interface
    EXCI_SIG_VCMD           =   6,                                                  // velocity command come from exitation signal source module
	REV_VCMD_SEL			=	0x8000
}tSeqVcmdSel;
// velocity command direction select
typedef	enum
{
	POSITIVE_DIR_VCMD		=	0,													// positive direction with velocity command
	NEGATIVE_DIR_VCMD		=	1,													// negative direction with velocity command
	REV_VCMD_DIR			=	0x8000
}tSeqVcmdDir;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// current command input source select
typedef	enum
{
	PC_USER_CCMD			=	0,													// current command come from app in PC
	DSP_SET_CCMD			=	1,													// current command come from current command set value in DSP
	LINK_NET_CCMD			=	2,													// current command come from bus network
	ANALOG_CCMD				=	3,													// current command come from analog signal input
    GANTY_NET_CCMD			=	4,													// current command come from ganty master
    EXCI_SIG_CCMD           =   5,                                                  // current command come from exitation signal source module
	REV_CCMD_SEL			=	0x8000
}tSeqCcmdSel;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// current command direction select
typedef	enum
{
	POSITIVE_DIR_CCMD		=	0,													// positive direction with current command
	NEGATIVE_DIR_CCMD		=	1,													// negative direction with current command
	REV_CCMD_DIR			=	0x8000
}tSeqCcmdDir;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// pressure command input source select
typedef	enum
{
    PC_USER_FCMD			=	0,													// force command come from app in PC
    DSP_SET_FCMD			=	1,													// force command come from current command set value in DSP
    LINK_NET_FCMD			=	2,													// force command come from bus network
    ANALOG_FCMD				=	3,													// force command come from analog signal input
    EMBED_APP_FCMD			=	4,													// force command come from embedded application output
    REV_FCMD_SEL			=	0x8000
}tSeqFcmdSel;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef	enum
{
    NORMAL_WORK_GTY_SEQ         =   0,                                              // the normal work mode fot gantry
    SLAVE_HOMING_GTY_SEQ        =	1,												// slave homing state of gantry
    SLAVE_HOMED_GTY_SEQ         =	2,												// slave home finished of gantry
    MASTER_HOMING_GTY_SEQ       =   3,                                              // mater homing state of gantry
    MASTER_HOMED_GTY_SEQ        =   4,                                              // master home finished of gantry
    REV_GTY_DB_HOME_SEQ			=	0x8000
}tSeqGtyDbHome;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef	enum
{
    SW_JUDG_BY_IO_SEQ           =   0,                                              // control parameter switch judge by IO input
    SW_JUDG_BY_CUR_LEVL         =   1,
    REV_SW_JUDG_SEQ             =	0x8000
}tSeqPrmSwJudgSel;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef	enum
{
    INIT_FIXED_SENLS            =   0,                                              // fixed state for initialization
    OPEN_START_SENLS            =   1,                                              // open start state
    VCLD_RUN_SENLS              =   2,                                              // velocity closed run state
    REV_SENS_LESS               =	0x8000
}tSeqSensLesState;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef	enum
{
    STOP_VCTL_ASYNM             =	0,												// stop in velocity mode of induction motors
    PROF_VCTL_ASYNM             =	1,                                              // profile velocity mode of induction motors
    REV_ASYNM_MODE              =	0x8000
}tSeqAsynMotMode;

typedef	enum
{
    PC_CMD_USCS                 =   0,                                              // empty application module
    FIELD_BUS_CMD_USCS          =	1,                                              // force position control art function
    IO_CMD_USCS                 =   2,                                              // advance point position control
    REV_CMD_USCS                =	0x8000
}tUsrSeqCmdSrc;



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef	enum
{
    READY_SPCOCS                =   0,                                              // ready state of pressure control compensation
    INIT_SPCOCS                 =   1,                                              // initialization state for pressure control compensation
    PCTLOUT_SPCOCS              =   2,                                              // pressure control output state
    CLEAR_SPCOCS                =   3,                                              // clear state for pressure control
    REV_SPCOCS                  =	0x8000
}tSeqPCtlCmpState;


//-------------------------------------------------------------------------------------
//					   		sequence module mask option 
//-------------------------------------------------------------------------------------
typedef struct	seq_mask_bits
{
    Uint16		CURF	: 1;                                                        // current feedback mask bit
    Uint16		VELF	: 1;                                                        // velocity feedback mask bit
    Uint16		POSF	: 1;                                                        // position feedback mask bit
    Uint16		STO		: 1;                                                        // STO response | 0/response, 1/not response
	
    Uint16		GLE		: 1;                                                        // glink two net error | 0/no error, 1/net error
    Uint16      LINC    : 1;                                                        // linear controler mask flag | 0/adopt linear controller,1/adopt nonlinear controller
	Uint16		LGEAR	: 1;														// gear c/d for link position command converse
    Uint16      ERRC    : 1;                                                        // position error correction enable bit | 0/disable, 1/enable

    Uint16      GTRY    : 1;                                                        // gantry control enable bit | 1/enable,0/disable
    Uint16      DDER    : 1;                                                        // error correction for DD motor enable bit | 1/enable, 0/disable
    Uint16      PFMAF   : 1;                                                        // position feedback maf enable bit | 1/enable, 0/disable
	Uint16		HCCTL	: 1;														// high speed current command sample mode enable bit | 1/enable, 0/disable
	
    Uint16		IOABS	: 1;														// IO point position ABS of ENC motion mode | 0/ABS, 1/ENC
    Uint16      MERRC   : 1;                                                        // error correction for master encoder | 0/disable, 1/enable
    Uint16      SERRC   : 1;                                                        // error correction for slave encoder | 0/disable, 1/enable

    Uint16		SFPL	: 1;	                                                    // software position limit enable bit | 0/disable, 1/enable
}SEQ_MASK_BITS;


typedef	union
{
	Uint16					all;
	SEQ_MASK_BITS			bit; 
}tSeqMaskFlag;

//-------------------------------------------------------------------------------------
//					   		sequence module config option
//-------------------------------------------------------------------------------------
typedef struct	seq_cfg_bits
{
    Uint16		FIXA	: 1;                                                        // fix special planner parameter enable bit | 1/enable, 0/disable
    Uint16      ECDIR   : 1;                                                        // direction of error compensation value add to encoder variable in FPGA
    Uint16      GLKDIR  : 1;                                                        // direction of position command from glink2 | 1/neagtive,0/positve
    Uint16      PERRF   : 1;                                                        // position error feedback enable bit | 1/enable,0/disable

    Uint16      GTRYW   : 1;                                                        // gtry bit write mask bit | 1/enable write gtry bit,0/disable write gtry bit
    Uint16      PTSYN   : 1;                                                        // pt sync register mask bit | 1/mask pt sync register status,0/enable pt sync register mask bit
    Uint16      TQRLIM  : 1;                                                        // tqr limit parameter switch by velocity value | 1/enable,0/disable
    Uint16      PVTQR   : 1;                                                        // torque feedforward enable bit in position or velocity control mode | 0/enable,1/mask

    Uint16      ILC     : 1;                                                        // iterative learn control enable bit | 1/enable,0/disable
    Uint16      GTSHM   : 1;                                                        // slave homing enable bit in gantry control | 1/enable slave homing function,0/disable slave homing
    Uint16      PCSHM   : 1;                                                        // slave homing enable bit in gantry control at pc mode | 1/enable,0/disable
    Uint16      DFSHM   : 1;                                                        // default slave homing enable bit in gantry control | 1/enable,0/disable

    Uint16      ECQLIM  : 1;                                                        // current reference delay limit between encoder sync to pcmd | 1/enable, 0/disable
    Uint16      PIPMOD  : 1;                                                        // position command interpolation mode | 0/second order interpolation, 1/first order interpolatioin
    Uint16      IOLIM   : 1;                                                        // position limit function enable bit | 1/enable, 0/disable
    Uint16		IOPPABS	: 1;                                                        // IO point position motion mode initialize position | 0/zero pos offset, 1/fix pos offset
}SEQ_CFG_BITS;


typedef	union
{
    Uint16					all;
    SEQ_CFG_BITS			bit;
}tSeqCfgOption;



//-------------------------------------------------------------------------------------
//					   		sequence module user define config bit
//-------------------------------------------------------------------------------------
typedef struct	usr_cfg_bits
{
    Uint16		UTEST0  : 1;                                                        // test variable0 enable bit
    Uint16      UTEST1  : 1;                                                        // test variable1 enable bit
    Uint16      UTEST2  : 1;                                                        // test variable2 enable bit
    Uint16      UTEST3  : 1;                                                        // test variable3 enable bit

    Uint16		rsvd	: 12;                                                       // reserve
}USR_CFG_BITS;


typedef	union
{
    Uint16					all;
    USR_CFG_BITS			bit;
}tUsrCfgOption;




//-------------------------------------------------------------------------------------
//					   		sequence module config option2
//-------------------------------------------------------------------------------------
typedef struct	seq_cfg2_bits
{
    Uint16		MSEREC      : 1;                                                        // take corrective action to master&slave encoder accumulate variable before poscld in gantry mode | 1/enable,0/disable
    Uint16      AOINCREC    : 1;                                                        // absolute or increment corrective to master&slave encoder in gantry mode | 0/absolute,1/increment
    Uint16      LERAORROT   : 1;                                                        // corrective in linear or rotate mode to master&slave encoder in gantry mode| 0/linear mode, 1/rotate mode
    Uint16      CSPDLIM     : 1;                                                        // speed limit in current control mode enable bit | 0/disable, 1/enable

    Uint16      SIOMUABS    : 1;                                                        // signal or muti absolute use for master&slave adjust | 0/signal, 1/muti cycle
    Uint16      POMPF       : 1;                                                        // power on motor phase find enable bit | 1/enable, 0/disable
    Uint16      IOLIMMOD    : 1;                                                        // io limit mode | 0/mode one, 1/mode two
    Uint16      ENCERRC     : 1;                                                        // encoder error compensation enable bit |0/disable, 1/enable

    Uint16      PCSFPL      : 1;                                                        // software limit base on PC command source | 1/enable, 0/disable
    Uint16      PRMSWBYCUR  : 1;                                                        // loop parameter switch by current level
    Uint16      CSPDLIMEX   : 1;                                                        // extern mode for speed limit in current control mode
    Uint16      VIUFWKSAT   : 1;                                                        // speed loop integral anti saturation in fwk mode | 1/enable, 0/disable

    Uint16      ADCSFPL     : 1;                                                        // software limit base on adc input
    Uint16      ADCSFPLDIR  : 1;                                                        // direction of software limit base on adc input |0/positive direction, 1/negative direction
    Uint16      MOTHEATING  : 1;                                                        // motor heating funciton enable bit | 1/ENABLE, 0/DISABLE
    Uint16      IDPLUSEN    : 1;                                                        // motor d axis current plus compensation enable bit | 1/ENABLE, 0/DISABLE
}SEQ_CFG2_BITS;


typedef	union
{
    Uint16					all;
    SEQ_CFG2_BITS			bit;
}tSeqCfgOption2;


//-------------------------------------------------------------------------------------
//					   		sequence module config option3
//-------------------------------------------------------------------------------------
typedef struct	seq_cfg3_bits
{
    Uint16		VCTLPLUSPRECTL   : 1;                                                    // velocity control plus pressure compensation | 1/enable, 0/disable
    Uint16      PRECTLEN         : 1;                                                    // pressure control compensation output enable bit | 1/enable, 0/disable
    Uint16      PRECTLOUTDIR     : 1;                                                    // pressure control output direction | 0/positive, 1/negative
    Uint16      IFBSEL           : 1;                                                    // q axis current feedback | 0/after filter, 1/actual value

    Uint16      IDCRUNEN         : 1;                                                    // motor d axis current plus compensation in motor run state | 1/enable,0/disable
    Uint16      SAFEFUNCEN       : 1;                                                    // safety function module enable bit |1/enable, 0/disable
    Uint16      PRESPRFESTEN     : 1;                                                    // pressure spring force estimate enable bit | 1/enable, 0/disable

    Uint16      rsvd             : 9;                                                    // reserve bits
}SEQ_CFG3_BITS;


typedef	union
{
    Uint16					all;
    SEQ_CFG3_BITS			bit;
}tSeqCfgOption3;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// servo driver instruction struct define
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
typedef struct	ins_ctlw_bits
{
	Uint16		SO		: 1;														// servo enable instruction bit
	Uint16		EO		: 1;														// enable operation instruction bit
	Uint16		FR		: 1;														// system reset instruction bit
	Uint16		EV		: 1;														// voltage enable instruction bit

	Uint16		OMS		: 4;														// servo driver work mode	

	Uint16		res		: 8;														// reserved
}INS_CTLW_BITS;


typedef	union
{
	Uint16					all;
	INS_CTLW_BITS			bit; 
}tDrvInsCtlW;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
typedef struct	ins_stsw_bits
{
	Uint16		RTSO	: 1;														// servo ready state status
	Uint16		SOS		: 1;														// servo on state status
	Uint16		OES		: 1;														// operation enable status
	Uint16		VES		: 1;														// voltage enable status

	Uint16		RSS		: 1;														// motor running status
	Uint16		TRS		: 1;														// target reached status
	Uint16		FALT	: 1;														// servo fault status
	Uint16		res1	: 1;														// reserved

	Uint16		OMSS	: 4;														// driver work mode status

    Uint16		res2	: 4;														// reserved
}INS_STSW_BITS;


typedef	union
{
	Uint16					all;
	INS_STSW_BITS			bit; 
}tDrvInsStsW;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

typedef		struct	io_pos_task
{
    int32                   pos_set;                                                // position command set for IO point position task
    int32                   max_spd;                                                // maximum speed set for IO point position task
    int32                   acc;                                                    // accrate of current IO point position task
    int32                   dec;                                                    // decrate of current IO point position task
}IO_POS_TASK;


//-------------------------------------------------------------------------------------
//						SEQUENCE CONTROL PARAMETER STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	seq_ctl_prm
{
// user define work task mode parameter
	tSeqWorkMode			usr_mode;												// user define work task mode
// POSCLD ID task sequence control parameter define
	tSeqServoMode			sev_mode_tmp;											// servo work mode temper in POSCLD task
	tSeqServoMode			sev_mode;												// servo work mode in POSCLD task 
	
	tSeqPoscldMode			pov_mode;												// position or velocity control mode switch in POSCLD task 
// position sequence control parameter
	tSeqPcmdSel				psrc_sel;												// position reference source select
	tSeqPcmdDir				posr_dir;												// position reference direction
	int32					fix_pos;												// fixed position value | 0 ~ [line_mum-1]
	int32					zcap_pos;												// Z capture position value | 0 ~ [line_mum-1]

	int32					fix_err_lim;											// fixing position error limit for position fixed judgment | unit[pulse]
	int16					fix_pos_times;											// delay times to fixing | unit[scan]
// velocity sequence control parameter
	tSeqVcmdSel				vsrc_sel;												// velocity reference source select
	tSeqVcmdDir				velr_dir;												// velocity reference direction
// accelerate & decelerate parameter define for only for app tuning
	int32					vpacc;													// accelerate parameter
	int32					vpdec;													// decelerate parameter		
// velocity reference setting value in DSP for setting value velocity closed control
	int16					vcmd_set_inx;											// index for velocity command setting value select
	int32					stop_vel_lim;											// velocity stopped success judge condition
	int32					vcmd_set[VEL_CMD_SET_NUM];								// array for storage velocity command setting value
// driver command instruction source select
	int16					cmd_src_sel;											// servo driver command instruction source select | 0/default, 1/glink2
// current sequence control parameter
	tSeqCcmdSel				csrc_sel;												// current reference source select
	tSeqCcmdDir				ccmd_dir;												// current reference direction select
	int32					kccmd_to_iqr;											// convert coefficient from current command to iq reference | [(Irate/10)/1000] ---> [15000---(Imax/10)] 
	int32					kiqr_to_ccmd;											// convert coefficient from iq reference to current command | [15000---(Imax/10)] ---> [(Irate/10)/1000]
// user mode configure
	tSeqWorkMode			usr_mode_fixed;											// fixed user mode set parameter after system power on 
	int16					usr_mode_cfg;											// user mode config | 0\user mode set by specified cmd source, 1\user mode set by fixed parameter in DSP									
// motion  parameter define for user debug
	int16					move_mode;												// position move mode for user debug | 0\single direction motion mode,1\Reciprocating motion mode
	int16					rec_mov_en;												// Reciprocating movie enable variable | 0/DISABLE, 1/ENABLE
	int32					move_delay_times;										// Reciprocating motion interval delay times		
// sequence mask flag
	tSeqMaskFlag			mask_flag;												// sequence mask flag variable
// parameter define for error correction
    int32                   err_pos_intv;                                           // the interval of position error correction
    int16                   err_tbl_num;                                            // effective data number table for position error correction
// position reference setting value in DSP for setting value position closed control
    int16                   pcmd_set_inx;                                           // index for position command setting value select
    int16                   pcmd_set_mv_mode;                                       // move mode for point position motion | 0/clockwise, 1/counter-clockwise, 2/shortest path, 3/direction by Positive and negative of position command
    int32                   pcmd_set[POS_CMD_SET_NUM];                              // array for storage position command setting value
// encoder err position interval
	int32					enc_err_pos_intv;										// intervar of position error for encoder
// parameter define for IO point position task
    IO_POS_TASK             io_task_cfg[IO_POINT_POS_TASK_NUM];                     // parameter define for io point position task

    int16                   fix_mv_mode;                                            // move mode of fix | 0/shortest path, 1/clockwise, 2/counter-clockwise
// pc point position mode parameter define
    int32                   kln_enc_to_mkr;                                         // line number tranform coefficient from encoder to position maker | unit[Q16]
    int64                   pc_pcmd_set_ofst;                                       // ofset for pc point position Coordinate origin set
    int64                   soft_pos_lim_pos;                                       // positive position limit of software
    int64                   soft_pos_lim_neg;                                       // negative position limit of software    
// fix planning parameter
    int32                   fix_max_spd;                                            // maximum speed set for fix position mode
    int32                   fix_acc;                                                // accrate of fix position mode
    int32                   fix_dec;                                                // decrate of fix position mode

    int32                   nom_max_spd;                                            // maximum speed set for nominal position mode
    int32                   nom_acc;                                                // accrate of for nominal position mode
    int32                   nom_dec;                                                // decrate of for nominal position mode

    tSeqCfgOption           cfg_opt;                                                // sequence config option parameter
//-------------------------------------------------------------------------------------------------------------------
    int16                   tqr_abs_lim_fst;                                        // the first stage of torque limit | Q12
    int16                   tqr_abs_lim_sec;                                        // the second stage of torque limit | Q12
    int32                   tqr_lim_sw_spd_ulim;									// velocity control loop torque limit switch upper speed limit | 2^24/Nos
    int32                   tqr_lim_sw_spd_llim;                                    // velocity control loop torque limit switch lower speed limit | 2^24/Nos
//-------------------------------------------------------------------------------------------------------------------
    int16                   mst_slv_sw_tim;                                         // switch time between master and slave
    int32                   mst_slv_home_err_lim;                                   // home error limit betweent master and slave
//-------------------------------------------------------------------------------------------------------------------
    Uint16                  iqr_abs_lim;                                            // iq reference absolute limit bwteen the sync form encoder to pcmd | 15000/Imax
    int16                   iqr_lim_delay_tim;                                      // delay time for iqr limit

    tUsrCfgOption           usr_cfg;                                                // user config option parameter
//-------------------------------------------------------------------------------------------------------------------
    int16                   pcmd_ip_tim;                                            // position command interpolation times | unit[scan of position loop]
    tSeqPrmSwJudgSel        ctl_prm_sw_judg;                                        // control parameter switch judge select
//-------------------------------------------------------------------------------------------------------------------
    tSeqCfgOption2          cfg_opt2;                                               // sequence config option2 parameter

    int32                   mst_abs_enc_org;                                        // origin point set up value of master absolute encoder
    int32                   slv_abs_enc_org;                                        // origin point set up value of slave absolute encoder
//-------------------------------------------------------------------------------------------------------------------
    int32                   prof_pcmd_gear_n;                                       // the numerator of gear for prof position mode command translation
    int32                   prof_pcmd_gear_d;                                       // the denominator of gear for prof position mode command translation

    int32                   k_prof_vtrg_to_vmd;                                     // convert coefficient from velocity target to velocity command | [Q12]
//-------------------------------------------------------------------------------------------------------------------
    int32                   ccld_spd_ulim;                                          // velocity upper limit in current control mode | unit[2^24/Nos]
    int32                   ccld_spd_llim;                                          // velocity lower limit in current control mode | unit[2^24/Nos]
//-------------------------------------------------------------------------------------------------------------------
    int32                   mst_enc_muti_org;                                       // muti cycle value of master absolute encoder
    int32                   slv_enc_muti_org;                                       // muti cycle value of slave absolute encoder
//-------------------------------------------------------------------------------------------------------------------
    int32                   pre_cmd_set;                                            // the setting command for pressure closed control input
    tSeqFcmdSel             fsrc_sel;                                               // pressure command source
//-------------------------------------------------------------------------------------------------------------------
    int32                   kspd_to_dphie;                                          // converse coefficient from motor speed to delta postion in electrical | unit[Q32 = Q24 + Q8]
// asynchronous motor parameter delcare
    int32                   kspd_to_elec_hz;                                        //  converse coefficient from motor speed to frequent(0.01hz) in electrical | unit[Q24]

    tUsrSeqCmdSrc           usr_cmd_src;                                            // command source select for user
    int16                   flux_id_cmd;                                            // d axis current command for IM motor rotor flux | unit[15000/Imax]
//-------------------------------------------------------------------------------------------------------------------
    int16                   ctlp_sw_curr_ulim;                                      // upper current limit for loop parameter switch
    int16                   ctlp_sw_curr_llim;                                      // lower current limit for loop parameter switch
//-------------------------------------------------------------------------------------------------------------------
    int16                   idr_heat_comp;                                          // heat compensation d axis current value for motor heating | unit[15000/Imax]
    int16                   idr_rmp_deta;                                           // d axis current compensation ramp deta parameter | unit[15000/Imax/ms]
//-------------------------------------------------------------------------------------------------------------------
    tSeqCfgOption3          cfg_opt3;                                               // config option three parameter
//-------------------------------------------------------------------------------------------------------------------
    int16                   zcap_spd_lim;                                           // zcap mode can working when speed lower than limit | unit[16384/Nos]
//-------------------------------------------------------------------------------------------------------------------
// the end of parameter define
}SEQ_CTL_PRM;

typedef		struct	seq_ctl
{
// sequence control parameter define
	SEQ_CTL_PRM			prm;														// parameter object define
// velocity closed control variable define
	int16				stop_flag;													// velocity stop
	int32				vcmd_in;													// velocity command input
	int32				abs_spd;													// absolute speed value for stop state judgment
// position closed control variable define
	int16				fix_pos_flag;												// fixing position flag | TRUE(fixed),FALSE(fixing)
	int16				fix_pos_cnt;												// fixing position control count			

	int64				pcmd_in;													// absolute position command input
	int64				pcmd_in_lst;												// absolute position command input in the last time 
	int64				pcmd_fix;													// fix positioning position command input
	int64				fix_pos_err;												// fix position error in real time
	
	int32				dpcmd_in;													// delta position command input
	int32				dpcmd;														// delta position command output
	int32				pcmd_out;													// for simple position command ramp output in PC user mode 
	int32				pcmd_out_lst;												// the last position command ramp output in PC user mode
//  current closed control variable define
	int32				ccmd_in;													// current command input
	int32				ccmd_out;													// current command output after current unit convert
	int16				iq_cmd;														// predict iq command	
// servo drv command instruction variable define
	tDrvInsCtlW			ctl_word;													// control word in servo driver instruction
	tDrvInsStsW			sts_word;													// status word in instruction
// motion  variable define for user debug
	tPRecMoveState		mov_rec_state;												// position Reciprocate move current state
    int32				mov_delay_cnt;												// move delay count variable
// accumulate position command variable
    int64               acc_pcmd;                                                   // accumulate position command
// variable define for position error correction
    int64               acc_pcmd_ec;                                                // accumulate position command for error correction
    int64               acc_pcmd_ec_lst;                                            // the last accumulate position command for error correction
    int32               dpcmd_tmp;                                                  // temporary variable of delta position command
// variable define for position reference setting value control
    int32               pcmd_set_real;                                              // the realtime position command set value
    int32               pcmd_set_real_lst;                                          // the last position command set value
    int16               cnt;                                                        // count variable
    int16               pcmd_set_reached_flag;                                      // position command reached flag | 1/reached, 0/not reached
	
	int16				opera_en_flag_lst;											// io point position mode enable operation flag
// master and slave encoder error compensation for gantry control
    int64               acc_mpfb_ec;                                                // accumulate variable of master position feedback
    int64               acc_mpfb_ec_lst;                                            // accumulate variable of the last master position feedback
    int64               acc_spfb_ec;                                                // accumulate variable of slave position feedback
    int64               acc_spfb_ec_lst;                                            // accumulate variable of the last slave position feedback
// variable define for current IO task
    int16               curr_io_task;                                               // number of current IO task module
    int16               io_task_en_flag;                                            // enable flag of IO task
// variable define for pc point position
    int16               soft_pos_lim_flag;                                          // software position limit flag
    int16               soft_neg_lim_flag;                                          // software negative limit flag

    int64               pc_pcmd_set_in;                                             // pc point position command input
    int64               pc_pcmd_set;                                                // pc point position command input
// pause mode variable define
    int64               pause_pcmd_in;                                              // pause position command in
    int16               pause_finish_flag;                                          // pause finish flag | 0/pause no finished,1/pause finished
	int16				pulse_ref_cnt;												// pulse reference count  
	int16				pulse_ref_cnt_lst;											// the last pulse reference count value
// variable define for clear alarm
    tDrvInsCtlW         ctl_word_lst;                                               // the last state of control word
    int16               tqr_abs_lim_rt;                                             // the real time tqr limit value | Q12
// reciprocating motion variable define
    int16               rec_mov_cnt;                                                // reciprocating motion count variable
    int16               rec_mov_inx;                                                // the index between reciprocating move
    int16               rec_mov_lth;                                                // the data length of reciprocating move

    int16               ilc_iqrc;                                                   // iq reference compensation variable
// gantry slave error compensation mask variable
    int16               enc_err_cmp_msk_flag;                                       // 1/mask encoder error compensation function,0/enable

    tSeqGtyDbHome       gty_db_home_state;                                          // gantry double home state
    int16               db_home_cnt;                                                // double home count variable for gantry control

    int32               mst_home_err;                                               // master home error in gantry control
    int32               slv_home_err;                                               // slave home error in gantry control
    int32               mst_slv_delt_err;                                           // delta home error between master and slave in for gantry control
// iqr delay limit count variable
    int16               iqr_lim_cnt;                                                // count variable for iqr limit
    int16               iqr_abs_lim_flag;                                           // iqr absolute limit flag
// user define vaiable for test
    int16               usr_test_var[4];                                            // user test variable array
// user define vaiable for test
    int16               pcmd_ip_cnt;                                                // position command interpolation count variable
    int32               pcmd_ip_remd;                                               // remainder of position command interpolation
    int32               dpcmd_ip_in;                                                // delta position command input of interpolation module
    int32               dpcmd_ip_out;                                               // delta position command output of interpolation module

    int32               dpcmd_out;                                                  // ouput if dpcmd

    int32               abs_pos_ofst;                                               // absolute position offset for IO point position or IO task work
// use for IO lim pcmd count
    int64               acc_dpcmd_out;                                              // accumulate delta pcmd output
    int64               acc_dpcmd;                                                  // accumulate delta pcmd
// use for velocity limit in current control mode
    int16               iqc_cmp_spl;                                                // current compensation value for speed limit
// use for pressure control mode
    int32               pre_cmd_out;                                                // pressure command output
// sensor less control variable define
    tSeqSensLesState    seles_run_state;                                            // sensor less run state
    Uint16              pos_elec_tmp;                                               // electronics position temp
// asynchronous motor control mode variable define
    tSeqAsynMotMode     imc_mode_tmp;                                              // asynchronous motor mode temporary
    tSeqAsynMotMode     imc_mode;                                                  // asynchronous motor mode

    tDrvInsCtlW			usr_ctl_word;                                               // control word in servo driver instruction
    tDrvInsCtlW			usr_ctl_word_lst;                                           // control word in servo driver instruction
    tDrvInsStsW			usr_sts_word;												// status word in instruction

    int32               vcmd_out;                                                   // velocity command output for inductor motor driver
// variable define for embedded app
    int16               eap_prof_bypas_flag;                                        // embedded app planner bypass flag | FALSE/through, TRUE/bypass
// variable define for control parameter switch
    int16               ctlp_sw_flag;                                               // software parameter switch flag
// variable define for motor heating
    int16               idr_comp_rt;                                                // real time d axis current compensation value
// variable define for velocity control plus pressure control output    
    tSeqPCtlCmpState    pctl_cmp_state;                                             // pressure control compensation state
    int32               pctl_out;                                                   // pressure control output variable
// sequence control function pointer declare
    int16	(* pfInitSeqCtlModule)(struct seq_ctl * m_ctl, void * m_curr, void * m_sev, int16 n_axis);
    int16	(* pfInitSeqCtlVar)(struct seq_ctl * m_ctl, void * m_sev, int16 n_axis);
	int16	(* pfSeqBackGroundRout)(struct seq_ctl * m_ctl, void * m_sev, void * m_schd);
	int16	(* pfSeqServoCtlIsr)(struct seq_ctl * m_ctl, void * m_sev, void * m_task);
	int16	(* pfCycDrvCmdUpdate)(struct seq_ctl * m_ctl, void * m_sev, int16 n_axis);
}SEQ_CTL;


// function declare
int16	KpiInitSeqCtlModule(SEQ_CTL * m_ctl, void * m_curr, void * m_sev, int16 n_axis);
int16	KpiInitSeqCtlVar(SEQ_CTL * m_ctl, void * m_sev, int16 n_axis);
int16	KpiSeqBackGroundRout(SEQ_CTL * m_ctl, void * m_sev, void * m_schd);
int16	KpiSeqServoCtlIsr(SEQ_CTL * m_ctl, void * m_sev, void * m_task);
int16	KpiCycDrvCmdUpdate(SEQ_CTL * m_ctl,void * m_sev, int16 n_axis);

int16   KpiGetMasterDeltaPosFeedback(SEQ_CTL * m_ctl, void * m_sev, int32 * dpfm);
int16   KpiGetSlaveDeltaPosFeedback(SEQ_CTL * m_ctl, void * m_sev, int32 * dpfs);

int16   KpiErrCompAccPcmdEcCal(SEQ_CTL * m_ctl);
int16   KpiSeqTqrLimInDiffSpd(SEQ_CTL * m_ctl, void * m_sev);

int16	KpiSeqSensLessServoCtlIsr(SEQ_CTL * m_ctl, void * m_sev, void * m_task);

int16	KpiSeqAsynMotCtlIsr(SEQ_CTL * m_ctl, void * m_sev, void * m_task);
int16   KpiEncErrCompensation(SEQ_CTL * m_ctl, void * m_sev);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// parameter & mode define for task schedule in background procedure
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



// user define sequence stage mode
typedef	enum
{
    INIT_STAGE_APIO				=	0,												// idle work mode in sequence control | IDLE_TASK_ID
    GRAD_ONE_STAGE_APIO			=	1,
    GRAD_ONE_RELAY_STATE_APIO	=	2,
    GRAD_TWO_STATE_APIO			=	3,
    GRAD_TWO_RELAY_STATE_APIO	=	4,
    GRAD_THREE_STATE_APIO       =	5,
    REV_SEQ_STATE_MODE_APIO		=	0x8000
}tSeqStageMode;


// user define sequence stage mode
typedef	enum
{
    DEFAULT_OPTION_APIO         =	0,												// default option mode
    MIPA_PLUS_OPTION_APIO		=	1,                                              // do motor initialize position adjust first
    MIPA_PLUS_USER_APIO         =	2,                                              // grad one/MIPA, grad three/user set
    NORMAL_PLUS_USER_APIO		=	3,                                              // grad one/IDLE, grad three/user set
    MIPA_PLUS_TQRC_MODE_APIO    =   4,                                              // grad one/MIPA, grad three/TQR
	REV_USR_STATE_OPTION_APIO	=	0x8000
}tUsrStageOption;


//-------------------------------------------------------------------------------------
//					   		apio module mask option
//-------------------------------------------------------------------------------------
typedef struct	APIO_mask_bits
{
    Uint16		START	: 1;                                                        // servo on mask bit
    Uint16		STOP	: 1;                                                        // emergency stop mask bit
    Uint16		CLEAR	: 1;                                                        // clear alarm mask bit
    Uint16		MDSW	: 1;                                                        // mode switch mask bit

    Uint16		FIX		: 1;                                                        // fix mask bit
    Uint16      HOME    : 1;                                                        // homing mask bit

    Uint16      AORP    : 1;                                                        // positon pulse mode or analog velocity mode for tapping | 0/analog tapping,1/pulse tapping
    Uint16      EXOIN   : 1;                                                        // seq work mode from outside mode or from inside mode | 0/outside task mode, 1/inside task mode
	Uint16		ZCEN	: 1;														// Z capture enable
    Uint16      TNEST   : 1;                                                        // IO task nest mask bit | 0/enable IO task nest, 1/disable IO task nest

    Uint16		POD		: 1;														// pulse or deg unit select in IO task module | 0/pulse, 1/deg
    Uint16      ECPS    : 1;                                                        // position command sync with position feedback in ethercat | 1/enable position sync in servo on instantaneous
    Uint16      ABSPS   : 1;                                                        // position command sync in absolute mode | 1/enable absolute position sync,0/disable
    Uint16      ATLSW   : 1;                                                        // absolute torque limit switch enable bit | 1/enable,0/disable

    Uint16      AIDZ    : 1;                                                        // dead zone enable for analog command input |1/enable, 0/disable

    Uint16		AITQL	: 1;                                                        // Analog input for torque saturation limit | 1/enable, 0/disable
}APIO_MASK_BITS;


typedef	union
{
    Uint16					all;
    APIO_MASK_BITS			bit;
}tApioMaskFlag;



//-------------------------------------------------------------------------------------
//					   		sequence module mask option
//-------------------------------------------------------------------------------------
typedef struct	APIO_cfg_opt_bits
{
    Uint16		AOTQR	: 1;                                                        //  Analog output for torque reference output | 1/enable,0/disable
    Uint16		rsvd	: 15;                                                       // reserved bits
}APIO_CFG_OPT_BITS;


typedef	union
{
    Uint16					all;
    APIO_CFG_OPT_BITS       bit;
}tApioCfgOpt;



//-------------------------------------------------------------------------------------
//					   		Hardware peripheral config option
//-------------------------------------------------------------------------------------
typedef struct	hwp_cfg_bits
{
    Uint32      ADSE    : 2;                                                        // adc input channel select | 0/ex adc channel0,1/ex adc channel1, 2/built-in adc sample channel0, 3,built-in adc sample channel1

    Uint32		rsvd	: 30;                                                       // rsvd
}HWP_CFG_BITS;


typedef	union
{
    Uint32					all;
    HWP_CFG_BITS			bit;
}tHwpCfgOption;


//-------------------------------------------------------------------------------------
//					   		sequence module mask option
//-------------------------------------------------------------------------------------
typedef struct	io_task_mask_bits
{
    Uint16		TASK0	: 1;                                                        // servo on mask bit
    Uint16		TASK1	: 1;                                                        // emergency stop mask bit
    Uint16		TASK2	: 1;                                                        // clear alarm mask bit
    Uint16		TASK3	: 1;                                                        // mode switch mask bit

    Uint16      rsvd    : 12;                                                       // reserved bits
}IO_TASK_MASK_BITS;


typedef	union
{
    Uint16                      all;
    IO_TASK_MASK_BITS			bit;
}tIoTaskMaskFlag;




/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef		struct	apio_conf_prm
{
    tApioMaskFlag       mask_flag;                                                  // IO function mask flag
// input IO MASK parameter define
    Uint16              start_ioi_mask;                                             // servo driver start IO mask value
    Uint16              stop_ioi_mask;                                              // servo driver stop IO mask value
    Uint16              clear_ioi_mask;                                             // servo driver clear IO mask value
    Uint16              mode_sw_ioi_mask;                                           // servo driver mode switch IO mask value
    Uint16              fix_ioi_mask;                                               // servo driver fixing IO mask value
    Uint16              home_ioi_mask;                                              // servo driver go home IO mask value
// output IO MASK parameter define
    Uint16              alarm_ioo_mask;                                             // servo driver alarm IO mask value
    Uint16              running_ioo_mask;                                           // servo driver running IO mask value
    Uint16              place_in_ioo_mask;                                          // servo driver fixed IO mask value
    Uint16              spd_reach_ioo_mask;                                         // servo driver speed reached IO mask value
    Uint16              zcap_sts_ioo_mask;                                          // servo driver zero position capture status IO mask value
//adc & pulse command config parameter define
    int16               grad_sw_delay_tim;                                          // grad switch delay time
    int16               servo_off_delay_tim;                                        // servo off delay time

    tUsrStageOption     usr_option;                                                 // user stage option
    tSeqWorkMode        grad_one_task;                                              // gradeone task
    tSeqWorkMode        grad_two_task;                                              // grad two task
    tSeqWorkMode        grad_three_task;                                            // grad three task
    tSeqStageMode       init_stage;                                                 // initialize stage
//  apio command
    int16               mipa_curr_cmd;                                              // motor initialize position adjust command
//  adc sample parameter
    int16               k_vadc_to_cmd;                                              // convert coefficient from voltage adc sample value to velocity or current command | unit[Q12]
    int16               k_vadc_ofst;                                                // voltage adc sample offset
// IO state output judge parameter
    int16               spd_err_ulim;                                               // running judgement speed error upper limit value | unit[16384/NOS]
    int16               spd_err_llim;                                               // running judgement speed error lower limit value | unit[16384/NOS]
// extend IO input MASK parameter define
    Uint16              pos_lim_sw_ioi_mask;                                        // position limit switch IO mask value
    Uint16              neg_lim_sw_ioi_mask;                                        // negative limit switch IO mask value
    Uint16              home_sw_ioi_mask;                                           // home switch IO mask value
// extern IO output MASK parameter defeine
    Uint16              servo_ready_ioo_mask;                                       // servo ready IO output mask value
    Uint16              home_finish_ioo_mask;                                       // homing complete IO output mask value
    Uint16              phase_finded_ioo_mask;                                      // motor phase find complete IO output mask value
    Uint16              curr_retra_ioo_mask;                                        // current retra flag IO output mask value
    Uint16              res1_out_ioo_mask;                                          // reserve first IO mask value
// DDR motor relevant parameter define
    int16               io_point_pos_bits;                                          // io point position bits used
    Uint16              pp_bit_ioi_mask[8];                                         // array for point position bit IO mask value
    Uint16              pp_finished_ioo_mask;                                       // point position finished IO output mask value

	Uint16				en_opera_ioi_mask;										    // enable DDR motion mask value
    Uint16				pp_bit_ioo_mask[6]; 										// point position current position output
    Uint16              io_task_ioi_mask[IO_POINT_POS_TASK_NUM];                    // array for point position task bit IO mask value
	
    Uint16				ioo_visit_bits_mask;										// output IO visit jurisdiction
// extend IO input MASK parameter define
    Uint16              pause_ioi_mask;                                             // servo driver pause IO mask value
// hardware peripheral option
    tHwpCfgOption       hwp_opt;                                                    // hardware peripheral option
// current reatch output parameter define
    Uint16              curr_reach_ioo_mask;                                        // current reatch io output mask value
    int16               curr_level_ulim;                                            // current level upper limit
    int16               curr_level_llim;                                            // current level lower limit
// parameter switch IO mask value
    Uint16              ctl_prm_sw_ioi_mask;                                        // control parameter switch IO input mask value
// position limit IO output mask value
    Uint16              lim_sw_warn_ioo_mask;                                       // position limit switch IO output mask value
// the second absolute torque limit parameter define
    Uint16              tqr_abs_rat_lim_sec;                                        // absolute torque command limit parameter | Q12
// absolute torque reference limit switch io
    Uint16              abs_tqr_lim_ioi_mask;                                       // absolute torque command limit switch IO mask value
// absolute torque reference limit switch io
    Uint16              pos_lim_real_ioi_mask;                                      // position limit switch IO mask value
    Uint16              neg_lim_real_ioi_mask;                                      // negative limit switch IO mask value
//----------------------------------------------------------------------------------------------------------------------
    Uint16              pos_cmp_fst_ioo_mask;                                       // the first position compare IO output mask value
    Uint16              pos_cmp_sec_ioo_mask;                                       // the second position compare IO coutput mask value
    Uint16              stop_sec_ioi_mask;                                          // the second servo driver stop IO mask value
//----------------------------------------------------------------------------------------------------------------------
    Uint16              homed_pulse_ioo_mask;                                       // homing complete pulse IO output mask value
    int16               homed_pulse_wd_tim;                                         // homing complete pulse width time | unit[ms]
//----------------------------------------------------------------------------------------------------------------------
    Uint16              ext_falt_ioi_mask;                                          // external fault IO input mask value
//----------------------------------------------------------------------------------------------------------------------
    tApioCfgOpt         cfg_opt;                                                    // config option for apio module
//----------------------------------------------------------------------------------------------------------------------
    int16               k_cmd_to_dac;                                               // convert coefficient from current command to voltage dac output value  | unit[Q12]
    int16               vdac_ofst;                                                  // dac offset
//----------------------------------------------------------------------------------------------------------------------
    int16               vadc_ofst2;                                                 // the second adc input offset parameter

    int16               adc_sfpl_ulim;                                              // upper limit of adc input value for soft position limit
    int16               adc_sfpl_llim;                                              // lower limit of adc input value for soft position limit
//----------------------------------------------------------------------------------------------------------------------
    Uint16              ss1_cmd_ioi_mask;                                           // ss1 command IO input mask value
    Uint16              ss2_cmd_ioi_mask;                                           // ss2 command IO input mask value

    Uint16              sls1_cmd_ioi_mask;                                          // sls1 command IO input mask value
    Uint16              sls2_cmd_ioi_mask;                                          // sls2 command IO input mask value
    Uint16              sls3_cmd_ioi_mask;                                          // sls3 command IO input mask value
    Uint16              sls4_cmd_ioi_mask;                                          // sls4 command IO input mask value

    Uint16              ack_cmd_ioi_mask;                                           // ack command IO input mask value

    Uint16              ss1_act_ioo_mask;                                           // ss1 command IO output mask value
    Uint16              ss2_act_ioo_mask;                                           // ss2 command IO output mask value

    Uint16              sls1_act_ioo_mask;                                          // sls1 command IO output mask value
    Uint16              sls2_act_ioo_mask;                                          // sls2 command IO output mask value
    Uint16              sls3_act_ioo_mask;                                          // sls3 command IO output mask value
    Uint16              sls4_act_ioo_mask;                                          // sls4 command IO output mask value

    Uint16              sos_act_ioo_mask;                                           // sos command IO output mask value
    Uint16              sto_act_ioo_mask;                                           // sto command IO output mask value
//----------------------------------------------------------------------------------------------------------------------
}APIO_CONF_PRM;

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef		struct	apio_conf
{
// sequence control parameter define
    APIO_CONF_PRM		prm;														// parameter object define
// variable define
    Uint16              io_in_reg;                                                  // input IO register
    Uint16              io_out_reg;                                                 // output IO register

    tSeqStageMode       curr_stage;                                                 // current work stage in afio mode
    int16               stage_delay_cnt;                                            // stage switch delay count

    int16               servo_act_on;                                               // servo driver active on
    int16               servo_off_delay_cnt;                                        // delay count variable for servo off

    tSeqWorkMode        task_mode_cmd;                                              // the command of user mode
    tSeqWorkMode        task_mode_out;                                              // current task mode output
// voltage command sample variable
    int16               vadc_in;                                                    // input value of voltage adc sample
    int16               vadc_out;                                                   // output value of voltage adc sample
// motor phase find variable
    int16               mot_pha_find_flag;                                          // mot phase find flag | 1/success,0/fail
// DDR motor relevant variable define
    int16               pp_io_inx;                                                  // current point position index value
	int16				opera_en_flag;												// operation enable flag | 1/enable, 0/disable	
	int16				opera_en_flag_lst;											// operation enable last flag	

    tIoTaskMaskFlag     io_task_io_flag;                                            // IO task current io state flag
    tIoTaskMaskFlag     io_task_io_flag_lst;                                        // the last io state flag of IO task
    tIoTaskMaskFlag     io_task_en_flag;                                            // IO task enable flag
// variable define for clear alarm
    Uint16              io_in_reg_lst;                                              // the last io input register variable state
// flag define for number 35 homing in ds402
    int16               home_n35_en_flag;                                           // number 35 home enable flag
// variable define for sync of pcmd and pfb
    int32               sync_pos_in;                                                // motor position record for sync
// clear alarm flag
    int16               clear_slv_flag;                                             // use for clear slave alarm flag in gantry control
// control parameter switch flag
    int16               ctl_prm_sw_flag;                                            // switch flag of control parameter
// position limit flag
    int16               pos_lim_io_flag;                                            // positive limit io flag
    int16               neg_lim_io_flag;                                            // negative limit io flag
// power on adjust finished flag
    int16               pompf_finish_flag;                                          // power on motor phase find finish flag | 1/finished
// homed delay
    int32               homed_delay_cnt;                                            // homed delay count variable
// variable define for dac output
    int16               vdac_in;                                                    // variable define for dac input
    int16               vdac_out;                                                   // variable define for dac output
// variable define for adc input 2
    int16               vadc_in2;                                                   // the second input value of analog 2
    int16               vadc_out2;                                                  // the second ouput value of analog 2    
// variable define for safety function design

// end of module
}APIO_CONF;


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// APIO function declare

int16	KpiInitApioCtlModule(APIO_CONF * m_apio, int16 n_axis);
int16	KpiInitApioCtlVar(APIO_CONF * m_apio);
int16   KpiApioBackGroundRout(APIO_CONF * m_apio, void * m_sev, void * m_schd, int16 n_axis);
int16   KpiApioPowerOnMotPhaseFind(APIO_CONF * m_apio, void * m_sev, void * m_schd);



#endif


///////////////////////////////////////////////////////// no more /////////////////////////////////////////////////////////
