//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system feedback value measure	& drive output			//
//	file				:	HalMeasDrive.h												//
//	Description			:	use for SERVO system measurement processing	& drvie output	//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2014/8/26	|	googoltech		|		2015 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef		__HALMEASDRIVE_H__
#define		__HALMEASDRIVE_H__



#define     ENC_ABS_TYPE_SANKYO_NUM                 3
#define     ENC_ABS_TYPE_TSC_TIM2_NUM               6
//-------------------------------------------------------------------------------------
//                            CURRENT SAMPLE PHASE SELECT
//-------------------------------------------------------------------------------------
typedef enum
{
	AB_PHS				=	1,
	BC_PHS				=	2,
	AC_PHS				=	3,
	REV_CURR_SAMP		=	0x8000
}tSelSampCurr;                                                                          // current sample phase select


//-------------------------------------------------------------------------------------
//								 ENCODER TYPE SELECT
//-------------------------------------------------------------------------------------
typedef enum
{
	ENCOD_ABS_VALUE		=	1,													
	ENCOD_INCREMENT		=	2,
	ENCOD_SENSOR_LESS	=	3,
	ENCOD_INC_PLUS_HALL	=	4,
    ENCOD_INC_POS_CMD   =   5,
	REV_ENC_TYPE		=	0x8000
}tEncoderType;                                                                          // 1--> absolute value encoder (resolver/abs) / 2 --> increment encoder

//-------------------------------------------------------------------------------------
//					   		Hardware peripheral config option
//-------------------------------------------------------------------------------------
typedef struct	adc_cfg_bits
{
    Uint16      cadj    : 4;                                                            // current adjust enable passport | 0110'b/enable

    Uint16		rsvd	: 12;                                                           // rsvd
}ADC_CFG_BITS;


typedef	union
{
    Uint16					all;
    ADC_CFG_BITS			bit;
}tAdcCfgOption;


//-------------------------------------------------------------------------------------
//                              ADC HARDWARE INPUT SELECT
//-------------------------------------------------------------------------------------
typedef struct	adc_in_sel_bits
{
    Uint16      VDC_SEL    : 2;                                                        //
    Uint16      MOT_SEL    : 2;
    Uint16      IGBT_SEL   : 2;
    Uint16      CMD_SEL    : 3;
    Uint16      PRE_SEL    : 3;
    Uint16      LIMIT_SEL  : 3;                                                        // [14:12] analog limit channel select

    Uint16		rsvd       : 1;                                                        // [15] rsvd
}ADC_IN_SEL_BITS;


typedef	union
{
    Uint16					all;
    ADC_IN_SEL_BITS			bit;
}tAdcInputSel;


//-------------------------------------------------------------------------------------
//                              ADC INPUT SOURCE SELECT ENUM
//-------------------------------------------------------------------------------------
typedef	enum
{
    ADC_IN_SRC_EXT      =   0,                                                          // external sample unit (FPGA) | default
    ADC_IN_SRC_MCU      =   1                                                           // MCU internal ADC
}tAdcInSrcSel;                                                                         // monitor signal source select (VDC/MOT/IGBT)

typedef	enum
{
    ADC_IN_AI_EXT_AI1   =   0,                                                          // external sample unit AI1 | default
    ADC_IN_AI_EXT_AI2   =   1,                                                          // external sample unit AI2
    ADC_IN_AI_MCU_AI1   =   2,                                                          // MCU internal ADC AI1
    ADC_IN_AI_MCU_AI2   =   3                                                           // MCU internal ADC AI2
}tAdcInAiSel;                                                                          // analog input pool channel select (CMD/PRE)


//-------------------------------------------------------------------------------------
//                            ADC MEASURE MODULE STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	adc_meas_prm
{
// current measure parameter define
    int16           kia;																// sampling gain of phase current a | unit[Q12]
    int16           kib;																// sampling gain of phase current b | unit[Q12]
    int16           kic;																// sampling gain of phase current c | unit[Q12]

    int16           ia_ofst;															// offset of a phase current
    int16           ib_ofst;															// offset of b phase current
    int16           ic_ofst;															// offset of c phase current

    tSelSampCurr	isamp_pha_sel;                                                      // current sample phase select
//-------------------------------------------------------------------------------------
// voltage measure parameter define
    int16           kvdc;																// sampling gain of DC bus Voltage
    int16           kv_uv;																// sampling gain of u-v phase-phase voltage
    int16           kv_vw;																// sampling gain of v-w phase-phase voltage

    int16           vdc_ofst;															// offset of DC bus Voltage
    int16           vuv_ofst;															// offset of u-v phase-phase voltage
    int16           vvw_ofst;															// offset of v-w phase-phase voltage
//-------------------------------------------------------------------------------------
// pressure measure parameter define
    int16           kpre;																// sampling gain of pressure input
    int16           pre_ofst;															// offset of pressure
    int16           klpf_pre_fb;														// pressure feedback low pass filter
//-------------------------------------------------------------------------------------
// temperature measure parameter define
    int16           kt_rtf;																// sampling gain of Rectifier temperature
    int16           kt_igbt;															// sampling gain of igbt temperature
    int16           t_rtf_ofst;															// offset of Rectifier temperature
    int16           t_igbt_ofst;														// offset of igbt temperature

    int16           kt_mot;																// sampling gain of motor temperature
    int16           t_mot_ofst;															// offset of motor temperature
// current sample coefficient adjust parameter
    int16           kia_adj;                                                            // current sampling adjust coefficient of a phase | [Q12]
    int16           kib_adj;                                                            // current sampling adjust coefficient of b phase | [Q12]
    int16           kic_adj;                                                            // current sampling adjust coefficient of c phase | [Q12]

    tAdcCfgOption   cfg_opt;                                                            // config option of adc sample
// sampling lowpass filter coefficient
    int16           klpf_tempr;                                                          // low pass filter for temperature sampling

    int16           t_hw_env_ofst;                                                      // ofsset of hardware enviroment temperature
    int16           kt_hw_env;                                                          // sampling gain of hardware environment tempetature
//-------------------------------------------------------------------------------------
    tAdcInputSel    adc_in_sel;                                                         // adc input channel select
//-------------------------------------------------------------------------------------
}ADC_MEAS_PRM;


typedef		struct	adc_meas 
{
// current measure parameter define
	ADC_MEAS_PRM	prm;
// variable define
    int16           ia;																	// current a phase current
    int16           ib;																	// current b phase current
    int16           ic;																	// current c phase current

    int16           ia_in;																// a phase current input
    int16           ib_in;																// b phase current input
    int16           ic_in;																// c phase current input

    Uint16          curr_adj_flag;														// current offset adjust flag TRUE/finished,FALSE/no
    Uint16          curr_adj_cnt;														// current offset adjust count variable

    int16           vdc;																// Voltage of DC bus
    int16           v_uv;																// u-v phase-phase voltage
    int16           v_vw;																// v-w phase-phase voltage

    int16           vdc_in;																// input of DC bus Voltage
    int16           v_uv_in;															// u-v phase-phase voltage input
    int16           v_vw_in;															// v-w phase-phase voltage input

    int16           pre;																// current pressure of Hydraulic
    int16           pre_in;																// pressure input
    Uint16          pre_adj_flag;														// pressure offset adjust flag
    Uint16          pre_adj_cnt;														// pressure offset adjust count variable

    int16           t_rtf;																// current Rectifier temperature
    int16           t_igbt;																// current igbt temperature
    int16           t_rtf_in;															// current Rectifier temperature input
    int16           t_igbt_in;															// current igbt temperature input

    int16           t_mot;																// current motor temperature
    int16           t_mot_in;															// current motor temperature input

    int32           s_ia;																// sum of a phase current
    int32           s_ib;																// sum of b phase current
    int32           s_ic;																// sum of c phase current
	
    int32           s_vdc;																// sum of DC bus voltage
    int32           s_vuv;																// sum of u-v phase voltage
    int32           s_vvw;																// sum of v-w phase voltage

    int32           s_pre;																// sum of pressure
    int32           s_trtf;																// sum of Rectifier temperature
    int32           s_tigbt;															// sum of IGBT temperature

    int32           pre_fb;                                                             // pressure feedback for control

    int16           t_hw_env_in;                                                        // hardware environment temperature input
    int16           t_hw_env;                                                           // hardware environment temperature
//-------------------------------- function pointer declare --------------------------
    int16           (* pfCurrFbGain)(struct adc_meas *m_adc, int16 n_axis);				//	point to ---> HalCurrFbGain()
    int16           (* pfCurrAdOfstAdj)(struct adc_meas *m_adc, int16 n_axis);			//	point to ---> HalCurrAdOfstAdj()
    int16           (* pfGetCurrFb)(struct adc_meas *m_adc, \
                        int16 *m_ia, int16 *m_ib, int16 *m_ic);							//  point to ---> HalGetCurrFb()

    int16           (* pfVoltFbGain)(struct adc_meas *m_adc, int16 n_axis);				//	point to ---> HalVoltFbGain()
    int16           (* pfVoltAdOfstAdj)(struct adc_meas *m_adc, int16 n_axis);			//	point to ---> HalVoltAdOfstAdj()
    int16           (* pfGetVoltFb)(struct adc_meas *m_adc, \
                    int16 *m_vdc, int16 *m_vuv, int16 *m_vvw);							//  point to ---> HalGetVoltFb()

    int16           (* pfPressFbGain)(struct adc_meas *m_adc, int16 n_axis);			//	point to ---> HalPressFbGain()
    int16           (* pfPressAdOfstAdj)(struct adc_meas *m_adc, int16 n_axis);			//	point to ---> HalPressAdOfstAdj()
    int16           (* pfGetPressFb)(struct adc_meas *m_adc, int16 *m_pre);				//  point to ---> HalGetPressFb()

    int16           (* pfTempFbGain)(struct adc_meas *m_adc, int16 n_axis);				//	point to ---> HalTempFbGain()
    int16           (* pfTempAdOfstAdj)(struct adc_meas *m_adc, int16 n_axis);			//	point to ---> HalTempAdOfstAdj()
    int16           (* pfGetTempFb)(struct adc_meas *m_adc, \
                        int16 *m_trtf, int16 *m_tigbt);									//  point to ---> HalGetTempFb()

    int16           (* pfInitAdcMeas)(struct adc_meas *m_adc, int16 n_axis);			// point to ---> HalInitAdcMeas()
    int16           (* pfInitAdcMeasVar)(struct adc_meas *m_adc);						// point to ---> HalInitAdcMeasVar()
}ADC_MEAS;

//-------------------------------------------------------------------------------------
//							MOTOR ROTATE ENCODE MODULE STRUCT
//-------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------
//					   		encoder  module mask option 
//-------------------------------------------------------------------------------------
typedef struct	rsv_mask_bits
{
    Uint16		PHC		: 1;                                                            // phase compensation mask flag bit
    Uint16		FEST	: 1;                                                            // fail data estimate mask flag bit
    Uint16		BAT		: 1;                                                            // battery error alarm mask flag bit
    Uint16      SCAN    : 3;                                                            // scan times of current loop period

    Uint16      SENC    : 1;                                                            // the second encoder enable bit
    Uint16      SDIR    : 1;                                                            // the direction of second encoder
    Uint16      ZSEL    : 1;                                                            // Z capture signal select | 0/main encoder, 1/aux encoder
    Uint16      SLVE    : 1;                                                            // slave servo axis encoder enable bit | 1/enable, 0/disable

    Uint16      DPL     : 1;                                                            // delta position input limit function | 1/enable, 0/disable
    Uint16      EOFS    : 1;                                                            // error offset compensation enable bit | 1/enable, 0/disable
    Uint16      MUEF    : 1;                                                            // multi user encoder feedback enable bit | 1/enable, 0/disable
    Uint16      SMUE    : 1;                                                            // signal circle encoder overflow to accumulate multi circle encoder | 1/enalbe, 0/disable

    Uint16		TDIR	: 1;                                                            // the direction of thrid encoder | 1/direction reverse,0/default
    Uint16      DIRSEL  : 1;                                                            // gantry slave encoder direction bit select | 0/SDIR, 1/TDIR
}RSV_MASK_BITS;

typedef union
{
	Uint16			all;
	RSV_MASK_BITS	bit; 
}tRsvMaskFlag;


//-------------------------------------------------------------------------------------
//					   		sequence module config option
//-------------------------------------------------------------------------------------
typedef struct	rsv_cfg_bits
{
    Uint16		ABS_ORG     : 1;                                                        // encoder accumulate initialization by absolute encoder value
    Uint16      CMPOFSTDIR  : 1;                                                        // offset direction for position error compensation | 1/direction by posdir, 0/by user
    Uint16      SENC_OBS    : 1;                                                        // observe for second encoder | 1/ENABLE, 0/DISABLE
    Uint16      SLVSPDEN    : 1;                                                        // slave motor speed enable bit | 1/ENABLE, 0/DISABLE

    Uint16      SLVSPDDIR   : 1;                                                        // slave motor speed direction | 0/positive, 1/negative
    Uint16      SETVELTOMST : 1;                                                        // set real time velocity to master | 0/diable, 1/enable
    Uint16      SPDCALSEL   : 1;                                                        // speed calculate select bit  | 0/ordinary, 1/high Resolution

    Uint16      rsvd        : 9;                                                        // rsvd
}RSV_CFG_BITS;


typedef	union
{
    Uint16					all;
    RSV_CFG_BITS			bit;
}tRSVCfgOption;

//-------------------------------------------------------------------------------------
//					   		ABS encoder type register information
//-------------------------------------------------------------------------------------
typedef struct	abs_enc_bits
{
    Uint16		TYPE	: 4;                                                            // ABS encoder type
	
    Uint16		LOCK	: 1;                                                            // 0/invalid data, 1/at least once more effective
    Uint16		LOST	: 1;                                                            // 0/encoder data right, 1/encoder data lost
    Uint16		DATA	: 1;                                                            // data type bit
    Uint16		FISH	: 1;                                                            // effective bit

    Uint16		REV		: 1;                                                            // reverse bit
    Uint16		BLK		: 1;                                                            // blank bit
    Uint16		CLS		: 1;                                                            // clear bit
    Uint16      INX     : 1;                                                            // index signal

    Uint16		HALL	: 3;                                                            // hall signal
    Uint16		rsvd	: 1;                                                            // rsvd
}ABS_ENC_BITS;

typedef union
{
	Uint16			all;
	ABS_ENC_BITS	bit; 
}tAbsEncType;

//-------------------------------------------------------------------------------------
//					   		encoder status register information
//-------------------------------------------------------------------------------------
typedef struct	enc_status_bits
{
    Uint16		FAULT               : 1;												// encoder read fault bit | 0/normal,1/fail
    Uint16      FISH_LST_FLAG       : 1;                                                // the last encoder finish flag | 1/finished, 0/error
    Uint16      FISH_SEC_FLAG       : 1;                                                // the second encoder finish flag | 1/finished, 0/error
    Uint16      FISH_THD_FLAG       : 1;                                                // the third encoder finish flag | 1/finished, 0/error

    Uint16      ZCAP_EN             : 1;                                                // Z signal capture enable flag | 1/enable, 0/disable
    Uint16      ZCAP_STS            : 1;                                                // Z signal capture status | 1/captured, 0/in captureing
    Uint16      CLR_ENC_ACC         : 1;                                                // clear encoder accumulate value | enable clear
    Uint16		EST_DPOS_UPDATE		: 1;												// estimate delta position update
	
    Uint16      DP_OL_FLAG          : 1;                                                // delta position over limit flag
    Uint16      MST_SLV_ENC_SYNC    : 1;                                                // encoder synchronization flag from master to slave in gantry mode |1/enable sync, 0/disable

    Uint16		rsvd                : 6;                                                // rsvd
}ENC_STATUS_BITS;

typedef union
{
	Uint16			all;
	ENC_STATUS_BITS	bit; 
}tEncStsFlag;


//-------------------------------------------------------------------------------------
//					   		HALL IO SIGNAL INPUT
//-------------------------------------------------------------------------------------
typedef struct	hall_in_bits
{
    Uint16		BIT0				: 1;                                                // bit0
    Uint16		BIT1				: 1;                                                // bit1
    Uint16		BIT2				: 1;                                                // bit2
    Uint16		rsvd				: 13;                                               // rsvd
}HALL_IN_BITS;

typedef union
{
	Uint16			all;
	HALL_IN_BITS	bit; 
}tHallInFlag;

//-------------------------------------------------------------------------------------
//					   		HALL IO SIGNAL OUTPUT
//-------------------------------------------------------------------------------------
typedef struct	hall_out_bits
{
    Uint16		WPHA				: 1;                                                // W phase
    Uint16		VPHA				: 1;                                                // V phase
    Uint16		UPHA				: 1;                                                // U phase
    Uint16		rsvd				: 13;                                               // rsvd
}HALL_OUT_BITS;

typedef union
{
	Uint16			all;
	HALL_OUT_BITS	bit; 
}tHallOutFlag;

//-------------------------------------------------------------------------------------
//					   		encoder parameter define
//-------------------------------------------------------------------------------------
typedef		struct	resv_enc_prm
{
// position feedback relevant parameter
    tEncoderType	coder_typ_3;                                                        // encoder type | 0/absolute ,1/increment
    tRsvMaskFlag	mask_flag;                                                          // rotary encoder module mask flag

    int16			seq_dir;                                                            // motor phase sequence
    Uint16			acc_num;                                                            // accumulation times  for moving average filter
    int32			klpf_spd_fb;                                                        // low pass filter coefficient of speed feedback | [Q24]

    int32			kspd;                                                               // transform coefficient from differential position to actual speed | unit[Q15]
    int32			kphc;                                                               // dq transform FLUX phase adjust coefficient | unit[Q15]

    int32			pos_ofst_3;                                                         // position feedback offset
    int32			line_num_3;                                                         // motor encoder line number in each circle
    int32			kpos_to_ephi;                                                       // transform coefficient from actual position to electrical phi | unit[Q17]
// position reference relevant parameter
    int32			rline_num;                                                          // position reference encoder line number in each circle
// absolute encoder type define	
    tAbsEncType		abs_type;                                                           // abs encoder type parameter
// encoder fail predictive estimation parameter define
    int16			fail_lim_num;                                                       // the maximum failt times of encoder feedback
// the relevant parameter of second encoder
    int32           line_num_sec;                                                       // the line number of second encoder
    int32           line_num_pctl;                                                      // actual encoder line number for position control
// hall IO select parameter
    Uint16			hall_sel;                                                           // the select parameter for hall use
//  delta feedback pulse limtit value
    int32           delta_pos_lim;                                                      // delta position limit parameter for encoder signal processing
// offset for acc pcmd error compensation calculate
    int32           err_comp_ofst;                                                      // offset for position command error compensation
// encoder config option
    tRSVCfgOption   cfg_opt;
// initialization of error compensation
    int32           err_comp_ofst_init;                                                 // initialization value of position command error compensation
    int32           kln_fst_to_sec;                                                     // converse coefficient from first encoder to second encoder | unit[Q16]
// initialization of
    int32           kaccpos_to_spd;                                                     // converse coefficient from delta acc position to motor speed
}RESV_ENC_PRM;


typedef		struct	resv_enc
{
	RESV_ENC_PRM	prm;
// rotate encoder feedback variable define
    int16			cnt;                                                                // position accumulation count variable
    int16			spd;                                                                // motor speed | 16384 <----> Nos
    int32			dif_spd;                                                            // differential speed variable
    int32			mot_spd;                                                            // motor speed | 2^24 <----> Nos

    int32			dpos;                                                               // increment delta position in sample period
    int32			acc_pos;                                                            // accumulation position for moving average filter
    int32			dpos_buf[8];                                                        // moving average filter buffer for differential position

    int32			pos_cnt;                                                            // increment position encoder pulse counter [0 ~ 2^24]
    int32			pos_cnt_last;                                                       // the last count value of increment position encoder [0 ~ 2^24]

    int32			pos_in;                                                             // position input | [0 ~ line_num]
    int32			pos;                                                                // motor position | [0 ~ line_num]
    int32			pos_lst;                                                            // the last motor position | [0 ~ line_num]
    Uint16			pos_elec;                                                           // electrical position of motor [0 ~ 65535]
    Uint16			pos_elec2;                                                          // electrical position after phase compensation of motor [0 ~ 65535]
// position pulse reference variable define
    int32			dpulr;                                                              // delta pulse reference

    int32			pulr_cnt;                                                           // increment position reference pulse counter | [0 ~ 2^24]
    int32			pulr_cnt_last;                                                      // the last count value of increment position reference | [0 ~ 2^24]

    int32			pulr;                                                               // pulse reference | [0 ~ line_num]
// encoder predictive estimation variable define
    tEncStsFlag		sts_flag;                                                           // encoder state flag
    int16			fail_cnt;                                                           // encoder error count variable
// accumulate encoder feedback
    int64           acc_enc_fb;                                                         // accumulate encoder feedback
// the second variable
    int32           pos2;                                                               // the realtime feedback position of second encoder
    int32           pos2_cnt;                                                           // the increment position of the second encoder
    int32           pos2_cnt_lst;                                                       // the last increment position of the second encoder

    int32           dpos2;                                                              // the second delta position variable
    int64           acc_enc_fb2;                                                        // the second accumulate encoder feedback variable
    int64           acc_enc_cap;                                                        // the capture value of accumulate encoder variable
    tAbsEncType     aux_enc_sts;                                                        // auxiliary encoder status variable
// encoder feedback maf filter variable
    int32			maf_pfb_cnt;                                                        // position feedback accumulae count value
// hall variable
    tHallInFlag		hall_in;                                                            // variable for storage hall input signal
    tHallOutFlag	hall_out;                                                           // variable for storage hall output signal
// delta position input value
    int32           dpos_in;                                                            // delta position input
// 	increment encoder count variable
    int16			abz_pos_cnt;                                                        // increment encoder position count
    int16			abz_pos_cnt_lst;                                                    // increment encoder position count lst

    int16           abz_pos2_cnt;                                                       // the increment position of the second encoder
    int16           abz_pos2_cnt_lst;                                                   // the last increment position of the second encoder
    
    Uint32          multi_pos_in;                                                       // multi cycle absolute variable value
// the second encoder alarm cfg status
    tAbsEncType     senc_cfg;                                                           // the config information of the second encoder
// variable define for gantry slave encoder feedback
    int32           pos3_cnt;                                                           // the increment position of the granty slave encoder
    int32           pos3_cnt_lst;                                                       // the last increment position of the granty slave encoder
    int32           dpos3;                                                              // the delta position of the granty slave encoder
    int64           acc_enc_fb3;                                                        // accumulate encoder feedback of granty slave
// master&slave encoder realtime value
    int32           mst_enc_rt;                                                         // realtime master encoder value
    int32           slv_enc_rt;                                                         // realtime slave encoder value

    int32           mst_muti_enc_rt;                                                    // realtime master encoder multi-turn value
    int32           slv_muti_enc_rt;                                                    // realtime slave encoder multi-turn value
// variable define for second encoder value observe
    int64           acc_enc_fb4;                                                        // accumulate encoder feedback of the second encoder for observe
// variable define for slave motor speed
    int32           slv_mot_spd;                                                        // slave motor speed

    int32           fst_sec_enc_err;                                                    // the error between fist and second encoder
    int64           acc_enc_fb5;                                                        // accumulate encoder feedback of the first encoder to second line number
//-------------------------------- function pointer declare --------------------------
    int16	(* pfCalMechPosSpeed)(struct resv_enc * m_resv, void * m_curr, \
                                  void * v_obj,	int16 n_axis);                          // calculate motor mechanical position and speed
    int16	(* pfGetMechSpeedFb)(struct resv_enc * m_resv, int32 * m_spd);              // Get the motor speed
    int16	(* pfGetMechPosFb)(struct resv_enc * m_resv, Uint32 * m_pos);               // Get the motor position
    int16	(* pfGetElecPosFb)(struct resv_enc * m_resv, Uint16 * m_pos);               // Get the motor electrical position

	int16	(* pfInitResolverMeas)(struct resv_enc * m_resv, \
                                PMSM_PARAMS * m_pmsm, int16 n_axis);                    // Resolver module Initialization
    int16	(* pfInitResolverMeasVar)(struct resv_enc * m_resv);                        // Resolver module Initialization
}RESV_ENC;

//-------------------------------------------------------------------------------------
//                           RESOLVER FUNCTION INTERFACE DECLARE
//-------------------------------------------------------------------------------------
int16	HalCalMechPosSpeed(RESV_ENC * m_resv, void * m_curr, void * v_obj, \
                                                int16 n_axis);                          // calculate motor mechanical position and speed

int16	HalGetMechSpeedFb(RESV_ENC * m_resv, int32 * m_spd);                            // Get the motor speed
int16	HalGetMechPosFb(RESV_ENC * m_resv, Uint32 * m_pos);                             // Get the motor position
int16	HalGetElecPosFb(RESV_ENC * m_resv, Uint16 * m_pos);                             // Get the motor electrical position feedback

int16	HalInitResolverMeas(RESV_ENC * m_resv, PMSM_PARAMS * m_pmsm,\
                        int16 n_axis);                                                  // Resolver module Initialization
int16	HalInitResolverMeasVar(RESV_ENC * m_resv);                                      // Resolver module variable initialization

int16   HalEnableDspEncCapture(RESV_ENC * m_resv);                                      // enable dsp encoder capture
int16   HalGetDspEncCaptureFlag(RESV_ENC * m_resv);                                     // get dsp encoder capture flag
int64   HalGetDspEncCaptureValue(RESV_ENC * m_resv);                                    // get encoder capture value

int16   HalInitMechOrgPosByAbsEnc(RESV_ENC * m_resv, void * v_obj, int16 n_axis);       // initialize mehanical origin position by absolute position
//-------------------------------------------------------------------------------------
//							DRIVE SIGNAL OUTPUT STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	drv_pwm_prm
{
// pwm generate parameter define
    int16	max_duty;                                                                   // the max duty of PWM module
    int16	frq;                                                                        // the frequency of PWM module
    Uint16	oc_duty;                                                                    // over current pwm duty value
    int16	ready_times;                                                                // PWM ready wait times
}DRV_PWM_PRM;

typedef		struct	drv_pwm 
{
// pwm generate parameter define
    DRV_PWM_PRM		prm;                                                                // parameter of PWM module
    int16			ready_flag;                                                         // PWM module was ready to output
    int16			ready_cnt;                                                          // PWM module ready count
// function pointer declare
	int16	(* pfInitPwmReg)(struct	drv_pwm * m_pwm, \
                                    PMSM_PARAMS * m_pmsm, int16 n_axis);                // PWM module Initialization
    int16	(* pfEnableIgbtPwm)(struct	drv_pwm * m_pwm, int16 n_axis);                 // enable IGBT PWM output
    int16	(* pfDisableIgbtPwm)(struct	drv_pwm * m_pwm, int16 n_axis);                 // disable IGBT PWM output
    int16	(* pfEnableLowIgbtPwm)(struct	drv_pwm * m_pwm, int16 n_axis);             // enable low IGBT PWM output
	int16	(* pfSetIgbtPwmDuty)(struct	drv_pwm * m_pwm, \
             Uint16 * da, Uint16 * db, Uint16 * dc, int16 n_axis);                      // set IGBT PWM DUTY
    int16	(* pfSetHalfIgbtPwmDuty)(struct drv_pwm * m_pwm, int16 n_axis);             // set IGBT PWM 50% DUTY output
    int16	(* pfEnableBrakePwm)(struct drv_pwm * m_pwm, int16 n_axis);                 // enable brake pwm module
    int16	(* pfDisableBrakePwm)(struct drv_pwm * m_pwm, int16 n_axis);                // disable brake pwm module
    int16	(* pfEnableOcPwm)(struct drv_pwm * m_pwm, int16 n_axis);                    // enable over current pwm module
    int16	(* pfDisableOcPwm)(struct drv_pwm * m_pwm, int16 n_axis);                   // disable over current pwm module
//------------------------------------------------------------------------------------
    int16	(* pfRelayOn)(int16 n_axis);                                                // power relay on
    int16	(* pfRelayOff)(int16 n_axis);                                               // power relay off
    int16	(* pfFanOn)(int16 n_axis);                                                  // power fan on
    int16	(* pfFanOff)(int16 n_axis);                                                 // power fan off
}DRV_PWM;
								

//-------------------------------------------------------------------------------------
//                           ADC FUNCTION INTERFACE DECLARE
//-------------------------------------------------------------------------------------
int16	HalCurrFbGain(ADC_MEAS *m_adc, int16 n_axis);                                   // Current measurement gain multiply
int16	HalCurrAdOfstAdj(ADC_MEAS *m_adc, int16 n_axis);                                // Current measurement offset adjust
int16	HalGetCurrFb(ADC_MEAS *m_adc, \
                     int16 *m_ia, int16 *m_ib, int16 *m_ic);                            // Get Current measurement value

int16	HalVoltFbGain(ADC_MEAS *m_adc, int16 n_axis);                                   // Voltage measurement gain multiply
int16	HalVoltAdOfstAdj(ADC_MEAS *m_adc, int16 n_axis);                                // Voltage measurement offset adjust
int16	HalGetVoltFb(ADC_MEAS *m_adc, \
                     int16 *m_vdc, int16 *m_vuv, int16 *m_vvw);                         // Get Voltage measurement value

int16	HalPressFbGain(ADC_MEAS *m_adc, int16 n_axis);                                  // Pressure measurement gain multiply
int16	HalPressAdOfstAdj(ADC_MEAS *m_adc, int16 n_axis);                               // Pressure measurement offset adjust
int16	HalGetPressFb(ADC_MEAS *m_adc, int16 *m_pre);                                   // Get Pressure measurement value

int16	HalTempFbGain(ADC_MEAS *m_adc, int16 n_axis);                                   // temperature measurement gain multiply
int16	HalTempAdOfstAdj(ADC_MEAS *m_adc, int16 n_axis);                                // temperature measurement offset adjust
int16	HalGetTempFb(ADC_MEAS *m_adc, int16 *m_trtf, int16 *m_tigbt);                   // Get Temperature measurement value

int16	HalInitAdcMeas(ADC_MEAS *m_adc, int16 n_axis);                                  // ADC sampling&processing module initialization
int16	HalInitAdcMeasVar(ADC_MEAS *m_adc);                                             // initialize adc measure variable

//-------------------------------------------------------------------------------------
//                        DRIVE OUTPUT  FUNCTION INTERFACE DECLARE
//-------------------------------------------------------------------------------------
int16	HalSetIgbtPwmDuty(DRV_PWM * m_pwm, \
                          Uint16 * da, Uint16 * db, Uint16 * dc, int16 n_axis);         // set IGBT PWM DUTY
int16	HalSetHalfIgbtPwmDuty(DRV_PWM * m_pwm, int16 n_axis);                           // set 50% IGBT PWM duty output
int16	HalEnableIgbtPwm(DRV_PWM * m_pwm, int16 n_axis);                                // enable IGBT PWM output
int16	HalDisableIgbtPwm(DRV_PWM * m_pwm, int16 n_axis);                               // disable IGBT PWM output
int16	HalEnableLowIgbtPwm(DRV_PWM * m_pwm, int16 n_axis);                             // enable low edge IGBT PWM output

int16	HalEnableBrakePwm(DRV_PWM * m_pwm, int16 n_axis);                               // enable brake pwm module
int16	HalDisableBrakePwm(DRV_PWM * m_pwm, int16 n_axis);                              // disable brake pwm module
int16	HalEnableOcPwm(DRV_PWM * m_pwm, int16 n_axis);                                  // enable over current pwm module
int16	HalDisableOcPwm(DRV_PWM * m_pwm, int16 n_axis);                                 // disable over current pwm module

int16	HalInitPwmReg(DRV_PWM * m_pwm, PMSM_PARAMS * m_pmsm, int16 n_axis);             // PWM module Initialization

int16	HalRelayOn(int16 n_axis);                                                       // relay on
int16	HalRelayOff(int16 n_axis);                                                      // relay off
int16	HalFanOn(int16 n_axis);                                                         // Turns on the fan
int16	HalFanOff(int16 n_axis);                                                        // Turn off the fan
int16	HalGpioSet(void);                                                               // GPIO output

int16	HalInitEncHallPos(RESV_ENC * m_resv, void * m_curr, void * v_obj);
//-------------------------------------------------------------------------------------
//							GLOBAL OBJECT DECLARE
//-------------------------------------------------------------------------------------



#endif

///////////////////////////////////////////// no more ///////////////////////////////////////////
