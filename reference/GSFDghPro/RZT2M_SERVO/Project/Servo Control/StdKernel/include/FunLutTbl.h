//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Function look up table										//
//	file				:	FunLutTbl.h													//
//	Description			:	use for SERVO system funciton value loop up					//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2013/01/01	|	googoltech		|		2014 - 2017			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef		__FUNLUTTBL_H__
#define		__FUNLUTTBL_H__

#define		SINT_LTH		1024								// total length of sin table
#define		SQRT_LTH		256									// total length of sqrt table
#define		ATAN_LTH		257									// total length of atan table
#define		TAN_LTH			1025								// total length of tan table

extern		const int16		SIN_TBL[SINT_LTH];					// SIN table declare
extern		const Uint16	SQR_TBL[SQRT_LTH];					// SQRT table declare
extern		const Uint16	ATAN_TBL[ATAN_LTH];					// ATAN table declare
extern		const Uint16	TAN_TBL[TAN_LTH];					// TAN table declare


#endif


///////////////////////////////////////// no more ////////////////////////////////////////
