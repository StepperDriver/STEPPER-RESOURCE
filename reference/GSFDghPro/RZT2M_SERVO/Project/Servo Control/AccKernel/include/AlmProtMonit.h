//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system Alarm Management								//
//	file				:	AlmProtMonit.h												//
//	Description			:	use for SERVO system protection processing					//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2014/08/28	|	googoltech		|		2014 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef		__ALMPROTMONIT_H__
#define		__ALMPROTMONIT_H__

//-------------------------------------------------------------------------------------
//							DRIVE PROTEC MASK BIT DEFINE
//-------------------------------------------------------------------------------------
#define		OC_PROC_BIT					0x0001                                      // over current protect mask bit
#define		OV_PROC_BIT					0x0002                                      // over voltage protect mask bit
#define		UV_PROC_BIT					0x0004                                      // under voltage protect mask bit
#define		PHA_BRK_PROC_BIT			0x0008                                      // phase brake protect mask bit

#define		RES_PROC_BIT				0x0010                                      // resolver protect mask bit
#define		OL_PROC_BIT					0x0020                                      // over load protect mask bit
#define		OT_PROC_BIT					0x0040                                      // over temperature mask bit
#define		IO_PROC_BIT					0x0080                                      // I/O protect mask bit

#define		REG_PROC_BIT				0x0100                                      // regen protect mask bit
#define		PS_PROC_BIT					0x0200                                      // power short circuit protect mask bit
#define		OS_PROC_BIT					0x0400                                      // over speed protect mask bit
#define		OPRE_PROC_BIT				0x0800                                      // over pressure protect mask bit

#define		DIR_PROC_BIT				0x1000                                      // signal direction protect mask bit
#define		SOC_PROC_BIT				0x2000                                      // instant over current protect 2
#define     OBPH_PROC_BIT               0x4000                                      // output phase brake


//-------------------------------------------------------------------------------------
//					   define the type of power safety time sequence state
//-------------------------------------------------------------------------------------
typedef enum
{
    IDLE_PWR_ST			=	1,                                                      // idle power state
    READY_PWR_ST		=	2,                                                      // ready to active servo state
    ON_PWR_ST			=	3,                                                      // servo was activated state
    OFF_PWR_ST			=	4,                                                      // servo shut down state
    ALM_PWR_ST			=	5,                                                      // servo not ready on state
	RES_SAFE_SEQ		=	0x8000
}tPwrSafeTimSeqST;	

//-------------------------------------------------------------------------------------
//					define the type of dynamic brake closed control mode
//-------------------------------------------------------------------------------------
typedef enum
{
    IDLE_DB_MODE			=	1,                                                  // idle power dynamic brake mode
    CURR_CTL_DB_MODE		=	2,                                                  // dynamic brake in current closed control mode
	RES_DB_MODE				=	0x8000
}tDynBrakCloseMod;	

//-------------------------------------------------------------------------------------
//					define the state for motor current foldback
//-------------------------------------------------------------------------------------
typedef enum
{
    INTI_MOT_FOLDBK             =	1,                                              // initialization state for motor foldback
    DELAY_MOT_FOLDBK            =   2,                                              // delay state for motor foldback
    RECY_MOT_FOLDBK             =   3,                                              // motor recovery state for motor foldback
    RES_MOT_FOLDBK				=	0x8000
}tMotCurrFoldBack;


//-------------------------------------------------------------------------------------
//					  define the type of protection mask structure
//-------------------------------------------------------------------------------------
typedef	struct	proc_bits
{
    Uint32		OC		: 1;                                                        // over current protect mask bit
    Uint32		OV		: 1;                                                        // over voltage protect mask bit
    Uint32		UV		: 1;                                                        // under voltage protect mask bit
    Uint32		BrkPh   : 1;                                                        // phase break protect mask bit

    Uint32		ResErr	: 1;                                                        // resolver protect mask bit
    Uint32		OL		: 1;                                                        // over load protect mask bit
    Uint32		OT		: 1;                                                        // power driver over temperature mask bit
    Uint32		IO_err	: 1;                                                        // I/O protect mask bit

    Uint32		REG		: 1;                                                        // regen protect mask bit
    Uint32		PS		: 1;                                                        // power short circuit protect mask bit
    Uint32		OS		: 1;                                                        // over speed protect mask bit
    Uint32		OPRE    : 1;                                                        // over pressure protect mask bit

    Uint32		DIR		: 1;                                                        // signal dir protect mask bit
    Uint32		SOC		: 1;                                                        // instant over current protect 2
    Uint32		OBPH	: 1;                                                        // output phase break
    Uint32		OT_MOT	: 1;                                                        // motor over temperature mask bit

    Uint32		PTE		: 1;                                                        // position tracking error alarm mask bit
    Uint32		STO		: 1;                                                        // STO alarm mask bit
    Uint32		OB_ERR	: 1;                                                        // out brake output error
    Uint32		FAN		: 1;                                                        // fan fault alarm mask bit

    Uint32		SRF		: 1;                                                        // safety relay fault mask bit
    Uint32		OBP		: 1;                                                        // output brake power fault mask bit
    Uint32		NET		: 1;                                                        // glink2 net error
    Uint32      VTE     : 1;                                                        // velocity follow error alarm

    Uint32      MPHA    : 1;                                                        // mot phase find fail alarm
    Uint32      HOME    : 1;                                                        // mechanic homing fail
    Uint32      PPNE    : 1;                                                        // encoder and motor pole pairs not matching
	Uint32		HALL	: 1;														// search hall fail
	
	Uint32		SYN_ERR : 1;														// gantry sync position error
    Uint32      OLD     : 1;                                                        // drive hardware over load
    Uint32      SENCER  : 1;                                                        // the second encoder alarm config status

    Uint32		POWDN   : 1;                                                        // power down fault
}PROC_BITS;

typedef	union
{
	Uint32		all;
	PROC_BITS	bit; 
}tProcFlag;


//-------------------------------------------------------------------------------------
//					  define the type of protection mask structure2
//-------------------------------------------------------------------------------------
typedef	struct	proc_sec_bits
{
    Uint32		SLVALM		: 1;                                                    // alarm form slave in gantry mode
    Uint32      FLASH       : 1;                                                    // flash read error
    Uint32      PIOLIM      : 1;                                                    // alarm for IO limit of position
    Uint32      PRETE       : 1;                                                    // pressure follow error alarm

    Uint32      STALL       : 1;                                                    // stall current alarm
    Uint32      BKROL       : 1;                                                    // brake resistance over load
    Uint32      SOFTLIM     : 1;                                                    // software position limit
    Uint32      UPRE        : 1;                                                    // under pressure protect

    Uint32      EXFALT      : 1;                                                    // external fault
    Uint32      FOLDBK      : 1;                                                    // motor foldback
    Uint32      OT_HEV      : 1;                                                    // hardware environment over temperature
    Uint32      DEFS_ERR    : 1;                                                    // The difference error over between the two encoders

    Uint32      SAFEFUNC    : 1;                                                    // the safety function module fault
    Uint32		rsvd        : 19;
}PROC_SEC_BITS;

typedef	union
{
    Uint32          all;
    PROC_SEC_BITS	bit;
}tProcFlagSec;


//-------------------------------------------------------------------------------------
//					   define the alarm status type of ABS encoder 
//-------------------------------------------------------------------------------------
typedef	struct	enc_alm_bits
{
    Uint16		BAT_E	: 1;                                                        // Battery error
    Uint16		BAT_ALM : 1;                                                        // Battery alarm
    Uint16		POS		: 1;                                                        // position error
    Uint16		MTUD		: 1;                                                        // Multi-turn error

    Uint16		COUT	: 1;                                                        // count error
    Uint16		OS		: 1;                                                        // over speed
    Uint16		OT		: 1;                                                        // over temperature
    Uint16		FAS		: 1;                                                        // Full absolute status

    Uint16		OF		: 1;                                                        // count overflow
    Uint16		MEM		: 1;                                                        // memory error
    Uint16		MEM_BSY : 1;                                                        // memory busy
    Uint16		ST		: 1;                                                        // ST error

    Uint16		BUSY_F	: 1;                                                        // busy flag
    Uint16		rsvd	: 3;                                                        // rsvd
}ENC_ALM_BITS;

typedef	union
{
	Uint16			all;
	ENC_ALM_BITS	bit; 
}tEncAlmInfo;


//-------------------------------------------------------------------------------------
//					   		POWER IO ALARM INFORMATION
//-------------------------------------------------------------------------------------
typedef struct	pow_alm_bits
{
    Uint16		PS		: 1;                                                        // power short circuit in IGBT | 1/fault, 0/normal
    Uint16		OT		: 1;                                                        // power over temperature | 1/fault, 0/normal
    Uint16		STO		: 1;                                                        // STO ALARM | 1/fault, 0/normal
    Uint16		SRF		: 1;                                                        // safety relay fault | 1/fault, 0/normal
	
    Uint16		OB		: 1;                                                        // motor out brake fault | 1/fault, 0/normal
    Uint16		PBK		: 1;                                                        // RST phase break fault | 1/fault, 0/normal
    Uint16		FAN		: 1;                                                        // FAN fault | 1/fault, 0/normal
    Uint16		OBP		: 1;                                                        // out brake power fault | 1/fault, 0/normal

    Uint16		GLINK	: 1;                                                        // Glink transform fault | 1/fault, 0/normal
    Uint16		PDF     : 1;                                                        // power down fault
    Uint16		rsvd	: 3;                                                        // rsvd

    Uint16		SOC		: 1;                                                        // instantaneous over current | 1/fault, 0/normal
    Uint16		STOHDFL : 1;                                                        // STO hardware fault | 1/hard fault, 0/normal
    Uint16		STOHDIN	: 1;                                                        // STO hardware input | 1/sto hardware input effective, 0/invalid
}POW_ALM_BITS;

typedef union
{
	Uint16			all;
	POW_ALM_BITS	bit; 
}tPowAlmInf;


//-------------------------------------------------------------------------------------
//					   		ALARM CONFIG OPTION
//-------------------------------------------------------------------------------------
typedef struct	alm_cfg_opt_bits
{
    Uint16		ADMT		: 1;                                                    // adc motor temperature alarm enable bit | 1/enable, 0/disable
    Uint16      UVMSK       : 1;                                                    // under voltage mask bit | 1/disable under voltage alarm, 0/enable under voltage alarm
    Uint16      FOLDBKEN    : 1;                                                    // foldback enable bit | 1/enable, 0/disable
    Uint16      rsvd        : 13;
}ALM_CFG_OPT_BITS;

typedef union
{
    Uint16              all;
    ALM_CFG_OPT_BITS	bit;
}tAlmCfgOpt;
//-------------------------------------------------------------------------------------
//					   define the type of protection structure
//-------------------------------------------------------------------------------------
typedef		struct	drv_proc_prm
{
//----------------------------------------------------------------------------------------
// protect parameter define
    tProcFlag		alm_mask_flag;                                                  // alarm mask flag
    Uint16          ts;                                                             // servo protect routine sample times | unit[1us]
// over current and over loader parameter define
    Uint16          oc_tf;                                                          // over current low pass filter time constant unit[0.01s]
    Uint16          ol_tf;                                                          // over load low pass filter time constant unit[0.01s]

    int16           kg_oc;                                                          // gain coefficient for over current [Q13]
    int16           kg_ol;                                                          // gain coefficient for over load [Q13]
    int16           kcur_to_nom;                                                    // gain coefficient from feedback value to nominal value [Q18]

    int32           kf_oc;                                                          // over current low pass filter coefficient [Q24]
    int32           kf_ol;                                                          // over load low pass filter coefficient [Q24]

    int32           ol_ulim;                                                        // over load max limits [Q10] = [Q5]*[Q5]
    int32           oc_ulim;                                                        // over current max limits
// bus voltage protect parameter define
    int16           k_lpf_vdc;                                                      // bus voltage protect low pass filter coefficient [Q15]

    int16           vdc_ulim_2;                                                     // upper limit of bus voltage for protect unit[0.1V]
    int16           vdc_llim_2;                                                     // lower limit of bus voltage for protect unit[0.1V]

    int16           bk_ulim_2;                                                      // upper limit of bus voltage for brake	unit[0.1V]
    int16           bk_llim_2;                                                      // lower limit of bus voltage for brake unit[0.1V]
// temperature and fan protect parameter
    int16           rtf_tp_lim;                                                     // rtf over temperature protect limit
    int16           igbt_tp_lim;                                                    // igbt over temperature protect limit

    int16           k_lpf_ot;                                                       // over temperature protect low pass filter coefficient [Q15]

    int16           fant_ulim;                                                      // fan on temperature
    int16           fant_llim;                                                      // fan off temperature
// over speed protect parameter define
    int16           os_ulim;                                                        // upper limit speed of motor
    int16           os_llim;                                                        // lower limit speed of motor

    int16           k_lpf_spd;                                                      // over speed protect low pass filter coefficient [Q15]
// over pressure protect parameter define
    int16           pre_ulim;                                                       // over pressure upper limit
// peak current limit
    int16           peak_curr_lim;                                                  // peak current limit
// dc bus voltage brake enable bit
    int16           brake_en;                                                       // dc bus voltage brake enable parameter
// sinc module current peak limit for PWM trip 
    int16           sinc_ipeak_ulim;                                                // peak current upper limit to initialize sinc module for pwm trip
    int16           sinc_ipeak_llim;                                                // peak current lower limit to initialize sinc module for pwm trip
// motor over temperature top limit
    int16           mot_tp_lim;                                                     // motor over temperature limit
// parameter for motor power line break detection 
    int16           mplb_ierr_lim;                                                  // iq follow error limit for judge motor power line break
    int16           mplb_spd_lim;                                                   // motor spd limit for judge motor power line break
    int16           k_lpf_mplb;                                                     // low pass filter coefficient for iq follow error output
// parameter for position tracking error alarm limit value set
    int32           pos_err_lim;                                                    // position tracking error limit value | unit[pulse]
// STO alarm delay time
    int16           sto_delay_tim;                                                  // STO alarm delay time | unit[1ms]
// power rst phase input break value limit
    int16           pha_in_bk_lim;                                                  // power phase input break limit
// self times
    int16           self_check_tim;                                                 // self checking time | unit[ms]
// under delay alarm parameter
    int16           uv_delay_tim;                                                   // under alarm delay tim
// current retrace parameter define
    int16           I_rate_retra;                                                   // current retrace rated value
    int16           I_hold_tim;                                                     // current retrace hold time | unit[ms]
    int32           k_lpf_retra;                                                    // current retrace lowpass filter coefficient | Q24
// output of control time window parameter define
    int16           spd_err_lim;                                                    // limit of speed error | unit[NOS/2^14]
    int16           spd_err_win_tim;                                                // the window of speed follow error | unit[ms]
    int16           pos_err_win_tim;                                                // the window of position follow error | unit[ms]
// sync error limit 	
    int32           sync_pos_err_lim;												// sync position error limit value for gantry application
// parameter define for driver hardware protect
    Uint16          drv_ol_tf;                                                      // over load for driver hardware protect low pass filter time constant unit[0.01s]
    Uint16          drv_i_rate;                                                     // driver rated current unit[0.1A]

    int32           drv_ol_ulim;                                                    // over load upper limit value
    int32           kf_ol_drv;                                                      // driver over load coefficient for hardware protect
// muti cycle absolute value processing
    int32           muti_enc_pos;                                                   // multi cycle encoder position current value
    int32           muti_usr_pos;                                                   // multi cycle user position current value
    int32           muti_pos_line_num;                                              // line number of multi cycle encoder position
    int32           muti_pos_clr_num;                                               // clear number of multi cycle encoder position
// alarm user option parameter define
    tAlmCfgOpt      alm_opt;                                                        // alarm config option parameter
// the second group pro mask flag bits
    tProcFlagSec    alm_mask_flag_sec;                                              // the second protect mask bits
// pressure control alarm parameter
    int16           pre_err_win_tim;                                                // the window time of pressure follow error | unit[ms]
    int32           pre_err_lim;                                                    // limit of pressure error | unit[Pmax/2^24]
// motor stall current protect
    int16           stall_vel_lim;                                                  // motor hold velocity limit | unit[16384/Nos]
    int16           stall_curr_lim;                                                 // motor hold current limit | unit[15000/Imax]
    int32           stall_hold_tim;                                                 // motor stall hold time | unit[1ms]
// brake resistance protect parameter
    Uint16          bk_res_power;                                                   // the power of brake resistance | unit[w]
    Uint16          bk_res_value;                                                   // the values of brake resistance | unit[0.1ohm]
    Uint16          bk_res_win_tim;                                                 // the windows time for brake resistance protect | unit[s]

    int32           bk_period_num;                                                  // the brake period count number value for protect;
    int32           bk_res_pro_num;                                                 // the brake number value for protect;
// hold time parameter for soc/ps/old alarm reset
    int32           spo_alm_hold_tim;                                               // hold times for seriously alarm | unit[ms]
// under pressure protect parameter
    int16           pre_llim;                                                       // pressure lower limit value
// parameter define for motor current foldback
    int16           foldbk_icont;                                                   // motor foldback continuous current | unit[15000/Imax]
    int16           foldbk_ipeak;                                                   // motor foldback peak current | unit[15000/Imax]
    int16           foldbk_ifault;                                                  // motor foldback fault current | unit[15000/Imax]
    int16           foldbk_iwarn;                                                   // motor foldback warning current | unit[15000/Imax]

    int16           foldbk_rmp_step;                                                // foldback ramp step | unit[foldback ramp in delay time]
    int16           foldbk_kg_recv;                                                 // gain coefficient for foldback current recovery | unit[Q13]
    int16           foldbk_irecv;                                                   // motor foldback recovery current | unit[15000/Imax]

    int32           foldbk_delay_tim;                                               // motor foldback delay time | unit[ms]
    int32           foldbk_tf_tim;                                                  // motor foldback delay time | unit[ms]
    int32           foldbk_recover_tim;                                             // motor foldback recover time | unit[ms]

    int32           foldbk_rmp_step_recv;                                           // foldback ramp step for recovery
    int32           foldbk_ibegin;                                                  // the begining current for motor foldback | unit|Imax\[15000 * 2^8]
    int32           foldbk_iend;                                                    // the ending current for motor fold back | unit|Imax\[15000 * 2^8]
    int32           klpf_foldbk;                                                    // low pass filter coefficient for current foldback | unit[Q24]
// motor over temperature warning top limit
    int16           mot_warn_tp_lim;                                                // motor over temperature warning top limit
    int16           hev_tp_lim;                                                     // hardware environment temperature top limit
    int16           hev_warn_tp_lim;                                                // hardware environment warnning top limit

    int32           defs_err_lim;                                                   // error limit between the two encoders
// the end of parameter declare
}DRV_PROC_PRM;

//----------------------------------------------------------------------------------------
//									SERVO ALARM STRUCT
//----------------------------------------------------------------------------------------
typedef		struct	drv_proc
{
//----------------------------------------------------------------------------------------
// protect parameter define
    DRV_PROC_PRM		prm;                                                        // driver protect parameter define
//----------------------------------------------------------------------------------------
// protect variable define
// over current and over loader variable define
    Uint16				alm_flag;                                                   // alarm information code define
    tProcFlag			alm_code;                                                   // alarm flag variable
    tEncAlmInfo			enc_info;                                                   // encoder alarm information

    int32				ol_out;														// Three-phase current over load effective value summation low pass filter output [Q10]
    int32				oc_out;														// Three-phase current over current effective value summation low pass filter output [Q10]
// bus over voltage protect variable define
    int16				vdc_out;													// bus voltage low pass filter output
    int16				bk_flag;													// brake flag 1:braking on / 0:brake off
// over	temperature variable define
    int16				t_igbt_out;													// IGBT temperature low pass filter output
    int16				t_rtf_out;													// RTF temperature low pass filter out
    int16				t_mot_out;													// motor temperature low pass filter output
// over speed protect variable define
    int16				spd_out;													// motor speed low pass filter output
// motor power line break detection variable define
    int16				iq_err;														// current iq follow error detect
    int16				iq_err_out;													// current iq follow error low pass filter output
//  sto delay count variable define
    int16				sto_delay_cnt;												// sto delay count variable
// power alarm information	
    tPowAlmInf			power_alm_inf;												// power alarm information
// power phase input break variable define
    int16				pha_in_bk_cnt;												// power input break count variable
    int16				pha_in_bk_value;											// power input break value variable
// device power on count variable define
    int16				self_check_cnt;												// self checking count variable
    int16				self_check_flag;											// self checking flag | 0/no finished, 1/finished
    int16               uv_delay_cnt;                                               // under voltage delay count variable
    tProcFlag           warn_code;                                                  // warning code
// current retrace variable define
    int16               retra_flag;                                                 // current retrace flag | 0/no retrace, 1/retracing
    int16               retra_curr_lim;                                             // current maximum current limit value
    int16               retra_cnt;                                                  // retra count value
// oc and ol temper variable
    int64               oc_out_sum;                                                 // over current output sum variable
    int64               ol_out_sum;                                                 // over load output sum variable
// velocity control error protect variable define
    int32               spd_err_abs;                                                // spd control error absolute value output
    int16               spd_err_cnt;                                                // spd control error count variable
    int16               pos_err_cnt;                                                // position control error count variable
// variable define for driver over load
    int32               drv_ol_out;                                                 // over load output for driver hardware protect
    int64               drv_ol_out_sum;                                             // sum for driver hardware protect
// variable for multi circle position save
    int16               mul_usr_pos_save_flag;                                      // multi circle user positon save flag | 1/to be save
// the second alarm&warn code variable define
    tProcFlagSec        alm_code_sec;                                               // the second group alarm code
    tProcFlagSec        warn_code_sec;                                              // the second warning code
// pressure protect variable define
    int16               pre_err_cnt;                                                // pressure control error count variable
    int32               stall_cnt;                                                  // stall count variable
// brake protect variable define
    int32               bk_period_cnt;                                              // brake period count variable
    int32               bk_cnt;                                                     // brake resistance protect variable
    int16               bk_cnt_start_flag;                                          // brake count start flag
// hold time count variable for soc/ps/old alarm reset
    int32               spo_hold_cnt;                                               // hold count variable for seriously alarm

    int16               pre_max_recod;                                              // real time pressure maximun value for record
    int16               pre_min_recod;                                              // real time pressure minimun value for record
// variable define for motor foldback
    int32               irt_mfc;                                                    // the real time motor foldback current | unit|Imax\[15000 * 2^8]
    tMotCurrFoldBack    mcfb_state;                                                 // motor current foldback state
    int16               cur_foldbk_flag;                                            // motor current foldback flag | 1/current over continuous value,0/not over
    int16               irt_foldbk_lim;                                             // real time foldback current limit
//------------------------------------------------------------------------------------------
    int16	(* pfDrvOverLoad)(struct drv_proc * m_proc, ADC_MEAS *m_meas);          // Overload protection routine
	int16	(* pfDrvOutOfCtl)(struct drv_proc * m_proc, \
                            void * v_drv, int16 n_axis);                            // driver out of control data measure
	int16	(* pfDrvVoltProc)(struct drv_proc * m_proc, ADC_MEAS *m_meas,\
                            DRV_PWM * m_drv, void * v_pwr, int16 n_axis);           // Over or under Voltage protection routine

	int16	(* pfDrvOverTem)(struct drv_proc * m_proc, ADC_MEAS *m_meas, \
                                        DRV_PWM * m_drv, int16 n_axis);             // Over temperature protection routine
	int16	(* pfDrvOverSpeed)(struct drv_proc * m_proc, \
                                    RESV_ENC * m_resv);                             // Over speed protection routine
    int16	(* pfDrvPowerShortCut)(struct drv_proc * m_proc, int16 n_axis);         // power short circuit protection routine
	int16	(* pfDrvResolver)(struct drv_proc * m_proc, \
                                    RESV_ENC * m_resv, void * v_obj, int16 n_axis); // resolver protection routine

	int16	(* pfDrvOverPressure)(struct drv_proc * m_proc, \
                                    ADC_MEAS *m_meas);                              // over pressure protection routine
    int16	(* pfDrvStoProcess)(struct drv_proc * m_proc,int16 n_axis);             // STO alarm protection routine
    int16	(* pfDrvPhaBreak)(struct drv_proc * m_proc, int16 n_axis);              // phase brake protection routine
	int16	(* pfDrvPeakCurrProc)(struct drv_proc * m_proc, \
                            ADC_MEAS *m_meas, int16 n_axis);                        // peak current protect
	int16	(* pfInitAlarmModule)(struct drv_proc * m_proc, \
                            PMSM_PARAMS * m_pmsm, int16 n_axis);                    // alarm parameter initialization
    int16	(* pfInitAlarmVar)(struct drv_proc * m_proc, int16 n_axis);             // alarm variable initialization
	int16	(* pfGetAlarmInfo)(struct drv_proc * m_proc, \
                        Uint16 *m_code, Uint16 *m_flag);                            // alarm information get
	int16   (* pfDrvAlarmManage)(struct drv_proc * m_proc, \
                            void * v_obj, int16 n_axis);                            // Driver alarm manage
}DRV_PROC;


//-------------------------------------------------------------------------------------
//					   		power manager module mask option 
//-------------------------------------------------------------------------------------
typedef struct	pwr_mask_bits
{
    Uint16		RELAY       : 1;                                                        // 0/enable soft start relay operation, 1/disable soft start relay operation
    Uint16		DBRA        : 1;                                                        // dynamic brake mask bit
    Uint16		OBRA        : 1;                                                        // outside brake mask bit
    Uint16      ALMDB       : 1;                                                        // alarm on db | db enable only in alarm state, 1/enable, 0/disable

    Uint16      HARDDB      : 1;                                                        // hardware db enable bit | 1/enable, 0/disable
    Uint16      DBDIRBYCUR  : 1;                                                        // dynamic brake direction judge by current limit value | 1/enable, 0/disable

    Uint16		rsvd        : 10;                                                       // rsvd
}PWR_MASK_BITS;


typedef	union
{
	Uint16					all;
	PWR_MASK_BITS			bit; 
}tPwrMaskFlag;
//-------------------------------------------------------------------------------------
//								POWER MANAGE STRUCT
//-------------------------------------------------------------------------------------

typedef		struct	pwr_mag_prm
{
// power manage parameter define
	int16			k_lpf_vbus;														// low pass filter coefficient of bus voltage [Q15]
	int16			k2_lpf_vbus;													// low pass filter coefficient two of bus voltage [Q15]
	int16			dv_lim;															// delta bus voltage limit for judge voltage stable 												
	
	int16			soft_on_thd_2;													// power soft on Threshold  10 --> 1V
	int16			soft_off_thd_2;													// power soft off Threshold 10 --> 1V
	tPwrMaskFlag	mask_flag;														// 1\enable soft start relay operation, 0\disable soft start relay operation
// driver brake parameter define	
// brake time constant define response servo on/off command 
	int16			dyn_brak_wait_tim;												// dynamic brake relax wait specified times after servo act_tmp on | unit [ms]   		
	int16			dyn_brak_hold_tim;												// brake relax hold specified times before servo on | unit [ms]
	int16			out_brak_delay_tim;												// outside brake relax wait specified times after servo on  | unit[ms] 
	int16			out_brak_wait_tim;												// outside brake action wait specified times after servo act off command | unit[ms]		
	int16			out_brake_hold_tim;												// outside brake action hold specified times before servo off | unit[ms]
// brake parameter define response servo alarm information
	int16			dyn_brake_lag_tim;												// dynamic brake lagging specified times after servo alarm | unit[ms]
	int16			out_brake_lag_tim;												// outside brake lagging specified times after servo alarm | unit[ms]
	int32			out_brake_spd_lim;												// outside brake limit speed after servo alarm | 2^24[NOS]
// dynamic brake current closed control parameter define	
	int16			db_curr_lim;													// dynamic brake current peak limit | 15000[Imax]
	int16			fnc;															// bandwidth in dynamic current loop | unit[Hz] 
	int32			tic;															// integral time constant in dynamic current loop | unit[us]

	int16			kpc;															// suitable Kp parameter in dynamic current loop | Q9
	int16			kic;															// suitable Ki parameter in dynamic current loop | Q13

	int16			co_ulim;														// output upper limit in dynamic current loop	
	int16			co_llim;														// output lower limit in dynamic current loop	
	int32			ci_ulim;														// integral upper limit in dynamic current loop
	int32			ci_llim;														// integral lower limit in dynamic current loop
// soft start input voltage stable parameter
	int16			vbus_detec_tim;													// soft start relay bus voltage detect times | unit [ms]
// interval time between soft DB and hardware DB
    int16           db_soh_sw_tim;                                                  // switch time between soft DB to Hardware DB | unit[ms]
// current direction judge limit value
    int16           db_curr_dir_lim;                                                // current limit define for direction judge | unit[15000/Imax]
}PWR_MAG_PRM;


typedef		struct	pwr_mag
{
// power manage parameter define
	PWR_MAG_PRM		prm;
// power manage variable define
	int16			vbus;															// current bus voltage value
	int16			vbus2;															// current bus voltage value2
	Uint16			soft_start_flag;												// system soft start flag  1/soft start finished, else/not
// brake relevant variable define
	tPwrSafeTimSeqST	safe_seq;													// power safe time sequence state		
	tDynBrakCloseMod	db_mod;														// dynamic brake closed control mode	
	int16				db_on_flag;													// dynamic brake on flag | 0/dynamic brake is not on, dynamic brake is on 		
	
	int16				dyn_brak_flag;												// dynamic brake flag | 1/relax dynamic brake, 0/dynamic brake action
	int16				out_brak_flag;												// outside brake flag | 1/relax outside brake, 0/outside brake action
	int16				delay_cnt;													// brake delay count variable
// dynamic brake current control variable define
	int16				idb;														// dynamic brake peak current feedback
	int16				idb_ref;													// dynamic brake peak current reference
	int16				udb;														// dynamic brake voltage output

	int32				idb_s;														// control output
	int32				idbi_s;														// control integral value output
// soft start relay bus voltage detect variable
	int16				vbus_detec_cnt;												// soft start relay bus voltage detect count variable
// Active release braking flag
    int16               act_res_ob_flag;                                            // active release brake flag    | 0/default,1/active relase brake
// function pointer define
	int16	(* pfInitPowerManageModule)(struct pwr_mag * m_pwr, \
						PMSM_PARAMS * m_pmsm, int16 n_axis);						// power manage module initialization
	int16	(* pfInitPowerManageVar)(struct pwr_mag * m_pwr);						// power manage module variable initialization
	int16	(* pfDrvPowerManage)(struct pwr_mag * m_pwr, \
						ADC_MEAS *m_meas, DRV_PWM * m_drv, int16 n_axis);			// power manage routine
	int16	(* pfDynBrakPwmOutEnable)(struct pwr_mag * m_pwr, \
						DRV_PWM * m_drv, int16 m_en, int16 n_axis);					// dynamic brake low side pwm output enable
	int16	(* pfDynBrakCurrClosedCtl)(struct pwr_mag * m_pwr, \
                        void * v_obj, int16 n_axis);                                // dynamic brake current closed control function
	int16	(* pfDynBrakWorkIsr)(struct pwr_mag * m_pwr, \
						void * v_obj, int16 n_axis);								// dynamic brake work interrupt service routine
}PWR_MAG;

//-------------------------------------------------------------------------------------
//                          ALARM FUNCTION INTERFACE DECLARE
//-------------------------------------------------------------------------------------
int16	AlmDrvOverLoad(DRV_PROC * m_proc, ADC_MEAS *m_meas);						// Overload protection routine
int16	AlmDrvOutOfCtl(DRV_PROC * m_proc, void * v_drv, int16 n_axis);				// Over current protection routine
int16	AlmDrvVoltProc(DRV_PROC * m_proc, ADC_MEAS *m_meas, \
					DRV_PWM * m_drv, void * v_pwr, int16 n_axis);					// Over or under Voltage protection routine
int16	AlmDrvPeakCurrProc(DRV_PROC * m_proc,\
					ADC_MEAS *m_meas, int16 n_axis);								// driver peak current protect

int16	AlmDrvOverTem(DRV_PROC * m_proc, ADC_MEAS *m_meas, \
					DRV_PWM * m_drv, int16 n_axis);									// Over temperature protection routine
int16	AlmDrvOverSpeed(DRV_PROC * m_proc, RESV_ENC * m_resv);						// Over speed protection routine
int16	AlmDrvPowerShortCut(DRV_PROC * m_proc, int16 n_axis);						// power short circuit protection routine
int16	AlmDrvResolver(DRV_PROC * m_proc, RESV_ENC * m_resv, \
                    void * v_obj, int16 n_axis);                                    // resolver protection routine

int16	AlmDrvOverPressure(DRV_PROC * m_proc, ADC_MEAS *m_meas);					// over pressure protection routine
int16	AlmDrvStoProcess(DRV_PROC * m_proc, int16 n_axis);							// STO alarm protection routine
int16	AlmDrvPhaBreak(DRV_PROC * m_proc, int16 n_axis);							// phase brake protection routine

int16	AlmInitAlarmVar(DRV_PROC * m_proc, int16 n_axis);							// alarm variable initialization
int16	AlmGetAlarmInfo(DRV_PROC * m_proc, \
						Uint16 *m_code, Uint16 *m_flag);							// alarm information get

int16	KpiDrvAlarmManage(DRV_PROC * m_proc, void * v_obj, int16 n_axis);			// Driver alarm manage
int16	AlmInitAlarmModule(DRV_PROC * m_proc, \
						PMSM_PARAMS * m_pmsm, int16 n_axis);						// alarm module initialization

int16   AlmGetFlashReadErrorInf(DRV_PROC * m_proc, int16 n_axis);                   // get flash read error infomation

int16	AlmDrvUnderPressure(DRV_PROC * m_proc, ADC_MEAS *m_meas);                   // under pressure protection routine

int16   AlmDrvMotCurrFoldback(DRV_PROC * m_proc, void * v_drv, int16 n_axis);       // driver motor current foldback
//-------------------------------------------------------------------------------------
//                        POWER MANAGE FUNCTION INTERFACE DECLARE
//-------------------------------------------------------------------------------------
int16	KpiInitPowerManageModule(PWR_MAG * m_pwr, \
					PMSM_PARAMS * m_pmsm, int16 n_axis);							// power manage module initialization
int16	KpiInitPowerManageVar(PWR_MAG * m_pwr);										// power manage module variable initialization
int16	KpiDrvPowerManage(PWR_MAG * m_pwr, \
					ADC_MEAS *m_meas, DRV_PWM * m_drv, int16 n_axis);				// power manage routine
int16	KpiDynBrakPwmOutEnable(PWR_MAG * m_pwr, \
					DRV_PWM * m_drv, int16 m_en, int16 n_axis);						// dynamic brake pwm output enable | m_en(1)\enable, m_en(0)\disable
int16	KpiDynBrakCurrClosedCtl(PWR_MAG * m_pwr, \
                    void * v_obj, int16 n_axis);                                    // dynamic brake current closed control function declare
int16	KpiDynBrakWorkIsr(PWR_MAG * m_pwr, \
					void * v_obj, int16 n_axis);									// dynamic brake work interrupt service routine
//-------------------------------------------------------------------------------------
//								GLOBAL OBJECT  DECLARE
//-------------------------------------------------------------------------------------


#endif

///////////////////////////////////////// no more ///////////////////////////////////////
