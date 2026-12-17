//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system Application Program Interface					//
//	file				:	ServoApp.h													//
//	Description			:	use for SERVO system Application Program Interface			//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2014/08/21	|	googoltech		|		2015 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__SERVOAPP_H__
#define		__SERVOAPP_H__


#define		MAX_WAVE_PLOT_NUM		20
#define		WAVE_BUF_TEST_EN		DISABLE


#define		MAX_WAVE_RECORD_NUM		    16
#define     WAVE_RECORD_BUF_MAX_SIZE    102400	/*Uint16字数=200KB;放链接脚本WAVE_REC_RAM区(0x0122A000),勿再放DLM(装不下)*/



//-------------------------------------------------------------------------------------
//					   		current control module mask option 
//-------------------------------------------------------------------------------------

typedef enum
{
  BASEADDR_GSEV = 0,
  BASEADDR_GAUX = 1
}tWaveBaseAddr;

typedef struct		wave_buf_cmd
{
	Uint16		TIM			: 8;												// sample times
	Uint16		NUM			: 5;												// wave number
	Uint16		ENP			: 1;												// wave plot enable bit
	Uint16		res			: 2;												// rsvd
}WAVE_BUF_CMD;

typedef	union
{
	Uint16					all;
	WAVE_BUF_CMD			bit; 
}tWaveBufCmd;

//-------------------------------------------------------------------------------------
typedef		struct	wave_info
{
	Uint16		bytes;																	// variable storage bytes
	Uint16		ofst;																	// variable storage offset
    Uint16      base;                                                                   // base addr choose 0：sev 1：aux 	
}WAVE_INFO;			



typedef		struct	wave_buf_prm
{
// current control object parameter
	tWaveBufCmd			cmd;															// wave buffer command information
	WAVE_INFO			inf[MAX_WAVE_PLOT_NUM];											// wave plot variable information
	int16				nfd;															// Frame head spacing number
}WAVE_BUF_PRM;


//--------------------------------------------------------------------------------------------------------------
//										SERVO CONTRL DATA WATCH BUFFER
//--------------------------------------------------------------------------------------------------------------
typedef		struct	wave_buf
{
// parameter define
  	WAVE_BUF_PRM			prm;			
// variable define
	int16					frm_cnt;														// count value of frame transmission		
	int16					tim_cnt;														// count value of fast sample
    int16                   sum;                                                            // sum all curve short count
// function pointer declare
	int16		(* pfInitWaveBuffModule)(struct wave_buf * m_buf);							// pointer to data buffer module initialization function
	int16		(* pfFillWaveToBuffer)(struct wave_buf * m_buf,RN_PLOT_SEND_TASK* pw);		// pointer to fill data to data buffer function
}WAVE_BUF;


int16	TpiInitWaveBuffModule(WAVE_BUF * m_buf);											// data buffer module initialization function
int16	TpiFillWaveToBuffer(WAVE_BUF * m_buf,RN_PLOT_SEND_TASK* pw);	                    // function to fill data to data buffer 



//--------------------------------------------------------------------------------------------------------------
//										SERVO APP FUNCITON DECALRE
//--------------------------------------------------------------------------------------------------------------
void	SpiInitServoSys(void);																// Initialization of servo system
void	SpiResetServoSysVar(void);															// reset servo system variable		
//---------------------------------------------------------------------------------------------------------------
void	SpiAccelerationControlIsr(void * pdata);											// interrupt service routine for acceleration control	
void	SpiPosVelControlIsr(void * pdata);													// interrupt service routine for position and velocity control	
void	SpiAlarmProtectionIsr(void * pdata);												// interrupt service routine for alarm and protection 			

//---------------------------------------------------------------------------------------------------------------
typedef enum
{
    MORE_THAN_WROC                          = 0,                                                // be more than 
    EQUAL_OR_MORE_THAN_WROC                 = 1,                                                // equal or more than
    LESS_THAN_WROC                          = 2,                                                // be less than
    EQUAL_OR_LESS_THAN_WROC                 = 3,                                                // equal or less than 
    EQUAL_WROC                              = 4,                                                // equal 
    NOT_EQUAL_WROC                          = 5,                                                // not equal
    AND_MORE_THAN_WROC                      = 6,                                                // be more than with and  
    AND_EQUAL_OR_MORE_THAN_WROC             = 7,                                                // equal or more than with and 
    AND_LESS_THAN_WROC                      = 8,                                                // be less than with and
    AND_EQUAL_OR_LESS_THAN_WROC             = 9,                                                // equal or less than with and
    AND_EQUAL_WROC                          = 10,                                               // equal with and
    AND_NOT_EQUAL_WROC                      = 11,                                               // not equal with and
    OR_MORE_THAN_WROC                       = 12,                                               // be more than with or
    OR_EQUAL_OR_MORE_THAN_WROC              = 13,                                               // equal or more than wish or
    OR_LESS_THAN_WROC                       = 14,                                               // be less than with or    
    OR_EQUAL_OR_LESS_THAN_WROC              = 15,                                               // equal or less than with or
    OR_EQUAL_WROC                           = 16,                                               // equal with or
    OR_NOT_EQUAL_WROC                       = 17,                                               // not equal with or
    RES_OPERA_WROC                          = 0x8000
}tWaveRecordOperaCond;



//---------------------------------------------------------------------------------------------------------------
typedef struct		wave_record_cfg
{
    Uint16		EN      : 1;												                    // wave record enable bit | 1/enable,0/disable
    Uint16      START   : 1;                                                                    // start wave record | 1/start,0/stop
    Uint16      AUTOREC : 1;                                                                    // auto recovery enable bit | 1/enalbe, 0/disable
    Uint16      SIGNED  : 1;                                                                    // 0/Unsigned numbers | 1/signed numbers

    Uint16		NUM     : 5;												                    // effective wave number
    Uint16		res     : 7;												                    // rsvd
}WAVE_RECORD_CFG;


typedef	union
{
    Uint16					all;
    WAVE_RECORD_CFG			bit;
}tWaveRecordCfg;

//---------------------------------------------------------------------------------------------------------------
typedef		struct	wave_record_info
{
    Uint16		bytes;																	        // variable storage bytes
    Uint16		ofst;																	        // variable storage offset
    Uint16      base;                                                                           // base addr choose 	
}WAVE_RECORD_INFO;


//---------------------------------------------------------------------------------------------------------------

typedef		struct	wave_record_prm
{
    // current control object parameter
    tWaveRecordCfg		    cfg;															    // wave buffer command information
    Uint32                  wave_buff_lth;                                                      // length of wave buffer for use | unit[word] 
    Uint16                  samp_div_num;                                                       // sample interval | unit[TS]
    Uint16                  frame_max_num;                                                      // total frame number
    Uint16                  frame_size;                                                         // total frame size of memory
    Uint16                  delay_num;                                                          // delay frame number after trigger

    tWaveRecordOperaCond    opera_cond;                                                         // Operational conditions
    Uint64                  and_or_data;                                                        // and or operational data
    int64                   opera_data;                                                         // Operational target data
    Uint16                  wave_sel;                                                           // the index of wave data for operational   
    WAVE_RECORD_INFO	    inf[MAX_WAVE_RECORD_NUM];										    // wave plot variable information
}WAVE_RECORD_PRM;


typedef struct		wave_record_flag
{
    Uint16		TRIGED        : 1;												                // wave record enable bit
    Uint16		FINISH        : 1;												                // wave number
    Uint16		HAVE_PREV     : 1;																// prev_src_data valid (relative mode baseline taken)
    Uint16		res           : 13;												                // rsvd
}WAVE_RECORD_FLAG;

typedef	union
{
    Uint16					all;
    WAVE_RECORD_FLAG		bit;
}tWaveRecordFlag;

typedef		struct	wave_record
{
    // parameter define
    WAVE_RECORD_PRM			prm;
    // variable define
    tWaveRecordFlag         flag;                                                               // wave record flag
    Uint16                  trig_num;                                                           // trigger frame number
    Uint16                  stop_num;                                                           // stop frame number       
                                            
    int16                   div_cnt;                                                            // count variable for sample frequency divider
    int16                   frame_cnt;                                                          // curve count variable
    int32                   total_cnt;                                                          // count variable for current buffer index
    int32                   delay_cnt;                                                          // count variable for delay
    Uint64                  frame_total;                                                        // absolute sampled-frame count since arm (not cleared at buffer wrap; Type2 scene reports it)
    int32                   fin_hours;                                                         // FINISH-moment gTimHms snapshot (scene timestamp source, immune to write/pause delay)
    int16                   fin_minutes;                                                       // FINISH-moment gTimHms snapshot
    int16                   fin_seconds;                                                       // FINISH-moment gTimHms snapshot
    Uint64                  fin_unix;                                                          // FINISH-moment g_unix_time snapshot (Type2 scene reports it)

    int64                   src_data;                                                           // source data for trigger
    int64                   prev_src_data;                                                      // previous frame's src_data (bit15 relative mode: replaces opera_data as right operand)
    Uint16                  *record_buf;
}WAVE_RECORD;


int16   KpiInitWaveRecordModule(WAVE_RECORD * m_recd);
int16   KpiRearmWaveRecord(WAVE_RECORD * m_recd);
int16   KpiFillWaveToRamBuf(WAVE_RECORD * m_recd);
int16   KpiWriteWaveRecordFromRamToFlash(WAVE_RECORD * m_recd);

int16   MpiSevWaveRecordBufPrmSet(void);



//-------------------------------------------------------------------------------------
//								GLOBAL VARIABLE DECLARE
//-------------------------------------------------------------------------------------
extern	WAVE_BUF	gWaveBuf;
extern	CUint16     gDspSoftMainVersion;     												// dsp software main version
extern	CUint16     gDspSoftMiniVersion;     												// dsp software mini version

extern WAVE_RECORD  gWaveRecord;

//
#endif
