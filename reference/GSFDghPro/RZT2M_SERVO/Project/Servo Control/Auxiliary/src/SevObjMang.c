//=========================================================================================================
// project		:	servo system object manage and operation
// File			:	SevObjMang.c
// discription	:	use in servo system object manage and operation
//	
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g/1487		
// date			:	2014/08/26
// copyright(C)	:	googoltech	(2014-2017)	
//=========================================================================================================

#include	"SevObjMang.h"
#include	"VirFloatMath.h"
#include	"FunLutTbl.h"
#include	"HalResource.h"

//*********************************************************************************************************
//*                                    GROBAL VARIABLE PROTOTYPES
//*********************************************************************************************************


//*********************************************************************************************************
//*                                  CURRENT CONTROL OBJECT MODULE INITIALIZATION
//*
//* Description: This function is used to initialize current control object in servo system
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system current control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitCurrCtlObj(CURR_CTL_OBJ * m_obj, int16 n_axis)
{
	Uint16	utmp;
    int32   ltmp;
    Uint32  lutmp;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
	HalInitPmsmMotParams(&m_obj->mot, n_axis);																// initialize motor parameter object
//--------------------------------------------------------------------------------------------------------
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
//		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_AXIS_SN, &utmp);
//		m_obj->prm.axis_sn					=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_MASK_FLAG_ALL, &utmp);
		m_obj->prm.mask_flag.all			=	utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_K_LPF_MCGC, &utmp);
        m_obj->prm.k_lpf_mcgc               =   IQSatLimit(utmp, 32767, 1);

//		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_KGCGTC, &utmp);
//        m_obj->prm.kg_cgtc					=	IQSatLimit(utmp, 32767, 1);
		
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_CGTC_OFST, &utmp);			
        m_obj->prm.cgtc_ofst				=	IQSatLimit(utmp, 1023, 0);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRM_AMP_CGTC_SIN, &lutmp);
        m_obj->prm.amp_cgtc_sin             =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_HARM_NUM_SIN, &utmp);
        m_obj->prm.harm_num_sin             =   IQSatLimit(utmp, 20, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRM_AMP_CGTC_SIN2, &lutmp);
        m_obj->prm.amp_cgtc_sin2            =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_CGTC_OFST2, &utmp);
        m_obj->prm.cgtc_ofst2               =   IQSatLimit(utmp, 1023, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_CFG_OPT_ALL, &utmp);
        m_obj->prm.cfg_opt.all              =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_DELT_UQR_RMP, &utmp);
        m_obj->prm.delt_uqr_rmp             =   IQSatLimit(utmp, 32767, 1);
/////////////////////////////////////////////////////////////////////////////////////////////////////////
// induction motors parameter define
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_IM_CTL_MODE, &utmp);
        m_obj->prm.im_ctl_mode              =   (tIMDrvCtlMode)(utmp);                                               // control mode of induction motors

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_IM_VF_TYPE, &utmp);
        m_obj->prm.im_vf_type               =   (tIMDrvVfType)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_V0_VF_SEG, &utmp);
        m_obj->prm.v0_vf_seg                =   IQSatLimit(utmp, 32767, 0);                                            // V0 of V/F curve | unit[0.01%]

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_V1_VF_SEG, &utmp);
        m_obj->prm.v1_vf_seg                =   IQSatLimit(utmp, 32767, 0);                                             // V1 of V/F curve | unit[0.01%]

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_V2_VF_SEG, &utmp);
        m_obj->prm.v2_vf_seg                =   IQSatLimit(utmp, 32767, 0);                                             // V2 of V/F curve | unit[0.01%]

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_V3_VF_SEG, &utmp);
        m_obj->prm.v3_vf_seg                =   IQSatLimit(utmp, 32767, 0);                                             // V3 of V/F curve | unit[0.01%]

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRM_F1_VF_SEG, &lutmp);
        m_obj->prm.f1_vf_seg                =   IQSatLimit(lutmp, 0x100000, 1);                                         // f1 of V/F curve | unit[0.01HZ]

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRM_F2_VF_SEG, &lutmp);
        m_obj->prm.f2_vf_seg                =   IQSatLimit(lutmp, 0x100000, 1);                                         // f2 of V/F curve | unit[0.01HZ]

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRM_F3_VF_SEG, &lutmp);
        m_obj->prm.f3_vf_seg                =   IQSatLimit(lutmp, 0x100000, 1);                                         // f3 of V/F curve | unit[0.01HZ]
/////////////////////////////////////////////////////////////////////////////////////////////////////////
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_KG_CGTC_TBL, &utmp);
        m_obj->prm.kg_cgtc_tbl              =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_CGTBL_OFST, &utmp);
        m_obj->prm.cgtbl_ofst               =   IQSatLimit(utmp, 4095, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_CGTBL_OFST2, &utmp);
        m_obj->prm.cgtbl_ofst2              =   IQSatLimit(utmp, 4095, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_CGTC_SIN_OFST2, &utmp);
        m_obj->prm.cgtc_sin_ofst2           =   IQSatLimit(utmp, 1023, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_CGTC_SIN2_OFST2, &utmp);
        m_obj->prm.cgtc_sin2_ofst2          =   IQSatLimit(utmp, 1023, 0);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN, &lutmp);
        m_obj->prm.amp2_cgtc_sin            =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN2, &lutmp);
        m_obj->prm.amp2_cgtc_sin2           =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_OFST_SW_SPD_LIM, &utmp);
        m_obj->prm.ofst_sw_spd_lim          =   IQSatLimit(utmp, 16384, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRM_OFST_SW_TIM, &utmp);
        m_obj->prm.ofst_sw_tim              =   IQSatLimit(utmp, 32767, 1);
/////////////////////////////////////////////////////////////////////////////////////////////////////////
	}
	else
	{	
        m_obj->prm.axis_sn					=	n_axis;                                                                 // axis serial number
        m_obj->prm.mask_flag.all			=	64;                                                                     // all current control function used in default state
//////////////////////////////////////////////////////////////////////////////////////////////////////////	
		m_obj->prm.mask_flag.bit.DVCP		=	1;
		m_obj->prm.mask_flag.bit.DTCP		=	1;
		m_obj->prm.mask_flag.bit.OVM		=	1;
		m_obj->prm.mask_flag.bit.FWK		=	1;
		m_obj->prm.mask_flag.bit.SVM		=	0;
		m_obj->prm.mask_flag.bit.TQCP		=	1;
//////////////////////////////////////////////////////////////////////////////////////////////////////////	
		m_obj->prm.kg_cgtc					=	IQ10(1.0);
		m_obj->prm.cgtc_ofst				=	0;		
        m_obj->prm.k_lpf_mcgc               =   IQ15(0.001);

        m_obj->prm.amp_cgtc_sin             =   100;
        m_obj->prm.harm_num_sin             =   1;

        m_obj->prm.amp_cgtc_sin2            =   1000;
        m_obj->prm.cgtc_ofst2               =   0;

        m_obj->prm.cfg_opt.all              =   0;

        m_obj->prm.delt_uqr_rmp             =   1;
/////////////////////////////////////////////////////////////////////////////////////////////////////////
        m_obj->prm.im_ctl_mode              =   VF_IM_ASYDCM;                                               // control mode of induction motors
        m_obj->prm.im_vf_type               =   SP_IM_VFTP;                                                 // V/F type

        m_obj->prm.v0_vf_seg                =   500;                                                        // V0 of V/F curve | unit[0.01%]
        m_obj->prm.v1_vf_seg                =   10000;                                                      // V1 of V/F curve | unit[0.01%]
        m_obj->prm.v2_vf_seg                =   10001;                                                      // V2 of V/F curve | unit[0.01%]
        m_obj->prm.v3_vf_seg                =   10002;                                                      // V3 of V/F curve | unit[0.01%]

        m_obj->prm.f1_vf_seg                =   1000;                                                       // f1 of V/F curve | unit[0.01HZ]
        m_obj->prm.f2_vf_seg                =   5000;                                                       // f2 of V/F curve | unit[0.01HZ]
        m_obj->prm.f3_vf_seg                =   10000;                                                      // f3 of V/F curve | unit[0.01HZ]
/////////////////////////////////////////////////////////////////////////////////////////////////////////
        m_obj->prm.kg_cgtc_tbl              =   IQ12(1.0);

        m_obj->prm.cgtbl_ofst               =   0;
        m_obj->prm.cgtbl_ofst2              =   0;

        m_obj->prm.cgtc_sin_ofst2           =   0;
        m_obj->prm.cgtc_sin2_ofst2          =   0;

        m_obj->prm.amp2_cgtc_sin            =   0;
        m_obj->prm.amp2_cgtc_sin2           =   0;

        m_obj->prm.ofst_sw_spd_lim          =   5;
        m_obj->prm.ofst_sw_tim              =   320;
/////////////////////////////////////////////////////////////////////////////////////////////////////////
	}
/////////////////////////////////////////////////////////////////////////////////////////////////////////
	m_obj->prm.axis_sn					=	n_axis;															// axis serial number
//--------------------------------------------------------------------------------------------------------
	m_obj->ud							=	0;																// initialization of global ud variable			
	m_obj->uq							=	0;																// initialization of global uq variable
	m_obj->ua							=	0;																// initialization of global ua variable
	m_obj->ub							=	0;																// initialization of global ub variable
	m_obj->uc							=	0;																// initialization of global uc variable

    m_obj->cgtqc						=	0;                                                              // real time torque compensation value
    m_obj->iqr_exp                      =   0;                                                              // real time load current value in low frequency band
    m_obj->iqr_tqc_est                  =   0;                                                              // real time load estimate value in low frequency band
    m_obj->tqc_lpf_acc                  =   0;                                                              // torque compensation low pass fitler accumulate value

	m_obj->sin_cgtqc					=	0;																// sinusoidal cogging compensation variable	
    m_obj->sin_cgtqc2                   =   0;                                                              // the second sinusoidal cogging compensation variable

    m_obj->uqr_acc                      =   0;
    m_obj->fre_out                      =   0;
    m_obj->iact_vf                      =   0;

    m_obj->tbl_ofst_rt                  =   0;
    m_obj->sin_ofst_rt                  =   0;
    m_obj->sin2_ofst_rt                 =   0;

    m_obj->ofst_sw_cnt                  =   0;
    m_obj->pos_neg_flag                 =   FALSE;
//--------------------------------------------------------------------------------------------------------
	HalInitPwmReg(&m_obj->drv, &m_obj->mot, n_axis);														// initialize PWM drive module
	HalEnableOcPwm(&m_obj->drv, n_axis);																	// initialize hardware over current protected
	HalInitResolverMeas(&m_obj->rsv, &m_obj->mot, n_axis);													// initialize resolver measure	
	HalInitAdcMeas(&m_obj->adc, n_axis);																	// initialize ADC measure
//--------------------------------------------------------------------------------------------------------
	AlmInitAlarmModule(&m_obj->pro, &m_obj->mot, n_axis);													// initialize alarm & protect module
	KpiInitPowerManageModule(&m_obj->pwr, &m_obj->mot, n_axis);																// initialize power manage module
//--------------------------------------------------------------------------------------------------------
	KpiInitDqTrasModule(&m_obj->dqtr, n_axis);																// initialize dq transform module
	KpiInitVoltPwmModul(&m_obj->ovm, &m_obj->mot, n_axis);													// initialize over voltage modulate & SPWM 
	KpiInitDecoupVoltComp(&m_obj->dcop, n_axis);															// initialize decoupling voltage compensation
	KpiInitDelayCompModule(&m_obj->dtcp, &m_obj->ovm, n_axis);												// initialize on-delay voltage compensation
	KpiInitCurrLoopModule(&m_obj->ctl, &m_obj->mot, m_obj, n_axis);											// initialize current control module
	KpiInitFwkCompModule(&m_obj->fwk, n_axis);																// initialize field-weakening compensator module
//-------------------------------------------------------------------------------------------------------
	KpiInitIdqFilterModule(&m_obj->lpf,&m_obj->mot, n_axis);												// initialize dq current reference filter module

    KpiInitVolFeedforwardModule(&m_obj->uffd, &m_obj->mot, n_axis);                                         // initialize voltage feedforword module
//--------------------------------------------------------------------------------------------------------------------------------------------------
//                          amp * 15000                          amp * 30
//                     ----------------------- * 2^15    ===  --------------
//                       1000 * Imax * 16384                       Imax
//--------------------------------------------------------------------------------------------------------------------------------------------------
    ltmp                                =   (30 * m_obj->prm.amp_cgtc_sin)/(int32)(m_obj->mot.Imax_1);
    m_obj->prm.kg_cgtc                  =   IQSatLimit(ltmp, 32767, 0);
//--------------------------------------------------------------------------------------------------------------------------------------------------
//               1        amp * Imax           1         15000        2^28                      amp * 2^14
//  iq_exp *  ------- * -------------- * ------------ * -------- * --------- * sintbl  ===> ----------------------
//             15000        Irate         Imax * 1000    16384        2^28                      Irate * 1000
//--------------------------------------------------------------------------------------------------------------------------------------------------
    ltmp                                =   IQdiv(m_obj->prm.amp_cgtc_sin2, m_obj->mot.Irat_1, 14);
    m_obj->prm.kg_cgtc2                 =   ltmp / 1000;
//--------------------------------------------------------------------------------------------------------------------------------------------------
//                          Imax * 15000 * 10 * 2^24               2^24
//                     ---------------------------------   == ------------------
//                         15000 * Irate * Imax * 1000		     100 * Irate
//--------------------------------------------------------------------------------------------------------------------------------------------------
    ltmp								=	(int32)(100) * (m_obj->mot.Irat_1);
    m_obj->prm.kg_tcs                   =   IQdiv(1, ltmp, 24);
//--------------------------------------------------------------------------------------------------------------------------------------------------
    m_obj->prm.kg_tcs_no_rev            =   IQdiv(150, m_obj->mot.Imax_1, 15);
//--------------------------------------------------------------------------------------------------------------------------------------------------
    m_obj->prm.k_pos_to_tbinx           =   ((int64)(1) << 36) / (int64)(m_obj->rsv.prm.line_num_3);
	
    ltmp                                =   m_obj->mot.PPN_1 * m_obj->prm.harm_num_sin;
    m_obj->prm.k_pos_to_sin_inx			=	(m_obj->prm.k_pos_to_tbinx * ltmp) >> 2;                                             // the total circle of PPN * num * 1024

    m_obj->prm.k_pos_to_sin2_inx        =   (m_obj->prm.k_pos_to_tbinx * (int32)(m_obj->mot.PPN_1)) >> 1;                        // the total circle of PPN * 2 * 1024
//--------------------------------------------------------------------------------------------------------------------------------------------------
//                          amp * 15000                          amp * 30
//                     ----------------------- * 2^15    ===  --------------
//                       1000 * Imax * 16384                       Imax
//--------------------------------------------------------------------------------------------------------------------------------------------------
    ltmp                                =   (30 * m_obj->prm.amp2_cgtc_sin)/(int32)(m_obj->mot.Imax_1);
    m_obj->prm.kg_cgtc_neg              =   IQSatLimit(ltmp, 32767, 0);
//--------------------------------------------------------------------------------------------------------------------------------------------------
//               1        amp * Imax           1         15000        2^28                      amp * 2^14
//  iq_exp *  ------- * -------------- * ------------ * -------- * --------- * sintbl  ===> ----------------------
//             15000        Irate         Imax * 1000    16384        2^28                      Irate * 1000
//--------------------------------------------------------------------------------------------------------------------------------------------------
   ltmp                                 =   IQdiv(m_obj->prm.amp2_cgtc_sin2, m_obj->mot.Irat_1, 14);
   m_obj->prm.kg_cgtc2_neg              =   ltmp / 1000;
//-------------------------------------------------------------------------------------------------------------------------------------------------
   m_obj->prm.kg_cgtc_rt                =   m_obj->prm.kg_cgtc;
   m_obj->prm.kg_cgtc2_rt               =   m_obj->prm.kg_cgtc2;
//-------------------------------------------------------------------------------------------------------------------------------------------------
    m_obj->pfInitCurrCtlObj             =	KpiInitCurrCtlObj;

    if ((m_obj->mot.mot_type == 2) || (m_obj->mot.mot_type == 3))
    {
        m_obj->pfCurrCtlObj                 =   KpiDcMotCurrCtlObj;
    }
    else
    {
        m_obj->pfCurrCtlObj                 =	KpiCurrCtlObj;
    }

    m_obj->pfRstCurrCtlObj              =	KpiRstCurrCtlObj;

	return	TRUE;
}

//*********************************************************************************************************
//*                                  CURRENT CONTROL OBJECT 
//*
//* Description: This function is used to current control object in servo system
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system current control object
//*				 m_idr		is a pointer to id reference
//*				 m_iqr		is a pointer to iq reference
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiCurrCtlObj(CURR_CTL_OBJ * m_obj, int16 * m_idr, int16 * m_iqr)
{
//////////////////////////////////////////////////////////////////////////////////////////////////////////
	int16	ia, ib, ic;
    int16	id_rin, iq_rin, iqr_sat;
	int16	id_ref, iq_ref;
	int16	id, iq;
    int16	ud, uq, udc, uqc, uff;
	Uint16	da, db, dc;

	udc		=	0;
	uqc		=	0;
//--------------------------------------------------------------------------------------------------------
	if (m_obj->prm.mask_flag.bit.FWK == 0)
	{
        m_obj->fwk.pfFwkCompCtl(&m_obj->fwk, &m_obj->ud, &m_obj->uq, &iqr_sat, m_idr, &id_rin);

        if ((m_obj->prm.mask_flag.bit.IQRC == 0) && (((m_obj->uq > 0) &&  ((*m_iqr) > 0)) || ((m_obj->uq < 0) &&  ((*m_iqr) < 0))))
        {
            iq_rin      =   IQSatLimit((*m_iqr), iqr_sat, -iqr_sat);
        }
        else
        {
            iq_rin      =   *m_iqr;
        }
	}
	else
	{
		id_rin  =   *m_idr;
        iq_rin  =   *m_iqr;
	}
//--------------------------------------------------------------------------------------------------------
	if (m_obj->prm.mask_flag.bit.MCGC == TRUE)
	{	
        KpiCoggingTqrComp(m_obj);
//--------------------------------------------------------------------------------------------------------
		if (m_obj->prm.mask_flag.bit.CGEN == TRUE)
		{
			iq_rin			=	iq_rin;		  	
		}
		else
		{
            iq_rin			=	iq_rin + m_obj->cgtqc + m_obj->sin_cgtqc + m_obj->sin_cgtqc2;
		}
	}
//--------------------------------------------------------------------------------------------------------
    iq_rin      =   IQSatLimit(iq_rin, m_obj->pro.irt_foldbk_lim, -m_obj->pro.irt_foldbk_lim);
//--------------------------------------------------------------------------------------------------------
    m_obj->lpf.pfIdqRefLpf(&m_obj->lpf, &id_rin, &iq_rin, &id_ref, &iq_ref);
//--------------------------------------------------------------------------------------------------------
	m_obj->adc.pfGetCurrFb(&m_obj->adc, &ia, &ib, &ic);

	m_obj->dqtr.pfMotorAbcToDq(&m_obj->dqtr, &m_obj->rsv.pos_elec, &ia, &ib, &ic, &id, &iq);
//--------------------------------------------------------------------------------------------------------
	if (m_obj->prm.mask_flag.bit.DVCP == 0)
	{
		m_obj->dcop.pfDecoupVoltComp(&m_obj->dcop, &m_obj->mot, &m_obj->ctl, &m_obj->rsv, &udc, &uqc, &udc, &uqc);
	}
//--------------------------------------------------------------------------------------------------------
    if (m_obj->prm.mask_flag.bit.UFFD == TRUE)
    {
        KpiVoltFeedforwardComp(&m_obj->uffd, &iq_ref, &uff);
        uqc                 =   uqc + uff;
    }
//--------------------------------------------------------------------------------------------------------
	m_obj->ctl.pfCurrCloseLoopCtrl(&m_obj->ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);

	m_obj->ud			=	ud;
	m_obj->uq			=	uq;

//--------------------------------------------------------------------------------------------------------
	if (m_obj->prm.mask_flag.bit.SVM == 0)
	{
		m_obj->ovm.pfSpaceVectorPwm(&m_obj->ovm, &m_obj->rsv.pos_elec2, &ud, &uq);
	}
	else
//--------------------------------------------------------------------------------------------------------
	{
		m_obj->dqtr.pfMotorDqToAbc(&m_obj->dqtr, &m_obj->ua, &m_obj->ub, &m_obj->uc, &ud, &uq);

		if (m_obj->prm.mask_flag.bit.OVM == 0)
		{
			m_obj->ovm.pfVoltOverModulComp(&m_obj->ovm, &m_obj->ua, &m_obj->ub, &m_obj->uc);
		}
		else
		{
			m_obj->ovm.va		=	IQSatLimit(m_obj->ua, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
			m_obj->ovm.vb		=	IQSatLimit(m_obj->ub, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
			m_obj->ovm.vc		=	IQSatLimit(m_obj->uc, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
		}
		m_obj->ovm.pfSinPwm(&m_obj->ovm);
	}
//--------------------------------------------------------------------------------------------------------
	if (m_obj->prm.mask_flag.bit.DTCP == 0)
	{
		m_obj->dtcp.pfDeadZoneDelayComp(&m_obj->dtcp, &m_obj->dqtr, &m_obj->ovm, &m_obj->ctl, &m_obj->adc, &da, &db, &dc);

		m_obj->drv.pfSetIgbtPwmDuty(&m_obj->drv, &da, &db, &dc, m_obj->prm.axis_sn);
	}
	else
	{
		m_obj->drv.pfSetIgbtPwmDuty(&m_obj->drv, &m_obj->ovm.da, &m_obj->ovm.db, &m_obj->ovm.dc, m_obj->prm.axis_sn);
	}

	return TRUE;
}

//*********************************************************************************************************
//*                                  CURRENT CONTROL OBJECT MODULE RESET
//*
//* Description: This function is used to reset current control object variable in servo system
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system current control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiRstCurrCtlObj(CURR_CTL_OBJ * m_obj)
{
//--------------------------------------------------------------------------------------------------------
	m_obj->ctl.pfInitCurrLoopVar(&m_obj->ctl);
	m_obj->fwk.pfInitFwkCompVar(&m_obj->fwk);
	m_obj->lpf.pfInitIdqFilterVar(&m_obj->lpf);
    KpiInitVolFeedforwardVar(&m_obj->uffd);

	m_obj->ud			=		0;
	m_obj->uq			=		0;
	m_obj->ua			=		0;																// initialization of global ua variable
	m_obj->ub			=		0;																// initialization of global ub variable
	m_obj->uc			=		0;																// initialization of global uc variable
	m_obj->cgtqc		=		0;		
    m_obj->iqr_exp      =       0;

    m_obj->iqr_tqc_est  =       0;
    m_obj->tqc_lpf_acc  =       0;
    m_obj->uqr_acc      =       0;
    m_obj->fre_out      =       0;
    m_obj->iact_vf      =       0;

    m_obj->tbl_ofst_rt                  =   0;
    m_obj->sin_ofst_rt                  =   0;
    m_obj->sin2_ofst_rt                 =   0;
    m_obj->ofst_sw_cnt                  =   0;
    m_obj->pos_neg_flag                 =   FALSE;
//--------------------------------------------------------------------------------------------------------
	return TRUE;
}						



//*********************************************************************************************************
//*                                  COGGING TORQUE COMPENSATION
//*
//* Description: This function is used to do motor cogging torque compensation
//*
//*
//* Arguments  : m_obj		is a pointer to servo system current control object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16       KpiCoggingTqrComp(CURR_CTL_OBJ * m_obj)
{
    int16   tmp, tmp2, delt_ofst;
    int32	ltmp, ltmp2;
    int64   enc_acc_tmp;
    Uint16  utmp;
//--------------------------------------------------------------------------------------------------------
    if (m_obj->prm.cfg_opt.bit.AOICGC == FALSE)
    {
        enc_acc_tmp         =   m_obj->rsv.pos_in;
    }
    else
    {
        enc_acc_tmp         =   m_obj->rsv.acc_enc_fb;
    }
//---------------------------------------------------------------------------------------------------------
    if (m_obj->prm.cfg_opt.bit.CGTOFSTSW != FALSE)
    {
        if (m_obj->rsv.prm.seq_dir != 1)
        {
            ltmp            =   m_obj->rsv.spd;
        }
        else
        {
            ltmp            =   -m_obj->rsv.spd;
        }

        if (ltmp > m_obj->prm.ofst_sw_spd_lim)
        {
            m_obj->pos_neg_flag             =   FALSE;
        }
        else if (ltmp < (-m_obj->prm.ofst_sw_spd_lim))
        {
            m_obj->pos_neg_flag             =   TRUE;
        }

        if ((m_obj->ofst_sw_cnt < m_obj->prm.ofst_sw_tim) && (m_obj->pos_neg_flag != TRUE))
        {
            m_obj->ofst_sw_cnt++;
        }
        else if ((m_obj->ofst_sw_cnt > 0) && (m_obj->pos_neg_flag != FALSE))
        {
            m_obj->ofst_sw_cnt--;
        }
        else
        {;}
//---------------------------------------------------------------------------------------------------------
        if (m_obj->prm.cfg_opt.bit.CGTBLBDIR != FALSE)
        {
            tmp                =   m_obj->prm.cgtbl_ofst - m_obj->prm.cgtbl_ofst2;
            tmp2               =   2048;

            if ((tmp >= (-tmp2)) && (tmp <= tmp2))                      // for the shortest path alignment
            {
                delt_ofst       =   tmp;
            }
            else if (tmp > tmp2)
            {
                delt_ofst       =   tmp - 4096;
            }
            else if (tmp < (-tmp2))
            {
                delt_ofst       =   tmp + 4096;
            }

            tmp                             =   ((int32)(delt_ofst) * (int32)(m_obj->ofst_sw_cnt)) / m_obj->prm.ofst_sw_tim;
            utmp                            =   m_obj->prm.cgtbl_ofst2 + tmp;

            m_obj->tbl_ofst_rt              =   (utmp & 0x0fff);
        }
        else
        {
            m_obj->tbl_ofst_rt              =   0;
        }
//---------------------------------------------------------------------------------------------------------
        if (m_obj->prm.cfg_opt.bit.CGTSINBDIR != FALSE)
        {
            tmp                =   m_obj->prm.cgtc_ofst - m_obj->prm.cgtc_sin_ofst2;
            tmp2               =   512;

            if ((tmp >= (-tmp2)) && (tmp <= tmp2))                      // for the shortest path alignment
            {
                delt_ofst       =   tmp;
            }
            else if (tmp > tmp2)
            {
                delt_ofst       =   tmp - 1024;
            }
            else if (tmp < (-tmp2))
            {
                delt_ofst       =   tmp + 1024;
            }

            tmp                             =   ((int32)(delt_ofst) * (int32)(m_obj->ofst_sw_cnt)) / m_obj->prm.ofst_sw_tim;
            utmp                            =   m_obj->prm.cgtc_sin_ofst2 + tmp;

            m_obj->sin_ofst_rt              =   (utmp & 0x03ff);
//------------------------------------------------------------------------------------------------------------
            if (m_obj->pos_neg_flag != TRUE)
            {
                m_obj->prm.kg_cgtc_rt       =   m_obj->prm.kg_cgtc;
            }
            else
            {
                m_obj->prm.kg_cgtc_rt       =   m_obj->prm.kg_cgtc_neg;
            }
        }
        else
        {
            m_obj->sin_ofst_rt              =   m_obj->prm.cgtc_ofst;
            m_obj->prm.kg_cgtc_rt           =   m_obj->prm.kg_cgtc;
        }
//-------------------------------------------------------------------------------------------------------------
        if (m_obj->prm.cfg_opt.bit.CGTSIN2BDIR != FALSE)
        {
            tmp                =   m_obj->prm.cgtc_ofst2 - m_obj->prm.cgtc_sin2_ofst2;
            tmp2               =   512;

            if ((tmp >= (-tmp2)) && (tmp <= tmp2))                      // for the shortest path alignment
            {
                delt_ofst       =   tmp;
            }
            else if (tmp > tmp2)
            {
                delt_ofst       =   tmp - 1024;
            }
            else if (tmp < (-tmp2))
            {
                delt_ofst       =   tmp + 1024;
            }

            tmp                             =   ((int32)(delt_ofst) * (int32)(m_obj->ofst_sw_cnt)) / m_obj->prm.ofst_sw_tim;
            utmp                            =   m_obj->prm.cgtc_sin2_ofst2 + tmp;

            m_obj->sin2_ofst_rt             =   (utmp & 0x03ff);
//------------------------------------------------------------------------------------------------------------
            if (m_obj->pos_neg_flag != TRUE)
            {
                m_obj->prm.kg_cgtc2_rt       =   m_obj->prm.kg_cgtc2;
            }
            else
            {
                m_obj->prm.kg_cgtc2_rt       =   m_obj->prm.kg_cgtc2_neg;
            }
        }
        else
        {
            m_obj->sin2_ofst_rt             =   m_obj->prm.cgtc_ofst2;
            m_obj->prm.kg_cgtc2_rt          =   m_obj->prm.kg_cgtc2;
        }
//---------------------------------------------------------------------------------------------------------
    }
    else
    {
        m_obj->tbl_ofst_rt          =   0;
        m_obj->sin_ofst_rt          =   m_obj->prm.cgtc_ofst;
        m_obj->sin2_ofst_rt         =   m_obj->prm.cgtc_ofst2;

        m_obj->prm.kg_cgtc_rt       =   m_obj->prm.kg_cgtc;
        m_obj->prm.kg_cgtc2_rt      =   m_obj->prm.kg_cgtc2;
    }
//---------------------------------------------------------------------------------------------------------
    if (m_obj->prm.mask_flag.bit.TBCE == FALSE)
    {
        ltmp            =   (int64)((int64)(m_obj->prm.k_pos_to_tbinx) * (int64)(enc_acc_tmp)) >> 24;
        ltmp            =   ltmp + m_obj->tbl_ofst_rt;
        ltmp			=	(ltmp & 0x0fff);

        if (m_obj->prm.mask_flag.bit.TCSE == TRUE)
        {
            ltmp2           =   (int32)(gSevCmdBuf[ltmp]) *  (int32)(m_obj->iqr_exp);

            ltmp2           =   ((int64)((int64)(ltmp2) * (int64)(m_obj->prm.kg_tcs)) >> 24);
        }
        else
        {
            ltmp2			=	((int32)(gSevCmdBuf[ltmp]) * m_obj->prm.kg_tcs_no_rev) >> 15 ;
        }
//---------------------------------------------------------------------------------------------------------
        if (m_obj->prm.cfg_opt.bit.KGCGTQTBL != FALSE)
        {
            ltmp2           =   IQmpy(ltmp2, m_obj->prm.kg_cgtc_tbl, 12);
        }
//---------------------------------------------------------------------------------------------------------
        m_obj->cgtqc	=	IQSatLimit(ltmp2, 15000, -15000);
    }
    else
    {
        m_obj->cgtqc    =   0;
    }

//--------------------------------------------------------------------------------------------------------
    if (m_obj->prm.mask_flag.bit.SINT == TRUE)
    {
        ltmp            		=   (int64)((int64)(m_obj->prm.k_pos_to_sin_inx) * (int64)(enc_acc_tmp)) >> 24;
        ltmp					=	ltmp + m_obj->sin_ofst_rt;
        ltmp					=	(ltmp & 0x03ff);

        ltmp2					=	IQmpy(SIN_TBL[ltmp], m_obj->prm.kg_cgtc_rt, 15);
        m_obj->sin_cgtqc		=	IQSatLimit(ltmp2, 15000, -15000);
    }
    else
    {
        m_obj->sin_cgtqc		=	0;
    }
//--------------------------------------------------------------------------------------------------------

    if (m_obj->prm.mask_flag.bit.SINT2 == TRUE)
    {
        ltmp            		=   (int64)((int64)(m_obj->prm.k_pos_to_sin2_inx) * (int64)(enc_acc_tmp)) >> 24;
        ltmp					=	ltmp + m_obj->sin2_ofst_rt;
        ltmp					=	(ltmp & 0x03ff);

        ltmp2                   =   (int32)(SIN_TBL[ltmp]) *  (int32)(m_obj->iqr_exp);
        ltmp2                   =   ((int64)((int64)(ltmp2) * (int64)(m_obj->prm.kg_cgtc2_rt)) >> 28);

        m_obj->sin_cgtqc2       =   IQSatLimit(ltmp2, 15000, -15000);
    }
    else
    {
        m_obj->sin_cgtqc2       =   0;
    }
//--------------------------------------------------------------------------------------------------------
    return  TRUE;
}


//********************************************************************************************************
//*                                VELOCITY CONTROL OBJECT INITIALIZE 
//*
//* Description: This function is used to Initialize the velocity control object in servo system
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system velocity control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitVelCtlObj(VEL_CTL_OBJ * m_obj, void * m_sev, int16 n_axis)
{	
	SERVO_OBJ		* p_sev;
	p_sev		=	(SERVO_OBJ *)(m_sev);
//--------------------------------------------------------------------------------------------------------
	KpiInitVelRefFiltModule(&m_obj->vrf,n_axis);
	KpiInitVelLoopModule(&m_obj->ctl,&p_sev->cur.mot,n_axis);
	KpiInitTqrFiltModule(&m_obj->trf,n_axis);
    KpiInitNolLoopModule(&m_obj->nlc, &p_sev->cur.mot, n_axis);
    KpiInitAutoTunningModule(&m_obj->atn, m_sev, n_axis);
    KpiInitSysIdentifyModule(&m_obj->idf, m_sev, n_axis);
//--------------------------------------------------------------------------------------------------------
	m_obj->pfInitVelCtlObj				=		KpiInitVelCtlObj;
	m_obj->pfRstVelCtlObj				=		KpiRstVelCtlObj;

	return TRUE;
}						


//********************************************************************************************************
//*                                VELOCITY CONTROL OBJECT RESET 
//*
//* Description: This function is used to reset the velocity control object in servo system
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system velocity control object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16		KpiRstVelCtlObj(VEL_CTL_OBJ * m_obj)
{
	m_obj->ctl.pfInitVelLoopVar(&m_obj->ctl);
	m_obj->trf.pfInitTqrFiltVar(&m_obj->trf);
	m_obj->vrf.pfInitVelRefFiltVar(&m_obj->vrf);

	return TRUE;
}				


//********************************************************************************************************
//*                                POSITION CONTROL OBJECT INITIALIZE 
//*
//* Description: This function is used to Initialize the velocity control object in servo system
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system velocity control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16		KpiInitPosCtlObj(POS_CTL_OBJ * m_obj, void * m_sev, int16 n_axis)
{
	SERVO_OBJ		* p_sev;
	p_sev		=	(SERVO_OBJ *)(m_sev);
//--------------------------------------------------------------------------------------------------------	
	KpiInitPosLoopModule(&m_obj->ctl,&p_sev->cur, n_axis);
	KpiInitPcmdFiltModule(&m_obj->fit, n_axis);
    KpiInitFeedFwdModule(&m_obj->ffd, &p_sev->cur, p_sev, n_axis);
    KpiInitPcmdMakerModule(&m_obj->mkr, &p_sev->cur, n_axis);
    KpiInitSeqCtlModule(&m_obj->seq, &p_sev->cur, p_sev, n_axis);
	KpiInitElecGearModule(&m_obj->gear, n_axis);
    KpiInitApioCtlModule(&m_obj->apio, n_axis);
    KpiInitPtInterpolatedModule(&m_obj->ptip, n_axis);
    KpiInitGantryCtlModule(&m_obj->gtry, p_sev, n_axis);
    KpiInitEncOutputElecGearModule(&m_obj->enco, n_axis);
    HalInitMechOrgPosByAbsEnc(&p_sev->cur.rsv, m_sev, p_sev->cur.prm.axis_sn);
//--------------------------------------------------------------------------------------------------------	
	m_obj->pfInitPosCtlObj			=	KpiInitPosCtlObj;
	m_obj->pfRstPosCtlObj			=	KpiRstPosCtlObj;
//--------------------------------------------------------------------------------------------------------	
	return	TRUE;
}

int16		KpiRstPosCtlObj(POS_CTL_OBJ * m_obj ,void * m_sev)
{
	SERVO_OBJ		* p_sev;
	p_sev		=	(SERVO_OBJ *)(m_sev);
//--------------------------------------------------------------------------------------------------------	
	m_obj->ctl.pfInitPosLoopVar(&m_obj->ctl, &p_sev->cur);
	m_obj->fit.pfInitPcmdFiltVar(&m_obj->fit);
    KpiInitFeedFwdVar(&m_obj->ffd, p_sev);
	m_obj->mkr.pfInitPcmdMakerVar(&m_obj->mkr,0);
	m_obj->gear.pfInitElecGearVar(&m_obj->gear);
    p_sev->vel.nlc.pfInitNolLoopVar(&p_sev->vel.nlc);

    KpiInitGantryCtlVar(&m_obj->gtry, p_sev);
	KpiInitApioCtlVar(&m_obj->apio);

    HalInitMechOrgPosByAbsEnc(&p_sev->cur.rsv, m_sev, p_sev->cur.prm.axis_sn);
//--------------------------------------------------------------------------------------------------------
	return	TRUE;
}

//********************************************************************************************************
//*                                SERVO CONTROL OBJECT INITIALIZE 
//*
//* Description: This function is used to Initialize the servo control object 
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitServoObj(SERVO_OBJ * m_obj, int16 n_axis)
{
    KpiInitCurrCtlObj(&m_obj->cur, n_axis);                                                 // initialize current control object
    KpiInitVelCtlObj(&m_obj->vel, m_obj, n_axis);                                           // initialize velocity control object
    KpiInitPosCtlObj(&m_obj->pos, m_obj, n_axis);                                           // initialize position control object
    KpiInitFluxPosAdjModule(&m_obj->mfj, m_obj, n_axis);                                    // initialize flux position adjust
    KpiInitModelParaDetecModule(&m_obj->mpd, m_obj, n_axis);                                // initialize model parameter detect module
    KpiInitDistObserverModule(&m_obj->dob, m_obj, n_axis);                                  // initialize disturbance observer module
    KpiInitVelObserverModule(&m_obj->vob, m_obj, n_axis);                                   // initialize velocity observer module

    KpiInitIteratLearnCtlModule(&m_obj->ilc, n_axis);                                       // initialize iterative learn control module
    KpiInitPreFitCtlModule(&m_obj->prft, n_axis);                                           // initialize
    KpiInitPreLoopModule(&m_obj->prec, n_axis);                                             // initialize pressure loop control module

    KpiInitRotorFluxEstModule(&m_obj->fob, m_obj, n_axis);                                  // initialize rotor flux estimate module
    ApiInitEmbeddedAppModule(&m_obj->ebap, n_axis);                                         // initialize embedded application module

    KpiInitImVfCurrPeakSupModule(&m_obj->imcps, n_axis);                                    // initialize inductor motor current peak suppression module
    KpiInitImRotorFluxEstModule(&m_obj->imfob, m_obj, n_axis);                              // initialize inductor motor rotor flux estimate module

    KpiInitSafeFuncModule(&m_obj->safe, n_axis);                                            // initialize safety function module
    KpiInitSweepTestModule(&m_obj->swp);                                                    // initialize sweep frequency test module
//--------------------------------------------------------------------------------------------------------	
    m_obj->pfInitServoObj		=	KpiInitServoObj;                                        // initialize servo system object
    m_obj->pfInitServoObjVar	=	KpiInitServoObjVar;                                     // initialize servo system object variable
	return	TRUE;
}

//********************************************************************************************************
//*                               SERVO CONTROL OBJECT VARIABLE INITIALIZE 
//*
//* Description: This function is used to Initialize the servo control object 
//*              
//*
//* Arguments  : m_obj		is a pointer to servo system control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitServoObjVar(SERVO_OBJ * m_obj)
{
	m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
	m_obj->vel.pfRstVelCtlObj(&m_obj->vel);
	m_obj->pos.pfRstPosCtlObj(&m_obj->pos, m_obj);

	return	TRUE;
}


int16       KpiDcMotCurrCtlObj(CURR_CTL_OBJ *m_obj, int16 * m_idr, int16 * m_iqr)
{
    int16   iq_ref, iq_ref_tmp, uq_ref;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    iq_ref_tmp      =   IQSatLimit((*m_iqr), m_obj->pro.irt_foldbk_lim, -m_obj->pro.irt_foldbk_lim);

    KpiDcIqRefLpf(&m_obj->lpf, &iq_ref_tmp, &iq_ref);

    KpiDcMotCurrCloseLoopCtl(&m_obj->ctl, &m_obj->adc.ia, &iq_ref, &uq_ref);

    KpiSetDcMotHPwmDuty(&m_obj->ovm, &uq_ref);

    HalSetIgbtPwmDuty(&m_obj->drv, &m_obj->ovm.da, &m_obj->ovm.db, &m_obj->ovm.dc, m_obj->prm.axis_sn);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


int16       KpiSenLesPmsmCurrCtlObj(CURR_CTL_OBJ *m_obj, void * m_sev, Uint16 * m_phie, int16 * m_idr, int16 * m_iqr)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    int16   ialp, ibeta;
    int16	id_ref, iq_ref, id_rin, iq_rin;
    int16	id, iq, iqr_sat;
    int16	ud, uq;
    int16   ualp, ubeta;
    int16   udc, uqc;
    Uint16  phie;

    SERVO_OBJ		* p_sev;
    p_sev                   =	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    phie                    =   *m_phie;
    udc                     =   0;
    uqc                     =   0;

    if (m_obj->prm.mask_flag.bit.FWK == 0)
    {
        KpiFwkCompCtl(&m_obj->fwk, &m_obj->ud, &m_obj->uq, &iqr_sat, m_idr, &id_rin);

        if ((m_obj->prm.mask_flag.bit.IQRC == 0) && (((m_obj->uq > 0) &&  ((*m_iqr) > 0)) || ((m_obj->uq < 0) &&  ((*m_iqr) < 0))))
        {
            iq_rin      =   IQSatLimit((*m_iqr), iqr_sat, -iqr_sat);
        }
        else
        {
            iq_rin      =   *m_iqr;
        }
    }
    else
    {
        id_rin          =   *m_idr;
        iq_rin          =   *m_iqr;
    }

    KpiIdqRefLpf(&m_obj->lpf, &id_rin, &iq_rin, &id_ref, &iq_ref);

    KpiMotorAbcToAlpBeta(&m_obj->dqtr, &m_obj->adc.ia, &m_obj->adc.ib, &m_obj->adc.ic, &ialp, &ibeta);

    KpiMotorAlpBetaToDq(&m_obj->dqtr, &phie, &id, &iq, &ialp, &ibeta);

    KpiCurrCloseLoopCtrl(&m_obj->ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);

    KpiMotorDqToAlpBeta(&m_obj->dqtr, &phie, &ud, &uq, &ualp, &ubeta);

    KpiMotorAlpBetaToAbc(&m_obj->dqtr, &m_obj->ua, &m_obj->ub, &m_obj->uc, &ualp, &ubeta);

    m_obj->ud			=	ud;
    m_obj->uq			=	uq;
//--------------------------------------------------------------------------------------------------------
    KpiPmsmRotorFluxEst(&p_sev->fob, p_sev, &ualp, &ubeta, &ialp, &ibeta);
//--------------------------------------------------------------------------------------------------------
    if (m_obj->prm.mask_flag.bit.OVM == 0)
    {
        KpiVoltOverModulComp(&m_obj->ovm, &m_obj->ua, &m_obj->ub, &m_obj->uc);
    }
    else
    {
        m_obj->ovm.va		=	IQSatLimit(m_obj->ua, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
        m_obj->ovm.vb		=	IQSatLimit(m_obj->ub, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
        m_obj->ovm.vc		=	IQSatLimit(m_obj->uc, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
    }
    KpiSinPwm(&m_obj->ovm);

    HalSetIgbtPwmDuty(&m_obj->drv, &m_obj->ovm.da, &m_obj->ovm.db, &m_obj->ovm.dc, m_obj->prm.axis_sn);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//********************************************************************************************************
//*                                 CONVERT FREQUENT TO VOLTAGE
//*
//* Description: This function is used to onvert frequent to voltage in IM VF control
//*
//*
//* Arguments  : m_obj		is a pointer to servo system control object
//*              m_fre      is a pointer to servo system frequent variable
//*              m_volt     is a pointer to servo system volt variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16       KpiFreToVoltTransImVf(CURR_CTL_OBJ *m_obj, int32 * m_fre, int16 * m_volt)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    int32   fre_rt, ltmp, ltmp2, ltmp3;
    int32   volt0, volt1, fre0, fre1;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    fre_rt              =   *m_fre;

    switch (m_obj->prm.im_vf_type)
    {
        case	SP_IM_VFTP:
        {
            ltmp2       =   m_obj->prm.v1_vf_seg    -   m_obj->prm.v0_vf_seg;
            ltmp        =   ((int64)(ltmp2) * (int64)(fre_rt))/(int64)(m_obj->prm.f1_vf_seg) + m_obj->prm.v0_vf_seg;

            *m_volt     =   IQSatLimit(ltmp, 32767, 0);
            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    MP_IM_VFTP:
        {
            if (fre_rt < m_obj->prm.f1_vf_seg)
            {
                fre0        =   0;
                fre1        =   m_obj->prm.f1_vf_seg;
                volt0       =   m_obj->prm.v0_vf_seg;
                volt1       =   m_obj->prm.v1_vf_seg;
            }
            else if (fre_rt < m_obj->prm.f2_vf_seg)
            {
                fre0        =   m_obj->prm.f1_vf_seg;
                fre1        =   m_obj->prm.f2_vf_seg;

                volt0       =   m_obj->prm.v1_vf_seg;
                volt1       =   m_obj->prm.v2_vf_seg;
            }
            else if (fre_rt < m_obj->prm.f3_vf_seg)
            {
                fre0        =   m_obj->prm.f2_vf_seg;
                fre1        =   m_obj->prm.f3_vf_seg;

                volt0       =   m_obj->prm.v2_vf_seg;
                volt1       =   m_obj->prm.v3_vf_seg;
            }
            else
            {
                fre0        =   m_obj->prm.f3_vf_seg;
                fre1        =   fre_rt;

                volt0       =   m_obj->prm.v3_vf_seg;
                volt1       =   m_obj->prm.v3_vf_seg;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            ltmp            =   fre1 - fre0;
            ltmp2           =   volt1 - volt0;
            ltmp3           =   fre_rt - fre0;

            if (ltmp != 0)
            {
                ltmp            =   ((int64)(ltmp2) * (int64)(ltmp3))/(int64)(ltmp) + volt0;
            }
            else
            {
                ltmp            =   volt0;
            }

            *m_volt         =   IQSatLimit(ltmp, 32767, 0);

            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    SQUA_IM_VFTP:
        {
            *m_volt     =   0;
            break;
        }
        default:
        {
            break;
            *m_volt     =   0;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



int16       KpiSenLesAsynMotCurrCtlObj(CURR_CTL_OBJ *m_obj, void * m_sev, Uint16 * m_phie, int16 * m_idr, int16 * m_iqr)                 // initialize sensorless pmsm current control object
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    int16   ialp, ibeta;
    int16	id_ref, iq_ref, id_rin, iq_rin;
    int16	id, iq, iqr_sat;
    int16	ud, uq;
    int16   ualp, ubeta;
    int16   udc, uqc;
    Uint16	da, db, dc;
    Uint16  phie;

    SERVO_OBJ		* p_sev;
    p_sev                   =	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    phie                    =   *m_phie;
    udc                     =   0;
    uqc                     =   0;

    if (m_obj->prm.mask_flag.bit.FWK == 0)
    {
        KpiFwkCompCtl(&m_obj->fwk, &m_obj->ud, &m_obj->uq, &iqr_sat, m_idr, &id_rin);

        if ((m_obj->prm.mask_flag.bit.IQRC == 0) && (((m_obj->uq > 0) &&  ((*m_iqr) > 0)) || ((m_obj->uq < 0) &&  ((*m_iqr) < 0))))
        {
            iq_rin      =   IQSatLimit((*m_iqr), iqr_sat, -iqr_sat);
        }
        else
        {
            iq_rin      =   *m_iqr;
        }
    }
    else
    {
        id_rin          =   *m_idr;
        iq_rin          =   *m_iqr;
    }

    KpiIdqRefLpf(&m_obj->lpf, &id_rin, &iq_rin, &id_ref, &iq_ref);

    KpiMotorAbcToAlpBeta(&m_obj->dqtr, &m_obj->adc.ia, &m_obj->adc.ib, &m_obj->adc.ic, &ialp, &ibeta);

    KpiMotorAlpBetaToDq(&m_obj->dqtr, &phie, &id, &iq, &ialp, &ibeta);

    KpiCurrCloseLoopCtrl(&m_obj->ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);

    KpiMotorDqToAlpBeta(&m_obj->dqtr, &phie, &ud, &uq, &ualp, &ubeta);

    KpiMotorAlpBetaToAbc(&m_obj->dqtr, &m_obj->ua, &m_obj->ub, &m_obj->uc, &ualp, &ubeta);

    m_obj->ud			=	ud;
    m_obj->uq			=	uq;
//--------------------------------------------------------------------------------------------------------
    KpiImRotorFluxEst(&p_sev->imfob, p_sev, &phie, &id_ref, &ualp, &ubeta, &ialp, &ibeta);
//--------------------------------------------------------------------------------------------------------
    if (m_obj->prm.mask_flag.bit.SVM == 0)
    {
        KpiSpaceVectorPwm(&m_obj->ovm, &phie, &ud, &uq);
    }
    else
    {
        if (m_obj->prm.mask_flag.bit.OVM == 0)
        {
            KpiVoltOverModulComp(&m_obj->ovm, &m_obj->ua, &m_obj->ub, &m_obj->uc);
        }
        else
        {
            m_obj->ovm.va		=	IQSatLimit(m_obj->ua, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
            m_obj->ovm.vb		=	IQSatLimit(m_obj->ub, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
            m_obj->ovm.vc		=	IQSatLimit(m_obj->uc, m_obj->ovm.prm.ov_ulim, m_obj->ovm.prm.ov_llim);
        }
        KpiSinPwm(&m_obj->ovm);
    }


    if (m_obj->prm.mask_flag.bit.DTCP == 0)
    {
        KpiDeadZoneDelayComp(&m_obj->dtcp, &m_obj->dqtr, &m_obj->ovm, &m_obj->ctl, &m_obj->adc, &da, &db, &dc);

        HalSetIgbtPwmDuty(&m_obj->drv, &da, &db, &dc, m_obj->prm.axis_sn);
    }
    else
    {
        HalSetIgbtPwmDuty(&m_obj->drv, &m_obj->ovm.da, &m_obj->ovm.db, &m_obj->ovm.dc, m_obj->prm.axis_sn);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

////////////////////////////////////////////////// no more ///////////////////////////////////////////////////
