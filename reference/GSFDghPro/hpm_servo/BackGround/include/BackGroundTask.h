//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	servo background task schedule 			                	//
//	file				:	BackGroundTask.h											//
//	Description			:	use for background tasks management	in servo system		    //
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2019/9/18	|	googoltech		|		2020 - 2028			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////


#ifndef	__BACKGROUNDTASK_H__
#define	__BACKGROUNDTASK_H__



/////////////////////////////////////////////////////////////////////////////////////////
//use for log alarm code and record how many times the different alarm occurred

#define LED_DISP_INDEX_A    0
#define LED_DISP_INDEX_B    1
#define LED_DISP_INDEX_C    2
#define LED_DISP_INDEX_D    3

#define LED_DISP_INDEX_E    4
#define LED_DISP_INDEX_F    5
#define LED_DISP_INDEX_G    6
#define LED_DISP_INDEX_H    7

#define LED_DISP_INDEX_L    8
#define LED_DISP_INDEX_N    9
#define LED_DISP_INDEX_P    10
#define LED_DISP_INDEX_Q    11

#define LED_DISP_INDEX_R    12
#define LED_DISP_INDEX_T    13
#define LED_DISP_INDEX_U    14
#define LED_DISP_INDEX_Y    15
/////////////////////////////////////////////////////////////////////////////////////////
// servo system led state display macro define
#define  MAX_LED_DISP_STATE_NUM  32


#define         ALM_HMS_LOG_MAX_NUM             20
#define     LOG_REN_ALM_MAX                 10                                              //record ten alarm code recently
#define     LOG_ALARM_KINDS_NUMNER          32                                              //record different alarm ,some bits are not used, so you nedd change this macro when you add the alarm bit 
#define     LOG_ALARM_TIMES_LIM             50000                                           //alarm times limit define when the value up to this limit,the value hold on 
//-------------------------------------------------------------------------------------
//								BACKGROUND TASK STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	bkgd_task_prm
{
// back ground task module parameter define
	int16			a_task_scan_tim;														// scan time of task a | unit[ms]
	int16			b_task_scan_tim;														// scan time of task b | unit[ms]
	int16			c_task_scan_tim;														// scan time of task c | unit[ms]
}BKGD_TASK_PRM;

//-------------------------------------------------------------------------------------
//					   				TASK FINISH FLAG
//-------------------------------------------------------------------------------------
typedef struct	bkgd_task_flag_bits
{
	Uint16		ATF		: 1;																// finish flag of task a
	Uint16		BTF		: 1;																// finish flag of task b
	Uint16		CTF		: 1;																// finish flag of task c

    Uint16		rsvd	: 13;																// rsvd
}BKGD_TASK_FLAG_BITS;


typedef	union
{
	Uint16						all;
	BKGD_TASK_FLAG_BITS			bit;
}tBkgdTaskFlag;


//-------------------------------------------------------------------------------------
//					   define the type of background task structure
//-------------------------------------------------------------------------------------
typedef		struct	bkgd_task
{
// back ground task module parameter define
	BKGD_TASK_PRM		prm;

	tBkgdTaskFlag		flag;
	int16				atk_cnt;
	int16				btk_cnt;
	int16				ctk_cnt;
}BKGD_TASK;


int16	KpiInitBackGroundTaskModule(BKGD_TASK * m_bkgd);
int16	KpiBackGroundCnt(BKGD_TASK * m_bkgd);

int16	KpiBackGroundTaskSched(BKGD_TASK * m_bkgd);
int16	KpiBackGroundTaskA(void);
int16	KpiBackGroundTaskB(void);
int16	KpiBackGroundTaskC(void);


extern	BKGD_TASK gBackGroundTask;



//-------------------------------------------------------------------------------------
//					   define the type of led display state
//-------------------------------------------------------------------------------------
// Nolinear control module mask parameter define
typedef struct	led_flag_bits
{
    Uint16      SEON    : 1;                                                    				// servo on state, 0/off, 1/on
    Uint16      SHNE   	: 1;                                                    				// LED shine state, 0/no shine, 1/shining
	Uint16		STAON	: 1;																	// station led display mask flag, 0/display station ID,1/mask station ID display
	Uint16		LETTE	: 4;																	// letter code define | 0/A, 1/B, 2/C, 3/D, 4/E, 5/F, 6/G, 7/H, 8/L, 9/N, 10/P, 11/Q, 12/R, 13/T, 14/U, 15/Y
	Uint16		rsvd	: 9;                                                    				// rsvd
}LED_FLAG_BITS;


typedef	union
{
    Uint16					all;
    LED_FLAG_BITS			bit;
}tLedStateFlag;



typedef enum
{
    STATION_ID_DISP_LED			=	1,                                                      	// idle power state
    ALARM_INF_DISP_LED			=	2,                                                      	// ready to active servo state
    RUN_INF_DISP_LED			=	3,                                                      	// servo was activated state
	RES_DISP_LED				=	0x8000
}tLedSevDispMode;	


typedef enum
{
    SINGLE_LED_USR_DISP_LED			=	0,                                                      // single user led dispaly mode
    KESAI_DEFAULT_USR_DISP_LED		=	1,                                                      // default led display mode for kesai
    DOUBLE_STATION_USR_DISP_LED		=	2,                                                      // station IO display mode in double LED
	PT_SYNC_MODAL_USR_DISP_LED		=	3,														// pt sync modal led display			
	RES_USR_DISP_LED				=	0x8000
}tUsrLedDispMode;	


typedef struct led_disp
{
	tLedSevDispMode		disp_mod;																// servo driver led state display mode
	tLedStateFlag		disp_flag;																// led display flag
	int16				shine_cnt;																// shine count variable	
	tUsrLedDispMode		usr_mode;																// user display mode
}LED_DISP;


int16	AuxInitLedStateDispTask(LED_DISP * m_led);
int16 	AuxLedStateDispTask(LED_DISP * m_led, tTaskId m_taskid, DRV_PROC * m_pro, \
  							Uint16 m_staid, tSeqWorkMode m_mode);

int16	AuxSaveMultiPosToFram(int32 *m_muti_enc, int32 *m_muti_usr, int16 n_axis);
extern LED_DISP 	gLedStateDisp;


////////////////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------------------------------------------------------
// time parameter type declare
//----------------------------------------------------------------------------------------------------------------------------
typedef struct time_hms
{
    int32           hours;                                                       // total hours
    int16           minutes;                                                     // total minutes
    int16           seconds;                                                     // total seconds
}TIME_HMS;

//----------------------------------------------------------------------------------------------------------------------------
// parameter define for alarm information record
//----------------------------------------------------------------------------------------------------------------------------
typedef struct alm_log_record_prm
{
    int16           index;
}ALM_LOG_RECORD_PRM;



typedef struct alm_log_record
{
    ALM_LOG_RECORD_PRM      prm;
    tProcFlag               alm_code;
    tProcFlag               alm_code_lst;
	tProcFlagSec			alm_code_sec;
	tProcFlagSec			alm_code_sec_lst;
}ALM_LOG_RECORD;

int16	AuxSaveMultiPosToFram(int32 *m_muti_enc, int32 *m_muti_usr, int16 n_axis);

int16   AuxInitTimHmsModule(TIME_HMS * m_hms);
int16   AuxInitAlmLogRecordModule(ALM_LOG_RECORD * m_alre, int16 n_axis);

int16   AuxServoTimUpdate(TIME_HMS * m_hms);
int16   AuxServoAlmLogRecord(ALM_LOG_RECORD * m_alre, DRV_PROC * m_pro, int16 n_axis);
////////////////////////////////////////////////////////////////////////////////////////

extern  TIME_HMS            gTimHms;
extern  ALM_LOG_RECORD      gAlmLogRecord[EFFEC_SEV_AXIS_NUM];
////////////////////////////////////////////////////////////////////////////////////////

#endif

////////////////////////////////////////////////////////////// no more //////////////////////////////////////////////////////////
