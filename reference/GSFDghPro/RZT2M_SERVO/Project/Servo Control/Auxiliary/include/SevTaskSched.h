//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system Tasks Classification and scheduling			//
//	file				:	SevTaskSched.h												//
//	Description			:	use for SERVO system tasks Task allocation					//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2014/8/22	|	googoltech		|		2015 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef		__SEVTASKSCHED_H__
#define		__SEVTASKSCHED_H__

// servo driver dsp software version
#define		SERVO_DRV_SOFTWARE_VERSION				150								// main version of servo driver software
#define		SERVO_SOFTWARE_MINI_VERSION				22								// mini version of servo driver software
#define		SERVO_SOFTWARE_TINY_VERSION				9 + (0 * 100)/*test version*/   // tiny version of servo driver software
#define		SERVO_HARDWARE_VERSION					1								// hardware generation(0:legacy 1:watchdog), burn gate compare base
//----------------------------------------------------------------------------------------

// servo func module number
#define     SERVO_DRV_PRM_FUNC_MODULE_NUM           6
//----------------------------------------------------------------------------------------


#define		SERVO_AXIS_NUM			2												// axis numbers of servo system

#define         EFFEC_SEV_AXIS_NUM              1
//----------------------------------------------------------------------------------------
#define		SERVO_MAX_TASKS			14												// max tasks of servo system

#define		IDLE_TASK_ID			0												// idle task ID
#define		AOA_TASK_ID				1											// adc offset adjust task ID
#define		MIPA_TASK_ID			2												// motor initialize phase adjust task ID
#define		MPSA_TASK_ID			3												// motor parameters self acquisition ID
#define		COLD_TASK_ID			4												// current open loop drive task ID
#define		CCLD_TASK_ID			5												// current closed loop drive task
#define		VCLD_TASK_ID			6												// Velocity closed loop drive task
#define		POSCLD_TASK_ID			7												// position closed loop drive task
#define     ATUNG_TASK_ID           8                                               // servo prameter auto-tunning
#define     ZPCAP_TASK_ID           9                                               // zero position capture ID
#define     FRSID_TASK_ID           10                                              // frequency response ID
#define     PFITCLD_TASK_ID         11                                              // pre-fit task ID
#define     SLSCLD_TASK_ID          12                                              // sensorless pmsm drive task ID
#define     IMDRV_TASK_ID           13                                              // induction motor drive task ID


typedef	void (* tpfTwoVoidPt)(void *, void *);										// task pointer type define
typedef	void (* tpfThrVoidPt)(void *, void *, void*);								// 3 pointer parameter function pointer

typedef enum
{
	OFF				=	1,
	INIT			=	2,
	ON				=	3,
	RES_SEV_SS		=	0x8000
}tServoState;																		// Servo state type define

typedef enum
{
	IDLE			=	0,															// TpiIdleRoutine()	----------> ID|0
	AOA				=	1,															// TpiAdcOfstAdj() -----------> ID|1
	MIPA			=	2,															// TpiMotorInitPosAdj() ------> ID|2
	MPSA			=	3,															// TpiMotorPhaSeqAdj()--------> ID|3
	COLD			=	4,															// TpiMotorPhaSeqAdj()--------> ID|4
	CCLD			=	5,															// TpiCurrCloseLoopDrv()------> ID|5
	VCLD			=	6,															// TpiVelCloseLoopDrv()-------> ID|6
	POSCLD			=	7,															// TpiPosCloseLoopDrv()-------> ID|7
    ATUNG           =   8,                                                          // TpiCtlPrmAutoTunning()-----> ID|8
    ZPCAP           =   9,                                                          // TpiZeroPosCapture()--------> ID|9
    FRSID           =   10,                                                         // TpiFreRepSysIdentify()-------> ID|10
    PFITCLD         =   11,                                                         // TpiPreFitCloseLoopDrv()------> ID|11
    SLSCLD          =   12,                                                         // TpiSensLessPmsmDrv()-------->ID|12
    IMDRV           =   13,                                                         // TpiAsynAcMotorDrv()--------->ID|13
    RES_SEV_TASK	=	0x8000
}tTaskId;


typedef	enum																		// voltage open loop tuning mode type define
{
	UQ_FORCE_OUT		=	1,
	UD_FORCE_OUT		=	2,
	UABC_FORCE_OUT		=	3,
	RES_VOL_MODE		=	0x8000
}tOpenLoopMode;

//-------------------------------------------------------------------------------------
//									SERVO OPERATE STRUCT
//-------------------------------------------------------------------------------------
typedef struct	servo_schd
{
// variable define
	int16			act_on;															// TRUE/active command on, FALSE/active command off
	int16			sec_on;															// TRUE/Drive no alarm, FALSE/Drive have alarm
	int16			sof_st_on;														// TRUE/power soft start ok, FALSE/no
	int16			serv_ready;														// TRUE/Servo ready to run ,serv_ready = (act_on && sec_on && sof_st_on)

	tTaskId			curr_id;														// The ID of the currently running task
	tTaskId			cmd_id;															// The ID of the Target running task
	tServoState		curr_state;														// current state of servo system
//--------------------------------------------------------------------------------------
// driver reference buffer
	int16			idr_tmp;														// id reference temp for servo task call
	int16			iqr_tmp;														// iq reference temp or servo task call

	int32			spdr_tmp;														// speed reference temp for servo task call
	int32			posr_tmp;														// position close loop control reference temp

	int16			udr_tmp;														// ud reference temp for servo task call
	int16			uqr_tmp;														// uq reference temp for servo task call

	int16			uar_tmp;														// ua reference temp for servo task call
	int16			ubr_tmp;														// ub reference temp for servo task call
	int16			ucr_tmp;														// uc reference temp for servo task call

	int16			pos_adjr_tmp;													// position offset adjust reference temp
	int16			act_on_tmp;														// TRUE/active command on, FALSE/active command off
	tTaskId			cmd_id_tmp;														// The ID of the Target running task temp

	Uint16			ref_upd_flag;													// reference update flag temp
//--------------------------------------------------------------------------------------
// function pointer declare
	tpfThrVoidPt	pfServoModeSwitch;												// servo mode switch
	int16		(* pfInitServoSwitch)(struct servo_schd * m_serv);					// initialize servo mode switch module
}SERVO_SCHD;

//-------------------------------------------------------------------------------------
//									SERVO TASK STRUCT
//-------------------------------------------------------------------------------------
typedef struct	servo_task_prm
{
// parameter define
	tOpenLoopMode	vol_mode;														// voltage open loop mode select
	int32			spd_stop_lim;													// motor stop speed value upper limit
}SERVO_TASK_PRM;

typedef struct	servo_task
{
// parameter define
	SERVO_TASK_PRM	prm;															// servo task parameter define
// variable define
	int16			id_ref;															// id reference for servo task call
	int16			iq_ref;															// iq reference for servo task call

	int32			spd_ref;														// speed reference for servo task call
	int32			pos_ref;														// position reference for servo task call

	int16			ud_ref;															// ud reference for servo task call
	int16			uq_ref;															// uq reference for servo task call

	int16			ua_ref;															// ua reference for servo task call
	int16			ub_ref;															// ub reference for servo task call
	int16			uc_ref;															// uc reference for servo task call

	int16			pos_adj_ref;													// position offset adjust reference
//------------------------------------------------------------------------------------------------------
    Uint16			pwm_en_flag;													// IGBT pwm drv enable flag in PVCLD mix control modal
	int16			clr_sts;														// clear protect state status
	Uint32			idle_cnt;														// count for idle loop
    int16           iqr_dob;                                                        // temp variable for q axis current reference to disturbance observer
//-------------------------------------------------------------------------------------------------------
// function pointer declare
	int16		(* pfInitServoTask)(struct servo_task * m_task, int16 n_axis);
	int16		(* pfInitServoTaskVar)(struct servo_task * m_task);
	tpfTwoVoidPt	TaskLut[3][SERVO_MAX_TASKS];
//-------------------------------------------------------------------------------------------------------
}SERVO_TASK;


//-------------------------------------------------------------------------------------
//									GROBAL SERVO STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	servo_drv
{
	// servo system variable define
	SERVO_SCHD		sev_chd[SERVO_AXIS_NUM];										// servo schedule multiple axis array variable
	SERVO_TASK		sev_task[SERVO_AXIS_NUM];										// servo task multiple axis array variable
	SERVO_OBJ		sev_obj[SERVO_AXIS_NUM];										// servo object multiple axis array variable
	// servo system function pointer declare
	int16		(* pfInitServoDriverSys)(struct	servo_drv * m_drv);					// function pointer to initialize servo driver system
	int16		(* pfServoMessageProcess)(struct servo_drv * m_drv);				// function pointer to servo system message process
	int16		(* pfServoTaskCallOne)(struct servo_drv * m_drv);					// function pointer to servo system task call one (in acceleration control interrupt service routine)
	int16		(* pfServoTaskCallTwo)(struct servo_drv * m_drv);					// function pointer to servo system task call two (in position and velocity control interrupt service routine)
	int16		(* pfServoSensorSignalPro)(struct servo_drv * m_drv);				// function pointer to servo system sensor signal process
	int16		(* pfServoAlarmPowerManage)(struct servo_drv * m_drv);				// function pointer to servo system alarm and power manage
	int16		(* pfServoBackGroundTask)(struct servo_drv * m_drv);				// function pointer to servo system back ground task
}SERVO_DRV;


//-------------------------------------------------------------------------------------
//							 SERVO DRIVER FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16	KpiInitServoDriverSys(SERVO_DRV * m_drv);
int16	KpiServoMessageProcess(SERVO_DRV * m_drv);
int16	KpiServoTaskCallOne(SERVO_DRV * m_drv);
int16	KpiServoTaskCallTwo(SERVO_DRV * m_drv);
int16	KpiServoSensorSignalPro(SERVO_DRV * m_drv);
int16	KpiServoAlarmPowerManage(SERVO_DRV * m_drv);
int16	KpiServoBackGroundTask(SERVO_DRV * m_drv);

///////////////////////////////////////////////////////////////////////////////////////////////////////
int16	TpiServoModeSwitch(SERVO_SCHD *m_serv, SERVO_TASK * m_task, \
												SERVO_OBJ * m_obj);					// Servo mode switch function
int16	TpiInitServoModeSwitch(SERVO_SCHD *m_serv);									// initialize servo mode switch module

///////////////////////////////////////////////////////////////////////////////////////////////////////
int16	TpiInitServoTask(SERVO_TASK *m_task, int16 n_axis);							// Servo task object initialization
int16	TpiInitServoTaskVar(SERVO_TASK *m_task);									// Initialize task variable of servo system

//								SERVO TASK 0 function declare
//-------------------------------------------------------------------------------------
void	TpiIdleRoutine(SERVO_TASK *m_task, SERVO_OBJ * m_obj);						// idle task routine
void	TpiIdleRoutineIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// idle task routine task 2

void	TpiInitIdleRoutine(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// initialize idle task routine
//-------------------------------------------------------------------------------------
//								SERVO TASK 1 function declare
//-------------------------------------------------------------------------------------
void	TpiAdcOfstAdj(SERVO_TASK *m_task, SERVO_OBJ * m_obj);						// AOA task routine
void	TpiInitAdcOfstAdj(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// initialize AOS task
//-------------------------------------------------------------------------------------
//								SERVO TASK 2 function declare
//-------------------------------------------------------------------------------------
void	TpiMotorInitPosAdj(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// MIPA task routine
void	TpiInitMotorInitPosAdj(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// initialize MIPA task
//-------------------------------------------------------------------------------------
//								SERVO TASK 3 function declare
//-------------------------------------------------------------------------------------
void	TpiMotorParaSelfAcq(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// MPSA task routine
void	TpiMotorParaSelfAcqIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// MPSA task routine 2

void	TpiInitMotorParaSelfAcq(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// initialize MPSA task routine
//-------------------------------------------------------------------------------------
//								SERVO TASK 4 function declare
//-------------------------------------------------------------------------------------
void	TpiCurrOpenLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// COLD task routine
void	TpiInitCurrOpenLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// initialize COLD task routine
//-------------------------------------------------------------------------------------
//								SERVO TASK 5 function declare
//-------------------------------------------------------------------------------------
void	TpiCurrCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// CCLD task routine
void	TpiCurrCloseLoopDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);             // CCLD task routine

void	TpiInitCurrCloseLoopDrv(SERVO_TASK *m_task, \
									SERVO_OBJ * m_obj);								// initialize CCLD task routine

//-------------------------------------------------------------------------------------
//								SERVO TASK 6 function declare
//-------------------------------------------------------------------------------------
void	TpiVelCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// VCLD task routine
void	TpiVelCloseLoopDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// VCLD task routine 2

void	TpiInitVelCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// initialize VCLD task routine

//-------------------------------------------------------------------------------------
//								SERVO TASK 7 function declare
//-------------------------------------------------------------------------------------
void	TpiPosCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);					// POSCLD task routine
void	TpiPosCloseLoopDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// POSCLD task routine 2

void	TpiInitPosCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);				// initialize POSCLD task routine


//-------------------------------------------------------------------------------------
//								SERVO TASK 8 function declare
//-------------------------------------------------------------------------------------
void	TpiCtlPrmAutoTunning(SERVO_TASK *m_task, SERVO_OBJ * m_obj);                // auto-tunning task routine
void	TpiCtlPrmAutoTunningIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);			// auto-tunning task routine 2

void	TpiInitCtlPrmAutoTunning(SERVO_TASK *m_task, SERVO_OBJ * m_obj);			// initialize auto-tunning task routine


//-------------------------------------------------------------------------------------
//								SERVO TASK 9 function declare
//-------------------------------------------------------------------------------------
void	TpiZeroPosCapture(SERVO_TASK *m_task, SERVO_OBJ * m_obj);                   // auto-tunning task routine
void	TpiZeroPosCaptureIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);               // auto-tunning task routine 2

void	TpiInitZeroPosCapture(SERVO_TASK *m_task, SERVO_OBJ * m_obj);               // initialize auto-tunning task routine

//-------------------------------------------------------------------------------------
//								SERVO TASK 10 function declare
//-------------------------------------------------------------------------------------
void	TpiFreRepSysIdentify(SERVO_TASK *m_task, SERVO_OBJ * m_obj);                // auto-tunning task routine
void	TpiFreRepSysIdentifyIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);            // auto-tunning task routine 2

void	TpiInitFreRepSysIdentify(SERVO_TASK *m_task, SERVO_OBJ * m_obj);            // initialize auto-tunning task routine

//-------------------------------------------------------------------------------------
//								SERVO TASK 11 function declare
//-------------------------------------------------------------------------------------
void    TpiPreFitCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);               // pre-fit task routine
void    TpiPreFitCloseLoopDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);           // pre-fit task routine 2
void    TpiInitPreFitCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);           // initialize pre-fit task routine

//-------------------------------------------------------------------------------------
//								SERVO TASK 12 function declare
//-------------------------------------------------------------------------------------
void    TpiSensLessPmsmDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);                  // sensorless pmsm drive routine
void    TpiSensLessPmsmDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);              // sensorless pmsm drive routine 2
void    TpiInitSensLessPmsmDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);              // initialize pmsm dirve task toutine


//-------------------------------------------------------------------------------------
//								SERVO TASK 13 function declare
//-------------------------------------------------------------------------------------
void    TpiAsynAcMotorDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);                   // induction motor drive routine
void    TpiAsynAcMotorDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj);               // induction motor drive routine 2
void    TpiInitiAsynAcMotorDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj);              // initialize induction motor dirve task toutine


//-------------------------------------------------------------------------------------
//								GLOBAL VARIABLE DECLARE
//-------------------------------------------------------------------------------------
extern		SERVO_DRV	gSevDrv;


#endif

///////////////////////////////////////// no more //////////////////////////////////////

