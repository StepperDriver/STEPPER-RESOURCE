//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system motor state predictive estimator				//
//	file				:	StatePredictEst.h											//
//	Description			:	use for SERVO system motor state predictive estimator	    //
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2016/11/23	|	googoltech		|		2018 - 2025			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__STATEPREDICTEST_H__
#define		__STATEPREDICTEST_H__


//-------------------------------------------------------------------------------------
//					   	disturbance observer module mask option 
//-------------------------------------------------------------------------------------
typedef struct	dob_mask_bits
{
    Uint16		EN          : 1;                                                                // 0/enable disturbance observer work, 1/disable disturbance observer work
    Uint16		AOD         : 1;                                                                // 0/disturbance feedback, 1/acceleration feedback
    Uint16		GRA         : 1;                                                                // Gravity compensation select bit, 0/no use gravity compensation, 1/ use gravity compensation
    Uint16      FRCF        : 1;                                                                // adaptive Friction force compensation select bit, 0/no use adaptive friction force compensation, 1/use friction force compensation

    Uint16      DOBE        : 1;                                                                // disturbance compensation enable bit, 0/disable disturbance compensation
    Uint16      CFRE        : 1;                                                                // coulomb friction compensation enable bit, 0/disable, 1/enable
    Uint16      VFRE        : 1;                                                                // viscous friction compensation enable bit
    Uint16      NOLC        : 1;                                                                // nonlinear characteristic compensation

    Uint16      FIXFC       : 1;                                                                // consider the situation of planning for pause
    Uint16      PDSTOP      : 1;                                                                // pcmd was stopped | 1/TRUE, 0/FALSE

    Uint16		rsvd        : 6;                                                                // rsvd
}DOB_MASK_BITS;


typedef	union
{
	Uint16					all;
	DOB_MASK_BITS			bit; 
}tDobMaskFlag;


//-------------------------------------------------------------------------------------
//							DISTURBANCE OBSERVER PARAMETER DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	dst_obs_prm
{
// parameter define for disturbance observer design
	tDobMaskFlag	mask_flag;																// disturbance observer mask flag variable
	int32			ts;																		// disturbance observer sample time[0.01us]
	int16			fn;																		// disturbance observer loop bandwidth | unit[Hz]
	Uint16			ti;																		// PI controller integral constant | unit[0.01ms]	

	int32			k_spd_to_wm;															// transform coefficient from calibration velocity value to Angular velocity | (rad/s)[Q13]
	int32			Kiq_to_tq;																// conversion coefficient from current to observer torque | N.m[Q13]
	int32			Ktq_to_iq;																// conversion coefficient from observer torque to current | N.m[Q13]

	int32			kv;																		// proportional constant
	int32			ki;																		// integral constant

	int32			kim;																	// rigid model integral constant
	
	int32			alpha;																	// proportional portion extraction coefficient | unit[Q20]	
	int32			kg;																		// disturbance current compensate gain coefficient | unit[Q20]
// actual limit parameter
	int32			wo_ulim;																// P control output upper limit
	int32			wo_llim;																// P control output lower limit
	int32			wi_ulim;																// I control integral output upper limit
	int32			wi_llim;																// I control integral output lower limit	
// parameter define for change gain in real time
    int32			iqr_gra;                                                                // gravity compensation set value | unit[15000/Imax]
    int32			iqgr_rmp_step;															// gravity compensation current ramp delta value | unit[15000/Imax]
// friction compensation  parameter define
    int16           clb_frc;                                                                // coulomb friction force
    int16           clbf_rmp_step;                                                          // the ramp step force of coulomb friction

    int16           k_lpf_clbf;                                                             // low pass filter coefficient of coulomb friction | unit[Q15]
    int32           kvel_to_visfrc;                                                         // converse coefficient from velocity to viscous friction force | unit[Q24]
// spd cmd zero duration times limit
    int16           zero_spdr_tim;                                                          // zero speed command duration times | unit[scan(pos loop)]
//
}DST_OBS_PRM;



//-------------------------------------------------------------------------------------
//				DISTURBANCE OBSERVER IN CLOSED FORM  (BASE ON VELOCITY)
//-------------------------------------------------------------------------------------
typedef		struct	dst_obs
{
// parameter define for disturbance observer design
	DST_OBS_PRM		prm;
// variable define for disturbance observer design
	int32			tqr;																	// motor torque reference output | unit[Q13]
	
	int32			tdr;																	// disturbance observer loop output torque | unit[Q13]
	int32			tdr_est;																// disturbance estimate value | unit[Q13]

	int32			wm;																		// current motor speed feedback | unit[Q13]
	int32			wm_est;																	// current motor speed estimate	| unit[Q13]
	int32			wm_err;																	// disturbance observer loop error

	int32			xwkp;																	// proportional output
	int32			xwki;																	// integral output
	
	int32			iw[2];																	// disturbance observer PI compensator integral accumulate variable
	int32			it[2];																	// disturbance observer torque integral accumulate variable
	
    int32			iqrg_cmp;																// gravity compensation value iqrg | unit[Imax/15000]
	int16			iq_td;																	// equivalent q axis current of disturbance torque

    int32           spdr_lst;                                                               // the lst spd reference for friction compensation
    int32           spdr;                                                                   // the current speed reference for friction compensation
// reserve variable define
    int16           clbf_rmp_out;                                                           // ramp output of coulomb friction force
    int16           clbf_lpf_out;                                                           // coulomb friction force after low pass filter output

    int16           visf_out;                                                               // viscous friction output
    int16           nolf_out;                                                               // nonlinear force compensation
	int16			clbf_tmp;	

    int16           slope_ramp_clbf;                                                        // the slope of friction compensation
    int32           spdr_lst_sec;                                                           // the sedond last speed reference

    int16           zero_spd_cnt;                                                           // count variable for zero speed judgment
// disturbance observer function pointer declare
	int16		(* pfInitDistObserverModule)(struct dst_obs * m_dob, \
										void * v_obj, int16 n_axis);						// point to disturbance observer module initialization function
	int16		(* pfInitDistObserverVar)(struct dst_obs * m_dob);							// point to disturbance observer module variable initialization function
	int16		(* pfServoDistObserve)(struct dst_obs * m_dob, int16 * m_iqr, \
                                                int32 * m_spd, int32 * m_spdr);				// point to disturbance observe initialization function
}DST_OBS;

//-------------------------------------------------------------------------------------
//						DISTURBANCE OBSERVER FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16		KpiInitDistObserverModule(DST_OBS * m_dob, void * v_obj, int16 n_axis);			// disturbance observer module initialization function
int16		KpiInitDistObserverVar(DST_OBS * m_dob);										// disturbance observer module variable initialization function
int16		KpiServoDistObserve(DST_OBS * m_dob, int16 * m_iqr, \
                                        int32 * m_spd, int32 * m_spdr);                     // disturbance observe initialization function

int16       KpiServoFricAndGraForceComp(DST_OBS *m_dob, int32 *m_spdr, int16 *m_iqcp);     // friction and gravy force compensation function

//-------------------------------------------------------------------------------------
//					   	velocity observer module mask option 
//-------------------------------------------------------------------------------------
typedef struct	vob_mask_bits
{
    Uint16		EN          : 1;																// 0/enable velocity observer work, 1/disable velocity observer work
    Uint16      SEL         : 1;                                                                // speed feedback handle select | 0/low pass filter,1/velocity observer
    Uint16      OPENVCL     : 1;                                                                // open velocity control loop | 1/enable, 0/disable
    Uint16		rsvd        : 13;																// rsvd
}VOB_MASK_BITS;


typedef	union
{
	Uint16					all;
	VOB_MASK_BITS			bit; 
}tVobMaskFlag;


//-------------------------------------------------------------------------------------
//							VELOCITY OBSERVER PARAMETER DEFINE
//-------------------------------------------------------------------------------------
typedef		struct	vel_obs_prm
{
// parameter define for velocity observer design
    tVobMaskFlag	mask_flag;																// velocity observer mask flag variable
	int32			ts;																		// velocity observer sample time[0.01us]
	int16			fn;																		// velocity observer loop bandwidth | unit[Hz]
	int32			tau;																	// velocity sensor delay constant | unit[us]

	int32			k_spd_to_wm;															// transform coefficient from calibration velocity value to Angular velocity | (rad/s)[Q13]
	int32			k_wm_to_spd;															// transform coefficient form angular velocity to calibration velocity

	int32			Kiq_to_aq;																// conversion coefficient from current to observer accelerate | rad/s^2[Q13]

	int32			k1;																		// differential constant
	int32			k2;																		// proportional constant
	int32			k3;																		// integral constant

	int32			kim;																	// rigid model integral constant
	int32			kf;																		// velocity sensor low pass filter constant
// actual limit parameter
	int32			wo_ulim;																// P control output upper limit
	int32			wo_llim;																// P control output lower limit
	int32			wi_ulim;																// I control integral output upper limit
	int32			wi_llim;																// I control integral output lower limit	
}VEL_OBS_PRM;


//-------------------------------------------------------------------------------------
//							VELOCITY OBSERVER IN CLOSED FORM  
//-------------------------------------------------------------------------------------
typedef		struct	vel_obs
{
// parameter define for velocity observer design
	VEL_OBS_PRM		prm;
// variable define for velocity observer design
	int32			aqr;																	// motor accelerate reference output | unit[Q13]
	int32			adr;																	// velocity observer loop output accelerate reference | unit[Q13]

	int32			wm_sens;																// motor speed sensor measure value | unit[Q13]
	int32			wm_sens_est;															// motor speed sensor measure estimate value | unit[Q13]
	int32			wm_err;																	// motor speed estimate error

	int32			wm_est;																	// motor angular velocity estimate	value | unit[Q13]
	int32			spd_est;																// motor speed estimate	value | unit[Nos/2^24]

	int32			xwkd;																	// differential output
	int32			xwkp;																	// proportional output
	int32			xwki;																	// integral output

	int32			iw[2];																	// velocity observer PI compensator integral accumulate variable
	int32			it[2];																	// velocity observer torque integral accumulate variable
// velocity observer function pointer declare
}VEL_OBS;


//-------------------------------------------------------------------------------------
//						VELOCITY OBSERVER FUNCTION DECLARE
//-------------------------------------------------------------------------------------
int16		KpiInitVelObserverModule(VEL_OBS * m_vob, void * v_obj, int16 n_axis);			// velocity observer module initialization function
int16		KpinitVelObserverVar(VEL_OBS * m_vob);											// velocity observer module variable initialization function
int16		KpiServoVelObserve(VEL_OBS * m_vob, int16 * m_iqr, int32 * m_spd);              // velocity observe initialization function







#endif
//////////////////////////////////////////////// no more //////////////////////////////////////////////////
