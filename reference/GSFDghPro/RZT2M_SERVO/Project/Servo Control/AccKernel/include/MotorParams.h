//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system motor parameter manage							//
//	file				:	MotorParams.h												//
//	Description			:	use for SERVO system motor parameter manage					//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2013/01/17	|	googoltech		|		2014 - 2017			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__MOTORPARAMS_H__
#define		__MOTORPARAMS_H__

//-------------------------------------------------------------------------------------
//									PMSM STRUCT
//-------------------------------------------------------------------------------------
typedef		struct	pmsm_params
{
// pmsm motor base parameter
	Uint16	Irat_1 ;													// continued phase current rated value | unit[0.1A]
	Uint16	Imax_1;														// instantaneous maximum current of driver system | unit[0.1A]

	Uint16	Sct_1;														// continued speed rated value |  unit[RPM]
	Uint16	Srat_1;														// over speed detection level |  unit[%]
	Uint16	Nos_1;														// over speed unit(max speed) | unit[RPM]

	Uint16	Tqr_1;														// motor rated torque | unit[0.1 N.m]
	Uint16	PPN_1;														// motor pole pair numbers
// pmsm motor driver system unit parameter
	Uint16	Vmax_1;														// maximum voltage of driver system Vmax [1V]
	Uint16	PHIm_1;														// EMF constant | unit[0.1mV/r/min]
	Uint16	Kti;														// Torque coefficient | unit[Q10]
// motor winding parameter
	Uint16	Ldm_1;														// motor d axis reactive resistance [0.01mH]
	Uint16	Lqm_1;														// motor q axis reactive resistance [0.01mH]
	Uint16	Rm_1;														// motor rotate winding resistance [1 m ohm]

	Uint32	Jm_1;														// rotary inertia of motor | unit[10^-6 kg.m^2]
	Uint16	Jrat_1;														// Inertia ratio 100 * ((Jtotal - Jmot)/Jmot) | unit[%]
    Uint16	Fm_1;														// friction coefficient of motor | unit[0.01mA/(rad/s)]

    Uint16  mot_type;                                                   // motor type parameter define|0/pmsm,1/pmlm,2/DC motor
// parameter delcare for IM motor
    Uint16  Llr;                                                        // the leakage inductance of rotor with IM | unit [0.01mH]
    Uint16  Rr;                                                         // the rotor resistance | unit [1m ohm]
// motor variable define
	int32	PHIc;														// Decoupling compensation EMF constant
	int32	LDc;														// Decoupling compensation LD constant
	int32	LQc;														// Decoupling compensation LQ constant
	int32	Rc;															// Decoupling compensation R constant
// motor digital control system parameter 
	Uint16	TS;															// digital control sample periods / unit[0.01us]
	Uint16	DT;															// PWM driver dead time / unit[1ns]
// pmsm motor function pointer driver 
	int16	(* pfInitPmsmMotParams)(struct pmsm_params * m_pmsm, \
									int16 n_axis);						// pmsm motor parameter initialize
	int16	(* pfInitPmsmMotVar)(struct pmsm_params * m_pmsm);			// pmsm motor variable initialize
}PMSM_PARAMS;


//-------------------------------------------------------------------------------------
//								MOTOR FUNCITON DECALRE
//-------------------------------------------------------------------------------------
int16	HalInitPmsmMotParams(PMSM_PARAMS * m_pmsm, int16 n_axis);		// pmsm motor parameter initialize 
int16	HalInitPmsmMotVar(PMSM_PARAMS * m_pmsm);						// pmsm motor variable initialize 



#endif


////////////////////////////////////////////////// no more ///////////////////////////////////////////////////
