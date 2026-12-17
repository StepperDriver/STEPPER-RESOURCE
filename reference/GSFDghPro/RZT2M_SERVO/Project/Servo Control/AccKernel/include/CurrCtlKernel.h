//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system current control Kernel algorithm design		//
//	file				:	CurrCtlKernel.h												//
//	Description			:	use for SERVO system Kernel servies							//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2012/12/27	|	googoltech		|		2013 - 2016			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef		__CURRCTLKERNEL_H__
#define		__CURRCTLKERNEL_H__

//-------------------------------------------------------------------------------------
//							CURRENT LOOP CONTROL STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	curr_ctl_prm
{
// current control module parameter define
    int32	Tid_4;                                                                                                          // d axis integral time constant | unit[us]
    int32	Tiq_4;                                                                                                          // q axis integral time constant | unit [us]
    int16	fnd_4;                                                                                                          // d axis frequent band width | unit[Hz]
    int16	fnq_4;                                                                                                          // q axis frequent band width | unit[Hz]

    int16	kpd;                                                                                                            // kp of d axis PI controller | unit[Q9]
    int16	kpq;                                                                                                            // kp of q axis PI controller | unit[Q9]
    int16	kid;                                                                                                            // ki of d axis PI controller | unit[Q13]
    int16	kiq;                                                                                                            // KI of q axis PI controller | unit[Q13]

    int16	do_ulim;                                                                                                        // d axis control output upper limit
    int16	do_llim;                                                                                                        // d axis control output lower limit
    int16	qo_ulim;                                                                                                        // q axis control output upper limit
    int16	qo_llim;                                                                                                        // q axis control output lower limit

    int32	di_ulim;                                                                                                        // d axis integral upper limit
    int32	di_llim;                                                                                                        // d axis integral lower limit
    int32	qi_ulim;                                                                                                        // q axis integral upper limit
    int32	qi_llim;                                                                                                        // q axis integral lower limit
}CURR_CTL_PRM;


typedef		struct	curr_ctl
{
// current control module parameter define
	CURR_CTL_PRM	prm;
// current control module variable define	
    int16	id;                                                                                                             // d axis current feedback
    int16	iq;                                                                                                             // q axis current feedback
    int16	id_ref;                                                                                                         // d axis current reference
    int16	iq_ref;                                                                                                         // q axis current reference
    int16	ud;                                                                                                             // d axis voltage output
    int16	uq;                                                                                                             // q axis voltage output

    int32	id_s;                                                                                                           // sum of d axis control output
    int32	iq_s;                                                                                                           // sum of q axis control output
    int32	idi_s;                                                                                                          // sum of d axis error integral
    int32	iqi_s;                                                                                                          // sum of q axis error integral
// current control function pointer declare
	int16	(* pfCurrCloseLoopCtrl)(struct curr_ctl * m_ctl, \
						int16 * m_id, int16 * m_iq, int16 * m_idr, \
						int16 * m_iqr, int16 * m_udc, int16 * m_uqc, \
                                    int16 * m_ud, int16 * m_uq);                                                            // point to current loop control function
	int16	(* pfInitCurrLoopModule)(struct curr_ctl * m_ctl, \
                        PMSM_PARAMS * m_pmsm, void * m_curr, int16 n_axis);                                                 // Initialize the parameter of current control loop
    int16	(* pfInitCurrLoopVar)(struct curr_ctl * m_ctl);                                                                 // Initialize the variable of current control loop
}CURR_CTL;


//-------------------------------------------------------------------------------------
//							DQ TRANSFORM STRUCT DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	dq_tras_prm
{
    int16	kt;                                                                                                             // dq transform coeff
}DQ_TRAS_PRM;

typedef		struct	dq_tras
{
// dq transform parameter define
    DQ_TRAS_PRM		prm;                                                                                                    // dq transform parameter
// dq transform variable define
    Uint16	mech_phi;                                                                                                       // motor mechanic phase
    Uint16	e_phi;                                                                                                          // motor electrical phase

    int16	sin_ph;                                                                                                         // sin(phi)
    int16	cos_ph;                                                                                                         // cos(phi)
    int16	sin_ph2;                                                                                                        // sin(phi+2/3*pi)
    int16	cos_ph2;                                                                                                        // cos(phi+2/3*pi)
    int16	sin_ph3;                                                                                                        // sin(phi+4/3*pi)
    int16	cos_ph3;                                                                                                        // cos(phi+4/3*pi)
// dq transform function pointer declare 
    int16	(* pfInitDqTrasModule)(struct dq_tras * m_tras, int16 n_axis);                                                  // initialize dq transform module
	int16	(* pfMotorAbcToDq)(struct dq_tras * m_tras, Uint16 * m_epos, \
							int16 * m_a, int16 * m_b, \
                            int16 * m_c, int16 * m_d, int16 * m_q);                                                         // 3S ----> 2R

	int16	(* pfMotorDqToAbc)(struct dq_tras * m_tras, \
							int16 * m_a, int16 * m_b, \
                            int16 * m_c, int16 * m_d, int16 * m_q);                                                         // 2R ----> 3S

	int16	(* pfMotorAbcToAlpBeta)(struct dq_tras * m_tras, int16 * m_a, int16 * m_b, \
                            int16 * m_c, int16 * m_alp, int16 * m_beta);                                                    // 3S ----> 2S

	int16	(* pfMotorAlpBetaToAbc)(struct dq_tras * m_tras,\
                            int16 * m_a, int16 * m_b, \
                            int16 * m_c, int16 * m_alp, int16 * m_beta);                                                    // 2S ----> 3S

	int16	(* pfMotorAlpBetaToDq)(struct dq_tras * m_tras,\
							Uint16 * m_phi, int16 * m_d, int16 * m_q,\
                            int16 * m_alp, int16 * m_beta);                                                                 // 2S ---->2R

	int16	(* pfMotorDqToAlpBeta)(struct dq_tras * m_tras,\
							Uint16 * m_phi, int16 * m_d, int16 * m_q,\
                            int16 * m_alp, int16 * m_beta);                                                                 // 2R ----> 2S
}DQ_TRAS;


//-------------------------------------------------------------------------------------
//							 NON-INTERFERENCE COMPENSATION
//-------------------------------------------------------------------------------------
typedef	struct dcop_cmp_prm
{
// Decoupling compensation parameter define
    int16	cur_sel;                                                                                                        // 0 use Id/iq[0] ; else use id_ref/iq_ref
}DCOP_CMP_PRM;

typedef	struct dcop_cmp
{
// Decoupling compensation parameter define
	DCOP_CMP_PRM	prm;
// Decoupling compensation variable define
    int16	vphi;                                                                                                           // EMF voltage compensation value
    int16	vlwd;                                                                                                           // d axis w*Lq*Iq voltage compensation value
    int16	vlwq;                                                                                                           // q axis w*Ld*Id voltage compensation value
    int16	vrd;                                                                                                            // d axis R*Id voltage compensation value
    int16   vrq;                                                                                                            // q axis R*Iq voltage compensation value
// Decoupling compensation function pointer declare
	int16	(* pfInitDecoupVoltComp)(struct dcop_cmp * m_dcop, \
                            int16 n_axis);                                                                                  // initialize Decoupling compensation module
	int16	(* pfDecoupVoltComp)(struct dcop_cmp * m_dcop, \
			PMSM_PARAMS * m_pmsm, CURR_CTL * m_ctl, RESV_ENC * m_resv, \
            int16 * m_udr, int16 * m_uqr, int16 * m_ud, int16 * m_uq);                                                      // Decoupling voltage compensation
}DCOP_CMP;


//-------------------------------------------------------------------------------------
//							OVER VOLTAGE MODUL & SPWM STRUCT
//-------------------------------------------------------------------------------------
typedef	struct ovm_spwm_prm
{
// parameter define
    int16	ov_ulim;                                                                                                        // upper limit of over voltage modulate
    int16	ov_llim;                                                                                                        // low limit of over voltage modulate
												
    int16	max_duty;                                                                                                       // max duty of PWM module
    int16	half_duty;                                                                                                      // Fifty percent duty cycle
    int16	kmodul;                                                                                                         // Modulation ratio
    int16	modul_duty;                                                                                                     // modul_duty = max_duty * kmodul

    int16	spwm_ulim;                                                                                                      // upper limit of spwm output
    int16	spwm_llim;                                                                                                      // low limit of spwm output
}OVM_SPWM_PRM;

typedef	struct ovm_spwm
{
	OVM_SPWM_PRM	prm;
//############################## space vector pulse width modulation ##############################
// variable define
    int16	va;                                                                                                             // a phase modulate voltage output
    int16	vb;                                                                                                             // b phase modulate voltage output
    int16	vc;                                                                                                             // c phase modulate voltage output

    Uint16	da;                                                                                                             // a phase duty output
    Uint16	db;                                                                                                             // b phase duty output
    Uint16	dc;                                                                                                             // c phase duty output
// variable define in SVPWM modulate mode
    Uint16	ta;                                                                                                             // A phase total conduction times in SVPWM modulate mode
    Uint16	tb;                                                                                                             // B phase total conduction times in SVPWM modulate mode
    Uint16	tc;                                                                                                             // C phase total conduction times in SVPWM modulate mode

    Uint16	volt_s;                                                                                                         // norm of voltage vector
    Uint16	theta_e;                                                                                                        // electrical angle of voltage vector
    Uint16	sec_num;                                                                                                        // number of sector
//--------------------------------------------------------------------------------------
	int16	(* pfVoltOverModulComp)(struct ovm_spwm * m_ovm,\
                        int16	* m_va, int16 * m_vb, int16 * m_vc);                                                        // voltage over modulate compensate
    int16	(* pfSinPwm)(struct ovm_spwm * m_ovm);                                                                          // Sinusoidal pulse width modulation
	int16	(* pfSpaceVectorPwm)(struct ovm_spwm * m_ovm, \
                        Uint16 * m_epos, int16 * m_ud, int16 * m_uq);                                                       // space vector pulse width modulation calculation
	int16	(* pfInitVoltPwmModul)(struct ovm_spwm * m_ovm, \
                        PMSM_PARAMS * m_pmsm, int16 n_axis);                                                                // initialize voltage over module & SPWM
}OVM_SPWM;


//-------------------------------------------------------------------------------------
//							 DEAD ZONE VOLTAGE COMPENSATION
//-------------------------------------------------------------------------------------
typedef	struct delay_cmp_prm
{
// dead zone voltage compensation parameter define
    Uint16	ip_sw;                                                                                                          // current switch percentage
    Uint16	ip_tra;                                                                                                         // current translate percentage

    int32	k_ondv;                                                                                                         // on delay compensation coefficient
    Uint16	ondv;                                                                                                           // on delay compensation saturation voltage
    Uint16	od_lvl;                                                                                                         // current switch level value

    int16	dt_ulim;                                                                                                        // duty time upper limit
    int16	dt_llim;                                                                                                        // duty time low limit
}DELAY_CMP_PRM;

typedef	struct delay_cmp
{
// dead zone voltage compensation parameter define
	DELAY_CMP_PRM	prm;
// dead zone voltage compensation variable define
    int16	dcu;                                                                                                            // u bridge dead zone compensation value
    int16	dcv;                                                                                                            // v bridge dead zone compensation value
    int16	dcw;                                                                                                            // w bridge dead zone compensation value
// dead zone voltage compensation function pointer declare
	int16	(* pfInitDelayCompModule)(struct delay_cmp * m_delay, \
                OVM_SPWM * m_ovm, int16 n_axis);                                                                            // initialize delay compensation module
	int16	(* pfDeadZoneDelayComp)(struct delay_cmp * m_delay, \
			DQ_TRAS * m_tras, \
			OVM_SPWM * m_ovm, CURR_CTL * m_ctl, ADC_MEAS * m_adc, \
            Uint16 * m_da, Uint16 * m_db, Uint16 * m_dc);                                                                   // dead zone compensation
}DELAY_CMP;


//-------------------------------------------------------------------------------------
//							 FIELD-WEAKENING COMPENSATION
//-------------------------------------------------------------------------------------
typedef	struct fwk_cmp_prm
{
// field-weakening compensation parameter define
    int16	kp;                                                                                                             // kp of field-weakening PI control
    int16	ki;                                                                                                             // ki of field-weakening PI control

    int16	fwo_ulim;                                                                                                       // field-weakening compensation output upper limit
    int16	fwo_llim;                                                                                                       // field-weakening compensation output low limit

    int32	fwi_ulim;                                                                                                       // field-weakening compensation	integrate upper limit
    int32	fwi_llim;                                                                                                       // field-weakening compensation integrate low limit

    int16	k_lpf_udq;                                                                                                      // d and q axis voltage low pass filter coefficient
    int16	v_sat;                                                                                                          // saturate voltage vector reference

    int16   kg_iqr_lim;                                                                                                     // gain coefficient for iq reference limit | unit[Q4]
    int16   k_lpf_iqr_lim;                                                                                                  // low pass filter for iq reference limit | unit[Q15]
}FWK_CMP_PRM;

typedef	struct fwk_cmp
{
// field-weakening compensation parameter define
	FWK_CMP_PRM		prm;
// field-weakening compensation variable define
    int16	ud;                                                                                                             // d axis voltage temporary
    int16	uq;                                                                                                             // q axis voltage temporary

    int16	v_r;                                                                                                            // (d q axis voltage quadratic sum)'s square root
    int16	idc;                                                                                                            // d axis current compensation value

    int32	fw_s;                                                                                                           // field-weakening compensation PI output
    int32	fwi_s;                                                                                                          // field-weakening compensation integrate sum

    int16	iqr_max;                                                                                                        // maximum value of q axis current limit
    int32	iqc_tmp;                                                                                                        // integral maximum value of d axis current limit
    int16   iqr_max_out;                                                                                                    // maximum value of q axis current limit after low pass filter
// field-weakening compensation function pointer declare
    int16	(* pfInitFwkCompModule)(struct fwk_cmp * m_fwk, int16 n_axis);                                                  // initialization field-weakening compensator module
    int16	(* pfInitFwkCompVar)(struct fwk_cmp * m_fwk);                                                                   // initialization field-weakening compensator variable
	int16	(* pfFwkCompCtl)(struct fwk_cmp * m_fwk, int16 * m_ud, \
              int16 * m_uq, int16 * m_iqrs, int16 * m_idr, int16 * m_idrc);                                                 // field-weakening compensator realize
}FWK_CMP;




//-------------------------------------------------------------------------------------
//							CURRENT REFERENCE FILTER MODULE
//-------------------------------------------------------------------------------------
typedef struct	idqr_fit_bits
{
    Uint16		LPFD		: 1;                                                                                            // d axis current reference filtering mask bit
    Uint16		LPFQ		: 1;                                                                                            // q axis current reference filtering mask bit

    Uint16		rsvd		: 14;                                                                                           // rsvd
}IDQR_FIT_BITS;

typedef	union
{
	Uint16					all;
	IDQR_FIT_BITS			bit; 
}tIdqrFitFlag;


typedef	struct idq_fit_prm
{
// current reference filter parameter define
    tIdqrFitFlag	mask_flag;                                                                                              // dq axis current reference filtering mask flag
    int16			tfd;                                                                                                    // d axis current reference low pass filter time constant | unit[us]
    int16			tfq;                                                                                                    // q axis current reference low pass filter time constant | unit[us]
    int16			kfd;                                                                                                    // d axis current reference low pass filter coefficient | unit[Q15]
    int16			kfq;                                                                                                    // q axis current reference low pass filter coefficient | unit[Q15]
}IDQ_FIT_PRM;



typedef	struct idq_fit
{	
// parameter define	
    IDQ_FIT_PRM		prm;                                                                                                    // parameter object
// variable define
    int32			xd;                                                                                                     // d axis current reference low pass filter state variable
    int32			xq;                                                                                                     // q axis current reference low pass filter state variable
// function pointer declare
    int16	(* pfInitIdqFilterModule)(struct idq_fit * m_fit,                                                               // init dq axis current reference filter module
				PMSM_PARAMS * m_pmsm, int16 n_axis);
	int16	(* pfInitIdqFilterVar)(struct idq_fit * m_fit);
	int16	(* pfIdqRefLpf)(struct idq_fit * m_fit, \
					int16 * d_in, int16 * q_in, int16 * d_out, int16 * q_out);
}IDQ_FIT;



//-------------------------------------------------------------------------------------
//                       DQ TRANSFORM FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16	KpiInitDqTrasModule(DQ_TRAS * m_tras, int16 n_axis);                                                                // initialize dq transform module

int16	KpiMotorAbcToDq(DQ_TRAS * m_tras, Uint16 * m_epos,\
						int16 * m_a, int16 * m_b, \
                        int16 * m_c, int16 * m_d, int16 * m_q);                                                             // 3S ----> 2R

int16	KpiMotorDqToAbc(DQ_TRAS * m_tras,\
						int16 * m_a, int16 * m_b, \
                        int16 * m_c, int16 * m_d, int16 * m_q);                                                             // 2R ----> 3S

int16	KpiMotorAbcToAlpBeta(DQ_TRAS * m_tras, int16 * m_a, int16 * m_b, \
                        int16 * m_c, int16 * m_alp, int16 * m_beta);                                                        // 3S ----> 2S

int16	KpiMotorAlpBetaToAbc(DQ_TRAS * m_tras,\
                        int16 * m_a, int16 * m_b, \
                        int16 * m_c, int16 * m_alp, int16 * m_beta);                                                        // 2S ----> 3S

int16	KpiMotorAlpBetaToDq(DQ_TRAS * m_tras,\
						Uint16 * m_phi, int16 * m_d, int16 * m_q,\
                        int16 * m_alp, int16 * m_beta);                                                                     // 2S ---->2R

int16	KpiMotorDqToAlpBeta(DQ_TRAS * m_tras,\
						Uint16 * m_phi, int16 * m_d, int16 * m_q,\
                        int16 * m_alp, int16 * m_beta);                                                                     // 2R ----> 2S


//-------------------------------------------------------------------------------------
//					NON-INTERFERENCE COMPENSATION FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16	KpiInitDecoupVoltComp(DCOP_CMP * m_dcop, int16 n_axis);                                                             // initialize Decoupling compensation module
int16	KpiDecoupVoltComp(DCOP_CMP * m_dcop, \
			PMSM_PARAMS * m_pmsm, CURR_CTL * m_ctl, RESV_ENC * m_resv,
            int16 * m_udr, int16 * m_uqr, int16 * m_ud, int16 * m_uq);                                                      // Decoupling voltage compensation


//-------------------------------------------------------------------------------------
//                      OVM & SPWM FUNCITON DECALRE
//-------------------------------------------------------------------------------------
int16	KpiVoltOverModulComp(OVM_SPWM * m_ovm,\
                    int16	* m_va, int16 * m_vb, int16 * m_vc);                                                            // voltage over modulate compensate
int16	KpiSinPwm(OVM_SPWM * m_ovm);                                                                                        // Sinusoidal pulse width modulation
int16	KpiSpaceVectorPwm(OVM_SPWM * m_ovm, \
                    Uint16 * m_epos, int16 * m_ud, int16 * m_uq);                                                           // space vector pulse width modulation calculation
int16	KpiInitVoltPwmModul(OVM_SPWM * m_ovm, \
                    PMSM_PARAMS * m_pmsm, int16 n_axis);                                                                    // initialize voltage over module & SPWM

//-------------------------------------------------------------------------------------
//                      DEAD ZONE COMPENSATION FUNCITON DECALRE
//-------------------------------------------------------------------------------------
int16	KpiInitDelayCompModule(DELAY_CMP * m_delay, \
                                    OVM_SPWM * m_ovm, int16 n_axis);                                                        // initialize delay compensation module
int16	KpiDeadZoneDelayComp(DELAY_CMP * m_delay, DQ_TRAS * m_tras,\
					OVM_SPWM * m_ovm, CURR_CTL * m_ctl, ADC_MEAS * m_adc, \
                    Uint16 * m_da, Uint16 * m_db, Uint16 * m_dc);                                                           // dead zone compensation



//-------------------------------------------------------------------------------------
//							CURRENT CONTROL FUNCITON DECALRE
//-------------------------------------------------------------------------------------
int16	KpiCurrCloseLoopCtrl(CURR_CTL * m_ctl, \
						int16 * m_id, int16 * m_iq, int16 * m_idr, \
						int16 * m_iqr,int16 * m_udc, int16 * m_uqc, \
                                    int16 * m_ud, int16 * m_uq);                                                            // current closed loop control
int16	KpiInitCurrLoopModule(CURR_CTL * m_ctl, \
                    PMSM_PARAMS * m_pmsm, void * m_curr, int16 n_axis);                                                     // Initialize the current control loop module
int16	KpiInitCurrLoopVar(CURR_CTL * m_ctl);                                                                               // Initialize the variable of current control loop



//-------------------------------------------------------------------------------------
//						FIELD-WEAKENING COMPENSATOR FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16	KpiInitFwkCompModule(FWK_CMP * m_fwk, int16 n_axis);                                                                // initialization field-weakening compensator module
int16	KpiInitFwkCompVar(FWK_CMP * m_fwk);                                                                                 // initialization field-weakening compensator variable
int16	KpiFwkCompCtl(FWK_CMP * m_fwk, int16 * m_ud, int16 * m_uq, \
                    int16 * m_iqrs, int16 * m_idr, int16 * m_idrc);                                                         // field-weakening compensator realize


//-------------------------------------------------------------------------------------
//						DQ AXIS CURRENT REFERENCE FILTER FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16	KpiInitIdqFilterModule(IDQ_FIT * m_fit, PMSM_PARAMS * m_pmsm, int16 n_axis);
int16	KpiInitIdqFilterVar(IDQ_FIT * m_fit);
int16	KpiIdqRefLpf(IDQ_FIT * m_fit, \
				int16 * d_in, int16 * q_in, int16 * d_out, int16 * q_out);

//-------------------------------------------------------------------------------------
//						DC MOTOR CURRENT CONTROL FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16   KpiDcMotCurrCloseLoopCtl(CURR_CTL * m_ctl, int16 * m_iq, int16 * m_iqr, int16 * m_uq);
int16   KpiDcIqRefLpf(IDQ_FIT * m_fit, int16 * q_in, int16 * q_out);
int16   KpiSetDcMotHPwmDuty(OVM_SPWM * m_ovm, int16 * m_uq);


//-------------------------------------------------------------------------------------
//							 UQ VOLTAGE FEEDFORWARD COMPENSATION
//-------------------------------------------------------------------------------------
typedef	struct uffd_cmp_prm
{
// voltage feedforward compensation parameter define
    int16	kg_uc;                                                                                                          // gain of voltage feedforward compensation | unit[Q12]
    int16   acc_num;                                                                                                        // maf number for voltage feedforward filt
    int16   uqc_dz_lim;                                                                                                     // uqc dead zone limit parameter

    int32   kuff;                                                                                                           // voltage feedforward coefficient | unit[Q12]
}UFFD_CMP_PRM;

typedef	struct uffd_cmp
{
// voltage feedforward compensation parameter define
    UFFD_CMP_PRM	prm;
// voltage feedforward compensation variable define
    int16   diq_buf[4];                                                                                                     // buffer variable for q axis current maf storage
    int16   iqr_lst;                                                                                                        // the last iq reference
    int16   uffc;                                                                                                           // voltage feedforward compensation variable
    int16   maf_cnt;                                                                                                        // count variable for maf

    int32   acc_diqr;                                                                                                       // delta iq reference accumulate variable
}UFFD_CMP;


int16   KpiInitVolFeedforwardModule(UFFD_CMP * m_ucp, PMSM_PARAMS * m_pmsm, int16 n_axis);                                  // voltage feedforward compensation module initialization
int16   KpiInitVolFeedforwardVar(UFFD_CMP * m_ucp);                                                                         // voltage feedforward compensation module variable initialization
int16   KpiVoltFeedforwardComp(UFFD_CMP * m_ucp, int16 * iqr, int16 * uffc);                                                // voltage feedforward compensation



#endif


///////////////////////////////////////// no more ////////////////////////////////////////
