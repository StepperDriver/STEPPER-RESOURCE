//=========================================================================================================
// project		:	servo system ADC measuring and PWM output
// File			:	HalMeasDrive.c
// discription	:	use in servo system ADC measuring and PWM output
//
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g
// date			:	2014/8/26
// copyright(C)	:	googoltech	(2015-2020)
//=========================================================================================================
#include	"DspCpu.h"
#include	"VirFloatMath.h"
#include	"Kernel.h"
#include	"MotorParams.h"
#include	"HalResource.h"
#include	"SevObjMang.h"
#include	"HalMeasDrive.h"


//*********************************************************************************************************
//*                                    GROBAL VARIABLE PROTOTYPES
//*********************************************************************************************************



//*********************************************************************************************************
//*                                          ADC   INITIALIZATION
//*
//* Description: This function is used to initialize ADC sampling&processing module in servo system
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	HalInitAdcMeas(ADC_MEAS *m_adc, int16 n_axis)
{
	Uint16	utmp;
    int32	ltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KIA, &utmp);
		m_adc->prm.kia					=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KIB, &utmp);
		m_adc->prm.kib					=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KIC, &utmp);
		m_adc->prm.kic					=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_IA_OFST, &utmp);
		m_adc->prm.ia_ofst				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_IB_OFST, &utmp);
		m_adc->prm.ib_ofst				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_IC_OFST, &utmp);
		m_adc->prm.ic_ofst				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_ISAMP_PHA_SEL, &utmp);
		m_adc->prm.isamp_pha_sel		=		(tSelSampCurr)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KVDC, &utmp);
		m_adc->prm.kvdc					=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KV_UV, &utmp);
		m_adc->prm.kv_uv				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KV_VW, &utmp);
		m_adc->prm.kv_vw				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_VDC_OFST, &utmp);
		m_adc->prm.vdc_ofst				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_VUV_OFST, &utmp);
		m_adc->prm.vuv_ofst				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_VVW_OFST, &utmp);
		m_adc->prm.vvw_ofst				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KPRE, &utmp);
		m_adc->prm.kpre					=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_PRE_OFST, &utmp);
		m_adc->prm.pre_ofst				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KLPF_PRE_FB, &utmp);
		m_adc->prm.klpf_pre_fb			=		IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KT_RTF, &utmp);
		m_adc->prm.kt_rtf				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KT_IGBT, &utmp);
		m_adc->prm.kt_igbt				=		(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_T_RTF_OFST, &utmp);
		m_adc->prm.t_rtf_ofst				=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_T_IGBT_OFST, &utmp);
		m_adc->prm.t_igbt_ofst				=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KT_MOT, &utmp);
		m_adc->prm.kt_mot					=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_T_MOT_OFST, &utmp);
		m_adc->prm.t_mot_ofst				=	(int16)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KIA_ADJ, &utmp);
        m_adc->prm.kia_adj                  =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KIB_ADJ, &utmp);
        m_adc->prm.kib_adj                  =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KIC_ADJ, &utmp);
        m_adc->prm.kic_adj                  =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_CFG_OPT_ALL, &utmp);
        m_adc->prm.cfg_opt.all              =   utmp;

        if (m_adc->prm.cfg_opt.bit.cadj     ==  6)
        {
            ltmp                            =   IQmpy(m_adc->prm.kia, m_adc->prm.kia_adj, 12);
            m_adc->prm.kia                  =   IQSatLimit(ltmp, 32767, 0);

            ltmp                            =   IQmpy(m_adc->prm.kib, m_adc->prm.kib_adj, 12);
            m_adc->prm.kib                  =   IQSatLimit(ltmp, 32767, 0);

            ltmp                            =   IQmpy(m_adc->prm.kic, m_adc->prm.kic_adj, 12);
            m_adc->prm.kic                  =   IQSatLimit(ltmp, 32767, 0);
        }

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KLPF_TEMPR, &utmp);
        m_adc->prm.klpf_tempr               =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_KT_HW_ENV, &utmp);
        m_adc->prm.kt_hw_env                =   (int16)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_T_HW_ENV_OFST, &utmp);
        m_adc->prm.t_hw_env_ofst            =   (int16)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_ADC_PRM_ADC_IN_SEL, &utmp);
        m_adc->prm.adc_in_sel.all           =   utmp;
//---------------------------------------------------------------------------------------------------------
	}
	else
	{
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//                      0.008(ohm)       125^3
//		IW = (-----------   * ----------- * 2^15) * IS  = Ksinc * IS
//	                0.32 (volt)     2^21
//---------------------------------------------------------------------------------------------------------
//		Iabc = (15000 / (Imax/10)) * IS = (150000/Imax) * (1/Ksinc) * IW
//              Kabc = 	(150000/Imax) * (1/Ksinc) = (1610612.736 / Imax) / 2^13
//              Kabc = 12884902/(Imax * R[mohm])
///////////////////////////////////////////////////////////////////////////////////////////////////////////
		m_adc->prm.kia					=		IQ12(1.953125);
		m_adc->prm.kib					=		m_adc->prm.kia;
		m_adc->prm.kic					=		m_adc->prm.kia;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
		m_adc->prm.ia_ofst				=		0;
		m_adc->prm.ib_ofst				=		0;
		m_adc->prm.ic_ofst				=		0;

		m_adc->prm.isamp_pha_sel		=		(tSelSampCurr)(AB_PHS);

		m_adc->prm.kv_uv				=		IQ14(1.0);
		m_adc->prm.kv_vw				=		IQ14(1.0);
		m_adc->prm.kvdc					=		IQ14(0.1557);

		m_adc->prm.vuv_ofst				=		0;
		m_adc->prm.vvw_ofst				=		0;
		m_adc->prm.vdc_ofst				=		0;

		m_adc->prm.pre_ofst				=		0;
		m_adc->prm.kpre					=		IQ13(1.0);
		m_adc->prm.klpf_pre_fb			=		4915;													// 0.1 * 32768

		m_adc->prm.t_igbt_ofst			=		0;
		m_adc->prm.kt_igbt				=		0;

		m_adc->prm.t_rtf_ofst			=		0;
		m_adc->prm.kt_rtf				=		0;

        m_adc->prm.kt_mot				=       0;
        m_adc->prm.t_mot_ofst			=       0;

        m_adc->prm.kia_adj              =       IQ12(1.0);
        m_adc->prm.kib_adj              =       IQ12(1.0);
        m_adc->prm.kic_adj              =       IQ12(1.0);

        m_adc->prm.cfg_opt.all          =       0;
        m_adc->prm.klpf_tempr           =       3276;

        m_adc->prm.kt_hw_env            =       IQ12(1.0);
        m_adc->prm.t_hw_env_ofst        =       0;

        m_adc->prm.adc_in_sel.all       =       0x1000;                                     // limit channel default = ext AI2 (legacy vadc_in2 source)
	}
//---------------------------------------------------------------------------------------------------------
	HalSetAdcInputSel(m_adc->prm.adc_in_sel.all, n_axis);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_adc->ia					=		0;
	m_adc->ib					=		0;
	m_adc->ic					=		0;

	m_adc->ia_in				=		0;
	m_adc->ib_in				=		0;
	m_adc->ic_in				=		0;

	m_adc->curr_adj_flag		=		FALSE;
	m_adc->curr_adj_cnt			=		0;

	m_adc->v_uv					=		0;
	m_adc->v_vw					=		0;
	m_adc->vdc					=		0;

	m_adc->v_uv_in				=		0;
	m_adc->v_vw_in				=		0;
	m_adc->vdc_in				=		0;

	m_adc->pre					=		0;
	m_adc->pre_in				=		0;
	m_adc->pre_adj_flag			=		FALSE;

	m_adc->t_igbt				=		0;
	m_adc->t_igbt_in			=		0;

	m_adc->t_rtf				=		0;
	m_adc->t_rtf_in				=		0;

	m_adc->t_mot				=		0;
	m_adc->t_mot_in				=		0;

	m_adc->s_ia					=		0;
	m_adc->s_ib					=		0;
	m_adc->s_ic					=		0;

	m_adc->s_vdc				=		0;
	m_adc->s_vuv				=		0;
	m_adc->s_vvw				=		0;

	m_adc->s_pre				=		0;
	m_adc->s_tigbt				=		0;
	m_adc->s_trtf				=		0;

    m_adc->pre_fb               =       0;

    m_adc->t_hw_env             =       0;
    m_adc->t_hw_env_in          =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_adc->pfCurrAdOfstAdj		=		HalCurrAdOfstAdj;
	m_adc->pfCurrFbGain			=		HalCurrFbGain;
	m_adc->pfGetCurrFb			=		HalGetCurrFb;
	m_adc->pfVoltAdOfstAdj		=		HalVoltAdOfstAdj;
	m_adc->pfVoltFbGain			=		HalVoltFbGain;
	m_adc->pfGetVoltFb			=		HalGetVoltFb;
	m_adc->pfPressAdOfstAdj		=		HalPressAdOfstAdj;
	m_adc->pfPressFbGain		=		HalPressFbGain;
	m_adc->pfGetPressFb			=		HalGetPressFb;
	m_adc->pfTempAdOfstAdj		=		HalTempAdOfstAdj;
	m_adc->pfTempFbGain			=		HalTempFbGain;
	m_adc->pfGetTempFb			=		HalGetTempFb;

	m_adc->pfInitAdcMeas		=		HalInitAdcMeas;
	m_adc->pfInitAdcMeasVar		=		HalInitAdcMeasVar;

	return	TRUE;
}
//*********************************************************************************************************
//*                                         ADC  VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize ADC sampling&processing module variable in servo system
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	HalInitAdcMeasVar(ADC_MEAS *m_adc)
{
	m_adc->ia					=		0;
	m_adc->ib					=		0;
	m_adc->ic					=		0;

	m_adc->ia_in				=		0;
	m_adc->ib_in				=		0;
	m_adc->ic_in				=		0;

	m_adc->curr_adj_flag		=		FALSE;
	m_adc->curr_adj_cnt			=		0;

	m_adc->v_uv					=		0;
	m_adc->v_vw					=		0;
	m_adc->vdc					=		0;

	m_adc->v_uv_in				=		0;
	m_adc->v_vw_in				=		0;
	m_adc->vdc_in				=		0;

	m_adc->pre					=		0;
	m_adc->pre_in				=		0;
	m_adc->pre_adj_flag			=		FALSE;

	m_adc->t_igbt				=		0;
	m_adc->t_igbt_in			=		0;

	m_adc->t_rtf				=		0;
	m_adc->t_rtf_in				=		0;

	m_adc->t_mot				=		0;
	m_adc->t_mot_in				=		0;

	m_adc->s_ia					=		0;
	m_adc->s_ib					=		0;
	m_adc->s_ic					=		0;

	m_adc->s_vdc				=		0;
	m_adc->s_vuv				=		0;
	m_adc->s_vvw				=		0;

	m_adc->s_pre				=		0;
	m_adc->s_tigbt				=		0;
	m_adc->s_trtf				=		0;

    m_adc->pre_fb               =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}

//*********************************************************************************************************
//*                                           ADC CURRENT MEASURE
//*
//* Description: This function is used to Current measurement and Multiplied by the gain in servo system
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalCurrFbGain(ADC_MEAS *m_adc, int16 n_axis)
{
	int32	ltmp;

	HalGetCurrSensorValue(&m_adc->ia_in, &m_adc->ib_in, &m_adc->ic_in, n_axis);

	if (m_adc->prm.isamp_pha_sel	==	AB_PHS)
	{
		ltmp		=	IQmpy((m_adc->ia_in - m_adc->prm.ia_ofst), m_adc->prm.kia, 12);
		m_adc->ia	=	IQSatLimit(ltmp, 32767, -32767);

		ltmp		=	IQmpy((m_adc->ib_in - m_adc->prm.ib_ofst), m_adc->prm.kib, 12);
		m_adc->ib	=	IQSatLimit(ltmp, 32767, -32767);

		ltmp		=	-m_adc->ia - m_adc->ib;
		ltmp		=	IQSatLimit(ltmp, 32767, -32767);
		m_adc->ic	=	ltmp;
	}
	else if (m_adc->prm.isamp_pha_sel	==	BC_PHS)
	{
		ltmp		=	IQmpy((m_adc->ib_in - m_adc->prm.ib_ofst), m_adc->prm.kib, 12);
		m_adc->ib	=	IQSatLimit(ltmp, 32767, -32767);

		ltmp		=	IQmpy((m_adc->ic_in - m_adc->prm.ic_ofst), m_adc->prm.kic, 12);
		m_adc->ic	=	IQSatLimit(ltmp, 32767, -32767);

		ltmp		=	-m_adc->ib - m_adc->ic;
		ltmp		=	IQSatLimit(ltmp, 32767, -32767);
		m_adc->ia	=	ltmp;
	}
	else
	{
		ltmp		=	IQmpy((m_adc->ia_in - m_adc->prm.ia_ofst), m_adc->prm.kia, 12);
		m_adc->ia	=	IQSatLimit(ltmp, 32767, -32767);

		ltmp		=	IQmpy((m_adc->ic_in - m_adc->prm.ic_ofst), m_adc->prm.kic, 12);
		m_adc->ic	=	IQSatLimit(ltmp, 32767, -32767);

		ltmp		=	-m_adc->ia - m_adc->ic;
		ltmp		=	IQSatLimit(ltmp, 32767, -32767);
		m_adc->ib	=	ltmp;
	}


	return TRUE;
}
//*********************************************************************************************************
//*                                       ADC CURRENT OFFSET ADJUST
//*
//* Description: This function is used to Current measurement offset adjust
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalCurrAdOfstAdj(ADC_MEAS *m_adc, int16 n_axis)
{
    Uint16  utmp;
//--------------------------------------------------------------------------------------------------------
	HalGetCurrSensorValue(&m_adc->ia_in, &m_adc->ib_in, &m_adc->ic_in, n_axis);

	m_adc->s_ia		=	m_adc->s_ia + m_adc->ia_in;
	m_adc->s_ib		=	m_adc->s_ib + m_adc->ib_in;
	m_adc->s_ic		=	m_adc->s_ic + m_adc->ic_in;

	if ((++m_adc->curr_adj_cnt) >= 1024)
	{
		m_adc->prm.ia_ofst		=		(m_adc->s_ia >> 10);
		m_adc->prm.ib_ofst		=		(m_adc->s_ib >> 10);
		m_adc->prm.ic_ofst		=		(m_adc->s_ic >> 10);
//--------------------------------------------------------------------------------------------------------
        utmp                    =       m_adc->prm.ia_ofst;
        SclFram_Write16(n_axis, SEV_OBJ_CUR_ADC_PRM_IA_OFST, &utmp);
        utmp                    =       m_adc->prm.ib_ofst;
        SclFram_Write16(n_axis, SEV_OBJ_CUR_ADC_PRM_IB_OFST, &utmp);
        utmp                    =       m_adc->prm.ic_ofst;
        SclFram_Write16(n_axis, SEV_OBJ_CUR_ADC_PRM_IC_OFST, &utmp);
//--------------------------------------------------------------------------------------------------------
		m_adc->s_ia			=		0;
		m_adc->s_ib			=		0;
		m_adc->s_ic			=		0;
		m_adc->curr_adj_cnt	=		0;
		m_adc->curr_adj_flag	=	TRUE;
	}
	return TRUE;
}
//*********************************************************************************************************
//*                                    GET ADC CURRENT MEASURE VALUE
//*
//* Description: This function is used to Get Current measurement value
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*				 m_ia		is a pointer to output a phase current variable
//*				 m_ib		is a pointer to output b phase current variable
//*				 m_ic		is a pointer to output c phase current variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalGetCurrFb(ADC_MEAS *m_adc, int16 *m_ia, int16 *m_ib, int16 *m_ic)
{
	*m_ia	=	m_adc->ia;
	*m_ib	=	m_adc->ib;
	*m_ic	=	m_adc->ic;
	return TRUE;
}

//*********************************************************************************************************
//*                                    ADC VOLTAGE MEASURE
//*
//* Description: This function is used to Voltage measurement gain multiply
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalVoltFbGain(ADC_MEAS * m_adc, int16 n_axis)
{
    int32   ltmp;
//-------------------------------------------------------------------------------------------------------
    HalGetVoltageSensorValue(&m_adc->vdc_in, &m_adc->t_hw_env_in, &m_adc->v_vw_in, n_axis);

	m_adc->vdc			=	IQmpy((m_adc->vdc_in - m_adc->prm.vdc_ofst), m_adc->prm.kvdc, 14);

    m_adc->t_hw_env     =	32767 - (m_adc->t_hw_env_in - m_adc->prm.t_hw_env_ofst);
//-------------------------------------------------------------------------------------------------------
	HalGetTemperatureSensorValue(&m_adc->t_igbt_in, &m_adc->t_mot_in, n_axis);

	m_adc->t_igbt		=	32767 - (m_adc->t_igbt_in - m_adc->prm.t_igbt_ofst);
//	m_adc->t_rtf		=	m_adc->t_rtf_in - m_adc->prm.t_rtf_ofst;

	if (m_adc->prm.kt_mot == 0)
	{
        ltmp                =	m_adc->t_mot_in - m_adc->prm.t_mot_ofst;
	}
	else
	{
        ltmp        		=	32767 - (m_adc->t_mot_in - m_adc->prm.t_mot_ofst);
	}
//-------------------------------------------------------------------------------------------------------
    ltmp                    =   ltmp - m_adc->t_mot;
    ltmp                    =	m_adc->t_mot + IQmpy(ltmp, m_adc->prm.klpf_tempr, 15);
    m_adc->t_mot            =   ltmp;
//-------------------------------------------------------------------------------------------------------
	return TRUE;
}

//*********************************************************************************************************
//*                                       ADC VOLTAGE OFFSET ADJUST
//*
//* Description: This function is used to voltage measurement offset adjust
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalVoltAdOfstAdj(ADC_MEAS *m_adc, int16 n_axis)
{
	return TRUE;
}

//*********************************************************************************************************
//*                                   GET ADC VOLTAGE MEASURE VALUE
//*
//* Description: This function is used to Get Voltage measurement value
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*				 m_vdc		is a pointer to output bus voltage variable
//*				 m_vuv		is a pointer to output u-v phase voltage variable
//*				 m_vvw		ia a pointer to output v=w phase voltage variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalGetVoltFb(ADC_MEAS *m_adc, int16 *m_vdc, int16 *m_vuv, int16 *m_vvw)
{
	*m_vdc		=	m_adc->vdc;
	*m_vuv		=	m_adc->v_uv;
	*m_vvw		=	m_adc->v_vw;
	return TRUE;
}

//*********************************************************************************************************
//*                                    ADC PRESSURE MEASURE
//*
//* Description: This function is used to pressure measurement gain multiply
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalPressFbGain(ADC_MEAS *m_adc, int16 n_axis)
{
	int32	ltmp, ltmp2;

	HalGetPressureSensorValue(&m_adc->pre_in, n_axis);

	ltmp			=	IQmpy((m_adc->pre_in - m_adc->prm.pre_ofst), m_adc->prm.kpre, 13);

	ltmp2			=	(ltmp - m_adc->pre) * m_adc->prm.klpf_pre_fb;
	ltmp2			=	((ltmp2 >> 14) + 1) >> 1;

	if (ltmp2 == 0)
	{
		m_adc->pre		=	m_adc->pre + ((ltmp - m_adc->pre) > 0) - ((ltmp - m_adc->pre) < 0);
	}
	else
	{
		m_adc->pre		=	m_adc->pre + ltmp2;
	}

    m_adc->pre_fb       =   (int32)(m_adc->pre) << 10;

	return TRUE;
}


//*********************************************************************************************************
//*                                       ADC PRESSURE OFFSET ADJUST
//*
//* Description: This function is used to pressure measurement offset adjust
//*
//*
//* Arguments  : m_adc		is a pointer to servo system measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalPressAdOfstAdj(ADC_MEAS * m_adc, int16 n_axis)
{
	HalGetPressureSensorValue(&m_adc->pre_in, n_axis);

	m_adc->s_pre	=	m_adc->s_pre + m_adc->pre_in;

	if ((++m_adc->pre_adj_cnt) >= 1024)
	{
		m_adc->prm.pre_ofst		=		(m_adc->s_pre >> 10);
		m_adc->s_pre		=		0;

		m_adc->pre_adj_cnt	=		0;
		m_adc->pre_adj_flag	=		TRUE;
	}

	return TRUE;
}

//*********************************************************************************************************
//*                                      PRESSURE VALUE GET
//*
//* Description: This function is used to get current pressure of injector
//*
//*
//* Arguments  : m_adc		is a pointer to servo system ADC object
//*				 m_pre		is a pointer to injector system pressure variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalGetPressFb(ADC_MEAS *m_adc, int16 *m_pre)
{
	*m_pre		=	m_adc->pre;
	return TRUE;
}



int16	HalTempFbGain(ADC_MEAS *m_adc, int16 n_axis){return TRUE;}						// temperature measurement gain multiply
int16	HalTempAdOfstAdj(ADC_MEAS *m_adc, int16 n_axis){return TRUE;}					// temperature measurement offset adjust
int16	HalGetTempFb(ADC_MEAS *m_adc, int16 *m_trtf, int16 *m_tigbt){return TRUE;}		// Get Temperature measurement value


//*********************************************************************************************************
//*                                       RESOLVER INITIALIZATION
//*
//* Description: This function is used to initialize Resolver module in servo system
//*
//*
//* Arguments  : m_RESV		is a pointer to servo system Resolver object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	HalInitResolverMeas(RESV_ENC * m_resv, PMSM_PARAMS * m_pmsm, int16 n_axis)
{
	int16 	i;
	int32	ltmp;
	int64	lltmp;

    Uint16	utmp, enc_type_two_tmp, scan_tims_tmp, utmp2;
    Uint32	lutmp;
    int32	sx, sy, kx, ky;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_RSV_PRM_CODER_TYP_3, &utmp);
		m_resv->prm.coder_typ_3				=	(tEncoderType)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_RSV_PRM_MASK_FLAG_ALL, &utmp);
		m_resv->prm.mask_flag.all			=	utmp;

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_RSV_PRM_SEQ_DIR, &utmp);
		m_resv->prm.seq_dir					=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_RSV_PRM_ACC_NUM, &utmp);
		m_resv->prm.acc_num					=	IQSatLimit(utmp, 8, 1);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_RSV_PRM_KLPF_SPD_FB, &lutmp);
		m_resv->prm.klpf_spd_fb				=	IQSatLimit(lutmp, 0x01000000, 1);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_RSV_PRM_POS_OFST_3, &lutmp);
		m_resv->prm.pos_ofst_3				=	(int32)(lutmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_RSV_PRM_LINE_NUM_3, &lutmp);
		m_resv->prm.line_num_3				=	IQSatLimit(lutmp, 0x70000000, 1);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_RSV_PRM_RLINE_NUM, &lutmp);
        m_resv->prm.rline_num				=	IQSatLimit(lutmp, 0x70000000, 0x80000);

		SclFramInit_Read16(n_axis, PRM_ABS_ENC_CFG_ALL, &utmp);
		m_resv->prm.abs_type.all			=	utmp;

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_RSV_PRM_FAIL_LIM_NUM, &utmp);
		m_resv->prm.fail_lim_num			=	IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC, &lutmp);
        m_resv->prm.line_num_sec            =   IQSatLimit(lutmp, 0x70000000, 1);

        if (m_resv->prm.mask_flag.bit.SENC == TRUE)
        {
            m_resv->prm.line_num_pctl       =       m_resv->prm.line_num_sec;

            lltmp                           =       ((int64)(m_resv->prm.line_num_sec) << 16) / (int64)(m_resv->prm.line_num_3);

            m_resv->prm.kln_fst_to_sec      =       IQSatLimit(lltmp, 0x70000000, 1);
        }
        else
        {
            m_resv->prm.line_num_pctl       =       m_resv->prm.line_num_3;
            m_resv->prm.kln_fst_to_sec      =       65536;
        }

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_RSV_PRM_HALL_SEL, &utmp);
        m_resv->prm.hall_sel				=		utmp;
//*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~
        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_RSV_PRM_ERR_COMP_OFST, &lutmp);
        m_resv->prm.err_comp_ofst_init      =       (int32)(lutmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_RSV_PRM_CFG_OPT_ALL, &utmp);
        m_resv->prm.cfg_opt.all             =       utmp;

        if (m_resv->prm.cfg_opt.bit.CMPOFSTDIR != FALSE)
        {
            SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_POSR_DIR, &utmp);
            utmp                            =   utmp & 0x0001;

            SclFramInit_Read16(n_axis, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL, &utmp2);

            utmp2                           =   (utmp2 & 0x0100) >> 8;
            utmp                            =   utmp ^ utmp2;

            if (utmp != 0)
            {
                m_resv->prm.err_comp_ofst           =       -m_resv->prm.err_comp_ofst_init;
            }
            else
            {
                m_resv->prm.err_comp_ofst           =       m_resv->prm.err_comp_ofst_init;
            }
        }
        else
        {
            m_resv->prm.err_comp_ofst           =       m_resv->prm.err_comp_ofst_init;
        }
//*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~

	}
	else
	{
        m_resv->prm.coder_typ_3             =		ENCOD_INCREMENT;
        m_resv->prm.seq_dir                 =		1;
        m_resv->prm.acc_num                 =		2;
        m_resv->prm.klpf_spd_fb             =		IQ24(0.2);

        m_resv->prm.pos_ofst_3              =		63;

        m_resv->prm.line_num_3              =		20000;
        m_resv->prm.rline_num               =		20000;

        m_resv->prm.abs_type.all            =		0;

        m_resv->prm.fail_lim_num            =		16;

        m_resv->prm.line_num_sec            =       0x20000;

        if (m_resv->prm.mask_flag.bit.SENC == TRUE)
        {
            m_resv->prm.line_num_pctl       =       m_resv->prm.line_num_sec;
        }
        else
        {
            m_resv->prm.line_num_pctl       =       m_resv->prm.line_num_3;
        }

		m_resv->prm.hall_sel				=		1;
        m_resv->prm.err_comp_ofst           =       0;

        m_resv->prm.cfg_opt.all             =       0;
	}

//--------------------------------------------------------------------------------------------------------
//*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~
    if (m_resv->prm.mask_flag.bit.SCAN != 7)
    {
        SclFramInit_Read16(n_axis, PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW, &utmp);
        enc_type_two_tmp                        =       utmp;

        if ((m_resv->prm.abs_type.bit.TYPE == 14) && ((enc_type_two_tmp == ENC_ABS_TYPE_SANKYO_NUM)) || \
            ((m_resv->prm.abs_type.bit.TYPE == 14) && (enc_type_two_tmp == ENC_ABS_TYPE_TSC_TIM2_NUM)))
        {
            scan_tims_tmp                       =       2;
        }
        else
        {
            scan_tims_tmp                       =       1;
        }
//*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~
        if (m_pmsm->TS == 6250)
        {
            if (scan_tims_tmp	==	2)
            {
                m_resv->prm.mask_flag.bit.SCAN      =   2;
            }
            else
            {
                m_resv->prm.mask_flag.bit.SCAN      =   1;
            }
        }
        else if (m_pmsm->TS == 3125)
        {
            if (scan_tims_tmp	==	2)
            {
                m_resv->prm.mask_flag.bit.SCAN      =   4;
            }
            else
            {
                m_resv->prm.mask_flag.bit.SCAN      =   2;
            }
        }
        else if (m_pmsm->TS == 12500)
        {
            m_resv->prm.mask_flag.bit.SCAN          =   1;
        }
        else
        {
            if (scan_tims_tmp	==	2)
            {
                m_resv->prm.mask_flag.bit.SCAN      =   4;
            }
            else
            {
                m_resv->prm.mask_flag.bit.SCAN      =   2;
            }
        }
    }
    else
    {
        m_resv->prm.mask_flag.bit.SCAN          =   1;
    }
//*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~
//--------------------------------------------------------------------------------------------------------
//								     16384 * 60									acc_num * TSE
//			kspd			=	--------------------				TS	=	-------------------
//								 Nos * Line_num * TS							   10^8
//--------------------------------------------------------------------------------------------------------
//								    10^8 * 60 * 16384
//			kspd			=	-------------------------------- * 2^15
//							     Nos * Line_num *(acc_num * TS)
//--------------------------------------------------------------------------------------------------------
	lltmp						=		(int64)(6000000000);										// 60 * 10^8
	lltmp						=		lltmp / (int64)(m_pmsm->Nos_1);

    ltmp                        =       (int32)(m_pmsm->TS) * (int32)(m_resv->prm.mask_flag.bit.SCAN);
    ltmp						=		(int32)(m_resv->prm.acc_num) * ltmp;
	lltmp						=		lltmp << 15;												// Q15
	lltmp						=		lltmp / (int64)(ltmp);

	lltmp						=		lltmp << 14;												// *16384

	lltmp						=		lltmp / (int64)(m_resv->prm.line_num_3);
	m_resv->prm.kspd			=		IQSatLimit(lltmp, 0x7fffffff, 0);							// Q15
//--------------------------------------------------------------------------------------------------------
//*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~
    ltmp                        =       (int32)(m_pmsm->TS) * (int32)(m_resv->prm.mask_flag.bit.SCAN);
    ltmp						=		(int32)(m_resv->prm.acc_num) * ltmp;

    sx                          =       0;
    kx                          =       IQPcalKxmulx(100000000, 60, 16777216, &sx);

    sy                          =       0;
    ky                          =       IQPcalKxmulx(ltmp, m_resv->prm.line_num_3, m_pmsm->Nos_1, &sy);

    m_resv->prm.kaccpos_to_spd  =       IQPcalKxdivx(kx,sx,ky,sy,24);
//*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~
//---------------------------------------------------------------------------------------------------------
//									   65536 * PPN
//			kpos_to_ephi		=	-----------------	* 2^15
//										line_num
//---------------------------------------------------------------------------------------------------------
	lltmp						=		((int64)(32768) << 16) * m_pmsm->PPN_1;							//

    m_resv->prm.kpos_to_ephi	=		(lltmp << 2) / (int64)(m_resv->prm.line_num_3);					//  k = ((65536 * 2^17) * PPN)/line_num  [Q17]
//--------------------------------------------------------------------------------------------------------
//									 spd		Nos
//				phc				= 	------- * ------ * 65536 * PPN * Ts
//									 16384		60
//--------------------------------------------------------------------------------------------------------
//										Nos * Tse * PPN
//				kphc			=	--------------------- * 2^15
//					    1				15 * 100000000
//--------------------------------------------------------------------------------------------------------
	lltmp						=		((int64)(m_pmsm->Nos_1) * (int64)(m_pmsm->TS)) << 15;			// phc = (((spd/16384) * Nos)/60)*65536*PPN*Ts)
	lltmp						=		lltmp * (int64)(m_pmsm->PPN_1);
	lltmp						=		lltmp / (int64)(1500000000);
	m_resv->prm.kphc			=		IQSatLimit(lltmp, 0x7fffffff, 0);								// kphc = ((Nos*Ts)/15)*2^15    [Q15]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//                                      Nos * Line_num * Ts * Scan * 2
//    delta_pos_lim             =     ----------------------------------
//                                                60 * 10^8
//--------------------------------------------------------------------------------------------------------
    ltmp                        =       (int32)(100000000) / (int32)(m_pmsm->TS);
    ltmp                        =       (ltmp * 30) / (int32)(m_resv->prm.mask_flag.bit.SCAN);
    lltmp                       =       (int64)(m_resv->prm.line_num_3) * (int64)(m_pmsm->Nos_1);
    lltmp                       =       lltmp / ltmp;
    m_resv->prm.delta_pos_lim   =       lltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_resv->cnt					=		0;
	m_resv->acc_pos				=		0;
	m_resv->dpos				=		0;
	for (i = 0; i < 8; i++) { m_resv->dpos_buf[i] = 0; }

	m_resv->spd					=		0;
	m_resv->dif_spd				=		0;

	m_resv->pos_cnt				=		0;
	m_resv->pos_cnt_last		=		0;

	m_resv->pos_elec			=		0;
	m_resv->pos_in				=		0;
	m_resv->pos					=		0;
	m_resv->pos_lst				=		0;

	m_resv->dpulr				=		0;
	m_resv->pulr_cnt			=		0;
	m_resv->pulr_cnt_last		=		0;

	m_resv->pulr				=		0;

	m_resv->sts_flag.all		=		0;
    m_resv->sts_flag.bit.FISH_LST_FLAG      =       m_resv->prm.abs_type.bit.FISH;
    m_resv->sts_flag.bit.FISH_SEC_FLAG      =       m_resv->sts_flag.bit.FISH_LST_FLAG;
    m_resv->sts_flag.bit.FISH_THD_FLAG      =       m_resv->sts_flag.bit.FISH_SEC_FLAG;

	m_resv->fail_cnt			=		0;

    m_resv->acc_enc_fb          =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_resv->pos2                =       0;
    m_resv->pos2_cnt            =       0;
    m_resv->pos2_cnt_lst        =       0;
    m_resv->dpos2               =       0;
    m_resv->acc_enc_fb2         =       0;
    m_resv->acc_enc_cap         =       0;

    m_resv->aux_enc_sts.all     =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_resv->maf_pfb_cnt			=		0;												// position feedback accumulae count value
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_resv->hall_in.all			=		0;
	m_resv->hall_out.all		=		0;

    m_resv->dpos_in             =       0;
	m_resv->abz_pos_cnt			=		0;
	m_resv->abz_pos_cnt_lst		=		0;

	m_resv->abz_pos2_cnt		=		0;
	m_resv->abz_pos2_cnt_lst	=		0;

    m_resv->multi_pos_in        =       0;

    m_resv->senc_cfg.all        =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_resv->pos3_cnt            =       0;
    m_resv->pos3_cnt_lst        =       0;
    m_resv->dpos3               =       0;
    m_resv->acc_enc_fb3         =       0;

    m_resv->mst_enc_rt          =       0;
    m_resv->slv_enc_rt          =       0;

    m_resv->mst_muti_enc_rt     =       0;
    m_resv->slv_muti_enc_rt     =       0;
    m_resv->acc_enc_fb4         =       0;

    m_resv->slv_mot_spd         =       0;
    m_resv->fst_sec_enc_err     =       0;

    m_resv->acc_enc_fb5         =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_resv->pfCalMechPosSpeed		=		HalCalMechPosSpeed;
	m_resv->pfGetMechPosFb			=		HalGetMechPosFb;
	m_resv->pfGetElecPosFb			=		HalGetElecPosFb;

	m_resv->pfGetMechSpeedFb		=		HalGetMechSpeedFb;
	m_resv->pfInitResolverMeas		=		HalInitResolverMeas;
	m_resv->pfInitResolverMeasVar	=		HalInitResolverMeasVar;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}

//*********************************************************************************************************
//*                                     RESOLVER VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize Resolver module variable in servo system
//*
//*
//* Arguments  : m_RESV		is a pointer to servo system Resolver object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	HalInitResolverMeasVar(RESV_ENC * m_resv)
{
	int16	i;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_resv->cnt					=		0;
	m_resv->acc_pos				=		0;
	m_resv->dpos				=		0;
	for (i = 0; i < 8; i++) { m_resv->dpos_buf[i] = 0; }

	m_resv->spd					=		0;
	m_resv->dif_spd				=		0;

	m_resv->pos_cnt				=		0;
	m_resv->pos_cnt_last		=		0;

	m_resv->pos_elec			=		0;
	m_resv->pos_in				=		0;
	m_resv->pos					=		0;
	m_resv->pos_lst				=		0;

	m_resv->dpulr				=		0;
	m_resv->pulr_cnt			=		0;
	m_resv->pulr_cnt_last		=		0;

	m_resv->pulr				=		0;

	m_resv->sts_flag.all		=		0;
    m_resv->sts_flag.bit.FISH_LST_FLAG      =       m_resv->prm.abs_type.bit.FISH;
    m_resv->sts_flag.bit.FISH_SEC_FLAG      =       m_resv->sts_flag.bit.FISH_LST_FLAG;
    m_resv->sts_flag.bit.FISH_THD_FLAG      =       m_resv->sts_flag.bit.FISH_SEC_FLAG;

	m_resv->fail_cnt			=		0;
    m_resv->acc_enc_fb          =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_resv->pos2                =       0;
    m_resv->pos2_cnt            =       0;
    m_resv->pos2_cnt_lst        =       0;
    m_resv->dpos2               =       0;
    m_resv->acc_enc_fb2         =       0;

    m_resv->dpos_in             =       0;
	m_resv->abz_pos_cnt			=		0;
	m_resv->abz_pos_cnt_lst		=		0;

	m_resv->abz_pos2_cnt		=		0;
	m_resv->abz_pos2_cnt_lst	=		0;

    m_resv->multi_pos_in        =       0;

    m_resv->senc_cfg.all        =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
  	m_resv->pos3_cnt            =       0;
    m_resv->pos3_cnt_lst        =       0;
    m_resv->dpos3               =       0;
    m_resv->acc_enc_fb3         =       0;

    m_resv->mst_enc_rt          =       0;
    m_resv->slv_enc_rt          =       0;

    m_resv->acc_enc_fb4         =       0;
    m_resv->slv_mot_spd         =       0;

    m_resv->fst_sec_enc_err     =       0;
    m_resv->acc_enc_fb5         =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return		TRUE;
}

int16   HalInitMechOrgPosByAbsEnc(RESV_ENC * m_resv, void * v_obj, int16 n_axis)
{
    int32   ltmp, ltmp2;
    int64   lltmp, acc_enc_fb_tmp;
    Uint32  abs_pos_tmp, mst_muti_enc_tmp;
    int32   enc_rt_tmp, muti_enc_rt_tmp;

    SERVO_OBJ       * p_sev;
    p_sev           =	(SERVO_OBJ *)(v_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_resv->prm.cfg_opt.bit.ABS_ORG == TRUE) && (p_sev->pos.seq.prm.mask_flag.bit.GTRY != TRUE))
    {
        if (m_resv->prm.mask_flag.bit.SENC == TRUE)
        {
            HalGetSecEncPosValue(&abs_pos_tmp, n_axis);
        }
        else
        {
            HalGetAbsPosValue(&abs_pos_tmp, n_axis);
        }
        HalGetMutiAbsPosValue(&mst_muti_enc_tmp, n_axis);

        enc_rt_tmp          =   abs_pos_tmp;
        muti_enc_rt_tmp     =   mst_muti_enc_tmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        ltmp                =   enc_rt_tmp - p_sev->pos.seq.prm.mst_abs_enc_org;
        ltmp2               =   muti_enc_rt_tmp - p_sev->pos.seq.prm.mst_enc_muti_org;

        lltmp               =   (int64)(ltmp2) * (int64)(p_sev->cur.rsv.prm.line_num_pctl) + ltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        if (p_sev->cur.rsv.prm.mask_flag.bit.SENC == TRUE)
        {
            if (m_resv->prm.mask_flag.bit.SDIR == 0)
            {
                acc_enc_fb_tmp     =   lltmp;
            }
            else
            {
                acc_enc_fb_tmp     =   -lltmp;
            }
        }
        else
        {
            if (m_resv->prm.seq_dir == 0)
            {
                acc_enc_fb_tmp     =   lltmp;
            }
            else
            {
                acc_enc_fb_tmp     =   -lltmp;
            }
        }

        m_resv->acc_enc_fb              =   acc_enc_fb_tmp;
        m_resv->acc_enc_fb2             =   m_resv->acc_enc_fb;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//*********************************************************************************************************
//*                                      MOTOR POSITION & SPEED CAL
//*
//* Description: This function is used to calculate motor mechanical position and speed
//*
//*
//* Arguments  : m_resv		is a pointer to servo system Resolver object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalCalMechPosSpeed(RESV_ENC * m_resv, void * m_curr, void * v_obj, int16 n_axis)
{
	int16			tmp;
	Uint16			utmp;
    int32			ltmp, ltmp2;
    int64			lltmp, lltmp2, acc_enc_fb_tmp, acc_enc_fb_tmp2;
	Uint32			pos_tmp;
    Uint32			abs_pos_tmp, mst_muti_enc_tmp, slv_muti_enc_tmp;
    int32           slv_mot_spd_tmp;
	tHallOutFlag	hall_out_lst;

	CURR_CTL_OBJ	* p_curr;
    SERVO_OBJ       * p_sev;

    p_curr          =	(CURR_CTL_OBJ *)(m_curr);
    p_sev           =	(SERVO_OBJ *)(v_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	HalGetAbsEncStas(&utmp, n_axis);
	m_resv->prm.abs_type.all			=	utmp;

	HalGetAbsPosValue(&pos_tmp, n_axis);
        abs_pos_tmp                     =       pos_tmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->prm.mask_flag.bit.DPL == TRUE)
    {
        m_resv->pulr                        =   pos_tmp;
        lltmp                               =	m_resv->pulr	-   m_resv->pulr_cnt_last;
        ltmp                                =	m_resv->prm.line_num_3 >> 1;
        m_resv->dpos_in                     =	(lltmp > ltmp)?(lltmp - m_resv->prm.line_num_3):((lltmp < -ltmp)?(lltmp + m_resv->prm.line_num_3):lltmp);

        if ((m_resv->dpos_in > m_resv->prm.delta_pos_lim) || (m_resv->dpos_in < (-m_resv->prm.delta_pos_lim)))
        {
            m_resv->sts_flag.bit.DP_OL_FLAG         =   TRUE;
        }
        else
        {
            m_resv->sts_flag.bit.DP_OL_FLAG         =   FALSE;
        }
        m_resv->pulr_cnt_last               =   m_resv->pulr;
    }
    else
    {
        m_resv->sts_flag.bit.DP_OL_FLAG         =   FALSE;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if ((m_resv->prm.mask_flag.bit.FEST == FALSE) && (p_curr->pro.self_check_flag == TRUE) && ((m_resv->prm.abs_type.bit.FISH == FALSE) || \
        (m_resv->sts_flag.bit.FISH_LST_FLAG == FALSE) || (m_resv->sts_flag.bit.FISH_SEC_FLAG == FALSE) || (m_resv->sts_flag.bit.DP_OL_FLAG == TRUE)))
	{
        ltmp					=	(m_resv->prm.seq_dir	==	0) ? m_resv->dpulr : -m_resv->dpulr;
        lltmp                   =	m_resv->pos_in + ltmp;

		m_resv->pos_in			=	(lltmp >= m_resv->prm.line_num_3)?(lltmp - m_resv->prm.line_num_3):\
									((lltmp < 0)?(lltmp + m_resv->prm.line_num_3):lltmp);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
		if (m_resv->sts_flag.bit.FAULT == FALSE)
		{
			m_resv->fail_cnt++;
			if (m_resv->fail_cnt >= m_resv->prm.fail_lim_num)
			{
				m_resv->sts_flag.bit.FAULT		=	TRUE;
				m_resv->fail_cnt				=	0;
			}
		}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	}
	else if (m_resv->prm.coder_typ_3	==	ENCOD_ABS_VALUE)
	{
		m_resv->fail_cnt						=	0;
		m_resv->pos_in							=	pos_tmp;
	}
	else if (m_resv->prm.coder_typ_3	==	ENCOD_INCREMENT)
	{
		m_resv->fail_cnt				=	0;

		HalGetEncPosValue(&pos_tmp, n_axis);

		m_resv->pos_cnt			=	pos_tmp;
        ltmp					=	m_resv->pos_cnt	- m_resv->pos_cnt_last;
//--------------------------------------------------------------------------------------------------------
		lltmp					=	m_resv->pos_in + ltmp;
		m_resv->pos_in			=	(lltmp >= m_resv->prm.line_num_3)?(lltmp - m_resv->prm.line_num_3):((lltmp < 0)?(lltmp + m_resv->prm.line_num_3):lltmp);

		m_resv->pos_cnt_last	=	m_resv->pos_cnt;
	}
	else
	{
        m_resv->fail_cnt						=	0;
        m_resv->pos_in							=	pos_tmp;
	}
//--------------------------------------------------------------------------------------------------------
	ltmp					=	m_resv->pos_in - m_resv->prm.pos_ofst_3;
	if (ltmp < 0) { ltmp	=	ltmp + m_resv->prm.line_num_3; }

	m_resv->pos	= (m_resv->prm.seq_dir	==	0) ? (ltmp) : (m_resv->prm.line_num_3 - ltmp - 1);
//--------------------------------------------------------------------------------------------------------
    lltmp					=	m_resv->pos_in	- m_resv->pos_lst;
    ltmp					=	m_resv->prm.line_num_3 >> 1;
    lltmp					=	(lltmp > ltmp)?(lltmp - m_resv->prm.line_num_3):((lltmp < -ltmp)?(lltmp + m_resv->prm.line_num_3):lltmp);
    lltmp                   =   IQSatLimit(lltmp,ltmp,-ltmp);

    if (m_resv->abz_pos2_cnt < 2)
    {
        m_resv->dpos            =   0;
    }
    else
    {
        m_resv->dpos			=	(m_resv->prm.seq_dir	==	0) ? lltmp : -lltmp;
    }

    m_resv->pos_lst			=	m_resv->pos_in;

    m_resv->acc_enc_fb      =   m_resv->acc_enc_fb + m_resv->dpos;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->prm.mask_flag.bit.SENC != TRUE)
    {
        m_resv->acc_enc_fb2             =           m_resv->acc_enc_fb;

        if ((p_sev->pos.seq.prm.cfg_opt2.bit.LERAORROT == 0) && (p_sev->pos.seq.prm.cfg_opt2.bit.AOINCREC == 0))
        {
            m_resv->mst_enc_rt          =           abs_pos_tmp;
        }
        else
        {
            m_resv->mst_enc_rt          =           m_resv->pos;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_resv->prm.mask_flag.bit.SENC == TRUE) || (m_resv->prm.cfg_opt.bit.SENC_OBS == TRUE))
    {
        HalGetSecEncPosValue(&abs_pos_tmp, n_axis);

        m_resv->pos2_cnt                =           (m_resv->prm.mask_flag.bit.SDIR	==	0) ? abs_pos_tmp : (m_resv->prm.line_num_pctl - abs_pos_tmp - 1);
        m_resv->pos2					=			m_resv->pos2_cnt;

        lltmp							=			m_resv->pos2_cnt - m_resv->pos2_cnt_lst;
        ltmp							=			m_resv->prm.line_num_pctl >> 1;

        if (m_resv->abz_pos2_cnt < 2)
        {
            m_resv->dpos2               =   0;
        }
        else
        {
            m_resv->dpos2               =			(lltmp > ltmp)?(lltmp - m_resv->prm.line_num_pctl):((lltmp < -ltmp)?(lltmp + m_resv->prm.line_num_pctl):lltmp);
        }
//---------------------------------------------------------------------------------------------------------
        m_resv->pos2_cnt_lst            =           m_resv->pos2_cnt;

        m_resv->acc_enc_fb4             =           m_resv->acc_enc_fb4 + m_resv->dpos2;

        if (m_resv->prm.mask_flag.bit.SENC == TRUE)
        {
            m_resv->acc_enc_fb2             =           m_resv->acc_enc_fb2 +  m_resv->dpos2;

            m_resv->acc_enc_fb5             =           (m_resv->acc_enc_fb * (int64)(m_resv->prm.kln_fst_to_sec)) >> 16;
            m_resv->fst_sec_enc_err         =           m_resv->acc_enc_fb5 - m_resv->acc_enc_fb2;
//--------------------------------------------------------------------------------------------------------
            if (p_sev->pos.seq.prm.cfg_opt2.bit.LERAORROT == 0)
            {
                m_resv->mst_enc_rt          =           abs_pos_tmp;
            }
            else
            {
                m_resv->mst_enc_rt          =           m_resv->pos2;
            }
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->prm.mask_flag.bit.SLVE == TRUE)
    {
        SclGetSlaveCycCmdPosFb(&abs_pos_tmp, n_axis);

        if (m_resv->prm.mask_flag.bit.DIRSEL == FALSE)
        {
            m_resv->pos3_cnt            =           (m_resv->prm.mask_flag.bit.SDIR	==	0) ? abs_pos_tmp : (m_resv->prm.line_num_pctl - abs_pos_tmp - 1);
        }
        else
        {
            m_resv->pos3_cnt            =           (m_resv->prm.mask_flag.bit.TDIR	==	0) ? abs_pos_tmp : (m_resv->prm.line_num_pctl - abs_pos_tmp - 1);
        }

        lltmp                           =           m_resv->pos3_cnt - m_resv->pos3_cnt_lst;
        ltmp							=			m_resv->prm.line_num_pctl >> 1;
        m_resv->dpos3					=			(lltmp > ltmp)?(lltmp - m_resv->prm.line_num_pctl):((lltmp < -ltmp)?(lltmp + m_resv->prm.line_num_pctl):lltmp);
        m_resv->acc_enc_fb3             =           m_resv->acc_enc_fb3 + m_resv->dpos3;
        m_resv->pos3_cnt_lst            =           m_resv->pos3_cnt;

        if (p_sev->pos.seq.prm.cfg_opt2.bit.LERAORROT == 0)
        {
            m_resv->slv_enc_rt          =           abs_pos_tmp;
        }
        else
        {
            m_resv->slv_enc_rt          =           m_resv->pos3_cnt;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        if (m_resv->prm.cfg_opt.bit.SLVSPDEN == TRUE)
        {
            SclGetSlaveCycCmdVelFb(&slv_mot_spd_tmp, n_axis);

            if (m_resv->prm.cfg_opt.bit.SLVSPDDIR != TRUE)
            {
                m_resv->slv_mot_spd             =   slv_mot_spd_tmp;
            }
            else
            {
                m_resv->slv_mot_spd             =   -slv_mot_spd_tmp;
            }
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    lltmp                               =           ((int64)(m_resv->pos) * (int64)(m_resv->prm.kpos_to_ephi)) >> 17;

	m_resv->hall_in.all					=			m_resv->prm.abs_type.bit.HALL;

	if ((m_resv->prm.coder_typ_3 == ENCOD_INC_PLUS_HALL) && (m_resv->prm.pos_ofst_3 == 0))
	{
	  	hall_out_lst.all						=	m_resv->hall_out.all;
		m_resv->hall_out.all					=	m_resv->hall_in.all;

	  	if ((m_resv->sts_flag.bit.EST_DPOS_UPDATE == FALSE) && \
		   (((m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_101) && (hall_out_lst.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_001)) || \
		    ((m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_001) && (hall_out_lst.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_101))))
		{
            m_resv->prm.rline_num						=	(Uint16)((int32)(p_sev->mfj.prm.hall_ephi_ofst) - lltmp);
		  	m_resv->sts_flag.bit.EST_DPOS_UPDATE		=	TRUE;
            m_resv->pos_elec							=	p_sev->mfj.prm.hall_ephi_ofst;
		}
		else
		{
			m_resv->pos_elec							=	(Uint16)(lltmp + m_resv->prm.rline_num);
		}
	}
	else
	{
	  	m_resv->pos_elec		=	(Uint16)(lltmp);
	}

	if (m_resv->prm.mask_flag.bit.PHC == 0)
	{
		ltmp					=	IQmpy(m_resv->spd, m_resv->prm.kphc, 15);
		tmp						=	IQSatLimit(ltmp, 32767, -32767);

		m_resv->pos_elec2		=	m_resv->pos_elec + tmp;
	}
	else
	{
		m_resv->pos_elec2		=	m_resv->pos_elec;
	}


//--------------------------------------------------------------------------------------------------------
    if ((m_resv->prm.abs_type.bit.FISH == TRUE) && (m_resv->sts_flag.bit.FISH_LST_FLAG == TRUE) &&\
         (m_resv->sts_flag.bit.FISH_SEC_FLAG == TRUE) && (m_resv->sts_flag.bit.FISH_THD_FLAG == TRUE))
    {
        m_resv->dpulr       =   m_resv->dpos;
    }

    m_resv->sts_flag.bit.FISH_THD_FLAG      =       m_resv->sts_flag.bit.FISH_SEC_FLAG;
    m_resv->sts_flag.bit.FISH_SEC_FLAG      =       m_resv->sts_flag.bit.FISH_LST_FLAG;
    m_resv->sts_flag.bit.FISH_LST_FLAG      =       m_resv->prm.abs_type.bit.FISH;

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ltmp								=           m_resv->acc_pos + m_resv->dpos - m_resv->dpos_buf[m_resv->cnt];
    m_resv->dpos_buf[m_resv->cnt++]		=           m_resv->dpos;
    m_resv->cnt							=           (m_resv->cnt < m_resv->prm.acc_num) ? m_resv->cnt : 0;
//--------------------------------------------------------------------------------------------------------
    m_resv->acc_pos						=           IQSatLimit(ltmp, 0x3fffffff, -0x3fffffff);

    if(m_resv->prm.cfg_opt.bit.SPDCALSEL != TRUE)
    {
        lltmp                           =           (int64)(m_resv->acc_pos) * (int64)(m_resv->prm.kspd) >> 5;							// Q0 = (Q0*Q15) >> 15
    }
    else
    {
        lltmp                           =           IQMpyGain27(m_resv->acc_pos, m_resv->prm.kaccpos_to_spd);
    }
    m_resv->dif_spd                     =           IQSatLimit(lltmp, 0x2000000, -0x2000000);
//--------------------------------------------------------------------------------------------------------
    m_resv->mot_spd                     =           KENLpfilter1(m_resv->dif_spd, m_resv->prm.klpf_spd_fb, m_resv->mot_spd);
//---------------------------------------------------------------------------------------------------------
    ltmp								=           m_resv->mot_spd >> 10;
    m_resv->spd							=           IQSatLimit(ltmp,32767,-32767);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->sts_flag.bit.CLR_ENC_ACC == TRUE)
    {
        if (m_resv->prm.mask_flag.bit.EOFS == TRUE)
        {
            m_resv->acc_enc_fb                      =           m_resv->prm.err_comp_ofst;
        }
        else
        {
            m_resv->acc_enc_fb                      =           0;
        }

        m_resv->acc_enc_fb2                     =           m_resv->acc_enc_fb;
        m_resv->acc_enc_fb3                     =           m_resv->acc_enc_fb;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (p_sev->pos.seq.prm.cfg_opt2.bit.ENCERRC == TRUE)
    {
        KpiEncErrCompensation(&p_sev->pos.seq, p_sev);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->sts_flag.bit.CLR_ENC_ACC == TRUE)
    {
        if (p_sev->pos.seq.prm.cfg_opt2.bit.ENCERRC == TRUE)
        {
            p_sev->pos.seq.acc_mpfb_ec_lst          =           p_sev->pos.seq.acc_mpfb_ec;
        }
        else
        {
            p_sev->pos.seq.acc_mpfb_ec              =           m_resv->acc_enc_fb2;
            p_sev->pos.seq.acc_mpfb_ec_lst          =           m_resv->acc_enc_fb2;
        }
//---------------------------------------------------------------------------------------------------------
        p_sev->pos.seq.acc_spfb_ec              =           m_resv->acc_enc_fb;
        p_sev->pos.seq.acc_spfb_ec_lst          =           m_resv->acc_enc_fb;

        m_resv->sts_flag.bit.CLR_ENC_ACC        =           FALSE;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((p_sev->pos.seq.prm.cfg_opt2.bit.MSEREC == TRUE) && (p_sev->pos.seq.prm.cfg_opt2.bit.SIOMUABS == TRUE))
    {
        HalGetMutiAbsPosValue(&mst_muti_enc_tmp, p_sev->cur.prm.axis_sn);
        m_resv->mst_muti_enc_rt                 =           mst_muti_enc_tmp;

        HalGetSlvMutiAbsPosValue(&slv_muti_enc_tmp, p_sev->cur.prm.axis_sn);
        m_resv->slv_muti_enc_rt                 =           slv_muti_enc_tmp;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->sts_flag.bit.MST_SLV_ENC_SYNC == TRUE)
    {
        if (p_sev->pos.seq.prm.cfg_opt2.bit.AOINCREC == 0)
        {
            if (p_sev->pos.seq.prm.cfg_opt2.bit.SIOMUABS == FALSE)
            {
                ltmp                =   m_resv->mst_enc_rt - p_sev->pos.seq.prm.mst_abs_enc_org;
                lltmp               =   ltmp;

                ltmp2               =   m_resv->slv_enc_rt - p_sev->pos.seq.prm.slv_abs_enc_org;
                lltmp2              =   ltmp2;
            }
            else
            {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                ltmp                =   m_resv->mst_enc_rt - p_sev->pos.seq.prm.mst_abs_enc_org;
                ltmp2               =   m_resv->mst_muti_enc_rt - p_sev->pos.seq.prm.mst_enc_muti_org;

                lltmp               =   (int64)(ltmp2) * (int64)(p_sev->cur.rsv.prm.line_num_pctl) + ltmp;
//---------------------------------------------------------------------------------------------------------
                ltmp                =   m_resv->slv_enc_rt - p_sev->pos.seq.prm.slv_abs_enc_org;
                ltmp2               =   m_resv->slv_muti_enc_rt - p_sev->pos.seq.prm.slv_enc_muti_org;

                lltmp2              =   (int64)(ltmp2) * (int64)(p_sev->cur.rsv.prm.line_num_pctl) + ltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            }

            if (p_sev->pos.seq.prm.cfg_opt2.bit.LERAORROT == 0)
            {
                if (p_sev->cur.rsv.prm.mask_flag.bit.SENC == TRUE)
                {
                    if (m_resv->prm.mask_flag.bit.SDIR == 0)
                    {
                        acc_enc_fb_tmp     =   lltmp;
                    }
                    else
                    {
                        acc_enc_fb_tmp     =   -lltmp;
                    }
                }
                else
                {
                    if (m_resv->prm.seq_dir == 0)
                    {
                        acc_enc_fb_tmp     =   lltmp;
                    }
                    else
                    {
                        acc_enc_fb_tmp     =   -lltmp;
                    }
                }
//---------------------------------------------------------------------------------------------------------
                if (m_resv->prm.mask_flag.bit.SLVE == TRUE)
                {
                    if (m_resv->prm.mask_flag.bit.DIRSEL == FALSE)
                    {
                        if (m_resv->prm.mask_flag.bit.SDIR	== 0)
                        {
                            acc_enc_fb_tmp2     =   lltmp2;
                        }
                        else
                        {
                            acc_enc_fb_tmp2     =   -lltmp2;
                        }
                    }
                    else
                    {
                        if (m_resv->prm.mask_flag.bit.TDIR	==	0)
                        {
                            acc_enc_fb_tmp2     =   lltmp2;
                        }
                        else
                        {
                            acc_enc_fb_tmp2     =   -lltmp2;
                        }

                    }
                }
                else
                {
                    acc_enc_fb_tmp2         =   0;
                }

            }
            else
            {
                if (lltmp < 0)
                {
                    acc_enc_fb_tmp              =   lltmp + m_resv->prm.line_num_pctl;
                }
                else
                {
                    acc_enc_fb_tmp              =   lltmp;
                }

                if (lltmp2 < 0)
                {
                    acc_enc_fb_tmp2             =   lltmp2 + m_resv->prm.line_num_pctl;
                }
                else
                {
                    acc_enc_fb_tmp2             =   lltmp2;
                }
            }

            m_resv->acc_enc_fb              =   acc_enc_fb_tmp;
            m_resv->acc_enc_fb2             =   acc_enc_fb_tmp;
            m_resv->acc_enc_fb3             =   acc_enc_fb_tmp2;

        }
//---------------------------------------------------------------------------------------------------------
        ltmp                                    =           (m_resv->acc_enc_fb2 - m_resv->acc_enc_fb3 + 1) >> 1;
        ltmp                                    =           IQSatLimit(ltmp, p_sev->pos.seq.prm.mst_slv_home_err_lim, -p_sev->pos.seq.prm.mst_slv_home_err_lim);

        p_sev->pos.seq.acc_mpfb_ec              =           m_resv->acc_enc_fb2;
        p_sev->pos.seq.acc_mpfb_ec_lst          =           m_resv->acc_enc_fb2 - ltmp;

        p_sev->pos.seq.acc_spfb_ec              =           m_resv->acc_enc_fb3;
        p_sev->pos.seq.acc_spfb_ec_lst          =           m_resv->acc_enc_fb3 + ltmp;
//---------------------------------------------------------------------------------------------------------
        m_resv->sts_flag.bit.MST_SLV_ENC_SYNC   =           FALSE;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->sts_flag.bit.ZCAP_EN == TRUE)
    {
        if (m_resv->prm.mask_flag.bit.ZSEL  == 0)
        {
            if (m_resv->prm.abs_type.bit.INX == TRUE)
            {

                m_resv->sts_flag.bit.ZCAP_STS       =   TRUE;
                m_resv->acc_enc_cap                 =   m_resv->acc_enc_fb2;
                m_resv->sts_flag.bit.ZCAP_EN        =   FALSE;

            }
        }
        else
        {
            HalGetAuxEncStas(&m_resv->aux_enc_sts.all, n_axis);
            if (m_resv->aux_enc_sts.bit.INX == TRUE)
            {
                m_resv->sts_flag.bit.ZCAP_STS       =   TRUE;
                m_resv->acc_enc_cap                 =   m_resv->acc_enc_fb2;
                m_resv->sts_flag.bit.ZCAP_EN        =   FALSE;
            }

        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->prm.cfg_opt.bit.SETVELTOMST != FALSE)
    {
        SclSetCycCmdVelFb(&m_resv->mot_spd, n_axis);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_resv->abz_pos2_cnt < 4)
    {
        m_resv->abz_pos2_cnt++;
    }
//---------------------------------------------------------------------------------------------------------
	return TRUE;
}


//*********************************************************************************************************
//*                                      MOTOR SPEED GET
//*
//* Description: This function is used to get motor mechanical speed
//*
//*
//* Arguments  : m_RESV		is a pointer to servo system Resolver object
//*				 m_spd		is a pointer to motor speed variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalGetMechSpeedFb(RESV_ENC * m_resv, int32 * m_spd)
{
	*m_spd		=	m_resv->mot_spd;
	return TRUE;
}

//*********************************************************************************************************
//*                                      MOTOR POSITION GET
//*
//* Description: This function is used to get motor mechanical position
//*
//*
//* Arguments  : m_RESV		is a pointer to servo system Resolver object
//*				 m_pos		is a pointer to motor position variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalGetMechPosFb(RESV_ENC * m_resv, Uint32 * m_pos)
{
	*m_pos		=	m_resv->pos;
	return TRUE;
}																							// Get the motor position
int16	HalGetElecPosFb(RESV_ENC * m_resv, Uint16 * m_pos)
{
	*m_pos		=	m_resv->pos_elec;
	return	TRUE;
}


int16	HalInitEncHallPos(RESV_ENC * m_resv, void * m_curr, void * v_obj)
{
	Uint16		utmp;
    int32		ltmp, pos_ofst_tmp;
	CURR_CTL_OBJ	* p_curr;
    SERVO_OBJ       * p_sev;

	p_curr			=	(CURR_CTL_OBJ *)(m_curr);
    p_sev           =	(SERVO_OBJ *)(v_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	HalGetAbsEncStas(&utmp, p_curr->prm.axis_sn);
	m_resv->prm.abs_type.all			=	utmp;
	m_resv->hall_in.all					=	m_resv->prm.abs_type.bit.HALL;
	m_resv->hall_out.all				=	m_resv->hall_in.all;

	if (m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_100)		// 3'b100
	{
	 	pos_ofst_tmp		=	0;
	}
	else if (m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_110) 	// 3'b110
	{
		pos_ofst_tmp		=	10923;
	}
	else if (m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_010)	// 3'b010
	{
		pos_ofst_tmp		=	21846;
	}
	else if (m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_011) 	// 3'b011
	{
		pos_ofst_tmp		=	32768;
	}
	else if (m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_001)	// 3'b001
	{
		pos_ofst_tmp		=	43691;
	}
	else if (m_resv->hall_out.all == p_sev->mfj.prm.hall_tbl_cfg.bit.ABC_101)	// 3'b101
	{
		pos_ofst_tmp		=	54614;
	}
	else
	{
		pos_ofst_tmp		=	0;
		p_curr->pro.alm_code.bit.HALL		=	TRUE;
	}

	m_resv->prm.pos_ofst_3			=	0;
	m_resv->prm.rline_num			=	pos_ofst_tmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}
//*********************************************************************************************************
//*                                      MOTOR POSITION GET
//*
//* Description: This function is used to get motor mechanical position
//*
//*
//* Arguments  : m_RESV		is a pointer to servo system Resolver object
//*				 m_pos		is a pointer to motor position variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16   HalEnableDspEncCapture(RESV_ENC * m_resv)
{
    m_resv->sts_flag.bit.ZCAP_STS           =   FALSE;
    m_resv->sts_flag.bit.ZCAP_EN            =   TRUE;

    return  TRUE;
}

int16   HalGetDspEncCaptureFlag(RESV_ENC * m_resv)
{
    return      m_resv->sts_flag.bit.ZCAP_STS;
}

int64   HalGetDspEncCaptureValue(RESV_ENC * m_resv)
{
    return      m_resv->acc_enc_cap;
}

//*********************************************************************************************************
//*                                             INITIALIZATION
//*
//* Description: This function is used to initialize PWM module in servo system
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	HalInitPwmReg(DRV_PWM * m_pwm, PMSM_PARAMS * m_pmsm, int16 n_axis)													// PWM module Initialization
{
	Uint16	utmp;
//--------------------------------------------------------------------------------------------------------
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_DRV_PRM_MAX_DUTY, &utmp);
		m_pwm->prm.max_duty				=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_DRV_PRM_FRQ, &utmp);
		m_pwm->prm.frq					=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_DRV_PRM_OC_DUTY, &utmp);
		m_pwm->prm.oc_duty				=	utmp;

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_DRV_PRM_READY_TIMES, &utmp);
		m_pwm->prm.ready_times			=	IQSatLimit(utmp, 32767, 1);
	}
	else
	{
		m_pwm->prm.max_duty				=		24000;
		m_pwm->prm.frq					=		0;
		m_pwm->prm.oc_duty				=		0;
		m_pwm->prm.ready_times			=		64;
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_pmsm->TS == 3125)
    {
        m_pwm->prm.max_duty				=		6250;
    }
    else if (m_pmsm->TS == 2500)
    {
        m_pwm->prm.max_duty				=		5000;
    }
    else if (m_pmsm->TS == 12500)
    {
        m_pwm->prm.max_duty				=		25000;
    }
    else
    {
        m_pwm->prm.max_duty				=		12500;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_pwm->ready_cnt				=		0;
	m_pwm->ready_flag				=		FALSE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_pwm->pfEnableIgbtPwm		=		HalEnableIgbtPwm;
	m_pwm->pfDisableIgbtPwm		=		HalDisableIgbtPwm;
	m_pwm->pfEnableLowIgbtPwm	=		HalEnableLowIgbtPwm;

	m_pwm->pfSetIgbtPwmDuty		=		HalSetIgbtPwmDuty;
	m_pwm->pfSetHalfIgbtPwmDuty	=		HalSetHalfIgbtPwmDuty;

	m_pwm->pfEnableBrakePwm		=		HalEnableBrakePwm;
	m_pwm->pfDisableBrakePwm	=		HalDisableBrakePwm;

	m_pwm->pfEnableOcPwm		=		HalEnableOcPwm;
	m_pwm->pfDisableOcPwm		=		HalDisableOcPwm;
	m_pwm->pfInitPwmReg			=		HalInitPwmReg;

	m_pwm->pfRelayOn			=		HalRelayOn;
	m_pwm->pfRelayOff			=		HalRelayOff;
	m_pwm->pfFanOn				=		HalFanOn;
	m_pwm->pfFanOff				=		HalFanOff;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return TRUE;
}

//*********************************************************************************************************
//*                                           IGBT PWM DUTY SET
//*
//* Description: This function is used to set IGBT PWM DUTY
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalSetIgbtPwmDuty(DRV_PWM * m_pwm, Uint16 * da, Uint16 * db, Uint16 * dc, int16 n_axis)
{
	HalSetThreePhasePwmDuty(da, db, dc, n_axis);

	return TRUE;
}

//*********************************************************************************************************
//*                                        50% IGBT PWM DUTY SET
//*
//* Description: This function is used to set 50% IGBT PWM DUTY
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalSetHalfIgbtPwmDuty(DRV_PWM * m_pwm, int16 n_axis)
{
	Uint16	utmp		=	m_pwm->prm.max_duty >> 1;

	HalSetThreePhasePwmDuty(&utmp, &utmp, &utmp, n_axis);

	return	TRUE;
}
//*********************************************************************************************************
//*                                           IGBT PWM ENABLE
//*
//* Description: This function is used to enable IGBT PWM module
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalEnableIgbtPwm(DRV_PWM * m_pwm, int16 n_axis)
{
    HalSetHalfIgbtPwmDuty(m_pwm, n_axis);
	HalEnableThreePhasePwm(n_axis);

	return TRUE;
}

//*********************************************************************************************************
//*                                           IGBT PWM DISABLE
//*
//* Description: This function is used to disable IGBT PWM module
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalDisableIgbtPwm(DRV_PWM * m_pwm, int16 n_axis)
{
	HalDisableThreePhasePwm(n_axis);

	m_pwm->ready_cnt		=	0;
	m_pwm->ready_flag		=	FALSE;


	return TRUE;
}
//*********************************************************************************************************
//*                                        LOW EDGE IGBT PWM ENABLE
//*
//* Description: This function is used to enable IGBT PWM module
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalEnableLowIgbtPwm(DRV_PWM * m_pwm, int16 n_axis)
{
	m_pwm->ready_cnt++;
	if (m_pwm->ready_cnt >= m_pwm->prm.ready_times)
	{
		m_pwm->ready_cnt	=	0;
		m_pwm->ready_flag	=	TRUE;
		HalDisableThreePhasePwm(n_axis);
		HalSetHalfIgbtPwmDuty(m_pwm, n_axis);
	}
	else
	{
		HalSetHalfIgbtPwmDuty(m_pwm, n_axis);
		HalEnableThreePhaseLowPwm(n_axis);
	}


	return	TRUE;
}



//*********************************************************************************************************
//*                                           BRAKE PWM ENABLE
//*
//* Description: This function is used to enable brake pwm module
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalEnableBrakePwm(DRV_PWM * m_pwm, int16 n_axis)
{
	HalEnableBrakePwmOutput(n_axis);

	return TRUE;
}
//*********************************************************************************************************
//*                                           BRAKE PWM DISABLE
//*
//* Description: This function is used to disable brake pwm module
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalDisableBrakePwm(DRV_PWM * m_pwm, int16 n_axis)
{
	HalDisableBrakePwmOutput(n_axis);

	return TRUE;
}

//*********************************************************************************************************
//*                                          OVER CURRENT PWM ENABLE
//*
//* Description: This function is used to enable over current pwm module
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalEnableOcPwm(DRV_PWM * m_pwm, int16 n_axis)
{
	HalEnableOcPwmOutput(&m_pwm->prm.oc_duty, n_axis);

	return TRUE;
}

//*********************************************************************************************************
//*                                          OVER CURRENT PWM DISABLE
//*
//* Description: This function is used to disable over current pwm module
//*
//*
//* Arguments  : m_pwm		is a pointer to servo system PWM object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalDisableOcPwm(DRV_PWM * m_pwm, int16 n_axis)
{
	HalDisableOcPwmOutput(n_axis);

	return TRUE;
}


//*********************************************************************************************************
//*                                           POWER RELAY ON
//*
//* Description: This function is used to servo system relay on
//*
//*
//* Arguments  : none
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalRelayOn(int16 n_axis)
{
	HalEnableRelayOutput(n_axis);
	return	TRUE;
}

//*********************************************************************************************************
//*                                           POWER RELAY OFF
//*
//* Description: This function is used to servo system relay off
//*
//*
//* Arguments  : none
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalRelayOff(int16 n_axis)
{
	HalDisableRelayOutput(n_axis);
	return TRUE;
}
//*********************************************************************************************************
//*                                           POWER FAN ON
//*
//* Description: This function is used to servo system fan on
//*
//*
//* Arguments  : none
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalFanOn(int16 n_axis)
{
	HalEnableFanOutput(n_axis);

	return	TRUE;
}
//*********************************************************************************************************
//*                                           POWER FAN OFF
//*
//* Description: This function is used to servo system fan off
//*
//*
//* Arguments  : none
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	HalFanOff(int16 n_axis)
{
	HalDisableFanOutput(n_axis);

	return TRUE;
}


int16	HalGpioSet(void){return TRUE;}														// GPIO output




////////////////////////////////////////////////// no more ///////////////////////////////////////////////////
