//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system model parameter detect							//
//	file				:	ModelParaDetect.h											//
//	Description			:	use for SERVO system controlled model parameter detect		//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2016/09/12	|	googoltech		|		2017 - 2025			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__MODELPARADETECT_H__
#define		__MODELPARADETECT_H__



// servo command buffer define
#define     SERVO_COMMAND_BUFFER_LTH                4096

//-------------------------------------------------------------------------------------
//                        PARAMETER DETECTOR WORK MODE DEFINE
//-------------------------------------------------------------------------------------
typedef enum
{
	L_R_PM_EST				=	1,													// estimate Ls and Rs only for pmsm 
	L_R_IM_EST				=	2,													// estimate Ls\Lr\Rs\Rr only for IM				
	JM_PHIM_EST				=	3,													// estimate motor inertia and back electromotive force coefficient
    L0_RARA_IM_EST          =   4,                                                  // estimate L0 parameter of IM
    RS_PARA_IM_EST          =   5,                                                  // estimate RS parameter fo IM
    LM_RR_PARA_IM_EST       =   6,                                                  // estimater LM&RR parameter of IM
	REV_DETEC_MOD			=	0x8000
}tPrmDetecMod;																		

//-------------------------------------------------------------------------------------
//                        STATE DEFINE IN L_R_PM_EST MODE
//-------------------------------------------------------------------------------------
typedef enum
{
	INIT_DETEC_LRP			=	1,
	LS_DETEC_FST_LRP		=	2,													// the first detect process of Ls
	LS_MEAS_FST_LRP			=	3,													// the first measure process of Ls
	LS_DETEC_SEC_LRP		=	4,													// the second detect process of Ls
	LS_MEAS_SEC_LRP			=	5,													// the second measure process of Ls
	RS_DETEC_FST_LRP		=	6,													// the first detect process of Rs
	RS_DETEC_SEC_LRP		=	7,													// the second detect process of Rs	
	RS_MEAS_LRP				=	8,													// measure process of Rs
	FINISH_LRP				=	9,													// finish state for fulfill Ls and Rs measure
	REV_DETEC_LRP			=	0x8000
}tLRPmEstState;																		// d axis inductance estimate state


//-------------------------------------------------------------------------------------
//                        STATE DEFINE IN J_DM_EST MODE
//-------------------------------------------------------------------------------------
typedef enum
{
	INIT_DETEC_JDP			=	1,													// initialize Jm\Dm\Phim detect process		
	PHIM_DETEC_FST			=	2,													// the first detect for phim estimate
	PHIM_MEAS_FST			=	3,													// the first phim measure process
	PHIM_DETEC_SEC			=	4,													// the second detect for phim estimate
	PHIM_MEAS_SEC			=	5,													// phim measure process	
	JDP_DETEC_FST			=	6,													// the first detect process of Jm\Dm\Phim
	JDP_MEAS_FST			=	7,													// the first measure process of Jm\Dm\Phim
	JDP_DETEC_SEC			=	8,													// the second detect process of Jm\Dm\Phim
	JDP_MEAS_SEC			=	9,													// the second measure process of Jm\Dm\Phim
	FINISH_JDP				=	10,													// finish state for fulfill Jm and phim measure
	REV_DETEC_JDP			=	0x8000
}tJmDmPhimEstState;							

//-------------------------------------------------------------------------------------
//                        PARAMETER DETECTOR EXCITATION MODE 
//-------------------------------------------------------------------------------------
typedef enum
{
	STEP_EXCI				=	1,													// step signal in excitation 
	RMP_EXCI				=	2,													// ramp signal in excitation
	SIN_EXCI				=	3,													// sine signal in excitation	
	REV_EXCI_MOD			=	0x8000
}tExciDetecMod;						

//-------------------------------------------------------------------------------------
//         INDUCTION MOTOR LEAKAGE INDUCTANCE PARAMETER DETECTOR MODE
//-------------------------------------------------------------------------------------
typedef enum
{
    INIT_L0_IM_DEC				=	1,												// initial stage for inductance motor l0 identification
    MEAS_L0_IM_DEC				=	2,												// measuare stage for inductance motor l0 identification
    END_L0_IM_DEC				=	3,												// the end stage for inductance motor l0 identification
    REV_L0_IM_DEC               =	0x8000
}tL0ImDecState;

//-------------------------------------------------------------------------------------
//         INDUCTION MOTOR STATOR RESISTANCE PARAMETER DETECTOR MODE
//-------------------------------------------------------------------------------------
typedef enum
{
    INIT_RS_IM_DEC				=	1,												// initial stage for inductance motor rs identification
    MEAS_FST_RS_IM_DEC          =	2,          									// the first measuare stage for inductance motor rs identification
    MEAS_SEC_RS_IM_DEC          =   3,                                              // the second measuare stage for inductance motor rs identification
    END_RS_IM_DEC				=	4,												// the end stage for inductance motor rs identification
    REV_RS_IM_DEC               =	0x8000
}tRsImDecState;


//-------------------------------------------------------------------------------------
//         INDUCTION MOTOR LM&RR PARAMETER DETECTOR MODE
//-------------------------------------------------------------------------------------
typedef enum
{
    INIT_LM_RR_IM_DEC			=	1,												// initial stage for inductance motor Lm&Rr identification
    MEAS_LM_RR_IM_DEC           =	2,          									// the first measuare stage for inductance motor Lm&Rr identification
    END_LM_RR_IM_DEC            =	3,												// the end stage for inductance motor Lm&Rr identification
    REV_LM_RR_IM_DEC            =	0x8000
}tLmRrImDecState;


//---------------------------------------------------------------------------------------
//					   		PMSM MODEL PARAMETER STRUCT
//---------------------------------------------------------------------------------------
typedef		struct	pmsm_mod_prm
{
// motor winding parameter
	Uint16	Ld;																		// motor d axis reactive inductance | unit[0.01mH]
	Uint16	Lq;																		// motor q axis reactive inductance | unit[0.01mH]
	Uint16	Rm;																		// motor rotate winding resistance | unit[1m ohm]
	Uint16	PPN;																	// motor pole pair numbers
// 
	Uint32	Jall;																	// rotary inertia of motor | unit[10^-6 kg.m^2]
	Uint16	Jrat;																	// Inertia ratio 100 * ((Jtotal - Jmot)/Jmot) | unit[%]
	Uint16	Dm;																		// friction coefficient of motor | unit[0.0001 N/rad/s]
// pmsm motor driver system unit parameter
	Uint16	PHIm;																	// EMF constant in phase voltage | unit[0.1mV/r/min]
	Uint16	Kti;																	// Torque coefficient | unit[Q10]
}PMSM_MOD_PRM;

//---------------------------------------------------------------------------------------
//					   		INDUCTION MOTOR MODEL PARAMETER STRUCT
//---------------------------------------------------------------------------------------
typedef		struct	im_mod_prm
{
	// motor winding parameter
    Uint16	Lm;																		// motor reactive inductance | unit[0.01mH]
	Uint16	Ls;																		// motor stator reactive inductance | unit[0.01mH]
	Uint16	Lr;																		// motor rotor winding resistance | unit[0.01mH]
	Uint16	Rs;																		// motor stator resistance	| unit[1m ohm]
	Uint16	Rr;																		// motor rotor resistance	| unit[1m ohm]
	// inductor motor driver system unit parameter
	Uint16	PPN;																	// motor pole pair numbers
	Uint32	Jall;																	// rotary inertia of motor | unit[10^-6 kg.m^2]
	Uint16	Jrat;																	// Inertia ratio 100 * ((Jtotal - Jmot)/Jmot) | unit[%]
	Uint16	Dm;																		// friction coefficient of motor [0.0001 Nms/rad]
	Uint16	Kti;																	// Torque coefficient | unit[Q10]
}IM_MOD_PRM;

//---------------------------------------------------------------------------------------
//				EXCITATION CONTROL PARAMETER STRUCT FOR MOTOR MODEL DETECT
//---------------------------------------------------------------------------------------
typedef		struct	exci_ctl_prm
{
//  current loop control parameter define
	int16	kpc_reg;																// regular Kp parameter	in detect current loop 
	int16	kic_reg;																// regular Ki parameter in detect current loop
	
	int16	fnc;																	// bandwidth in detect current loop | unit[Hz] 
	int32	tic;																	// integral time constant in detect current loop | unit[us]

	int16	kpc;																	// suitable Kp parameter in detect current loop | Q9
	int16	kic;																	// suitable Ki parameter in detect current loop | Q13

	int16	co_ulim;																// output upper limit in detect current loop	
	int16	co_llim;																// output lower limit in detect current loop	
	int32	ci_ulim;																// integral upper limit in detect current loop
	int32	ci_llim;																// integral lower limit in detect current loop
// velocity control parameter define
	int16	fnv;																	// gain bandwidth in detect velocity loop | unit[Hz]
	int32	tiv;																	// integral time constant in detect velocity loop | unit[0.01ms]
}EXCI_CTL_PRM;

//---------------------------------------------------------------------------------------
//				EXCITATION REFERENCE PARAMETER STRUCT FOR MOTOR MODEL DETECT
//---------------------------------------------------------------------------------------
typedef		struct	exci_ref_prm
{
	tExciDetecMod		style;														// excitation style			
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// Ls detect parameter define
	int16				icr_ls_amp;													// amplitude of excitation current reference for Ls detect| unit [15000/IMAX]					
	int16				icr_rs_fst;													// amplitude of excitation current reference for first Rs detect process| unit [15000/IMAX]										
	int16				icr_rs_sec;													// amplitude of excitation current reference for second Rs detect process| unit [15000/IMAX]	

	int16				icr_tf;														// current reference excitation period time | unit[0.1ms]
	int16				icr_num;													// current reference excitation period numbers	
	int16				icr_ramp_step;												// current reference ramp excitation ramp step	
	int16				delay_tim;													// delay time for insulate detect operation | unit[current loop TS]
	
	int32				kua_to_ls;													// gain coefficient from a phase voltage to Ls
// Rs detect parameter define
	int32				kua_to_rs;													// gain coefficient from a phase voltage to Rs
	int16				rs_avg_num;													// voltage average numbers for Rs detect with a phase voltage measure
	int16				rs_delay_tim;												// delay time for A phase voltage to be stable | unit[current loop TS]
// Jm/Phim detect parameter define
	int16				velr_amp;													// amplitude of excitation velocity reference | unit[16384/Nos]
	int16				velr_tf;													// velocity reference excitation period time | unit[0.1ms]
	int16				velr_num;													// velocity reference excitation period numbers
	int32				velr_ramp_step;												// velocity reference ramp excitation ramp step | unit[2^24/Nos]

	int16				uq_avg_num;													// voltage average number for Phim detect
	int16				uq_delay_tim;												// delay time for q axis voltage to be stable | unit[pmsm TS]	

	int32				velr_ramp_step2;											// velocity reference ramp excitation ramp step in reverse phim detect | only use for reverse phim detect				
	int16				uq_avg_num2;												// reverse voltage average number for Phim detect | only use for reverse phim detect	
	int16				uq_delay_tim2;												// reverse delay time for q axis voltage to be stable | unit[pmsm TS] | only use for reverse phim detect		

	int32				kiq_to_jm;													// gain coefficient from q axis current accumulate value to Jm 	
	int32				kuq_to_phim;												// gain coefficient from q axis voltage to phim
	int32				kiq_to_phim;												// gain coefficient form q axis current to phim
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
// general excitation parameter
	int32				cycle_tims;													// half period count times limit 
	int32				cycle_num;													// cycle numbers
	int32				ramp_step;													// excitation module ramp step
}EXCI_REF_PRM;


//---------------------------------------------------------------------------------------
//                       INDUCTION MOTOR PARAMETER IDENTIFICATION
//---------------------------------------------------------------------------------------
typedef		struct	im_mdl_idf_prm
{
    int16                 volt_cmd_l0;                                              // voltage command for leakage inductance identification | unit[16384/Vmax]
    int16                 fre_cmd_l0;                                               // frequent command for leakage inductance identification | unit[0.1HZ]
    int16                 l0_dec_tim;                                               // duration times for l0 detect | unit[TS]

    int16                 ia_cmd_lm_rr;                                             // a phase current command for mutual inductance identification | unit[15000/Imax]
    int16                 fre_cmd_lm_rr;                                            // frequent command for mutual inductance identification | unit[0.1HZ]
    int16                 integ_cyc_tim;                                            // integral cycle times for mutal inductance identification | unit[s]

    int32                 k_veie_to_l0;                                             // conversion coefficient from voltage & current to leakage inductance value | unit[to 0.01mH]
    int32                 delt_theta0;                                              // delta theta value for sinusoid signal generate | unit[2^24/circle]
    int32                 k_dudi_to_rs;                                             // converse coefficient from delta voltage & delta current to Rs

    int32                 delt_theta_lm;                                            // delta theta value of sinusoid signal generate for mutual inductance identification | unit[2^24/circle]
    int32                 k_vacc_to_z;                                              // conversion coefficient from accumulate voltage to impedance | unit[Q16]
    int32                 acc_num_lm_dec;                                           // all number for accumulate variable value

    int32                 L0;                                                       // leakage inductance of inductance motor | unit[0.01mH]
    int32                 Lm;                                                       // mutual inductance | unit[0.01mH]
    int32                 Rs;                                                       // stator resistance of inductance motor | unit[0.001ohm]
    int32                 Rr;                                                       // rotor resistance of inductance motor | unit[0.001ohm]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}IM_MDL_IDF_PRM;



//-------------------------------------------------------------------------------------
//						SERVO MODEL IDENTIFICATION MODULE PARAMETER
//-------------------------------------------------------------------------------------
typedef		struct	model_detec_prm
{
	tPrmDetecMod	mode;															// detector work mode
	PMSM_MOD_PRM	pm;																// pmsm detect aims parameter
	IM_MOD_PRM		im;																// im detect aims parameter	
	EXCI_CTL_PRM	ctl;															// detector excitation control parameter
	EXCI_REF_PRM	ref;															// detector excitation reference parameter			
    IM_MDL_IDF_PRM  immi;                                                           // induction motor model parameter identification
}MODEL_DETEC_PRM;



//-------------------------------------------------------------------------------------
//							SERVO MODEL IDENTIFICATION MODULE
//-------------------------------------------------------------------------------------
typedef		struct	model_detec
{
// model detect module parameter define
	MODEL_DETEC_PRM		prm;														// include the parameter for model detect
// model detect module variable define
// excitation part variable define
	int16				kgv;														// gain coefficient for detector accumulation
	int32				exci_in;													// excitation module input signal	
	int32				exci_tmp;													// excitation generate temper
	int32				exci_out;													// excitation module output signal
	int32				exci_end_flag;												// excitation signal work flag | TRUE\working state, FALSE\stop state 
	
	int32				tim_cnt;													// times count in current cycle	
	int32				cyc_cnt;													// cycles count value
// current control variable define
	int16				ia;															// a phase current feedback
	int16				ia_ref;														// a phase current reference
	int16				ua;															// a phase voltage output
									
	int32				ia_s;														// control output
	int32				iai_s;														// control integral value output
// Ls\Rs of pmsm detect variable
	tLRPmEstState		lrp_state;													// Ls and Rs estimate state	
	int32				ua_sum;														// A phase voltage accumulation
	int32				ua_sum_low;													// low level A phase voltage measure for Rs detect
	int32				ua_sum_high;												// high level A phase voltage measure for Rs detect															
// Jm\Phim detect variable
	tJmDmPhimEstState	jdp_state;													// Jm and Phim estimate state
	int32				iq_sum;														// iq accumulate for inertia detect

	int32				uq_sum;														// uq voltage average accumulate for phim detect
	int32				iq_ur_sum;													// iq average ur voltage accumulate for phim detect	
	int16				phim_tmp;													// phim estimate tempter variable
// common variable
	int16				delay_cnt;													// delay count value;
	int16				finish_flag;												// current detect mode finish flag | TRUE\finished, FALSE\not finished
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter identification for induction motor
    tL0ImDecState       l0_im_dec_state;                                            // state for l0 of im detection
    tRsImDecState       rs_im_dec_state;                                            // state for Rs of im detection
    tLmRrImDecState     lm_rr_im_dec_state;                                         // state for Lm&Rr of im parameter detection

    int16               ia_max_value;                                               // the maximum value of ia
    int16               ia_min_value;                                               // the minimum value of ia
    Uint32              acc_theta;                                                  // accumulate theta value | unit[2^24/circle

    int16               rv_sin_tbl;                                                 // right value of sine table
    int16               lv_sin_tbl;                                                 // left value of sine table

    int16               cos_theta_rt;                                               // real time value of cosine signal | unit[16384/1.0]
    int16               sin_theta_rt;                                               // real time value of sinusoid signal | unit[16384/1.0]

    int32               z_re_lm_rr;                                                 // ZRe of LR CIRCUIT | unit[0.001ohm]
    int32               z_im_lm_rr;                                                 // ZIm of LR CIRCUIT | unit[0.001]

    int64               acc_vcos_sum;                                               // accumulate v*sin(wt) summation
    int64               acc_vsin_sum;                                               // accumulate v*cos(wt) summation
// model parameter detect function pointer define
	int16	(* pfInitModelParaDetecModule)(struct model_detec * m_dec, \
								void * v_obj, int16 n_axis);						// initialization of mode parameter detect module
	int16	(* pfInitModelParaDetecVar)(struct model_detec * m_dec);				// initialization of mode parameter detect variable
	int16	(* pfModelParaDetect)(struct model_detec * m_dec, void * v_obj);		// general servo system detect mode function pointer define
	int16	(* pfDetecExciRefGenetate)(struct model_detec * m_dec, int32 * m_out);	// excitation reference generate
	int16	(* pfIaCurrentControl)(struct model_detec * m_dec, \
								int16 * m_ia, int16 * m_iar, int16 * m_ua);			// A phase current control function pointer		
	int16	(* pfLRPmParaDetect)(struct model_detec * m_dec, void * v_obj);			// Ls\Rs parameter estimate function pointer with PMSM 
	int16	(* pfJmPhimParaDetect)(struct model_detec * m_dec, void * v_obj);		// Jm\Phim parameter estimate function pointer define	
}MODEL_DETEC;


//-------------------------------------------------------------------------------------
//						SERVO SYSTEM PARAMETER DETECT FUNCTION DEFINE
//-------------------------------------------------------------------------------------
int16	KpiInitModelParaDetecModule(MODEL_DETEC * m_dec, void * v_obj, \
									int16 n_axis);									// initialization of mode parameter detect module
int16	KpiInitModelParaDetecVar(MODEL_DETEC * m_dec);								// initialization of mode parameter detect variable

int16	KpiDetecExciRefGenetate(MODEL_DETEC * m_dec, int32 * m_out);				// excitation reference generate
int16	KpiIaCurrentControl(MODEL_DETEC * m_dec, \
							int16 * m_ia, int16 * m_iar, int16 * m_ua);				// a phase current control function

int16	KpiModelParaDetect(MODEL_DETEC * m_dec, void * v_obj);						// general servo system detect mode function define
int16	KpiLRPmParaDetect(MODEL_DETEC * m_dec, void * v_obj);						// Ls\Rs parameter estimate function pointer with PMSM 
int16	KpiJmPhimParaDetect(MODEL_DETEC * m_dec, void * v_obj);						// Jm\Phim parameter estimate function declare

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int16   KpiL0ImParaDetec(MODEL_DETEC * m_dec, void * v_obj);                        // L0 of induction motor detect
int16   KpiRsImParaDetec(MODEL_DETEC * m_dec, void * v_obj);                        // Rs of induction motor detect
int16   KpiLmRrImParaDetec(MODEL_DETEC * m_dec, void * v_obj);                      // Lm&Rr of induction motor detect

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



//#####################################################################################
// system identification module
//#####################################################################################

// system identification work mode define
typedef enum
{
    DCCTL_RCPM_SID                  =	1,											// D axis current reciprocate move mode
    QCCTL_RCPM_SID                  =	2,											// Q axis current reciprocate move mode
    VCTL_RCPM_SID                   =	3,											// velocity control loop reciprocate move mode
    VCTL_JOG_MOV_SID    			=	4,											// velocity control loop jog move mode
    QCCTL_EXCIT_MOV_SID 			=	5,											// Q axis current excitation move mode
    VCTL_RCP_PLUS_IQ_EXCI_SID		=	6,											// velocity control loop reciprocate plus Q axis current excitation move mode
    VCTL_JOG_PLUS_IQ_EXCI_SID       =   7,                                          // velocity control loop jog add Q axis current excitation move mode
    VCTL_RCP_PLUS_SPDR_EXCI_SID     =   8,                                          // velocity control loop reciprocate plus Q velocity reference excitation move mode
    VCTL_JOG_PLUS_SPDR_EXCI_SID     =   9,                                          // velocity control loop reciprocate plus Q velocity reference excitation move mode
    QCCTL_SIN_WAVE_EXCIT_SID        =   10,                                         // sinusoidal wave excitation mode in q axis current close loop control
    VCTL_SIN_WAVE_EXCIT_SID         =   11,                                         // sinusoidal wave excitation mode in velocity close loop control
    PRBS_SIG_EXCIT_SID              =   12,                                         // prbs signal excitation
    CHIRP_SIG_EXCIT_SID             =   13,                                         // chirp signal excitation
    SQUARE_WAVE_EXCIT_SID           =   14,                                         // square wave signal excitation
    REV_WORK_MOD_SID                =	0x8000
}tSidWorkMod;


//#############################################################################################################################

typedef struct	prbs_prod_bits
{
    Uint32		PB_X1              : 1;                                             // BIT 0
    Uint32      PB_X2_X27          : 26;                                            // BIT 2 ---> 27
    Uint32      PB_X28             : 1;                                             // BIT 28
    Uint32      PB_X29_X30         : 2;                                             // BIT 29 ---> 30
    Uint32		PB_X31             : 1;                                             // BIT 31
    Uint32      PB_X32             : 1;                                             // BIT 32
}PRBS_PROD_BITS;


typedef	union
{
    Uint32                      all;
    PRBS_PROD_BITS              bit;
}tPrbsProdFlag;


typedef	enum
{
    INIT_STAGE_ESPS			=	0,                                                  // initialization stage of excitation signal produce
    WORK_STAGE_ESPS			=	1,                                                  // work stage of excitation signal produce
    END_STAGE_ESPS          =   2,                                                  // end stage of excitation signal produce
    REV_STAGE_ESPS			=	0x8000
}tExciSigProdState;

typedef	enum
{
    INIT_STAGE_SWES             =	0,                                                  // initialization stage of excitation signal produce
    POS_MOV_STAGE_SWES			=	1,                                                  // positive move stage of square wave
    POS_DELAY_STAGE_SWES        =   2,                                                  // positive move delay stage of square wave
    NEG_MOV_STAGE_SWES			=	3,                                                  // negative move stage of square wave
    NEG_DELAY_STAGE_SWES        =   4,                                                  // nggative move delay stage of square wave
    REV_STAGE_SWES              =	0x8000
}tSquareWaveExiState;




/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef		struct	sys_idenf_prm
{
// system identification parameter define
    tSidWorkMod         work_mode;                                                  // IO function mask flag
    int16               kg_exci;                                                    // gain for excitation signal multiplication | unit[Q13]
    int16               kg_cmd;                                                     // gain for velocity or current command compare to Nos or Imax | unit[Q13]

    int16               curr_rmp_step;                                              // current ramp step parameter
    int16               delay_tim;                                                  // delay time in begin or stop

    int32               mov_finish_tim;                                             // the total mode times | unit[velocity control scan]
    int32               perod_tim;                                                  // period times for move | unit[velocity control scan]
// parameter define for sinusoidal excitation
    int16               sin_hz_start;                                               // start frequency of sinusoidal excitation | unit[HZ]
    int16               sin_hz_step;                                                // step of sinusoidal excitation | unit[HZ]
    int16               sin_harm_num;                                               // sinusoidal excitation numbers (numbers of sine waves)

    int32               k_sc_to_1024;                                               // converse coefficient form servo cycle to sin table index | unit[Q17]
// parameter define for prbs
    int16               prbs_upd_num;                                               // update number for prbs signal
    int16               square_delay_tim;                                           // square wave delay time | unit[ms]
// parameter define for chirp excitation signal generate
    int32               k0_chirp;                                                   // k0 coeffient for chirp signal generate
    int32               k1_chirp;                                                   // k1 coeffient for chirp signal generate
}SYS_IDENF_PRM;


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
typedef		struct	sys_idenf
{
// sequence control parameter define
    SYS_IDENF_PRM		prm;														// parameter object define
// variable define
    int16               exci_inx;                                                   // excitation index in excitation array
    int16               curr_cmd;                                                   // current command | unit[15000/Imax]
    int16               curr_ref;                                                   // current reference | unit[15000/Imax]

    int16               id_ref;                                                     // d axis current reference output
    int16               iq_ref;                                                     // q axis current reference output

    int16               delay_cnt;                                                  // delay count variable define
    int16               delay_finish_flag;                                          // start delay finish flag
    int16               mov_finish_flag;                                            // move finished flag | 1/finished,0/not finish

    int32               spd_cmd;                                                    // velocity command | unit[2^24/Nos]
    int32               spd_ref;                                                    // velocity reference | unit[2^24/Nos]
    int32               half_perod_tim;                                             // half period time| unit[velocity control scan]

    int32               mov_period_cnt;                                             // period count variable
    int32               mov_total_cnt;                                              // total count variable
// variable define for sinusoidal signal excitation
    int16               real_sin_hz;                                                // current sinusoidal wave frequency in HZ
    int16               acc_sin_pha;                                                // accumulate sinusoidal phase value
    int16               acc_sin_tbl;                                                // current simusoidal table accumulate value
// variable define for prbs signal generate
    tPrbsProdFlag       prbs_flag;                                                  // the prbs generate flag
    tExciSigProdState   exci_state;                                                 // exci state
    int16               exci_sig_out;                                               // the output of exictation signal
    tSquareWaveExiState square_wave_state;                                          // square wave excitation state
// function pointer declare
    int16   (* pfInitSysIdentifyModule)(struct	sys_idenf * m_idt, void * m_sev, int16 n_axis);   // initialization of system identification module
}SYS_IDENF;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// function declare
int16   KpiInitSysIdentifyModule(SYS_IDENF * m_idt, void * m_sev, int16 n_axis);
int16   KpiInitSysIdentifyVar(SYS_IDENF * m_idt, void * m_sev);
int16   KpiDoSysIdentifyIsr(SYS_IDENF * m_idt, void * m_sev, \
                                            int16 * m_idr, int16 * m_iqr);

int16   KpiExciSigProdIsr(SYS_IDENF * m_idt, int16 * exci_out);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//#####################################################################################
// sensorless pmsm flux observer module
//#####################################################################################
typedef struct flux_obs_prm
{
    int16               spd_diff_num;                                               // difference times for speed estimate
    int16               fnc;                                                        // frequent band width of flux observer | unit[Hz]
    int16               spd_est_sw_tim;                                             // switch time from feedforward velocity to velocity estimate | unit[velocity loop scan]
    int16               pos_est_sw_tim;                                             // switch time from plan position to position esitmate | unit[current loop scan]
    int16               tqr_cp;                                                     // torque compensation value | unit[16384/Imax]

    int32               Tic;                                                        // integral time constant of flux observer | unit[us]
    int32               tf_metc;                                                    // time constant of motor electrical time constant | [L/R] | unit[us]
//----------------------------------------------------------------------------------------------------------------------
    int32               k_lpf_ie;                                                   // low pass filter coefficient of motor dynamic | unit[Q24]

    int16               kpc;                                                        // kp coefficient of flux observer | unit[Q9]
    int16               kic;                                                        // ki coefficient of flux observer | unit[Q13]

    int32               kua_to_ie;                                                  // coefficient form ua to iest | [1/R] | unit[Q8]
//----------------------------------------------------------------------------------------------------------------------
    int16               uo_ulim;                                                    // pi control output upper limit
    int16               uo_llim;													// pi control output lower limit

    int32               ui_ulim;													// pi integral upper limit
    int32               ui_llim;													// pi integral lower limit
//----------------------------------------------------------------------------------------------------------------------
    int32               k_dphie_to_spd;                                             // delta phie to motor speed | unit[Q5]
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}FLUX_OBS_PRM;

typedef struct flux_obs
{
// parameter define for open step driver
    FLUX_OBS_PRM       prm;                                                         // parameter define
// current control module variable define
    int16               ialp_est;                                                   // alpha phase current estimate
    int16               ibeta_est;                                                  // beta phase current estimate

    int16               ialp_fb;                                                    // alpha phase current feedback
    int16               ibeta_fb;                                                   // beta phase current feedback

    int16               ialp_err;                                                   // current error of alpha phase
    int16               ibeta_err;                                                  // current error of beta phase

    int32               ialp_s;                                                     // sum of alpha phase control output
    int32               ibeta_s;                                                    // sum of beta phase control output
    int32               ialpi_s;                                                    // sum of alpha phase error integral
    int32               ibetai_s;                                                   // sum of beta phase error integral

    int16               ualp_emf;                                                   // electrodynamic force of alpha phase
    int16               ubeta_emf;                                                  // electrodynamic force of beta phase

    int16               ualp;                                                       // alpha phase voltage
    int16               ubeta;                                                      // beta phase voltage

    int32               ialp_est_lpfo;                                              // alpha phase current low pass filter output
    int32               ibeta_est_lpfo;                                             // beta phase current low pass filter output

    Uint16              theta;                                                      // electric position
    Uint16              pos_elec_est;                                               // motor position estimate value
    int16               pos_elec_est_lst;                                           // the last motor position estimate value
    int16               cnt;                                                        // period count variable
    int16               vcld_sw_cnt;                                                // switch count variable from open loop to closed loop control

    int32               acc_pos_in;                                                 // accumulate position input
    int32               acc_pos_out;                                                // accumulate position output

    int32               dpos_est;                                                   // delta position estimate value
    int32               diff_spd_est;                                               // motor speed estimate value
    int32               spd_est;                                                    // motor speed estimate value
// the end of pmsm rotor flux observe module
}FLUX_OBS;


int16   KpiInitRotorFluxEstModule(FLUX_OBS * m_obs, void * m_sev, int16 n_axis);
int16   KpiInitRotorFluxEstVar(FLUX_OBS * m_obs);
int16   KpiPmsmRotorFluxEst(FLUX_OBS * m_obs, void * m_sev, \
                            int16 * m_ualp, int16 * m_ubeta, \
                            int16 * m_ialp, int16 * m_ibeta);


//#####################################################################################
// inductor motor V/F control current peak suppression module
//#####################################################################################
typedef struct imvf_cps_prm
{
    int16               imax_setf;                                                  // Imax set command for frequent compensation
    int16               imax_setv;                                                  // Imax set command for voltage compensation

    int16               kpv;                                                        // kp coefficient for voltage compensation | unit[Q4]
    int16               kiv;                                                        // ki coefficient for voltage compensation | unit[Q13]

    int16               kpf;                                                        // kp coefficient for frequent compensation | unit[Q4]
    int16               kif;                                                        // ki coefficient for frequent compensation | unit[Q13]
//----------------------------------------------------------------------------------------------------------------------
    int16               fo_ulim;                                                    // frequent output upper limit
    int16               vo_ulim;													// voltage output upper limit
    int32               fi_ulim;													// frequent integral output upper limit
    int32               vi_ulim;													// voltage integral output upper limit

    int16               kg_foc;                                                     // gain coefficient for frequent compensation | unit[Q4]
//----------------------------------------------------------------------------------------------------------------------
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}IMVF_CPS_PRM;


typedef struct imvf_cps
{
// parameter define for inductor motor current peak suppression
    IMVF_CPS_PRM        prm;                                                        // parameter define
// variable define for inductor motor current peak suppression
    int16               iact;                                                       // actual peak current
    int16               ierrf;                                                      // current error value for frequent compensation
    int16               ierrv;                                                      // current error value for voltage compensation

    int32               fo_s;                                                       // proportional output for frequent compensation
    int32               fi_s;                                                       // integral output for frequent compensation

    int32               vo_s;                                                       // proportional output for voltage compensation
    int32               vi_s;                                                       // integral output for voltage compensation

    int32               vel_cp;                                                     // velocity compensation value
    int16               dvrmp_cp;                                                   // delta velocity ramp compensation value
    int16               volt_cp;                                                    // volt compensation value
// the end of pmsm rotor flux observe module
}IMVF_CPS;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int16   KpiInitImVfCurrPeakSupModule(IMVF_CPS * m_cps, int16 n_axis);
int16   KpiInitImVfCurrPeakSupVar(IMVF_CPS * m_cps);

int16   KpiDoImVfFreComp(IMVF_CPS * m_cps, int16 * m_iact, int16 * m_drmpc, int32 * m_velc);
int16   KpiDoImVfVoltComp(IMVF_CPS * m_cps, int16 * m_iact, int16 * m_volc);


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//#####################################################################################
// inductor motor flux observer module parameter
//#####################################################################################
typedef struct im_fob_prm
{
//---------------------------------------------------------------------------------------------------------------------
// mixture model compensation parameter
    int16               kpm;                                                        // proportionality factor of mixture model | unit[Q5]
    int16               kim;                                                        // integral factor of mixture model | unit[Q15]

    int16               spd_diff_num;                                               // difference numbers for speed calculate | unit[SCAN]

    int32               mo_ulim;                                                    // upper limit of mixture model output
    int32               mo_llim;                                                    // lower limit of mixture model output
//----------------------------------------------------------------------------------------------------------------------
    int32               k_ide_to_phir;                                              // converse coefficient from ide to phir | unit[Q24]
    int32               k_lpf_tr;                                                   // low pass filter coefficient from ide to phir | unit[Q24]

    int16               sigma_im;                                                   // leakage coefficient of induction motor | unit[Q15]

    int32               k_ue_to_us;                                                 // converse coefficient from uab to us | unit[Q9]
    int32               k_ire_to_us;                                                // converse coefficient from iab*r to us | unit[Q10]

    int32               k_us_to_phis;                                               // converse coefficient from us to phis | unit[Q30]
    int32               k_li_to_phis;                                               // converse coefficient from is to phis | unit[Q15]

    int32               k_dpos_to_we;                                               // converse coefficient from dpos to we | unit[Q10]
    int32               k_we_to_wm;                                                 // converse coefficient from we to wm | unit[Q15]

    int32               k_i_to_ws;                                                  // converse coefficient from ise to ws | unit[Q15]
//----------------------------------------------------------------------------------------------------------------------
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
}IM_FOB_PRM;


typedef struct im_fob
{
// parameter define for inductor motor flux observer
    IM_FOB_PRM          prm;                                                        // parameter define
// variable define for inductor motor flux observer
    int16               ualp;                                                       // alpha phase voltage
    int16               ubeta;                                                      // beta phase voltage

    int16               ialp;                                                       // alpha phase current
    int16               ibeta;                                                      // beta phase current

    int16               ism;                                                        // exciting current | unit[15000/Imax]

    Uint16              pos_elec_est;                                               // electrical position estimate | unit
    int16               pos_elec_est_lst;                                           // the last pos electronics variable

    int32               acc_pos_elec;                                               // accumulate position electronic variable
    int32               acc_pos_elec_lst;                                           // the last accumulate position electronic variable

    int32               dpos_est;                                                   // delta position estimate value
    int32               diff_we;                                                    // we of motor | unit[0.0001rad/s]
    int32               ws_est;                                                     // the estimate of ws | unit[0.0001]

    int32               diff_spd_est;                                               // difference speed estimate | unit[2^24/Nos]
    int32               spd_est;                                                    // motor speed estimate | unit[2^24/Nos]
//----------------------------------------------------------------------------------------------------------------------------------------
    int16               alp_tmp;                                                    // temporary variable for alpha phase flux linkage
    int16               beta_tmp;                                                   // temporary variable for beta phase flux linkage

    int32               phir_alp_i;                                                 // the alpha phase phi of rotor current model
    int32               phir_beta_i;                                                // the beta phase phi of rotor current model

    int32               phir_alp_u;                                                 // the alpha phase phi of rotor voltage model
    int32               phir_beta_u;                                                // the beta phase phi of rotor voltage model

    int32               err_phi_alp;                                                // the alpha phase phi error between voltage & current model
    int32               err_phi_beta;                                               // the beta phase phi error between voltage & current model

    int32               mo_s_alp;                                                   // alpha phase proportionality output of mixture model
    int64               mi_s_alp;                                                   // alpha phase integral output of mixture model

    int32               mo_s_beta;                                                  // beta phase proportionality output of mixture model
    int64               mi_s_beta;                                                  // beta phase integral output of mixture model

    int32               ucmp_alp;                                                   // the voltage compensation value of alpha phase
    int32               ucmp_beta;                                                  // the voltage compensation value of beta phase

    int32               du_alp;                                                     // the alpha phase delta voltage of voltage model
    int32               du_beta;                                                    // the beta phase delta voltage of voltage model

    int64               acc_phir_alp;                                               // accumulate phir of alpha phase | unit[Q10]
    int64               acc_phir_beta;                                              // accumulate phir of beta phase | unit[Q10]

    int16               delay_cnt;                                                  // delay count variable
// the end of IM rotor flux observe module
}IM_FOB;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int16   KpiInitImRotorFluxEstModule(IM_FOB * m_obs, void * m_sev, int16 n_axis);
int16   KpiInitImRotorFluxEstVar(IM_FOB * m_obs);
int16   KpiImRotorFluxEst(IM_FOB * m_obs, void * m_sev, Uint16 * m_phie, int16 * m_idr, \
                          int16 * m_ualp, int16 * m_ubeta, int16 * m_ialp, int16 * m_ibeta);





////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
extern      int16       gSevCmdBuf[SERVO_COMMAND_BUFFER_LTH];
extern      int16       gMENCErrCpBuf[SERVO_COMMAND_BUFFER_LTH];
extern      int16       gSENCErrCpBuf[SERVO_COMMAND_BUFFER_LTH];


#endif


//////////////////////////////////////////////// no more //////////////////////////////////////////////////
