//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system feedback value measure							//
//	file				:	HalResource.h												//
//	Description			:	use for SERVO system Hardware resource definition			//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2014/08/22	|	googoltech		|		2015 - 2020			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////
#ifndef	__HALRESOURCE_H__
#define	__HALRESOURCE_H__

// mode select in servo parameter initialization  | ENABLE\from FLASH, DISABLE\from software inside 
#define		SEV_PRM_FROM_EX_MEM_EN			ENABLE								// enable flag for servo system parameter initialize from external memory 

// servo run platform select | DSP or PC 
#define		SEV_PC_SIM		1
#define		SEV_DSP_RUN		2

#define		SEV_CURRENT_RUN_MODE			SEV_DSP_RUN



#if (SEV_CURRENT_RUN_MODE == SEV_DSP_RUN)

    #include	"HalHardResRZT2M.h"
	#include	"spiFramOpt.h"
#else
//-------------------------------------------------------------------------------------------
//                                   PC SIMULATE RESOURCE
//-------------------------------------------------------------------------------------------
	#include "VirHardRes.h"

//-------------------------------------------------------------------------------------------
//int16			HalGetAlarmIOInf(Uint16 * m_inf);								// include in BSP application procedure
// int16		HalGetCurrFbValue(int16 * ia, int16 * ib, int16 * ic);			// include in BSP application procedure
// int16		HalGetAdcMeasValue(int16 * padc);								// include in BSP application procedure (padc/a pointer to adc data array)
// int16		HalGetRotatePosValue(Uint16 * ppulse);							// include in BSP application procedure (pcode/a pointer to encoder data array)
// int16		HalGetRotateSpeedValue(int16 * pvel);							// include in BSP application procedure (pvel/a pointer to 	rotate speed value)	
//-------------------------------------------------------------------------------------------
// int16		HalSetThreePhasePwmDuty(Uint16 * da, Uint16 * db, Uint16 * dc);	// include in BSP application procedure (set three PWM duty)
// int16		HalEnableThreePhasePwm(void);									// include in BSP application procedure (PWM initialize set)	
// int16		HalDisableThreePhasePwm(void);									// include in BSP application procedure (disable three phase pwm output)									
// int16		HalEnableBrakePwmOutput(void);									// include in BSP application procedure (enable brake pwm output)
// int16		HalDisableBrakePwmOutput(void);									// include in BSP application procedure (disable Brake pwm output)
// int16		HalEnableOcPwmOutput(Uint16 * dt);								// include in BSP application procedure (enable over current protect pwm output)		
// int16		HalDisableOcPwmOutput(void);									// include in BSP application procedure (disable over current protect pwm output)
// int16		HalEnableRelayOutput(void);										// include in BSP application procedure (enable relay output)
// int16		HalDisableRelayOutput(void);									// include in BSP application procedure (disable relay output)
// int16		HalEnableFanOutput(void);										// include in BSP application procedure (enable fan output)
// int16		HalDisableFanOutput(void);										// include in BSP application procedure (disable fan output)		


#endif



#endif


///////////////////////////////////////// no more ////////////////////////////////////////
