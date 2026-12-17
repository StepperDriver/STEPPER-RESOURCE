//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system tuning command function interface				//
//	file				:	TuningCmd.h													//
//	Description			:	use for SERVO system tuning command design					//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2015/10/27	|	googoltech		|		2015 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__TUNINGCMD_H__
#define		__TUNINGCMD_H__

//-----------------------------------------------------------------------------
#define		TUNING_MESSAGE_AXIS_MAX_NUM			2

#define		READ_TUN_COMM						1
#define		WRITE_TUN_COMM						0

// object infomation visit through object word
#define     SEV_OBJ_WORD_OFST_LLIM          	0x2000
#define     SEV_OBJ_WORD_OFST_ULIM          	0x4000

#define     SEV_PRM_BEGIN_OBWD_OFST         	0x2000
#define     SYS_PRM_BEGIN_OBWD_OFST         	0x2800
#define     SEV_VAR_BEGIN_OBWD_OFST         	0x3000
#define     SYS_VAR_BEGIN_OBWD_OFST         	0x3800	
#define     AXIS_FLASH_BANK_SIZE            	4096

typedef enum
{
	SERVO_EN_COMM				=	0,															// MpiServoEnable()	----------> ID|0
	SERVO_TASK_COMM				=	1,															// MpiServoTaskMode() -----------> ID|1
	MIX_MODE_COMM				=	2,															// MpiMixMode()
	WR_16BIT_COMM				=	3,															// MpiWr16BitByAdr
	WR_32BIT_COMM				=	4,															// MpiWr32BitByAdr
	WR_64BIT_COMM				=	5,															// MpiWr64BitByAdr
	ID_REF_WR_COMM				=	6,															// id reference read/write
	IQ_REF_WR_COMM				=	7,															// iq reference read/write
	SPD_REF_WR_COMM				=	8,															// speed reference read/write
	PRE_REF_WR_COMM				=	9,																
	UD_REF_WR_COMM				=	10,															// d axis voltage reference read/write
	UQ_REF_WR_COMM				=	11,															// q axis voltage reference read/write
	UA_REF_WR_COMM				=	12,															// a phase voltage reference read/write	
	UB_REF_WR_COMM				=	13,															// b phase voltage reference read/write
	UC_REF_WR_COMM				=	14,															// c phase voltage reference read/write
	POS_ADJ_IREF_COMM			=	15,															// motor position adjust reference read/write
	POS_REF_WR_COMM				=	16,															// position reference read/write 
	FND_CURR_WR_COMM			=	17,															// d axis fn value set in current loop
	FNQ_CURR_WR_COMM			=	18,															// q axis fn value set in current loop
	TID_CURR_WR_COMM			=	19,															// d axis integrate time constant set	
	TIQ_CURR_WR_COMM			=	20,															// q axis integrate time constant set	
	FN_VEL_WR_COMM				=	21,															// velocity loop fn value set
	TI_VEL_WR_COMM				=	22,															// velocity loop integrate time constant set
	ABS_LIM_VEL_WR_COMM			=	23,															// absolute saturate limit rate of of velocity loop output 			
	POS_LIM_VEL_WR_COMM			=	24,															// positive saturate limit rate of of velocity loop output 
	NEG_LIM_VEL_WR_COMM			=	25,															// negative saturate limit rate of of velocity loop output
	FN_POS_WR_COMM				=	26,															// fn value of position loop 
	ABS_LIM_POS_WR_COMM			=	27,															// absolute limit rate value of position loop output
	POS_LIM_POS_WR_COMM			=	28,															// positive limit rate value of position loop output
	NEG_LIM_POS_WR_COMM			=	29,															// negative limit rate velue of position loop output
	KGA_FF_POS_WR_COMM			=	30,															// kga value of accelerate feedforward 	
	KGV_FF_POS_WR_COMM			=	31,															// kgv value of velocity feedforward
	TFA_FF_POS_WR_COMM			=	32,															// tfa value of accelerate feedforward		
	TFV_FF_POS_WR_COMM			=	33,															// tfv value of accelerate feedforward	
	WAVE_BUF_SET_WR_COMM		=	34,
    WR_FRAM_16BIT_COMM	    	=	35,															// MpiWr16BitByAdr
	WR_FRAM_32BIT_COMM	    	=	36,															// MpiWr32BitByAdr
	WR_FRAM_64BIT_COMM			=	37,	
	WR_SPI_FLASH_COMM			=	38,	                                // burn spi flash 
    SPI_ERASE_FLASH_COMM    	=   39,                                                         // erase all flash
    INTERRUPT_SWITCH_COMM   	=   40,                                                         // interrupt enable and disable       
    GET_DRV_VAR_INFO_COMM   	=   41,                                                         // get var information according to the id 
    RESET_SYSTEM_COMM       	=   42,                                                         // reset system to reset isr routine
    CHECK_RESET_FINISH_COMM 	=   43,                                                         // check if the reset ok                        
    RD_PROCESSOR_VER_COMM   	=   44,                                                         // read dsp software version                       
    ALARM_CLEAR_COMM        	=   45,                                                         // clear alarm
    RD_ALARM_LOG_CODE_COM   	=   46,                                                         // read alarm log code ,just log ten recently
    RD_ALARM_LOG_TIMES_COM  	=   47,                                                         // read different kind of alarm times 
	FN_SEC_VEL_WR_COMM			=	48,															// the second velocity loop fn value set
	TI_SEC_VEL_WR_COMM			=	49,															// the second velocity loop integrate time constant set	
	FN_SEC_POS_WR_COMM			=	50,															// the second fn value of position loop 	
    OUT_BRAKE_RELEASE_COMM		=	51,
	VEL_CTL_MUTI_SEG_COMM		=	52,
	VEL_CTL_PI_SW_TIM			=	53,
	VEL_CTL_PI_SW_USPD			=	54,
	VEL_CTL_PI_SW_LSPD			=	55,
	POS_CTL_MUTI_SEF_COMM		=	56,
	POS_CTL_P_SW_TIM_COMM		=	57,
	POS_CTL_P_SW_USPD_COMM		=	58,
	POS_CTL_P_SW_LSPD_COMM		=	59,
	CUR_REF_FIT_SEL_COMM		=	60,
	CUR_REF_ONE_LPF_FN_COMM		=	61,
	CUR_REF_TWO_LPF_FN_COMM		=	62,
	CUR_REF_TWO_LPF_QX_COMM		=	63,
	CUR_REF_NCH_FIT_FN_COMM		=	64,
	CUR_REF_NCH_FIT_QX_COMM		=	65,
	CUR_REF_NCH_FIT_KN_COMM		=	66,
	POS_REF_IIR_FIT_SEL_COMM	=	67,
	POS_REF_ONE_LPF_FN_COMM		=	68,
	POS_REF_TWO_LPF_FN_COMM		=	69,
	POS_REF_TWO_LPF_QX_COMM		=	70,
	POS_REF_NCH_FIT_FN_COMM		=	71,
	POS_REF_NCH_FIT_QX_COMM		=	72,
	POS_REF_NCH_FIT_KN_COMM		=	73,
	POS_REF_FIT_MASK_COMM		=	74,
	POS_REF_FIR_MAF_TIM_COMM	=	75,
	POS_REF_DIR_COMM			=	76,
	POS_MAKER_MAX_SPD_COMM		=	77,
	POS_MAKER_ACC_COMM			=	78,
	POS_MAKER_DEC_COMM			=	79,
	POS_MAKER_ZDELAY_TIM_COMM	=	80,
	MOTION_MODE_COMM			=	81,
	MOTION_OPEA_EN_COMM			=	82,
	POS_REF_SRC_SEL_COMM		=	83,
	VEL_REF_SRC_SEL_COMM		=	84,
	NOL_POS_CTL_SEL_COMM		=	85,
	DIFF_GAIN_NOL_COMM			=	86,
	PROP_GAIN_NOL_COMM			=	87,
	INTG_GAIN_NOL_COMM			=	88,
	NOL_GAIN_NOL_COMM			=	89,
	TQR_SAT_LIM_NOL_COMM		=	90,
	TQR_PLIM_NOL_COMM			=	91,
	TQR_NLIM_NOL_COMM			=	92,
	GROBAL_GAIN_NOL_COMM		=	93,
	GROBAL_GAIN_TWO_NOL_COMM	=	94,
	GAIN_SW_MODE_NOL_COMM		=	95,
	GAIN_SW_TIM_NOL_COMM		=	96,
	GAIN_SW_USPD_NOL_COMM		=	97,
	GAIN_SW_LSPD_NOL_COMM		=	98,
	ADV_ANTI_VIBRA_EN_COMM		=	99,
	ADV_ANTI_VIBRA_FN_COMM		=	100,
	ADV_ANTI_VIBRA_BW_COMM		=	101,
	ADV_ANTI_VIBRA_GAIN_COMM	=	102,
	AUTG_DIFF_GAIN_NOL_COMM		=	103,
	AUTG_PROP_GAIN_NOL_COMM		=	104,
	AUTG_INTG_GAIN_NOL_COMM		=	105,
	AUTG_NOL_GAIN_NOL_COMM		=	106,
	AUTG_FINISH_STS_NOL_COMM	=	107,
 	IO_DIGIT_INPUT_COMM    		=   108,
	IO_DIGIT_OUTPUT_COMM  		=   109,
	ACQ_MOTOR_FIX_POS_COMM		=	110,
	PT_MOTION_ENABLE_COMM		=	111,
	PT_BUF_DATA_PUSH_COMM		=	112,
	PT_GET_BUF_DATA_NUM_COMM	=	113,
	PT_CLEAR_BUF_DATA_COMM		=	114,
	PT_KESAI_CMD_DATA_COMM		=	115,
	CURR_REF_SRC_SEL_COMM		=	116,
	MOT_PHA_ADJ_MODE_COMM		=	117,
	AUTG_MODE_SEL_COMM			=	118,
	JM_IDF_SPD_REF_AMP_COMM		=	119,
	JM_IDF_MOTION_PERIOD_COMM	=	120,
	JM_IDF_FINISH_FALG_COMM		=	121,
//---------------------------------------------------------------------------------------------------------
	SERVO_VISIT_BY_OBJ_WORD				=	122,	
	SERVO_WAVE_SET_BY_OBJ_WORD			=	123,
	SERVO_WAVE_SET_EX_BY_OBJ_WORD		=	124,	
//---------------------------------------------------------------------------------------------------------	
	TUNING_MESSAGE_ID_MAX_NUM
}tTuningMessageId;		
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

typedef enum
{
  VAR_ID_MOT_IRAT           = 1,
  VAR_ID_MOT_IMAX           = 2,
  VAR_ID_MOT_SCT            = 3,
  VAR_ID_MOT_SRAT           = 4,
  VAR_ID_MOT_NOS            = 5,
  VAR_ID_MOT_TQR            = 6,
  VAR_ID_MOT_PPN            = 7,
  VAR_ID_MOT_VMAX           = 8,
  VAR_ID_MOT_PHIM           = 9,
  VAR_ID_MOT_LDM            = 10,
  VAR_ID_MOT_LQM            = 11,
  VAR_ID_MOT_RM             = 12,
  VAR_ID_MOT_JM             = 13,
  VAR_ID_MOT_JAT            = 14,
  VAR_ID_MOT_FM             = 15,
  VAR_ID_VDC_ULIM           = 16,
  VAR_ID_VDC_LLIM           = 17,
  VAR_ID_BK_ULIM            = 18,
  VAR_ID_BK_LLIM            = 19,
  VAR_ID_SOFT_ON_THD        = 20,
  VAR_ID_SOFT_OFF_THD       = 21,
  VAR_ID_CODER_TYPE         = 22,
  VAR_ID_LINENUMBER         = 23,
  VAR_ID_CURR_STATE         = 24,
  VAR_ID_VDC                = 25,
  VAR_ID_PRO_ALARM_FLAG     = 26,
  VAR_ID_PRO_ALARM_CODE     = 27,
  VAR_ID_CMD_ID             = 28,
  VAR_ID_CURR_ID            = 29,
  VAR_ID_SEQ_USER_MODE      = 30,
  VAR_ID_RSV_POS_IN         = 31,
  VAR_ID_RSV_POS            = 32,
  VAR_ID_RSV_POS_OFST       = 33,
  VAR_ID_POS_ADJ_FLAG       = 34,
  VAR_ID_SEQ_CMD_SRC_SEL    = 35,                                              	 	//driver system cmd source select
  VAR_ID_SEQ_POSREF_DIR     = 36,
  VAR_ID_SEQ_VELREF_DIR     = 37,
  VAR_ID_SEQ_CURREF_DIR     = 38,  
  VAR_ID_ENC_ALARM_INFO		= 39,
  VAR_ID_RSV_POS_SEQ_DIR	= 40,													// motor position sequence
  VAR_ID_DOB_PRM_JL_EST		= 41,													// JM WRITE
  VAR_ID_SOFT_MINI_VERSION	= 42,													// dsp software mini version	
  VAR_ID_MOT_BRK_OUT_POL	= 43,													// motor brake polarity | 1/Negative, 0/Positive
  VAR_ID_ENC_CFG_STS		= 44,													// encoder config status state value
  VAR_ID_DYN_BRAK_WAIT_TIM	= 45,													// dynamic brake relax wait specified times after servo act_tmp on | unit [ms]  
  VAR_ID_DYN_BRAK_HOLD_TIM	= 46,													// brake relax hold specified times before servo on | unit [ms]
  VAR_ID_OUT_BRAK_DELAY_TIM	= 47,													// outside brake relax wait specified times after servo on  | unit[ms] 
  VAR_ID_OUT_BRAK_WAIT_TIM	= 48,													// outside brake action wait specified times after servo act off command | unit[ms]
  VAR_ID_OUT_BRAK_HOLD_TIM	= 49,													// outside brake action hold specified times before servo off | unit[ms]
  VAR_ID_DYN_BRAK_LAG_TIM	= 50,													// dynamic brake lagging specified times after servo alarm | unit[ms]
  VAR_ID_OUT_BRAK_LAG_TIM	= 51,													// outside brake lagging specified times after servo alarm | unit[ms]
  VAR_ID_VEL_REF_RMP_TF		= 52,													// velocity reference ramp times | unit[ms]
  VAR_ID_ENC_ABS_PROTOCOL	= 53,													// protocol abs encoder value	
  VAR_ID_EX_ADC_SAMPLE		= 54,													// extern adc sample value	
  VAR_ID_IDF_JRATE_VALUE	= 55,													// Jrate value of after Jm identification | %
  VAR_ID_POS_CTL_ERR_VALUE	= 56,													// position control error
  VAR_ID_IO_IN_POL_VALUE	= 57,													// digit IO input polarity in FPGA register 
  VAR_ID_GANTRY_EN_VALUE	= 58,												    // gantry enable value		
  VAR_ID_MPD_PRM_RM_VALUE   = 59,                                                   // R parameter        
  VAR_ID_ABS_ENC_MUTI_VALUE = 60,                                                   // muti circle value of absolute encoder motor    
  VAR_ID_DAC_OUT_VALUE      = 61,                                                   // dac output value set  
  VAR_ID_ENC_ABS_PROTOCOL2  = 62,                                                   // the second protocol abs encoder value	
  VAR_ID_MAX
}tVarId;

typedef enum
{
	FALL_MPRS				=	0,														// 
	OK_MPRS					=	1,														// 
	INVALID_DATA_MPRS		=	2,														// 
	ILLEGAL_OPEA_MPRS		=	3,														// 
	INVALID_OBJ_WORD_MPRS	=	4
}tMessPrcessRetState;		

//-------------------------------------------------------------------------------------
//			define the type of tuning command write/read flag structure
//-------------------------------------------------------------------------------------
//when debug mode is pc mode ,then need this define
struct	TCMD_BITS
{
	Uint16		ACPT		: 1;												// accept flag bit | 1/cmd in,0/accept finished
	Uint16		RETN		: 1;												// cmd return flag bit | 1/cmd return finishend,0/not return

	Uint16		rsvd		: 14;												// rsvd
};

union tTcmdFlag
{
	Uint16		all;
	struct 	TCMD_BITS	bit; 
};


//-------------------------------------------------------------------------------------
//			define the type of tuning command ID structure
//-------------------------------------------------------------------------------------
struct	TID_BITS
{
	Uint16		ID			: 12;												// number of ID
	Uint16		AXIS		: 4;												// number of axis
};

union tTidPack
{
	Uint16		all;
	struct 	TID_BITS	bit; 
};

typedef enum
{
    SEV_SECTION = 0,
    AUX_SECTION = 1
}tRwRamPrm;

//-------------------------------------------------------------------------------------
//			define the type of tuning information structure
//-------------------------------------------------------------------------------------
struct	TINFO_BITS
{
	Uint16		WR			: 1;												// 0/write,1/read
    Uint16      Param       : 2;                                                // use for ram read write address for different section temporarily 0: gSev,1:gAux
	Uint16		rsvd		: 13;												// else
};

union tTinfoPack
{
	Uint16		all;
	struct 	TINFO_BITS	bit; 
};


typedef		struct	wave_info_comm
{
	Uint16		bytes;																	// variable storage bytes
	Uint16		ofst;																	// variable storage offset
    Uint16      base;                                                                   // base addr choose 0：sev 1：aux 
	Uint16		axis;																	// axis information
}WAVE_INFO_COMM;		


//###########################################################################################################
// object dictionary structure define
//###########################################################################################################
typedef struct	obj_visit_inf_bits
{
    Uint16		AXIS	: 4;                                                                    // axis number
    Uint16		BYTES	: 4;                                                                    // byte number
    Uint16		RW      : 1;                                                                    // read or write | 0/read, 1/write
    Uint16      RORF    : 1;                                                                    // ram or flash | 0/visit ram, 1/visit flash

    Uint16		rsvd	: 6;                                                                    // rsvd
}OBJ_VISIT_INF_BITS;


typedef	union
{
    Uint16                      all;
    OBJ_VISIT_INF_BITS			bit;
}tObjVisitInf;


//###########################################################################################################
// kesai sdo option define
//###########################################################################################################
typedef struct	ks_sdo_opt_bits
{
	Uint16		 pt_data_valid			: 1;													// 1/read position/time command,0/not read 
    Uint16     	 rsvd       			: 7;                                                	// reserved
	Uint16		 mode					: 8;													// work mode
}KS_SDO_OPT_BITS;

typedef	union
{
	Uint16		 					all;
	KS_SDO_OPT_BITS					bit; 
}tKsSdoOpt;



typedef	void (* tpfOneVoidPt)(void *);											// command function pointer


typedef		struct	tung_comm
{
  union tTcmdFlag			cmd_flag;
  union tTidPack			id_pack;
  union tTinfoPack			info_pack;
//------------------------------------------------------------------------------------------		
  int16	(* pfInitTuningMessageProcessModule)(struct tung_comm * m_comm);			// Initialization tuning message process function 
  int16	(* pfTuningMessageProcessing)(struct tung_comm * m_comm,int16 com_type);					// tuning message processing
  tpfOneVoidPt	pfTuningMessagePump[TUNING_MESSAGE_ID_MAX_NUM];	
}TUNG_COMM;

extern TUNG_COMM		gTungComm;

//extern aux_sdo_frame_t         g_sdo_frame_r;
//extern aux_sdo_frame_t         g_sdo_frame_s;
//extern Uint16                  g_sdo_rlen;
//extern Uint16                  g_sdo_wlen;

//-------------------------------------------------------------------------------------
//						tuning command main function interface define
//-------------------------------------------------------------------------------------
int16	TpiInitTuningMessageProcessModule(TUNG_COMM * m_comm);						// Init tuning message process function 
int16	TpiTuningMessageProcessing(TUNG_COMM * m_comm,int16 com_type);								// tuning message processing

//-------------------------------------------------------------------------------------
//						function interface define
//-------------------------------------------------------------------------------------
void	MpiServoEnable(void * m_data);
void	MpiServoTaskMode(void * m_data);
void	MpiMixMode(void * m_data);

void	MpiWr16BitByAdr(void * m_data);
void	MpiWr32BitByAdr(void * m_data);
void	MpiWr64BitByAdr(void * m_data);
//------------------------------------------------------------------------------------
void	MpiIdRefWr(void * m_data);
void	MpiIqRefWr(void * m_data);
void	MpiSpdRefWr(void * m_data);
void	MpiPreRefWr(void * m_data);
void	MpiUdRefWr(void * m_data);
void	MpiUqRefWr(void * m_data);
void	MpiUaRefWr(void * m_data);
void	MpiUbRefWr(void * m_data);
void	MpiUcRefWr(void * m_data);
void	MpiPosAdjRefWr(void * m_data);
void	MpiPosRefWr(void * m_data);
//------------------------------------------------------------------------------------
void	MpiFndCurrWr(void * m_data);
void	MpiFnqCurrWr(void * m_data);
void	MpiTidCurrWr(void * m_data);
void	MpiTiqCurrWr(void * m_data);
//------------------------------------------------------------------------------------
void	MpiFnVelWr(void * m_data);
void	MpiTiVelWr(void * m_data);
void	MpiAbsLimVelWr(void * m_data);
void	MpiPosLimVelWr(void * m_data);
void	MpiNegLimVelWr(void * m_data);
//------------------------------------------------------------------------------------
void	MpiFnPosWr(void * m_data);
void	MpiAbsLimPosWr(void * m_data);
void	MpiPosLimPosWr(void * m_data);
void	MpiNegLimPosWr(void * m_data);

void	MpiKgaFfdPosWr(void * m_data);
void	MpiKgvFfdPosWr(void * m_data);
void	MpiTfaFfdPosWr(void * m_data);
void	MpiTfvFfdPosWr(void * m_data);
//------------------------------------------------------------------------------------
void	MpiWaveBufSet(void * m_data);

void	MpiFramWr16BitByAdr(void * m_data);
void	MpiFramWr32BitByAdr(void * m_data);
void	MpiFramWr64BitByAdr(void * m_data);
//------------------------------------------------------------------------------------
void    MpiSpiFlashWr(void * m_data);
void    MpiSpiEraseFlash(void * m_data);

//------------------------------------------------------------------------------------
void    MpiInterruptSwitch(void* m_data);

void    MpiDrvInfoWr(void* m_data);

void    MpiResetSystem(void* m_data);
void    MpiCheckResetFinish(void* m_data);

void    MpiRdDspVersion(void* m_data);
//------------------------------------------------------------------------------------

void    MpiClrAlram(void* m_data);

//------------------------------------------------------------------------------------
void    MpiRdAlarmCodeLog(void* m_data);
void    MpiRdAlarmTimesLog(void* m_data);

void	MpiFnSecVelWr(void * m_data);
void	MpiTiSecVelWr(void * m_data);
void	MpiFnSecPosWr(void * m_data);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void	MpiOutBkRelease(void * m_data);

void	MpiVctlMutiSegMode(void * m_data);

void	MpiVctlPiSwTim(void * m_data);

void	MpiVctlSwUpperSpd(void * m_data);

void	MpiVctlSwLowerSpd(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiPctlMutiSegMode(void * m_data);

void	MpiPctlFnSwTim(void * m_data);

void	MpiPctlSwUpperSpd(void * m_data);

void	MpiPctlSwLowerSpd(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiIcmdFitSel(void * m_data);

void	MpiIcmdOneLpfFn(void * m_data);

void	MpiIcmdSecLpfFn(void * m_data);

void	MpiIcmdSecLpfQx(void * m_data);

void	MpiIcmdNchFn(void * m_data);

void	MpiIcmdNchQx(void * m_data);

void	MpiIcmdNchKn(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiPcmdFitSel(void * m_data);

void	MpiPcmdOneLpfFn(void * m_data);

void	MpiPcmdSecLpfFn(void * m_data);

void	MpiPcmdSecLpfQx(void * m_data);

void	MpiPcmdNchFn(void * m_data);

void	MpiPcmdNchQx(void * m_data);

void	MpiPcmdNchKn(void * m_data);

void	MpiPcmdFitMask(void * m_data);

void	MpiPcmdFirMafTim(void * m_data);

void	MpiPcmdDirSet(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiMotionProfVel(void * m_data);

void	MpiMotionProfAcc(void * m_data);

void	MpiMotionProfDec(void * m_data);

void	MpiMotionZeroDelay(void * m_data);

void	MpiMotionModeSet(void * m_data);

void	MpiMotionEnOperation(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiPcmdSrcSel(void * m_data);

void	MpiVcmdSrcSel(void * m_data);

void	MpiNolOrLinCtlSel(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiNolDiffGain(void * m_data);

void	MpiNolPropGain(void * m_data);

void	MpiNolInteGain(void * m_data);

void	MpiNolNolGain(void * m_data);

void	MpiNolTqrSatLim(void * m_data);

void	MpiNolTqrPosLim(void * m_data);

void	MpiNolTqrNegLim(void * m_data);

void	MpiNolGrobalGain(void * m_data);

void	MpiNolGrobalGainTwo(void * m_data);

void	MpiNolGrobalGainSwMode(void * m_data);

void	MpiNolGrobalGainSwTim(void * m_data);

void	MpiNolGrobalGainSwUpperSpd(void * m_data);

void	MpiNolGrobalGainSwLowerSpd(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiAdvAntiVbraEn(void * m_data);

void	MpiAdvAntiVbraFn(void * m_data);

void	MpiAdvAntiVbraBw(void * m_data);

void	MpiAdvAntiVbraGain(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiAtugDiffGain(void * m_data);

void	MpiAtugPropGain(void * m_data);

void	MpiAtugIntegGain(void * m_data);

void	MpiAtugNolGain(void * m_data);

void	MpiAtugFinishState(void * m_data);
//---------------------------------------------------------------------------------------------------------
void    MpiDigitIoInputState(void * m_data);

void    MpiDigitIoOutputState(void * m_data);

void 	MpiAcquareMotorFixPos(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiPtMotionEnable(void * m_data);

void	MpiPtBuffDataPush(void * m_data);

void	MpiPtBuffDataNumGet(void * m_data);

void	MpiPtClearBuffData(void * m_data);

void	MpiPtKesaiSetAndGet(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiCCmdSrcSel(void * m_data);

void	MpiMotPhaAdjMode(void * m_data);

void	MpiAutgModeSel(void * m_data);

void	MpiJmIdfSpdRefAmp(void * m_data);										// unit[RPM]

void	MpiJmIdfMotionPeriod(void * m_data);									// unit[ms]		

void	MpiJmIdfFinishFlag(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiServoVisitByObjWord(void * m_data);

void	MpiSevObjWordWaveBufSet(void * m_data);

void	MpiSevObjWordWaveBufSetEx(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiPcmdElecGearC(void * m_data);

void	MpiPcmdElecGearD(void * m_data);
//---------------------------------------------------------------------------------------------------------
void	MpiVctlFiltRampTf(void * m_data);

//---------------------------------------------------------------------------------------------------------
void    MpiPosLimPreWr(void *m_data);
//---------------------------------------------------------------------------------------------------------
void	VpiPreCtlOutSatLim(void * m_data);
void	VpiPreRefRmpTfSet(void * m_data);
//---------------------------------------------------------------------------------------------------------
// general object visit by word id
int16   VpiObjVisitInf(tObjVisitInf m_inf, Uint16 m_obwd, void * m_data);


#endif

//////////////////////////////////////// no more /////////////////////////////////////////
