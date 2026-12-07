#ifndef __CUR_MOTOR_PARAMS_H
#define __CUR_MOTOR_PARAMS_H

#include "std_servolib.h"
#include "misc_config.h"

#ifdef __plusplus
extern "C" {
#endif // DEBUG



/*---------------[ac machinery structure]---------------*/

/*
*@brief :the parameters of AC machinery structure
*/
typedef struct motor_params
{

//motor motor base parameters
    uint16_t    Irat;           // continued phase current rated value | unit[0.1A]
    uint16_t    Imax;           // instantaneous maximum current of driver system | unit[0.1A]

	uint16_t	Sct;			// continued speed rated value |  unit[RPM]
	uint16_t	Srat;		    // over speed detection level  |  unit[%]
	uint16_t	Nos;			// over speed unit(max speed)  |  unit[RPM]

	uint16_t	Tqr;			// motor rated torque | unit[0.1 N.m]
	uint16_t	PPN;			// motor pole pair numbers
    uint16_t    PPD;            // motor pole Dis | unit[mm] 
// pmsm motor driver system unit parameter
	/*U_line-line * sqrt(2) / sqrt(3)*/
	uint16_t	Vmax;		    // maximum voltage of driver system Vmax [1V]
	uint16_t	PHIm;		    // EMF constant | unit[0.1mV/r/min]
	uint16_t	Kti;			// Torque coefficient | unit[Q10]

// motor winding parameter
	uint16_t	Ldm;			// motor d axis reactive resistance [0.01mH]
	uint16_t	Lqm;			// motor q axis reactive resistance [0.01mH]
	uint16_t	Rm;			    // motor rotate winding resistance [1 m ohm]

	uint16_t	Jrat;			// Inertia ratio 100 * ((Jtotal - Jmot)/Jmot) | unit[%]
    uint16_t	Fm;				// friction coefficient of motor | unit[0.01mA/(rad/s)]
	uint32_t	Jm;			    // rotary inertia of motor | unit[10^-6 kg.m^2]	
    

// motor digital control system parameter 
	uint32_t	TS;				// digital control sample periods / unit[ns]
	uint16_t	DT;				// PWM driver dead time / unit[1ns]

// motor type
    uint16_t    Mtype;          //motor type
    uint16_t    Sct_liner;      // continued speed rated value |  unit[mm/s]
    uint16_t    Nos_liner;      // over speed unit(max speed)  |  unit[mm/s]
    uint32_t    Mass;           // motor mass | unit[0.1kg]
    uint16_t	PHIm_liner;		// EMF constant | unit[0.1mV/mm/s]

#if (SERVO_AC_MACHINE_TYPE == IM)

// parameter delcare for IM motor
    uint16_t  Llr;              // the leakage inductance of rotor with IM | unit [0.01mH]
    uint16_t  Rr;               // the rotor resistance | unit [1m ohm]

#endif

// motor variable define
	uint32_t	PHIc;			// Decoupling compensation EMF constant[Q15]
	uint32_t	LDc;			// Decoupling compensation LD constant [Q40]
	uint32_t	LQc;	        // Decoupling compensation LQ constant [Q40]
	uint32_t	Rc;				// Decoupling compensation R constant  [Q15]
	uint32_t    LDt;            //Decoupling compensation LD di/dt constant  [Q9]
	uint32_t    LQt;            //Decoupling compensation LD di/dt constant  [Q9]


//ac machine operation function
    struct
    {

        int16_t (*fp_motor_params_init)(struct motor_params *m_mot ,\
                                        int16_t m_axis);// pmsm motor parameter initialize
        
        int16_t (*fp_motor_var_init)(struct motor_params *m_mot);// pmsm motor parameter initialize

    }func;

}motor_params_t;




/*---------------[ac machinery function declare]---------------*/

// pmsm motor parameter initialize 
int16_t motor_params_init(motor_params_t *m_mot ,int16_t m_axis);

// pmsm motor variable initialize 
int16_t motor_var_init(motor_params_t *m_mot);




#ifdef __plusplus
}
#endif // DEBUG


#endif // !__CUR_MOTOR_PARAMS_H