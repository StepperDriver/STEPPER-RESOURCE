//=========================================================================================================
// project		:	injector system motor parameter manage
// File			:	MotorParams.c
// discription	:	use in servo system 
//	
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g		
// date			:	2013/01/17
// copyright(C)	:	googoltech	(2014-2017)	
//=========================================================================================================
#include	"DspCpu.h"
#include        "PrmMacroDef.h"
#include	"VirFloatMath.h"
#include	"HalResource.h"

#include	"MotorParams.h"

//*********************************************************************************************************
//*                                   PMSM PARAMETER INITIALIZATION
//*
//* Description: This function is used to initialize pmsm motor parameter in servo system
//*              
//*
//* Arguments  : m_pmsm		is a pointer to servo system pmsm parameter object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	HalInitPmsmMotParams(PMSM_PARAMS * m_pmsm, int16 n_axis)
{
	int32	ltmp, ltmp2;
	Uint16	utmp;
	Uint32	lutmp;
//---------------------------------------------------------------------------------------------------------
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_IRAT_1, &utmp);
		m_pmsm->Irat_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_IMAX_1, &utmp);
		m_pmsm->Imax_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_SCT_1, &utmp);
		m_pmsm->Sct_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_SRAT_1, &utmp);
		m_pmsm->Srat_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_NOS_1, &utmp);
		m_pmsm->Nos_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_TQR_1, &utmp);
		m_pmsm->Tqr_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_PPN_1, &utmp);
		m_pmsm->PPN_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_VMAX_1, &utmp);
		m_pmsm->Vmax_1			=	IQSatLimit(utmp, 1000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_PHIM_1, &utmp);
		m_pmsm->PHIm_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_LDM_1, &utmp);
        m_pmsm->Ldm_1			=	IQSatLimit(utmp, 65000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_LQM_1, &utmp);
        m_pmsm->Lqm_1			=	IQSatLimit(utmp, 65000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_RM_1, &utmp);
        m_pmsm->Rm_1			=	IQSatLimit(utmp, 65000, 1);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_MOT_JM_1, &lutmp);
		m_pmsm->Jm_1			=	IQSatLimit(lutmp, 0x70000000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_JRAT_1, &utmp);
		m_pmsm->Jrat_1			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_FM_1, &utmp);
		m_pmsm->Fm_1			=	IQSatLimit(utmp, 32767, 1);

//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_TS, &utmp);
        utmp                    =	IQSatLimit(utmp, 32767, 1);
        if ((utmp == 3125) || (utmp == 2500)|| (utmp == 12500))
        {
            m_pmsm->TS          =   utmp;
        }
        else
        {
            m_pmsm->TS          =   6250;
        }
//---------------------------------------------------------------------------------------------------------
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_DT, &utmp);
		m_pmsm->DT				=	IQSatLimit(utmp, 32767, 1);

                SclFramInit_Read16(n_axis, PRM_STATION_MOTOR_TYPE, &utmp);
                m_pmsm->mot_type        =   IQSatLimit(utmp, 10, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_LIR, &utmp);
        m_pmsm->Llr             =   IQSatLimit(utmp, 65000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_MOT_RR, &utmp);
        m_pmsm->Rr              =   IQSatLimit(utmp, 65000, 1);
	}
	else
	{
		m_pmsm->Irat_1			=	10;
		m_pmsm->Imax_1			=	50;

		m_pmsm->Sct_1			=	1500;
		m_pmsm->Srat_1			=	200;
		m_pmsm->Nos_1			=	3000;

		m_pmsm->Tqr_1			=	13;
		m_pmsm->PPN_1			=	3;

		m_pmsm->Vmax_1			=	12;
		m_pmsm->PHIm_1			=	200;													// EMF constant [0.1mV/r/min]

		m_pmsm->Ldm_1			=	300;
		m_pmsm->Lqm_1			=	300;
		m_pmsm->Rm_1			=	3500;

		m_pmsm->Jm_1			=	6;
		m_pmsm->Jrat_1			=	0;
		m_pmsm->Fm_1			=	1000;
//--------------------------------------------------------------------------------------------------------
		m_pmsm->TS				=	3125;													// 31.25us / unit [0.01us]
		m_pmsm->DT				=	3000;													// 3us / unit [1ns]

                m_pmsm->Llr             =   10;
                m_pmsm->Rr              =   500;
	}


	m_pmsm->Kti				=	IQmpy(m_pmsm->PHIm_1, IQ20(0.0014324),10);					// Q10 = (Q0*Q20)>>10
//--------------------------------------------------------------------------------------------------------
//							 PHIc	=	(3.2768 * Nos * PHIm) / Vmax
//--------------------------------------------------------------------------------------------------------
	ltmp					=	IQmpy(m_pmsm->Nos_1, IQ11(3.2768), 11);
	m_pmsm->PHIc			=	(ltmp * (int32)(m_pmsm->PHIm_1))/(int32)(m_pmsm->Vmax_1);
//--------------------------------------------------------------------------------------------------------
//										  Nos * Lqm * Imax 
//							 LQc	=	--------------------
//										  133.414 * Vmax
//--------------------------------------------------------------------------------------------------------
//										  Nos * Ldm * Imax 
//							 LDc	=	--------------------
//										  133.414 * Vmax
//--------------------------------------------------------------------------------------------------------
	ltmp2					=	IQmpy(m_pmsm->Nos_1, m_pmsm->Imax_1, 3);					// Q3
	ltmp					=	IQmpy(m_pmsm->Vmax_1, IQ6(133.414), 9);						// Q3

	m_pmsm->LQc				=	(ltmp2 * m_pmsm->Lqm_1) / ltmp;								// QO = Q3/Q3
	m_pmsm->LDc				=	(ltmp2 * m_pmsm->Ldm_1) / ltmp;
//--------------------------------------------------------------------------------------------------------
//										  3.579 * Rm * Imax 
//							 Rc		=	--------------------
//												Vmax
//--------------------------------------------------------------------------------------------------------
	m_pmsm->Rc				=	(IQmpy(m_pmsm->Imax_1, IQ11(3.579), 11) * m_pmsm->Rm_1) / m_pmsm->Vmax_1 ;
//--------------------------------------------------------------------------------------------------------
	m_pmsm->pfInitPmsmMotParams		=	HalInitPmsmMotParams;
	m_pmsm->pfInitPmsmMotVar		=	HalInitPmsmMotVar;

	return TRUE;	
}					// pmsm motor parameter initialize 

//*********************************************************************************************************
//*                                   PMSM VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize pmsm motor variable in servo system
//*              
//*
//* Arguments  : m_pmsm		is a pointer to servo system pmsm variable object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	HalInitPmsmMotVar(PMSM_PARAMS * m_pmsm)						
{
	int32	ltmp, ltmp2;
//--------------------------------------------------------------------------------------------------------
//							 PHIc	=	(3.2768 * Nos * PHIm) / Vmax
//--------------------------------------------------------------------------------------------------------
	ltmp					=	IQmpy(m_pmsm->Nos_1, IQ11(3.2768), 11);
	m_pmsm->PHIc			=	(ltmp * (int32)(m_pmsm->PHIm_1))/(int32)(m_pmsm->Vmax_1);
//--------------------------------------------------------------------------------------------------------
//										  Nos * Lqm * Imax 
//							 LQc	=	--------------------
//										  133.414 * Vmax
//--------------------------------------------------------------------------------------------------------
//										  Nos * Ldm * Imax 
//							 LDc	=	--------------------
//										  133.414 * Vmax
//--------------------------------------------------------------------------------------------------------
	ltmp2					=	IQmpy(m_pmsm->Nos_1, m_pmsm->Imax_1, 3);					// Q3
	ltmp					=	IQmpy(m_pmsm->Vmax_1, IQ6(133.414), 9);						// Q3

	m_pmsm->LQc				=	(ltmp2 * m_pmsm->Lqm_1) / ltmp;								// QO = Q3/Q3
	m_pmsm->LDc				=	(ltmp2 * m_pmsm->Ldm_1) / ltmp;
//--------------------------------------------------------------------------------------------------------
//										  3.579 * Rm * Imax 
//							 Rc		=	--------------------
//												Vmax
//--------------------------------------------------------------------------------------------------------
	m_pmsm->Rc				=	(IQmpy(m_pmsm->Imax_1, IQ11(3.579), 11) * m_pmsm->Rm_1) / m_pmsm->Vmax_1 ;

	return	TRUE;
}


////////////////////////////////////////////////// no more ///////////////////////////////////////////////////
