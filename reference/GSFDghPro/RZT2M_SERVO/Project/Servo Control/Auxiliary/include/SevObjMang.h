//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system object manage									//
//	file				:	SevObjMang.h												//
//	Description			:	use for servo system object manage							//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2014/08/27	|	googoltech		|		2015 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef		__SEVOBJMANG_H__
#define		__SEVOBJMANG_H__

//-------------------------------------------------------------------------------------
#include	"DspCpu.h"
//-------------------------------------------------------------------------------------
#include	"MotorParams.h"	
#include	"HalMeasDrive.h"
#include	"AlmProtMonit.h"
#include	"CurrCtlKernel.h"
#include	"VelCtlKernel.h"
#include	"PosCtlKernel.h"
#include	"SeqCtlKernel.h"
#include	"SweepTest.h"
#include	"RefFilt.h"
#include	"PcmdMaker.h"
#include    "AdvCtlKernel.h"
#include    "IteratLearnCtl.h"
//-------------------------------------------------------------------------------------
#include    "PreFitCtlKernel.h"
#include    "EmbdAppKernel.h"
//-------------------------------------------------------------------------------------
#include	"FluxPosAdj.h"
#include	"ModelParaDetect.h"
#include	"StatePredictEst.h"
#include    "Safetyfunc.h"

#include    "PrmMacroDef.h"
#include	"VirFloatMath.h"
#include    "Kernel.h"
#include	"HalResource.h"
//-------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------
//					   		current control module mask option 
//-------------------------------------------------------------------------------------
typedef struct	cur_mask_bits
{
    Uint16		OVM		: 1;                                                        // under voltage protect mask bit
    Uint16		DVCP	: 1;                                                        // decoupling voltage compensation mask bit
    Uint16		DTCP	: 1;                                                        // on delay compensation mask bit
    Uint16		FWK		: 1;                                                        // field-weakening mask bit

    Uint16		SVM		: 1;                                                        // 0/space pulse width modulation enable, 1/disable space vector pulse width modulation
    Uint16		PHC		: 1;                                                        // phase compensation for dq transform 1/disable phase compensation 0/enable phase compensation
    Uint16		TQCP	: 1;                                                        // torque predict compensation | 0/ENABLE, 1/DISABLE
    Uint16      IQRC    : 1;                                                        // iq reference saturation limit | 0/enable, 1/disable iq reference saturation limit

    Uint16		MCGC	: 1;                                                        // motor cogging torque compensation
    Uint16		CGEN	: 1;                                                        // motor cogging enable bit
    Uint16      UFFD    : 1;                                                        // voltage feedforward compensation enable bit | 1/enable, 0/disable
    Uint16      TCSE    : 1;                                                        // cogging toqrue compensation table relevance enable bit | 1/enable, 0/disable

    Uint16      LFTC    : 1;                                                        // motor torque compensation low pass filter enable bit | 1/enable, 0/disable
    Uint16		SINT	: 1;                                                        // sinusoidal toqrque compensation for every times pole of pairs | 1/enable, 0/disable
    Uint16		SINT2	: 1;                                                        // sinusoidal toqrque compensation for every times Pole number| 1/enable, 0/disable

    Uint16		TBCE	: 1;                                                        // torque table compensation mask bit | 0/enable torque table compensation, 1/disable torque table compensation
}CUR_MASK_BITS;


typedef	union
{
	Uint16					all;
	CUR_MASK_BITS			bit; 
}tCurMaskFlag;


//-------------------------------------------------------------------------------------
//					   		current control module config option
//-------------------------------------------------------------------------------------
typedef struct	cur_cfg_opt_bits
{
    Uint16		AOICGC		: 1;                                                    // absolute or incremental encoder select for motor cogging torque compensation |0/absolute encoder,1/incremental encoder
    Uint16      UQLIM       : 1;                                                    // uq limit enable bit|1/enable, 0/disable
    Uint16      DACSLO      : 1;                                                    // Dual axis common speed loop output | 1/enable,0/disable
    Uint16      UQRAMP      : 1;                                                    // uqr ramp enable bit | 1/enable, 0/disable

    Uint16      VFFREC      : 1;                                                    // frequent compensation in V/F control mode
    Uint16      VFVOLC      : 1;                                                    // voltage compensation in V/F control mode
    Uint16      IMVFBSEL    : 1;                                                    // velocity feedback select for velocity loop  | 1/velocity observe,0/encoder
    Uint16      KGCGTQTBL   : 1;                                                    // gain for cogging torque table enable bit | 1/enable, 0/disable

    Uint16      CGTBLBDIR   : 1;                                                    // bidirectional enable bit for Cogging torque compensation table | 1/enable, 0/disable
    Uint16      CGTSINBDIR  : 1;                                                    // bidirectional enable bit for Cogging torque sin wave compensation  | 1/enable, 0/disable
    Uint16      CGTSIN2BDIR : 1;                                                    // bidirectional enable bit for Cogging torque sin2 wave compensation  | 1/enable, 0/disable
    Uint16      CGTOFSTSW   : 1;                                                    // cogging offset switch enable bit | 1/enable, 0/disable

    Uint16		rsvd        : 4;                                                    // decoupling voltage compensation mask bit
}CUR_CFG_OPT_BITS;


typedef	union
{
    Uint16                  all;
    CUR_CFG_OPT_BITS        bit;
}tCurCfgOpt;


typedef	enum
{
    VF_IM_ASYDCM                =	0,												// V/F control mode for asynchronous motor drive
    FVC_IM_ASYDCM				=	1,												// FVC control mode for asynchronous motor drive
    SVC_IM_ASYDCM               =	2,												// SVC control mode for asynchronous motor drive
    REV_IM_ASYDCM				=	0x8000                                          // reserved control mode
}tIMDrvCtlMode;



typedef	enum
{
    SP_IM_VFTP                  =	0,												// single point V/F control mode for asynchronous motor drive
    MP_IM_VFTP                  =	1,												// multi point V/F control mode for asynchronous motor drive
    SQUA_IM_VFTP                =	2,												// square V/F control mode for asynchronous motor drive
    REV_IM_VFTP                 =	0x8000                                          // reserved control mode
}tIMDrvVfType;
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//-------------------------------------------------------------------------------------
//									CURRENT OBJECT STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	curr_ctl_obj_prm
{
// current control object parameter
    int16			axis_sn;                                                        // current axis
    tCurMaskFlag	mask_flag;                                                      // current control mask option flag
    int16           k_lpf_mcgc;                                                     // low pass filter for motor torque compensation | [Q15]
//------------------------------------------------------------------------------------- 
    Uint16			cgtc_ofst;                                                      // offset of cogging torque compensation table for the first harmonic sine signal |1024-->2pi
    int32			amp_cgtc_sin;                                                   // the amplitude of first sine torque signal | unit[0.1mA]
    int16			harm_num_sin;                                                   // harmonic number of first sine torque signal	| default[1]
//------------------------------------------------------------------------------------- 	
    int32			amp_cgtc_sin2;                                                  // the amplitude of second sine torque signal | unit[0.1mA]
    Uint16			cgtc_ofst2;                                                     // offset of cogging torque compensation table for the first harmonic sine signal |1024-->2pi

    int16			kg_cgtc;                                                        // gain of motor cogging torque for the first harmonic sine signal | [Q15]
    int32			kg_cgtc2;                                                       // gain of motor cogging torque for the second harmonic sine signal | [Q28]
//-------------------------------------------------------------------------------------   
    int32           kg_tcs;                                                         // gain of torque compensation schedule | [Q24] | mA --> iqr
    int32			kg_tcs_no_rev;                                                  // gain of torque compensation schedule without relevance| [Q15] | mA --> iqr

    int32           k_pos_to_tbinx;                                                 // converse coefficient from position input to index of table | Q24
    int32			k_pos_to_sin_inx;                                               // converse coefficient from position input to index of sin table | Q24
    int32			k_pos_to_sin2_inx;                                              // converse coefficient from position input to index of the second sin table | Q24
//-------------------------------------------------------------------------------------
    tCurCfgOpt      cfg_opt;                                                        // config option define for current loop module
//-------------------------------------------------------------------------------------
    int16           delt_uqr_rmp;                                                   // delta ramp for uq_ref set
//-------------------------------------------------------------------------------------
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// induction motors parameter define
    tIMDrvCtlMode   im_ctl_mode;                                                    // control mode of induction motors
    tIMDrvVfType    im_vf_type;                                                     // V/F control mode

    int16           v0_vf_seg;                                                      // V0 of V/F curve | unit[16384/100%]
    int16           v1_vf_seg;                                                      // V1 of V/F curve | unit[16384/100%]
    int16           v2_vf_seg;                                                      // V2 of V/F curve | unit[16384/100%]
    int16           v3_vf_seg;                                                      // V3 of V/F curve | unit[16384/100%]

    int32           f1_vf_seg;                                                      // f1 of V/F curve | unit[0.01HZ]
    int32           f2_vf_seg;                                                      // f2 of V/F curve | unit[0.01HZ]
    int32           f3_vf_seg;                                                      // f3 of V/F curve | unit[0.01HZ]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter for motor cogging torque compensation
    int16           kg_cgtc_tbl;                                                    // gain of cogging torque compensation table | [Q12]

    Uint16          cgtbl_ofst;                                                     // the first offset of cogging table
    Uint16          cgtbl_ofst2;                                                    // the second offset of cogging table

    Uint16          cgtc_sin_ofst2;                                                 // the second offset phase for sin wave
    Uint16          cgtc_sin2_ofst2;                                                // the second offset phase for sin2 wave

    int32			amp2_cgtc_sin;                                                  // the second amplitude for sin wave
    int32			amp2_cgtc_sin2;                                                 // the second amplitude for sin2 wave

    int16           ofst_sw_spd_lim;                                                // motor speed limit for motor rotate direction judge | [16384/Nos]
    int16           ofst_sw_tim;                                                    // times for cogging offset phase switch | unit[scan]

    int16			kg_cgtc_neg;                                                    // gain of motor cogging torque for the first harmonic sine signal in negative direction | [Q15]
    int16			kg_cgtc_rt;                                                     // gain of motor cogging torque for the first harmonic sine signal in negative direction | [Q15]

    int32			kg_cgtc2_neg;                                                   // gain of motor cogging torque for the second harmonic sine signal in negative direction | [Q28]
    int32			kg_cgtc2_rt;                                                    // gain of motor cogging torque for the second harmonic sine signal in negative direction | [Q28]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}CURR_CTL_OBJ_PRM;

typedef		struct	curr_ctl_obj
{
// current control object parameter define
    CURR_CTL_OBJ_PRM	prm;                                                        // current control object parameter define
// motor & mechanical model parameter variable define
    PMSM_PARAMS	mot;                                                                // motor parameter object
// hardware variable define
    ADC_MEAS	adc;                                                                // driver adc sampling object
    RESV_ENC	rsv;                                                                // driver resolver object
    DRV_PWM		drv;                                                                // driver an pwm object
// auxiliary variable define	
    DRV_PROC	pro;                                                                // driver protect object
    PWR_MAG		pwr;                                                                // driver power manage
// filter variable define
    IDQ_FIT		lpf;                                                                // current reference filter object
// current control variable define
    CURR_CTL	ctl;                                                                // current closed control object
    DQ_TRAS		dqtr;                                                               // dq transform object
    OVM_SPWM	ovm;                                                                // over voltage modulation object
    DCOP_CMP	dcop;                                                               // decoupling voltage compensation
    DELAY_CMP	dtcp;                                                               // on delay compensation
    FWK_CMP		fwk;                                                                // field-weakening compensation

    UFFD_CMP    uffd;                                                               // voltage feedforward compensation
// observer object define
// current control object variable
    int16		ud;                                                                 // global variable for ud storage
    int16		uq;                                                                 // global variable for uq storage
    int16		ua;                                                                 // global variable for ua storage
    int16		ub;                                                                 // global variable for ub storage
    int16		uc;                                                                 // global variable for uc storage
	
    int16		cgtqc;                                                              // real time motor cogging torque compensation value
    int16       iqr_exp;                                                            // iq expect for torque compensation | 15000/Imax
    int16       iqr_tqc_est;                                                        // torque compensation load current esimate | 15000/Imax

    int32       tqc_lpf_acc;                                                        // torque compensation low pass filter accumulate variable | Q15
    int16		sin_cgtqc;                                                          // sinusoidal cogging torque compensation value in every circle
    int16       sin_cgtqc2;                                                         // the second sinusoidal cogging torque compensation value in every circle
// accumulate variable for uq command ramp
    int32       uqr_acc;
// variable define for induction motor control
    int32       fre_out;                                                            // electrical frequent output for induction motor control | unit[0.01HZ]
    int16       iact_vf;                                                            // the actual current peak value of inductor motor
// variable define for cogging compensation
    Uint16      tbl_ofst_rt;                                                        // the realtime table offset for cogging compensation
    Uint16      sin_ofst_rt;                                                        // the realtime sin wave offset for cogging compensation
    Uint16      sin2_ofst_rt;                                                       // the realtime sin2 wave offset for cogging compensation

    int16       ofst_sw_cnt;                                                        // the count variable for cogging switch
    int16       pos_neg_flag;                                                       // direction flag for cogging compensation | 0/positive,1/negative
// current control object function pointer declare
	int16	(* pfInitCurrCtlObj)(struct	curr_ctl_obj * m_obj,\
                    int16 n_axis);                                                  // point to initialize current control object function
    int16	(* pfRstCurrCtlObj)(struct	curr_ctl_obj * m_obj);                      // point to reset current control object function
	int16	(* pfCurrCtlObj)(struct curr_ctl_obj * m_obj, \
                            int16 * m_idr, int16 * m_iqr);                          // point to current loop control function
}CURR_CTL_OBJ;

//-------------------------------------------------------------------------------------
//					   			velocity control module 
//-------------------------------------------------------------------------------------
typedef		struct	vel_ctl_obj
{
    VELR_FIT	vrf;                                                                // velocity reference filter object
    VEL_CTL		ctl;                                                                // velocity control object
    TQR_FIT		trf;                                                                // torque filter object
    NOL_CTL     nlc;                                                                // nonlinear servo control object
    AUTO_TNG    atn;                                                                // nonlinear control parameter auto-tunning
    SYS_IDENF   idf;                                                                // system frequency response identification
	// current control object function pointer declare
	int16	(* pfInitVelCtlObj)(struct	vel_ctl_obj * m_obj,\
                    void * m_sev, int16 n_axis);                                    // point to initialize velocity control object function
    int16	(* pfRstVelCtlObj)(struct	vel_ctl_obj * m_obj);                       // point to reset velocity control object function
}VEL_CTL_OBJ;


//-------------------------------------------------------------------------------------
//					   			position control module 
//-------------------------------------------------------------------------------------
typedef		struct	pos_ctl_obj
{
    PCMD_FIT	fit;                                                                // position command filter object
    POS_CTL		ctl;                                                                // position control filter object
    FEED_FWD	ffd;                                                                // feed-forward object
    SEQ_CTL		seq;                                                                // sequence control object
    PCMD_MAKER	mkr;                                                                // position command maker object

    ELE_GEAR	gear;                                                               // electronic gear object
    APIO_CONF   apio;                                                               // analog&pulse&IO command object
    PT_INTERP   ptip;                                                               // postition time command interpolate
    GTY_CTL     gtry;                                                               // gantry control object
    ENC_OUT     enco;                                                               // encoder output module
	// current control object function pointer declare
	int16	(* pfInitPosCtlObj)(struct	pos_ctl_obj * m_obj,\
                    void * m_sev, int16 n_axis);                                    // point to initialize position control object function
	int16	(* pfRstPosCtlObj)(struct	pos_ctl_obj * m_obj, \
                    void * m_sev);                                                  // point to reset position control object function
}POS_CTL_OBJ;

//-------------------------------------------------------------------------------------
//									SERVO OBJECT STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	servo_obj
{
// servo object variable define
    CURR_CTL_OBJ	cur;                                                            // current layer control object
    VEL_CTL_OBJ		vel;                                                            // velocity layer control object
    POS_CTL_OBJ		pos;                                                            // position layer control object
    FLUX_ADJ		mfj;                                                            // pmsm flux initialize position adjust
    MODEL_DETEC		mpd;                                                            // model parameter detect
// observer object define
    DST_OBS			dob;                                                            // disturbance observer object define
    VEL_OBS         vob;                                                            // velocity observer object define
// open loop object define
    ILC_CPS         ilc;                                                            // iterative learnning control compensation
// pressure&position mix control object define
    PRE_FTP         prft;                                                           // pre-fit control object
    PRE_CTL         prec;                                                           // pressure control object
// embedded industrial application object define
    EMBD_INDP       ebap;                                                           // embedded industrial application object
    FLUX_OBS        fob;                                                            // rotor Flux observer object define
// inductor motor module define
    IMVF_CPS        imcps;                                                          // inductor motor current peak suppress
    IM_FOB          imfob;                                                          // rotor Flux observer object define for induction motor
// safety function module define
    SAFE_FUNC       safe;                                                           // safety function object define
// sweep frequency test module define
    SWEEP_TEST      swp;                                                            // sweep frequency test object define
// servo system function pointer declare
	int16		(* pfInitServoObj)(struct servo_obj * m_obj, \
                            int16 n_axis);                                          // point to initialize servo system object
    int16		(* pfInitServoObjVar)(struct servo_obj * m_obj);                    // point to initialize servo system variable
}SERVO_OBJ;

//-------------------------------------------------------------------------------------
//							SERVO OBJECT FUNCITON DECALRE
//-------------------------------------------------------------------------------------
int16		KpiInitCurrCtlObj(CURR_CTL_OBJ * m_obj, int16 n_axis);                  // initialize current control object
int16		KpiRstCurrCtlObj(CURR_CTL_OBJ * m_obj);                                 // reset current control object
int16		KpiCurrCtlObj(CURR_CTL_OBJ * m_obj, \
                          int16 * m_idr, int16 * m_iqr);                            // call current control object
int16       KpiCoggingTqrComp(CURR_CTL_OBJ * m_obj);                                // motor cogging torque compensation
//-------------------------------------------------------------------------------------
int16		KpiInitVelCtlObj(VEL_CTL_OBJ * m_obj, \
                        void * m_sev, int16 n_axis);                                // initialize velocity control object
int16		KpiRstVelCtlObj(VEL_CTL_OBJ * m_obj);                                   // reset velocity control object variable
//-------------------------------------------------------------------------------------
int16		KpiInitPosCtlObj(POS_CTL_OBJ * m_obj, \
                        void * m_sev, int16 n_axis);                                // initialize velocity control object
int16		KpiRstPosCtlObj(POS_CTL_OBJ * m_obj, void * m_sev);                     // reset velocity control object variable
//-------------------------------------------------------------------------------------
int16		KpiInitServoObj(SERVO_OBJ * m_obj, int16 n_axis);                       // initialize servo system object
int16		KpiInitServoObjVar(SERVO_OBJ * m_obj);                                  // initialize servo system object variable

int16       KpiDcMotCurrCtlObj(CURR_CTL_OBJ *m_obj, int16 * m_idr, int16 * m_iqr);

//-------------------------------------------------------------------------------------
int16       KpiSenLesPmsmCurrCtlObj(CURR_CTL_OBJ *m_obj, void * m_sev, \
                    Uint16 * m_phie, int16 * m_idr, int16 * m_iqr);                 // initialize sensorless pmsm current control object


int16       KpiFreToVoltTransImVf(CURR_CTL_OBJ *m_obj, \
                                  int32 * m_fre, int16 * m_volt);                   // transform from frequent to volt in IM VF control mode


int16       KpiSenLesAsynMotCurrCtlObj(CURR_CTL_OBJ *m_obj, void * m_sev, \
                    Uint16 * m_phie, int16 * m_idr, int16 * m_iqr);                 // initialize sensorless pmsm current control object
//-------------------------------------------------------------------------------------
//								GLOBAL OBJECT  DECLARE
//-------------------------------------------------------------------------------------


#endif



////////////////////////////////////////////////// no more ///////////////////////////////////////////////////
