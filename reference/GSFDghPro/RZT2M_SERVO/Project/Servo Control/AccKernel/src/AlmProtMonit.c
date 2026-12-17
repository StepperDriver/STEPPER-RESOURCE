//=========================================================================================================
// project		:	servo system alarm & protect manage 
// File			:	AlmProtMonit.c
// discription	:	use in servo system alarm & protect manage
//	
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g		
// date			:	2014/08/28
// copyright(C)	:	googoltech	(2013-2016)	
//=========================================================================================================
#include	"DspCpu.h"
#include	"MotorParams.h"
#include	"Kernel.h"
#include	"HalResource.h"
#include	"VirFloatMath.h"   
#include	"HalMeasDrive.h"
#include    "PrmMacroDef.h"
#include	"SevObjMang.h"
#include	"SevTaskSched.h"

#include	"AlmProtMonit.h"



//*********************************************************************************************************
//*                                    GROBAL VARIABLE PROTOTYPES
//*********************************************************************************************************

//*********************************************************************************************************
//*                                    ALARM MODULE INITIALIZATION
//*
//* Description: This function is used to initialize alarm & protect module in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	AlmInitAlarmModule(DRV_PROC * m_proc, PMSM_PARAMS * m_pmsm, int16 n_axis)
{
	int32	ltmp;
	int64	lltmp;
	Uint16	utmp;
	Uint32	lutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_ALL, &lutmp);
		m_proc->prm.alm_mask_flag.all			=	lutmp;

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_TS, &utmp);
		m_proc->prm.ts							=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_OC_TF, &utmp);
		m_proc->prm.oc_tf						=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_OL_TF, &utmp);
		m_proc->prm.ol_tf						=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_KG_OC, &utmp);
		m_proc->prm.kg_oc						=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_KG_OL, &utmp);
		m_proc->prm.kg_ol						=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_K_LPF_VDC, &utmp);
		m_proc->prm.k_lpf_vdc					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_VDC_ULIM_2, &utmp);
		m_proc->prm.vdc_ulim_2					=	IQSatLimit(utmp, 10000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_VDC_LLIM_2, &utmp);
		m_proc->prm.vdc_llim_2					=	IQSatLimit(utmp, 10000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_BK_ULIM_2, &utmp);
		m_proc->prm.bk_ulim_2					=	IQSatLimit(utmp, 10000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_BK_LLIM_2, &utmp);
		m_proc->prm.bk_llim_2					=	IQSatLimit(utmp, 10000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_RTF_TP_LIM, &utmp);
		m_proc->prm.rtf_tp_lim					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_IGBT_TP_LIM, &utmp);
		m_proc->prm.igbt_tp_lim					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_K_LPF_OT, &utmp);
		m_proc->prm.k_lpf_ot					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FANT_ULIM, &utmp);
		m_proc->prm.fant_ulim					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FANT_LLIM, &utmp);
		m_proc->prm.fant_llim					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_K_LPF_SPD, &utmp);
		m_proc->prm.k_lpf_spd					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_PRE_ULIM, &utmp);
		m_proc->prm.pre_ulim					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_PEAK_CURR_LIM, &utmp);
		m_proc->prm.peak_curr_lim				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_BRAKE_EN, &utmp);
		m_proc->prm.brake_en					=	(int16)(utmp);	

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_ULIM, &utmp);
		m_proc->prm.sinc_ipeak_ulim				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_LLIM, &utmp);
		m_proc->prm.sinc_ipeak_llim				=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_MOT_TP_LIM, &utmp);
		m_proc->prm.mot_tp_lim					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_MPLB_IERR_LIM, &utmp);
		m_proc->prm.mplb_ierr_lim				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_MPLB_SPD_LIM, &utmp);
		m_proc->prm.mplb_spd_lim				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_K_LPF_MPLB, &utmp);
		m_proc->prm.k_lpf_mplb					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_POS_ERR_LIM, &lutmp);
		m_proc->prm.pos_err_lim					=	(int32)(lutmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_STO_DELAY_TIM, &utmp);
		m_proc->prm.sto_delay_tim				=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_PHA_IN_BK_LIM, &utmp);
		m_proc->prm.pha_in_bk_lim				=	IQSatLimit(utmp, 32767, 0);
		
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_SELF_CHECK_TIM, &utmp);
        m_proc->prm.self_check_tim				=	IQSatLimit(utmp, 32767, 1);         					// unit [ms]

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_UV_DELAY_TIM, &utmp);
        m_proc->prm.uv_delay_tim                =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_I_RATE_RETRA, &utmp);
        m_proc->prm.I_rate_retra                =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_I_HOLD_TIM, &utmp);
        m_proc->prm.I_hold_tim                  =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_K_LPF_RETRA, &lutmp);
        m_proc->prm.k_lpf_retra                 =	IQSatLimit(lutmp, 0x1000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_SPD_ERR_LIM, &utmp);
        m_proc->prm.spd_err_lim                 =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_SPD_ERR_WIN_TIM, &utmp);
        m_proc->prm.spd_err_win_tim             =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_POS_ERR_WIN_TIM, &utmp);
        m_proc->prm.pos_err_win_tim             =   IQSatLimit(utmp, 32767, 1);
		
		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_SYNC_POS_ERR_LIM, &lutmp);
        m_proc->prm.sync_pos_err_lim			=	IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_DRV_OL_TF, &utmp);
        m_proc->prm.drv_ol_tf                   =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_DRV_I_RATED, &utmp);
        m_proc->prm.drv_i_rate                  =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_ENC_POS, &lutmp);
        m_proc->prm.muti_enc_pos                =   (int32)(lutmp);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_USR_POS, &lutmp);
        m_proc->prm.muti_usr_pos                =   (int32)(lutmp);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_POS_LINE_NUM, &lutmp);
        m_proc->prm.muti_pos_line_num           =   IQSatLimit(lutmp, 0x7fffffff, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_MUTI_POS_CLR_NUM, &lutmp);
        m_proc->prm.muti_pos_clr_num            =   IQSatLimit(lutmp, 0x7fffffff, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_ALM_OPT_ALL, &utmp);
        m_proc->prm.alm_opt.all                 =   utmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_SEC_ALL, &lutmp);
        m_proc->prm.alm_mask_flag_sec.all       =   lutmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_PRE_ERR_WIN_TIM, &utmp);
        m_proc->prm.pre_err_win_tim             =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_PRE_ERR_LIM, &lutmp);
        m_proc->prm.pre_err_lim                 =   IQSatLimit(lutmp, 0x70000000, 1);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_STALL_VEL_LIM, &utmp);
        m_proc->prm.stall_vel_lim               =       IQSatLimit(utmp, 16384, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_STALL_CURR_LIM, &utmp);
        m_proc->prm.stall_curr_lim              =       IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_STALL_HOLD_TIM, &lutmp);
        m_proc->prm.stall_hold_tim              =       IQSatLimit(lutmp, 0x7fffffff, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_BK_RES_POWER, &utmp);
        m_proc->prm.bk_res_power                =       IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_BK_RES_VALUE, &utmp);
        m_proc->prm.bk_res_value                =       IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_BK_RES_WIN_TIM, &utmp);
        m_proc->prm.bk_res_win_tim              =       IQSatLimit(utmp, 32767, 1);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_SPO_ALM_HOLD_TIM, &lutmp);
        m_proc->prm.spo_alm_hold_tim            =       IQSatLimit(lutmp, 0x70000000, 1);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_PRE_LLIM, &utmp);
        m_proc->prm.pre_llim                    =       utmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_ICONT, &utmp);
        m_proc->prm.foldbk_icont                =       IQSatLimit(utmp, 15000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_IPEAK, &utmp);
        m_proc->prm.foldbk_ipeak                =       IQSatLimit(utmp, 15000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_IWARN, &utmp);
        m_proc->prm.foldbk_iwarn                =       IQSatLimit(utmp, 15000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_IFAULT, &utmp);
        m_proc->prm.foldbk_ifault               =       IQSatLimit(utmp, 15000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_KG_RECV, &utmp);
        m_proc->prm.foldbk_kg_recv              =       IQSatLimit(utmp, 10000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_RMP_STEP, &utmp);
        m_proc->prm.foldbk_rmp_step             =       IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_DELAY_TIM, &lutmp);
        m_proc->prm.foldbk_delay_tim            =       IQSatLimit(lutmp, 0x10000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_RECOVER_TIM, &lutmp);
        m_proc->prm.foldbk_recover_tim          =       IQSatLimit(lutmp, 0x10000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_FOLDBK_TF_TIM, &lutmp);
        m_proc->prm.foldbk_tf_tim               =       IQSatLimit(lutmp, 0x10000000, 1);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_MOT_WARN_TP_LIM, &utmp);
        m_proc->prm.mot_warn_tp_lim             =       IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_HEV_TP_LIM, &utmp);
        m_proc->prm.hev_tp_lim                  =       IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PRO_PRM_HEV_WARN_TP_LIM, &utmp);
        m_proc->prm.hev_warn_tp_lim             =       IQSatLimit(utmp, 32767, 1);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PRO_PRM_DEFS_ERR_LIM, &lutmp);
        m_proc->prm.defs_err_lim                =       IQSatLimit(lutmp, 0x10000000, 1);
//--------------------------------------------------------------------------------------------------------
	}
	else
	{
		m_proc->prm.alm_mask_flag.all			=		0;													// alarm mask bit
		m_proc->prm.alm_mask_flag.bit.OS		=		0;
		m_proc->prm.alm_mask_flag.bit.UV		=		1;
		m_proc->prm.alm_mask_flag.bit.OPRE		=		1;
		m_proc->prm.alm_mask_flag.bit.ResErr	=		1;
		m_proc->prm.alm_mask_flag.bit.BrkPh		=		1;
//--------------------------------------------------------------------------------------------------------
		m_proc->prm.ts						=		1000;												// unit[1us]

		m_proc->prm.oc_tf					=		300;												// unit[0.01s]
		m_proc->prm.ol_tf					=		6000;												// unit[0.01s]				

		m_proc->prm.kg_oc					=		IQ13(2.0);											// over current protect point Irate%
		m_proc->prm.kg_ol					=		IQ13(1.1);											// over loader protect point Irate%	
	
		m_proc->prm.k_lpf_vdc				=		IQ15(0.25);											// Q15

		m_proc->prm.vdc_ulim_2				=		4500;
		m_proc->prm.vdc_llim_2				=		1500;

		m_proc->prm.bk_ulim_2				=		4200;
		m_proc->prm.bk_llim_2				=		4000;
//--------------------------------------------------------------------------------------------------------
		m_proc->prm.mot_tp_lim				=		8400;
		m_proc->prm.igbt_tp_lim				=		8400;

		m_proc->prm.k_lpf_ot				=		IQ15(0.25);											// Q15

		m_proc->prm.fant_ulim				=		5000;
		m_proc->prm.fant_llim				=		4000;	

		m_proc->prm.k_lpf_spd				=		IQ15(0.25);
//--------------------------------------------------------------------------------------------------------
		m_proc->prm.pre_ulim				=		15000;
//--------------------------------------------------------------------------------------------------------
		m_proc->prm.peak_curr_lim			=		25000;
		
		m_proc->prm.brake_en				=		TRUE;		

		m_proc->prm.sinc_ipeak_ulim				=	6500;
		m_proc->prm.sinc_ipeak_llim				=	1500;

		m_proc->prm.mot_tp_lim					=	0;
// motor power line break variable initialization
		m_proc->prm.mplb_ierr_lim				=	1500;
		m_proc->prm.mplb_spd_lim				=	8192;
		m_proc->prm.k_lpf_mplb					=	IQ15(0.1);

		m_proc->prm.pos_err_lim					=	0x60000;

		m_proc->prm.sto_delay_tim				=	50;
		m_proc->prm.pha_in_bk_lim				=	20;

		m_proc->prm.self_check_tim				=	2000;

        m_proc->prm.uv_delay_tim                =   50;
// current retrace parameter initialization
        m_proc->prm.I_rate_retra                =   5000;
        m_proc->prm.I_hold_tim                  =   10000;
        m_proc->prm.k_lpf_retra                 =   IQ24(0.001);

        m_proc->prm.spd_err_lim                 =   327;
        m_proc->prm.spd_err_win_tim             =   20;
        m_proc->prm.pos_err_win_tim             =   20;
		
		m_proc->prm.sync_pos_err_lim			=	10000;

        m_proc->prm.drv_ol_tf                   =   500;
        m_proc->prm.drv_i_rate                  =   50;
// multi cycle absolute value parameter initialization
        m_proc->prm.muti_enc_pos                =   0;
        m_proc->prm.muti_usr_pos                =   0;
        m_proc->prm.muti_pos_line_num           =   65536;
        m_proc->prm.muti_pos_clr_num            =   100;

        m_proc->prm.alm_opt.all                 =   0;
        m_proc->prm.alm_mask_flag_sec.all       =   0;

        m_proc->prm.pre_err_lim                 =   1677721;
        m_proc->prm.pre_err_win_tim             =   20;
//--------------------------------------------------------------------------------------------------------
        m_proc->prm.stall_vel_lim               =   163;
        m_proc->prm.stall_curr_lim              =   7500;
        m_proc->prm.stall_hold_tim              =   2000;

        m_proc->prm.bk_res_power                =   10000;
        m_proc->prm.bk_res_value                =   1000;
        m_proc->prm.bk_res_win_tim              =   10;

        m_proc->prm.spo_alm_hold_tim            =   60000;

        m_proc->prm.pre_llim                    =   -30000;
//--------------------------------------------------------------------------------------------------------
        m_proc->prm.foldbk_icont                =   5000;
        m_proc->prm.foldbk_ipeak                =   15000;
        m_proc->prm.foldbk_iwarn                =   7500;
        m_proc->prm.foldbk_ifault               =   5500;
        m_proc->prm.foldbk_kg_recv              =   IQ13(0.95);

        m_proc->prm.foldbk_rmp_step             =   256;
        m_proc->prm.foldbk_delay_tim            =   2000;
        m_proc->prm.foldbk_recover_tim          =   10000;
        m_proc->prm.foldbk_tf_tim               =   5000;

        m_proc->prm.mot_warn_tp_lim             =   7500;
        m_proc->prm.hev_tp_lim                  =   8500;
        m_proc->prm.hev_warn_tp_lim             =   7500;
//--------------------------------------------------------------------------------------------------------
        m_proc->prm.defs_err_lim                =   100000;
//--------------------------------------------------------------------------------------------------------
	}
/////////////////////////////////////////////////////////////////////////////////////////////////////////

	lltmp							=		(int64)(m_pmsm->Imax_1) << 18;
	lltmp							=		lltmp / (int64)(150000);								// Q18(Imax/10/15000)
	m_proc->prm.kcur_to_nom			=		IQSatLimit(lltmp, 32767, 0);							// Q18	
//--------------------------------------------------------------------------------------------------------
	ltmp							=		(int32)(m_proc->prm.oc_tf) * (int32)(10000) + (int32)(m_proc->prm.ts);
	ltmp							=		IQSatLimit(ltmp, 0x70000000, 1);

	lltmp							=		(int64)(m_proc->prm.ts) << 24;
	lltmp							=		lltmp / (int64)(ltmp);
	m_proc->prm.kf_oc				=		IQSatLimit(lltmp, 0x00FFFFFF,0);
//--------------------------------------------------------------------------------------------------------
	ltmp							=		(int32)(m_proc->prm.ol_tf) * (int32)(10000) + (int32)(m_proc->prm.ts);
	ltmp							=		IQSatLimit(ltmp, 0x70000000, 1);

	lltmp							=		(int64)(m_proc->prm.ts) << 24;
	lltmp							=		lltmp / (int64)(ltmp);
	m_proc->prm.kf_ol				=		IQSatLimit(lltmp, 0x00FFFFFF,0);
//--------------------------------------------------------------------------------------------------------
	ltmp							=		((int32)(m_pmsm->Irat_1) << 5) / (int32)(10);			// Q5

	lltmp							=		((int64)(ltmp) * (int64)(m_proc->prm.kg_oc)) >> 13;
	lltmp							=		((int64)(3) * lltmp * lltmp) >> 1;
	m_proc->prm.oc_ulim				=		IQSatLimit(lltmp, 0x7FFFFFFF,0);						// Q10 = (3 * Q5 * Q5) >> 1

	lltmp							=		((int64)(ltmp) * (int64)(m_proc->prm.kg_ol)) >> 13;
	lltmp							=		((int64)(3) * lltmp * lltmp) >> 1;
	m_proc->prm.ol_ulim				=		IQSatLimit(lltmp, 0x7FFFFFFF,0);						// Q10 = (3 * Q5 * Q5) >> 1

    ltmp							=		((int32)(m_proc->prm.drv_i_rate) << 5) / (int32)(10);   // Q5
    lltmp                           =       ((int64)(ltmp) * (int64)(12288)) >> 13;                 // Q13(1.5)
    lltmp                           =       lltmp * lltmp;
    m_proc->prm.drv_ol_ulim         =       IQSatLimit(lltmp, 0x7FFFFFFF,0);
//--------------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------------
	ltmp							=		((int32)(m_pmsm->Sct_1) * (int32)(m_pmsm->Srat_1))/((int32)(m_pmsm->Nos_1));
	ltmp							=		(ltmp << 14) / ((int32)(100));
	m_proc->prm.os_ulim				=		IQSatLimit(ltmp,32767,0);
	m_proc->prm.os_llim				=		-m_proc->prm.os_ulim;		

 //--------------------------------------------------------------------------------------------------------
    ltmp							=		(int32)(m_proc->prm.drv_ol_tf) * (int32)(10000) + (int32)(m_proc->prm.ts);
    ltmp							=		IQSatLimit(ltmp, 0x70000000, 1);

    lltmp							=		(int64)(m_proc->prm.ts) << 24;
    lltmp							=		lltmp / (int64)(ltmp);
    m_proc->prm.kf_ol_drv			=		IQSatLimit(lltmp, 0x00FFFFFF,0);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ltmp                                    =   m_proc->prm.bk_ulim_2/10;
    ltmp                                    =   (10 * ltmp * ltmp) / (int32)(m_proc->prm.bk_res_value);
    ltmp                                    =   IQSatLimit(ltmp, 0x10000000, 1);

    lltmp                                   =   ((int64)(m_proc->prm.bk_res_win_tim) * (int64)(1000));
    m_proc->prm.bk_period_num               =   lltmp;

    lltmp                                   =   (lltmp * (int64)(m_proc->prm.bk_res_power))/(int64)(ltmp);
    m_proc->prm.bk_res_pro_num              =   IQSatLimit(lltmp, 0x7fffffff, 1);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ltmp                                    =   (int32)(m_proc->prm.foldbk_ipeak) << 8;
    lltmp                                   =   m_proc->prm.foldbk_rmp_step * m_proc->prm.foldbk_delay_tim + ltmp;
    m_proc->prm.foldbk_ibegin               =   IQSatLimit(lltmp,0x70000000, 1);

    m_proc->prm.foldbk_iend                 =   (int32)(m_proc->prm.foldbk_icont) << 8;

    ltmp                                    =   ((int32)(1) << 24)/(m_proc->prm.foldbk_tf_tim + 1);
    m_proc->prm.klpf_foldbk                 =   IQSatLimit(ltmp,0x1000000, 1);

    ltmp                                    =   (m_proc->prm.foldbk_ibegin - m_proc->prm.foldbk_iend) / m_proc->prm.foldbk_recover_tim;
    m_proc->prm.foldbk_rmp_step_recv        =   IQSatLimit(ltmp,0x20000000, 1);

    m_proc->prm.foldbk_irecv                =   IQmpy(m_proc->prm.foldbk_icont, m_proc->prm.foldbk_kg_recv, 13);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_proc->alm_code.all			=		0;
	m_proc->alm_flag				=		FALSE;

	m_proc->enc_info.all			=		0;

	m_proc->oc_out					=		0;
	m_proc->ol_out					=		0;

	m_proc->vdc_out					=		0;
	m_proc->bk_flag					=		FALSE;

	m_proc->t_igbt_out				=		0;
	m_proc->t_rtf_out				=		0;
	m_proc->t_mot_out				=		0;

	m_proc->spd_out					=		0;

	m_proc->iq_err					=		0;
	m_proc->iq_err_out				=		0;

	m_proc->sto_delay_cnt			=		0;

	m_proc->pha_in_bk_cnt			=		0;
	m_proc->pha_in_bk_value			=		0;

	m_proc->self_check_cnt			=		0;
	m_proc->self_check_flag			=		FALSE;

    m_proc->uv_delay_cnt            =       0;
    m_proc->warn_code.all           =       0;
// current retrace variable initialization
    m_proc->retra_flag              =       FALSE;
    m_proc->retra_curr_lim          =       15000;
    m_proc->retra_cnt               =       0;
// oc and ol sum variable initialization
    m_proc->oc_out_sum              =       0;
    m_proc->ol_out_sum              =       0;
// spd error and postion error variable initialization
    m_proc->spd_err_abs             =       0;
    m_proc->spd_err_cnt             =       0;
    m_proc->pos_err_cnt             =       0;
// driver hardware protect variable initialization
    m_proc->drv_ol_out              =       0;
    m_proc->drv_ol_out_sum          =       0;

    m_proc->mul_usr_pos_save_flag   =       FALSE;

    m_proc->alm_code_sec.all        =       0;
    m_proc->warn_code_sec.all       =       0;
    m_proc->pre_err_cnt             =       0;

    m_proc->stall_cnt               =       0;
    m_proc->bk_period_cnt           =       0;                                                      // brake period count variable
    m_proc->bk_cnt                  =       0;                                                      // brake resistance protect variable
    m_proc->bk_cnt_start_flag       =       FALSE;

    m_proc->spo_hold_cnt            =       0;

    m_proc->pre_max_recod           =       0;
    m_proc->pre_min_recod           =       0;

    m_proc->irt_mfc                 =       m_proc->prm.foldbk_ibegin;
    m_proc->mcfb_state              =       INTI_MOT_FOLDBK;
    m_proc->cur_foldbk_flag         =       0;
    m_proc->irt_foldbk_lim          =       15000;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_proc->pfDrvAlarmManage		=		KpiDrvAlarmManage;
	m_proc->pfDrvOutOfCtl			=		AlmDrvOutOfCtl;
	m_proc->pfDrvOverLoad			=		AlmDrvOverLoad;
	m_proc->pfDrvPeakCurrProc		=		AlmDrvPeakCurrProc;

	m_proc->pfDrvOverPressure		=		AlmDrvOverPressure;
	m_proc->pfDrvOverSpeed			=		AlmDrvOverSpeed;
	m_proc->pfDrvOverTem			=		AlmDrvOverTem;
	m_proc->pfDrvVoltProc			=		AlmDrvVoltProc;
	m_proc->pfDrvPhaBreak			=		AlmDrvPhaBreak;
	m_proc->pfDrvPowerShortCut		=		AlmDrvPowerShortCut;
	m_proc->pfDrvResolver			=		AlmDrvResolver;
	m_proc->pfDrvStoProcess			=		AlmDrvStoProcess;
	m_proc->pfGetAlarmInfo			=		AlmGetAlarmInfo;
	m_proc->pfInitAlarmVar			=		AlmInitAlarmVar;
	m_proc->pfInitAlarmModule		=		AlmInitAlarmModule;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return TRUE;
}	

//*********************************************************************************************************
//*                                    ALARM MODULE VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize alarm & protect module variable in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	AlmInitAlarmVar(DRV_PROC * m_proc, int16 n_axis)
{
	if (m_proc->alm_code.bit.SOC == 1)
	{
		HalClearPwmFaultTripFlag(n_axis);
	}

	if (m_proc->alm_code.bit.OC	==	1)
	{
		m_proc->oc_out		=	0;
        m_proc->oc_out_sum  =   0;
	}

	if (m_proc->alm_code.bit.OL	==	1)
	{
		m_proc->ol_out		=	0;
        m_proc->ol_out_sum  =   0;
	}

	if (m_proc->alm_code.bit.OBPH == 1)
	{
		m_proc->iq_err				=		0;
		m_proc->iq_err_out			=		0;
	}

    if (m_proc->alm_code_sec.bit.STALL == TRUE)
    {
        m_proc->stall_cnt           =       0;
    }

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_proc->alm_code.bit.SOC == TRUE) || (m_proc->alm_code.bit.PS == TRUE) || (m_proc->alm_code.bit.OLD == TRUE))
    {
        if (m_proc->spo_hold_cnt >= m_proc->prm.spo_alm_hold_tim)
        {
            m_proc->alm_code.all		=		0;
            m_proc->alm_flag            =		FALSE;
            m_proc->warn_code.all       =       0;

            m_proc->spo_hold_cnt        =       0;
        }
    }
    else
    {
        m_proc->alm_code.all			=		0;
        m_proc->alm_flag				=		FALSE;
        m_proc->warn_code.all           =       0;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_proc->alm_code_sec.all        =       0;
    m_proc->warn_code_sec.all       =       0;

	return TRUE;
}							

//*********************************************************************************************************
//*                                    ALARM INFORMATION GET
//*
//* Description: This function is used to get alarm & protect module information in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_code		is a pointer to servo system alarm code
//*				 m_flag		is a pointer to servo system alarm flag
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmGetAlarmInfo(DRV_PROC * m_proc, Uint16 *m_code, Uint16 *m_flag)
{
	*m_code			=	m_proc->alm_code.all;
	*m_flag			=	m_proc->alm_flag;
	return TRUE;
}							

//*********************************************************************************************************
//*                                     ALARM PROTECT MANAGE
//*
//* Description: This function is used to alarm protect manage in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*				 m_resv		is a pointer to servo system resolver object
//*				 m_drv		is a pointer to servo system drv and pwm object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiDrvAlarmManage(DRV_PROC * m_proc, void * v_obj, int16 n_axis)
{
	SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(v_obj);
	Uint16	utmp;
    int32   ltmp, ltmp2, ltmpa, ltmpb, ltmpc;
//--------------------------------------------------------------------------------------------------------
	if (m_proc->self_check_flag == FALSE)
	{
		m_proc->self_check_cnt++;
		if (m_proc->self_check_cnt >= m_proc->prm.self_check_tim)
		{
			m_proc->self_check_flag = TRUE;
		}
	}
//--------------------------------------------------------------------------------------------------------
	if (HalGetAlarmIOInf(&utmp, n_axis) == TRUE)
	{
		m_proc->power_alm_inf.all	=	utmp;
	}
//--------------------------------------------------------------------------------------------------------
	m_proc->pfDrvOverLoad(m_proc, &m_obj->cur.adc);
	m_proc->pfDrvVoltProc(m_proc, &m_obj->cur.adc, &m_obj->cur.drv, &m_obj->cur.pwr, n_axis);
	m_proc->pfDrvPowerShortCut(m_proc, n_axis);
//--------------------------------------------------------------------------------------------------------
	if (m_proc->prm.alm_mask_flag.bit.OPRE == 0)
	{
		m_proc->pfDrvOverPressure(m_proc, &m_obj->cur.adc);
	}

    if (m_proc->prm.alm_mask_flag_sec.bit.UPRE == 0)
    {
        AlmDrvUnderPressure(m_proc, &m_obj->cur.adc);
    }

	if(m_proc->prm.alm_mask_flag.bit.SOC	==	0)
	{
		m_proc->pfDrvPeakCurrProc(m_proc, &m_obj->cur.adc, n_axis);
	}

    m_proc->pfDrvOverSpeed(m_proc, &m_obj->cur.rsv);

    m_proc->pfDrvOverTem(m_proc, &m_obj->cur.adc, &m_obj->cur.drv, n_axis);

	if (m_proc->prm.alm_mask_flag.bit.BrkPh	==	0)
	{
		m_proc->pfDrvPhaBreak(m_proc, n_axis);
	}

	if ((m_proc->prm.alm_mask_flag.bit.ResErr == 0) && (m_proc->self_check_flag == TRUE))
	{
        m_proc->pfDrvResolver(m_proc, &m_obj->cur.rsv, m_obj, n_axis);
	}

    if ((m_proc->prm.alm_mask_flag.bit.SENCER == 0) && (m_proc->self_check_flag == TRUE))
    {
        if (m_obj->cur.rsv.prm.mask_flag.bit.SENC == TRUE)
        {
            HalGetSecAbsEncStas(&m_obj->cur.rsv.senc_cfg.all, n_axis);

            if (m_obj->cur.rsv.senc_cfg.bit.LOST == TRUE)
            {
                m_proc->alm_code.bit.SENCER     =   TRUE;
            }
        }
    }

	if (m_proc->prm.alm_mask_flag.bit.STO == 0)
	{
		m_proc->pfDrvStoProcess(m_proc, n_axis);
	}

	if ((m_proc->prm.alm_mask_flag.bit.FAN == 0) && (m_proc->power_alm_inf.bit.FAN == TRUE))
	{
		m_proc->alm_code.bit.FAN		=	TRUE;
	}

	if ((m_proc->prm.alm_mask_flag.bit.SRF == 0) && (m_proc->power_alm_inf.bit.SRF == TRUE))
	{
		m_proc->alm_code.bit.SRF		=	TRUE;
	}

	if ((m_proc->prm.alm_mask_flag.bit.OB_ERR == 0) && (m_proc->power_alm_inf.bit.OB == TRUE))
	{
		m_proc->alm_code.bit.OB_ERR		=	TRUE;
	}

	if ((m_proc->prm.alm_mask_flag.bit.OBP == 0) && (m_proc->power_alm_inf.bit.OBP == TRUE))
	{
		m_proc->alm_code.bit.OBP		=	TRUE;
	}

	if ((m_proc->prm.alm_mask_flag.bit.NET == 0) && (m_proc->power_alm_inf.bit.GLINK == TRUE) && (m_proc->self_check_flag == TRUE))
	{
		m_proc->alm_code.bit.NET		=	TRUE;
	}

    if ((m_proc->prm.alm_mask_flag.bit.POWDN == 0) && (m_proc->power_alm_inf.bit.PDF == TRUE) && (m_proc->self_check_flag == TRUE))
    {
        m_proc->alm_code.bit.POWDN      =   TRUE;
    }
//--------------------------------------------------------------------------------------------------------
    if ((m_proc->prm.alm_mask_flag_sec.bit.SLVALM == FALSE) && (m_obj->pos.seq.prm.mask_flag.bit.GTRY == TRUE) && (m_proc->self_check_flag == TRUE))
    {
        if (m_obj->pos.gtry.prm.slv_sts_word.bit.FALT == TRUE)
        {
            m_proc->alm_code_sec.bit.SLVALM     =   TRUE;
        }
        else
        {
            if ((m_proc->alm_code.all	==	0) && (m_proc->alm_code_sec.all == 0x01))
            {
                m_proc->alm_flag                =   FALSE;
            }
            m_proc->alm_code_sec.bit.SLVALM     =   FALSE;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.FLASH == FALSE)
    {
        m_proc->alm_code_sec.bit.FLASH      =   AlmGetFlashReadErrorInf(m_proc, n_axis);
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.SOFTLIM == FALSE)
    {
        if ((m_obj->pos.seq.soft_pos_lim_flag == TRUE) && (m_obj->pos.seq.soft_neg_lim_flag == TRUE))
        {
            m_proc->alm_code_sec.bit.SOFTLIM     =   TRUE;
        }

        if ((m_obj->pos.seq.soft_pos_lim_flag == TRUE) || (m_obj->pos.seq.soft_neg_lim_flag == TRUE))
        {
            m_proc->warn_code_sec.bit.SOFTLIM     =   TRUE;
        }
        else
        {
            m_proc->warn_code_sec.bit.SOFTLIM     =   FALSE;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.PIOLIM == FALSE)
    {
        if ((m_obj->pos.apio.pos_lim_io_flag == TRUE) && (m_obj->pos.apio.neg_lim_io_flag == TRUE))
        {
            m_proc->alm_code_sec.bit.PIOLIM     =   TRUE;
        }

        if ((m_obj->pos.apio.pos_lim_io_flag == TRUE) || (m_obj->pos.apio.neg_lim_io_flag == TRUE))
        {
            m_proc->warn_code_sec.bit.PIOLIM     =   TRUE;
        }
        else
        {
            m_proc->warn_code_sec.bit.PIOLIM     =   FALSE;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.EXFALT == FALSE)
    {
        HalGetIoInputValue(&utmp, n_axis);

        if (utmp & m_obj->pos.apio.prm.ext_falt_ioi_mask)
        {
            m_proc->alm_code_sec.bit.EXFALT     =   TRUE;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.STALL == FALSE)
    {
        ltmp                =   IQAbsCal(m_proc->spd_out);

        ltmpa               =   IQAbsCal(m_obj->cur.adc.ia);
        ltmpb               =   IQAbsCal(m_obj->cur.adc.ib);
        ltmpc               =   IQAbsCal(m_obj->cur.adc.ic);

        ltmp2               =   IQMaxOfThree(ltmpa, ltmpb, ltmpc);

        if ((ltmp <= m_proc->prm.stall_vel_lim) && (ltmp2 >= m_proc->prm.stall_curr_lim))
        {
            m_proc->stall_cnt++;
        }
        else
        {
            m_proc->stall_cnt       =   0;
        }

        if (m_proc->stall_cnt >= m_proc->prm.stall_hold_tim)
        {
            m_proc->alm_code_sec.bit.STALL          =   TRUE;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.DEFS_ERR == FALSE)
    {
        if (m_obj->cur.rsv.prm.mask_flag.bit.SENC == TRUE)
        {
            ltmp        =   IQAbsCal(m_obj->cur.rsv.fst_sec_enc_err);

            if (ltmp > m_proc->prm.defs_err_lim)
            {
                m_proc->alm_code_sec.bit.DEFS_ERR      =   TRUE;
            }
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.SAFEFUNC != TRUE)
    {
        if ((m_obj->safe.safe_alm_code.all != 0) && (m_obj->safe.sto_sts != FALSE))
        {
            m_proc->alm_code_sec.bit.SAFEFUNC              =   TRUE;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (((m_proc->alm_code.all	!=	0) || (m_proc->alm_code_sec.all != 0)))
	{
		m_proc->alm_flag	=	TRUE;
	}
//--------------------------------------------------------------------------------------------------------
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_proc->alm_code.bit.SOC == TRUE) || (m_proc->alm_code.bit.PS == TRUE) || (m_proc->alm_code.bit.OLD == TRUE))
    {
        if (m_proc->spo_hold_cnt < 0x3fffffff)
        {
            m_proc->spo_hold_cnt++;
        }
    }
    else
    {
        m_proc->spo_hold_cnt        =       0;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

	return	TRUE;
}


//*********************************************************************************************************
//*                                     OVER LOAD PROTECT HANDLE
//*
//* Description: This function is used to over load protect in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvOverLoad(DRV_PROC * m_proc, ADC_MEAS * m_meas)
{
    int32	ltmp, ltmpa, ltmpb, ltmpc;
    int64	lltmp, lltmp2;
//--------------------------------------------------------------------------------------------------------
	ltmpb				=	IQmpy(m_meas->ib, m_proc->prm.kcur_to_nom, 13);								// Q5 = (Q0*Q18) >> 13
	ltmpc				=	IQmpy(m_meas->ic, m_proc->prm.kcur_to_nom, 13);								// Q5 = (Q0*Q18) >> 13

	lltmp				=	(ltmpb * ltmpb) + (ltmpc * ltmpc) + (ltmpb * ltmpc); 
    ltmp				=	IQSatLimit(lltmp, 0x7FFFFFFF, 0);
    lltmp2              =   (int64)(ltmp) << 24;
//-------------------------------------------------------------------------------------------------------
    lltmp               =   (lltmp2 - m_proc->oc_out_sum) >> 24;
    lltmp               =   lltmp * (int64)(m_proc->prm.kf_oc);
    m_proc->oc_out_sum  =   m_proc->oc_out_sum + lltmp;
    m_proc->oc_out      =   m_proc->oc_out_sum >> 24;

    lltmp               =   (lltmp2 - m_proc->ol_out_sum) >> 24;
    lltmp               =   lltmp * (int64)(m_proc->prm.kf_ol);
    m_proc->ol_out_sum  =   m_proc->ol_out_sum + lltmp;
    m_proc->ol_out      =   m_proc->ol_out_sum >> 24;
//-------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag.bit.OLD != TRUE)
    {
        ltmpa       =   IQAbsCal(m_meas->ia);
        ltmpb       =   IQAbsCal(m_meas->ib);
        ltmpc       =   IQAbsCal(m_meas->ic);

        ltmp        =   IQMaxOfThree(ltmpa, ltmpb, ltmpc);
        ltmp        =   IQmpy(ltmp, m_proc->prm.kcur_to_nom, 13);
        lltmp       =   ltmp * ltmp;
        ltmp        =	IQSatLimit(lltmp, 0x7FFFFFFF, 0);

        lltmp2                      =   (int64)(ltmp) << 24;

        lltmp                       =   (lltmp2 - m_proc->drv_ol_out_sum) >> 24;
        lltmp                       =   lltmp * (int64)(m_proc->prm.kf_ol_drv);
        m_proc->drv_ol_out_sum      =   m_proc->drv_ol_out_sum + lltmp;
        m_proc->drv_ol_out          =   m_proc->drv_ol_out_sum >> 24;
    }
//-------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag.bit.OL    !=  TRUE)
    {
        if (m_proc->oc_out >= m_proc->prm.oc_ulim)
        {
            m_proc->alm_code.bit.OC			=	TRUE;
        }

        if (m_proc->ol_out >= m_proc->prm.ol_ulim)
        {
            m_proc->alm_code.bit.OL			=	TRUE;
        }

        if (m_proc->drv_ol_out >= m_proc->prm.drv_ol_ulim)
        {
            m_proc->alm_code.bit.OLD       =   TRUE;
        }

    }
    else
    {
        if (m_proc->retra_flag == TRUE)
        {
            if (m_proc->retra_cnt < 32000)
            {
                m_proc->retra_cnt++;
            }
            m_proc->retra_curr_lim      =   KENLpfilter1(m_proc->prm.I_rate_retra, \
                                                         m_proc->prm.k_lpf_retra, m_proc->retra_curr_lim);
            ltmpb       =   m_proc->prm.oc_ulim >> 2;
            ltmpc       =   m_proc->prm.ol_ulim >> 2;

            if ((m_proc->oc_out <= ltmpb) && (m_proc->ol_out <= ltmpc) && (m_proc->retra_cnt >= m_proc->prm.I_hold_tim))
            {
                m_proc->retra_flag      =   FALSE;
                m_proc->retra_cnt       =   0;
            }
        }
        else
        {
            if ((m_proc->oc_out >= m_proc->prm.oc_ulim) || (m_proc->ol_out >= m_proc->prm.ol_ulim) || (m_proc->drv_ol_out >= m_proc->prm.drv_ol_ulim))
            {
                m_proc->retra_flag      =   TRUE;
                m_proc->retra_cnt       =   0;
            }
            m_proc->retra_curr_lim      =   KENLpfilter1(15000, m_proc->prm.k_lpf_retra, m_proc->retra_curr_lim);
        }
    }
//---------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------
	return TRUE;
}	

//*********************************************************************************************************
//*                                     OVER CURRENT PROTECT HANDLE
//*
//* Description: This function is used to over current protect in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvOutOfCtl(DRV_PROC * m_proc, void * v_drv, int16 n_axis)
{
	SERVO_DRV	* m_drv		=	(SERVO_DRV *)(v_drv);

	int32	ltmp;
	int32	abs_spd;
//--------------------------------------------------------------------------------------------------------
	if (m_proc->prm.alm_mask_flag.bit.OBPH == 0)
	{
		if ((m_drv->sev_chd[n_axis].curr_id == POSCLD) && (m_drv->sev_chd[n_axis].curr_state == ON))
		{
			abs_spd		=	IQAbsCal(m_drv->sev_obj[n_axis].cur.rsv.spd);

			if (abs_spd <= m_proc->prm.mplb_spd_lim)
			{
				ltmp				=	m_drv->sev_obj[n_axis].cur.ctl.iq_ref - m_drv->sev_obj[n_axis].cur.ctl.iq;
				m_proc->iq_err		=	IQSatLimit(ltmp, 32767, -32767);
				ltmp				=	m_proc->iq_err_out	+ IQmpy((m_proc->iq_err - m_proc->iq_err_out), m_proc->prm.k_lpf_mplb, 15);
				m_proc->iq_err_out	=	IQSatLimit(ltmp, 32767, -32767);

				ltmp				=	IQAbsCal(m_proc->iq_err_out);
				if (ltmp >= m_proc->prm.mplb_ierr_lim)
				{
					m_proc->alm_code.bit.OBPH	=	TRUE;
				}
			}
		}	
	}
//--------------------------------------------------------------------------------------------------------
	if (m_proc->prm.alm_mask_flag.bit.PTE == 0)
	{
		if ((m_drv->sev_chd[n_axis].curr_id == POSCLD) && \
            (m_drv->sev_chd[n_axis].curr_state == ON) && \
            ((m_drv->sev_obj[n_axis].pos.seq.prm.pov_mode == POS_CTL_POSCLD) || (m_drv->sev_obj[n_axis].pos.seq.prm.pov_mode == NOL_CTL_POSCLD) ||\
             (m_drv->sev_obj[n_axis].pos.seq.prm.pov_mode == GTY_CTL_POSCLD)))
        {
            ltmp	=	IQAbsCal(m_drv->sev_obj[n_axis].pos.ctl.err);

            if ((ltmp > m_proc->prm.pos_err_lim) && (m_proc->alm_code.bit.PTE == FALSE))
            {
                m_proc->pos_err_cnt++;
                if (m_proc->pos_err_cnt >= m_proc->prm.pos_err_win_tim)
                {
                    m_proc->alm_code.bit.PTE	=	TRUE;
                }
            }
            else
            {
                m_proc->pos_err_cnt         =   0;
            }
		}                
	}
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag.bit.VTE == 0)
    {
        if ((m_drv->sev_chd[n_axis].curr_id == POSCLD) && \
            (m_drv->sev_chd[n_axis].curr_state == ON) && \
            (m_drv->sev_obj[n_axis].pos.seq.prm.pov_mode == VEL_CTL_POSCLD))
        {         

            m_proc->spd_err_abs     =   IQAbsCal(m_drv->sev_obj[n_axis].vel.ctl.spd_err);
            ltmp                    =	(m_proc->prm.spd_err_lim << 10);

            if ((m_proc->spd_err_abs > ltmp) && (m_proc->alm_code.bit.VTE == FALSE))
            {
                m_proc->spd_err_cnt++;
                if (m_proc->spd_err_cnt >= m_proc->prm.spd_err_win_tim)
                {
                    m_proc->alm_code.bit.VTE    =   TRUE;
                }
            }
            else
            {
                m_proc->spd_err_cnt         =   0;
            }
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_mask_flag_sec.bit.PRETE == 0)
    {
        if ((m_drv->sev_chd[n_axis].curr_id == POSCLD) && \
            (m_drv->sev_chd[n_axis].curr_state == ON) && \
            (m_drv->sev_obj[n_axis].pos.seq.prm.pov_mode == PRE_CTL_POSCLD))
        {
            ltmp	=	IQAbsCal(m_drv->sev_obj[n_axis].prec.pre_err);

            if ((ltmp > m_proc->prm.pre_err_lim) && (m_proc->alm_code_sec.bit.PRETE == FALSE))
            {
                m_proc->pre_err_cnt++;
                if (m_proc->pre_err_cnt >= m_proc->prm.pre_err_win_tim)
                {
                    m_proc->alm_code_sec.bit.PRETE	=	TRUE;
                }
            }
            else
            {
                m_proc->pre_err_cnt         =   0;
            }
        }
    }
//--------------------------------------------------------------------------------------------------------
	if (m_proc->prm.alm_mask_flag.bit.SYN_ERR == 0)
	{
		if ((m_drv->sev_chd[n_axis].curr_id == POSCLD) && \
            (m_drv->sev_chd[n_axis].curr_state == ON) && \
            (m_drv->sev_obj[n_axis].pos.seq.prm.pov_mode == GTY_CTL_POSCLD))
        {
		  	ltmp	=	IQAbsCal(m_drv->sev_obj[n_axis].pos.gtry.yaw_pos_err);
		  	if (ltmp >= m_proc->prm.sync_pos_err_lim)
			{
			  	m_proc->alm_code.bit.SYN_ERR	=	TRUE;
			}
		}
	}
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_opt.bit.FOLDBKEN == TRUE)
    {
        AlmDrvMotCurrFoldback(m_proc, m_drv, n_axis);
        ltmp                                =   m_proc->irt_mfc >> 8;

        m_proc->irt_foldbk_lim              =   (ltmp < m_proc->retra_curr_lim) ? ltmp : m_proc->retra_curr_lim;
    }
    else
    {
        m_proc->irt_foldbk_lim              =   m_proc->retra_curr_lim;
    }
//--------------------------------------------------------------------------------------------------------
	return TRUE;
}			

//*********************************************************************************************************
//*                                     VOLTAGE PROTECT HANDLE
//*
//* Description: This function is used to over or under voltage protect in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*				 m_drv		is a pointer to servo system drv and pwm object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvVoltProc(DRV_PROC * m_proc, ADC_MEAS *m_meas, DRV_PWM * m_drv, void * v_pwr, int16 n_axis)
{
	int32	ltmp;
	PWR_MAG * m_pwr		=	(PWR_MAG *)(v_pwr);
//--------------------------------------------------------------------------------------------------------
	ltmp		=	m_proc->vdc_out	+ IQmpy((m_meas->vdc - m_proc->vdc_out), m_proc->prm.k_lpf_vdc, 15);

	m_proc->vdc_out	=	IQSatLimit(ltmp, 32767, -32767);
//--------------------------------------------------------------------------------------------------------
	if ((m_proc->vdc_out > m_proc->prm.vdc_ulim_2) && (m_proc->alm_code.bit.OV == FALSE))
    {
        m_proc->alm_code.bit.OV		=	TRUE;
	}
	else if ((m_proc->vdc_out < m_proc->prm.vdc_llim_2) && (m_proc->alm_code.bit.UV == FALSE) && (m_proc->self_check_flag == TRUE))
	{        
        m_proc->uv_delay_cnt++;

        if ((m_proc->uv_delay_cnt > m_proc->prm.uv_delay_tim) && (m_proc->prm.alm_opt.bit.UVMSK == FALSE))
        {
            m_proc->alm_code.bit.UV		=	TRUE;
            m_proc->uv_delay_cnt        =   0;
        }

        m_proc->warn_code.bit.UV        =   TRUE;
	}
	else if ((m_proc->alm_code.bit.UV == TRUE) && (m_proc->vdc_out > (m_proc->prm.vdc_llim_2 + 50)) \
			&& (m_proc->prm.alm_mask_flag.bit.UV == TRUE))
	{
        if ((m_proc->alm_code.all	==	UV_PROC_BIT) && (m_proc->alm_code_sec.all == 0))
		{
			m_proc->alm_flag		=	FALSE;
		}
		m_proc->alm_code.bit.UV		=	FALSE;	
        m_proc->warn_code.bit.UV    =   FALSE;
	}
	else if(m_proc->vdc_out > (m_proc->prm.vdc_llim_2 + 50))
	{
        m_proc->warn_code.bit.UV    =   FALSE;
	}
	else
	{;}

	if (m_proc->prm.brake_en == TRUE)
	{
//---------------------------------------------------------------------------------------------------------
		if ((m_proc->vdc_out > m_proc->prm.bk_ulim_2) && \
			(m_proc->alm_code.bit.OV == FALSE) && (m_pwr->soft_start_flag == TRUE))
		{
			m_drv->pfEnableBrakePwm(m_drv, n_axis);
            m_proc->bk_flag             =	TRUE;

            m_proc->bk_cnt_start_flag   =   TRUE;
		}
		else if ( (m_proc->vdc_out < m_proc->prm.bk_llim_2) || \
				(m_proc->alm_code.bit.OV == TRUE) || (m_pwr->soft_start_flag == FALSE))
		{
			m_drv->pfDisableBrakePwm(m_drv, n_axis);
			m_proc->bk_flag		=	FALSE;
		}
		else
		{;}
//---------------------------------------------------------------------------------------------------------
        if ((m_proc->bk_cnt_start_flag == TRUE) && (m_proc->prm.alm_mask_flag_sec.bit.BKROL == FALSE))
        {
            m_proc->bk_period_cnt++;
            if (m_proc->bk_flag == TRUE)
            {
                m_proc->bk_cnt++;
            }

            if (m_proc->bk_period_cnt >= m_proc->prm.bk_period_num)
            {
                if (m_proc->bk_cnt >= m_proc->prm.bk_res_pro_num)
                {
                    m_proc->alm_code_sec.bit.BKROL      =   TRUE;
                }

                m_proc->bk_period_cnt           =   0;
                m_proc->bk_cnt                  =   0;
                m_proc->bk_cnt_start_flag       =   FALSE;
            }
        }
//---------------------------------------------------------------------------------------------------------
	}

	return TRUE;
}	

//*********************************************************************************************************
//*                                     OVER SPEED PROTECT HANDLE
//*
//* Description: This function is used to Over speed protection in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_resv		is a pointer to servo system resolver object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvOverSpeed(DRV_PROC * m_proc, RESV_ENC * m_resv)
{
	int32	ltmp;

	ltmp				=	m_proc->spd_out + IQmpy((m_resv->spd - m_proc->spd_out), m_proc->prm.k_lpf_spd, 15);
	m_proc->spd_out		=	IQSatLimit(ltmp, 32767, -32767);


	if (((m_proc->spd_out > m_proc->prm.os_ulim) || (m_proc->spd_out < m_proc->prm.os_llim)) && \
        (m_proc->prm.alm_mask_flag.bit.OS == FALSE))
	{
		m_proc->alm_code.bit.OS		=	TRUE;
	}
	return TRUE;
}							

//*********************************************************************************************************
//*                                     SHORT CIRCUIT PROTECT HANDLE
//*
//* Description: This function is used to power short circuit protection in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvPowerShortCut(DRV_PROC * m_proc, int16 n_axis)
{
	if (m_proc->power_alm_inf.bit.PS == TRUE)
	{
		m_proc->alm_code.bit.PS		=	TRUE;
	}

	return TRUE;
}						
//*********************************************************************************************************
//*                                     PRESSURE PROTECT HANDLE
//*
//* Description: This function is used to over pressure protect in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvOverPressure(DRV_PROC * m_proc, ADC_MEAS *m_meas)
{
    int16   tmp;
//---------------------------------------------------------------------------------------------------------
	if ((m_meas->pre > m_proc->prm.pre_ulim) && (m_proc->alm_code.bit.OPRE == FALSE))
	{
		m_proc->alm_code.bit.OPRE		=	TRUE;
	}
//---------------------------------------------------------------------------------------------------------
    tmp     =   IQAbsCal(m_meas->pre);
    if (tmp > m_proc->pre_max_recod)
    {
        m_proc->pre_max_recod           =   tmp;
    }
//---------------------------------------------------------------------------------------------------------
	return TRUE;
}		



//*********************************************************************************************************
//*                                     PRESSURE PROTECT HANDLE
//*
//* Description: This function is used to under pressure protect in servo system
//*
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvUnderPressure(DRV_PROC * m_proc, ADC_MEAS *m_meas)
{
    if ((m_meas->pre < m_proc->prm.pre_llim) && (m_proc->alm_code_sec.bit.UPRE == FALSE))
    {
        m_proc->alm_code_sec.bit.UPRE		=	TRUE;
    }

    if (m_meas->pre < m_proc->pre_min_recod)
    {
        m_proc->pre_min_recod               =   m_meas->pre;
    }

    return TRUE;
}

//*********************************************************************************************************
//*                                     PEAK CURRENT PROTECT HANDLE
//*
//* Description: This function is used to peak current protect in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvPeakCurrProc(DRV_PROC * m_proc, ADC_MEAS * m_meas, int16 n_axis)
{	
	int16	tmpb, tmpc;	
	
	tmpb	=	IQAbsCal(m_meas->ib);
	tmpc	=	IQAbsCal(m_meas->ic);

	if (((tmpb > m_proc->prm.peak_curr_lim) || (tmpc > m_proc->prm.peak_curr_lim) || \
		(m_proc->power_alm_inf.bit.SOC == TRUE)) && (m_proc->alm_code.bit.SOC == FALSE))
	{
		m_proc->alm_code.bit.SOC	=	TRUE;
	}

	return TRUE;
}

//*********************************************************************************************************
//*                                     OVER TEMPERATURE PROTECT HANDLE
//*
//* Description: This function is used to over temperature protect in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*			     m_meas		is a pointer to servo system ADC measure object
//*				 m_drv		ia a pointer to servo system drv and pwm object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvOverTem(DRV_PROC * m_proc, ADC_MEAS *m_meas, DRV_PWM * m_drv, int16 n_axis)
{
    if (m_proc->power_alm_inf.bit.OT == TRUE)
    {
        if (m_proc->prm.alm_mask_flag.bit.OT == FALSE)
        {
            m_proc->alm_code.bit.OT		=	TRUE;
        }
        else
        {
            m_proc->warn_code.bit.OT    =   TRUE;
        }
	}
//--------------------------------------------------------------------------------------------------------
    if (m_proc->enc_info.bit.OT == TRUE)
    {
        if (m_proc->prm.alm_mask_flag.bit.OT_MOT == FALSE)
        {
            m_proc->alm_code.bit.OT_MOT     =   TRUE;
        }
        else
        {
            m_proc->warn_code.bit.OT_MOT    =   TRUE;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_proc->prm.alm_opt.bit.ADMT == TRUE)
    {
        if (m_meas->t_mot >= m_proc->prm.mot_tp_lim)
        {
            if (m_proc->prm.alm_mask_flag.bit.OT_MOT == FALSE)
            {
                m_proc->alm_code.bit.OT_MOT     =   TRUE;
            }
            else
            {
                m_proc->warn_code.bit.OT_MOT    =   TRUE;
            }
        }
        else
        {
            if (m_meas->t_mot >  m_proc->prm.mot_warn_tp_lim)
            {
                m_proc->warn_code.bit.OT_MOT    =   TRUE;
            }
            else if (m_meas->t_mot < (m_proc->prm.mot_warn_tp_lim - 100))
            {
                m_proc->warn_code.bit.OT_MOT    =   FALSE;
            }
        }
    }
//--------------------------------------------------------------------------------------------------------
	return TRUE;    
}			

//*********************************************************************************************************
//*                                     PHASE BREAK PROTECT HANDLE
//*
//* Description: This function is used to phase brake  protection in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvPhaBreak(DRV_PROC * m_proc, int16 n_axis)
{
//---------------------------------------------------------------------------------------------------------
	if ((m_proc->alm_code.bit.UV == FALSE) && (m_proc->alm_code.bit.BrkPh == FALSE))
	{
		m_proc->pha_in_bk_cnt++;
		if (m_proc->power_alm_inf.bit.PBK == TRUE)
		{
			m_proc->pha_in_bk_value++;
		}

		if (m_proc->pha_in_bk_cnt >= 100)
		{
			if (m_proc->pha_in_bk_value >= m_proc->prm.pha_in_bk_lim)
			{
				m_proc->alm_code.bit.BrkPh		=	TRUE;
			}

			m_proc->pha_in_bk_cnt		=	0;
			m_proc->pha_in_bk_value		=	0;
		}
	}
	else
	{
		m_proc->pha_in_bk_cnt		=	0;
		m_proc->pha_in_bk_value		=	0;
	}
//---------------------------------------------------------------------------------------------------------
	return TRUE;
}	

//*********************************************************************************************************
//*                                    RESOLVER BREAK PROTECT HANDLE
//*
//* Description: This function is used to resolver protection in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvResolver(DRV_PROC * m_proc, RESV_ENC * m_resv, void * v_obj, int16 n_axis)
{
	Uint16	utmp;
    int32   ltmp, ltmp2, ltmp3;
    Uint32  lutmp;
    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(v_obj);
//---------------------------------------------------------------------------------------------------------
	HalGetEncAlarmInf(&utmp, n_axis);
	m_proc->enc_info.all				=	utmp;
//---------------------------------------------------------------------------------------------------------
	if (m_resv->sts_flag.bit.FAULT == TRUE)
	{
		m_proc->alm_code.bit.ResErr		=	TRUE;
		m_resv->sts_flag.bit.FAULT		=	FALSE;
	}
//---------------------------------------------------------------------------------------------------------
    if ((m_resv->prm.coder_typ_3 == ENCOD_ABS_VALUE) && (m_resv->prm.mask_flag.bit.MUEF == TRUE))
    {
        if (m_resv->prm.mask_flag.bit.SMUE == FALSE)
        {
            HalGetMutiAbsPosValue(&m_resv->multi_pos_in, n_axis);
        }
        else
        {
            HalGetAbsPosValue(&m_resv->multi_pos_in, n_axis);
        }
//----------------------------------------------------------------------------------------------------------
        ltmp                            =   m_resv->multi_pos_in;
        ltmp                            =   ltmp - m_proc->prm.muti_enc_pos;
        m_proc->prm.muti_enc_pos        =   m_resv->multi_pos_in;

        if (ltmp != 0)
        {
            m_proc->mul_usr_pos_save_flag   =   TRUE;

        }

        if (m_resv->prm.mask_flag.bit.SMUE == FALSE)
        {
            ltmp2							=	m_proc->prm.muti_pos_line_num >> 1;
            ltmp3                           =	(ltmp >= ltmp2)?(ltmp - m_proc->prm.muti_pos_line_num):((ltmp < -ltmp2)?(ltmp + m_proc->prm.muti_pos_line_num):ltmp);
        }
        else
        {
            ltmp2							=	m_resv->prm.line_num_3 >> 1;
            ltmp3                           =	(ltmp >= ltmp2)?(-1):((ltmp < -ltmp2)?(1):0);
        }
//----------------------------------------------------------------------------------------------------------
        ltmp                            =   m_proc->prm.muti_usr_pos + ltmp3;
        if (ltmp >= m_proc->prm.muti_pos_clr_num)
        {
            m_proc->prm.muti_usr_pos            =   ltmp - m_proc->prm.muti_pos_clr_num;
        }
        else if (ltmp < 0)
        {
            m_proc->prm.muti_usr_pos            =   ltmp + m_proc->prm.muti_pos_clr_num;
        }
        else
        {
            m_proc->prm.muti_usr_pos            =   ltmp;
        }
//---------------------------------------------------------------------------------------------------------
    }
//---------------------------------------------------------------------------------------------------------
	if ((m_resv->prm.mask_flag.bit.BAT == FALSE) && (m_resv->prm.coder_typ_3 == ENCOD_ABS_VALUE))
	{
        if ((m_proc->enc_info.bit.BAT_E == TRUE) || (m_proc->enc_info.bit.MTUD == TRUE))
		{
			m_proc->alm_code.bit.ResErr		=	TRUE;
		}
	}

    if (((m_proc->enc_info.bit.COUT == TRUE) || (m_proc->enc_info.bit.ST == TRUE))\
          && (m_resv->prm.coder_typ_3 == ENCOD_ABS_VALUE))
    {
        m_proc->alm_code.bit.ResErr		=	TRUE;
    }
	
	if ((m_resv->prm.mask_flag.bit.FEST == TRUE) && (m_resv->prm.abs_type.bit.LOST == TRUE))
	{
	  	 m_proc->alm_code.bit.ResErr	=	TRUE;
	}
//---------------------------------------------------------------------------------------------------------
    if ((m_obj->mfj.pos_adj_flag == TRUE) && (m_proc->alm_code.bit.ResErr == TRUE))
    {
        m_obj->mfj.pos_adj_flag         =   FALSE;
    }
//---------------------------------------------------------------------------------------------------------
	return TRUE;  
}								


//*********************************************************************************************************
//*                                    SERVO DRIVER STO PEOCESS 
//*
//* Description: This function is used to do sto process in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system alarm object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	AlmDrvStoProcess(DRV_PROC * m_proc, int16 n_axis)
{
	if (m_proc->alm_code.bit.STO	==	FALSE)
	{
		if (m_proc->power_alm_inf.bit.STO == TRUE)
		{
			m_proc->sto_delay_cnt++;
		}

		if (m_proc->sto_delay_cnt >= m_proc->prm.sto_delay_tim)
		{
			m_proc->alm_code.bit.STO	=	TRUE;
			m_proc->sto_delay_cnt		=	0;
		}
	}

	return TRUE;
}																					// rotate direction protection routine


int16   AlmGetFlashReadErrorInf(DRV_PROC * m_proc, int16 n_axis)
{ 	
  	 if (gFlashReadErrSts != FLASH_READ_ERROR_CODE_ID)
	 {
	   	return	FALSE;
	 }
	 else
	 {
	   	return	TRUE;
	 }
}
int16   AlmDrvMotCurrFoldback(DRV_PROC * m_proc, void * v_drv, int16 n_axis)
{
//---------------------------------------------------------------------------------------------------------
    int16   iqr_abs;
    int32   irt_foldbk;
    SERVO_DRV	* m_drv		=	(SERVO_DRV *)(v_drv);
//---------------------------------------------------------------------------------------------------------
    if (((m_drv->sev_chd[n_axis].curr_id == POSCLD) || (m_drv->sev_chd[n_axis].curr_id == VCLD) ||\
         (m_drv->sev_chd[n_axis].curr_id == CCLD)) && (m_drv->sev_chd[n_axis].curr_state == ON))
    {
        iqr_abs             =   IQAbsCal(m_drv->sev_obj[n_axis].cur.ctl.iq_ref);

        if (iqr_abs >= m_proc->prm.foldbk_icont)
        {
            m_proc->cur_foldbk_flag         =   TRUE;
        }
        else if (iqr_abs < m_proc->prm.foldbk_irecv)
        {
            m_proc->cur_foldbk_flag         =   FALSE;
        }
    }
    else
    {
        m_proc->cur_foldbk_flag         =   FALSE;
    }
//---------------------------------------------------------------------------------------------------------
    irt_foldbk                          =   m_proc->irt_mfc >> 8;

    switch (m_proc->mcfb_state)
    {
        case    INTI_MOT_FOLDBK:
        {
            m_proc->irt_mfc             =   m_proc->prm.foldbk_ibegin;
            m_proc->mcfb_state          =   DELAY_MOT_FOLDBK;
            break;
        }
        case    DELAY_MOT_FOLDBK:
        {
            if (m_proc->cur_foldbk_flag == TRUE)
            {
                m_proc->irt_mfc         =   IQRmpFilter(m_proc->prm.foldbk_iend, m_proc->irt_mfc, m_proc->prm.foldbk_rmp_step);
            }
            else
            {
                m_proc->irt_mfc         =   IQRmpFilter(m_proc->prm.foldbk_ibegin, m_proc->irt_mfc, m_proc->prm.foldbk_rmp_step);
            }

            if (irt_foldbk <= m_proc->prm.foldbk_ipeak)
            {
                m_proc->mcfb_state      =   RECY_MOT_FOLDBK;
            }

            break;
        }
        case    RECY_MOT_FOLDBK:
        {
            if (m_proc->cur_foldbk_flag == TRUE)
            {
                m_proc->irt_mfc         =   KENLpfilter1(m_proc->prm.foldbk_iend, m_proc->prm.klpf_foldbk, m_proc->irt_mfc);
            }
            else
            {
                m_proc->irt_mfc         =   IQRmpFilter(m_proc->prm.foldbk_ibegin, m_proc->irt_mfc, m_proc->prm.foldbk_rmp_step_recv);

                if (m_proc->irt_mfc >= m_proc->prm.foldbk_ibegin)
                {
                    m_proc->mcfb_state      =   DELAY_MOT_FOLDBK;
                }
            }
            break;
        }
        default:
        {
            m_proc->mcfb_state      =   INTI_MOT_FOLDBK;
            break;
        }
    }
//---------------------------------------------------------------------------------------------------------
    if (irt_foldbk <= m_proc->prm.foldbk_iwarn)
    {
        m_proc->warn_code_sec.bit.FOLDBK        =   TRUE;
    }
    else
    {
        m_proc->warn_code_sec.bit.FOLDBK        =   FALSE;
    }


    if ((irt_foldbk <= m_proc->prm.foldbk_ifault) && (m_proc->prm.alm_mask_flag_sec.bit.FOLDBK == FALSE))
    {
        m_proc->alm_code_sec.bit.FOLDBK         =   TRUE;
    }
//---------------------------------------------------------------------------------------------------------
    return  TRUE;
}



//*********************************************************************************************************
//*                                   POWER MAGNAGE MODULE INITIALIZATION
//*
//* Description: This function is used to initialize power manage module in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system power manage object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitPowerManageModule(PWR_MAG * m_pwr, PMSM_PARAMS * m_pmsm, int16 n_axis)
{
	Uint16	utmp;
	Uint32	lutmp;
	int32	ltmp1, ltmp2;
	int64	lltmp;
//---------------------------------------------------------------------------------------------------------
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_K_LPF_VBUS, &utmp);
		m_pwr->prm.k_lpf_vbus				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_K2_LPF_VBUS, &utmp);
		m_pwr->prm.k2_lpf_vbus				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_DV_LIM, &utmp);
		m_pwr->prm.dv_lim					=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_SOFT_ON_THD_2, &utmp);
		m_pwr->prm.soft_on_thd_2			=	IQSatLimit(utmp, 10000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_SOFT_OFF_THD_2, &utmp);
		m_pwr->prm.soft_off_thd_2			=	IQSatLimit(utmp, 10000, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_MASK_FLAG_ALL, &utmp);
		m_pwr->prm.mask_flag.all			=	utmp;
//---------------------------------------------------------------------------------------------------------
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_WAIT_TIM, &utmp);
        m_pwr->prm.dyn_brak_wait_tim		=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_HOLD_TIM, &utmp);
        m_pwr->prm.dyn_brak_hold_tim		=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_DELAY_TIM, &utmp);
        m_pwr->prm.out_brak_delay_tim		=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_WAIT_TIM, &utmp);
        m_pwr->prm.out_brak_wait_tim		=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_HOLD_TIM, &utmp);
        m_pwr->prm.out_brake_hold_tim		=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_DYN_BRAKE_LAG_TIM, &utmp);
        m_pwr->prm.dyn_brake_lag_tim		=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_LAG_TIM, &utmp);
        m_pwr->prm.out_brake_lag_tim		=	IQSatLimit(utmp, 32767, 0);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_SPD_LIM, &lutmp);
		m_pwr->prm.out_brake_spd_lim		=	(int32)(lutmp);
// dynamic brake current control parameter initialization
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_DB_CURR_LIM, &utmp);		
		m_pwr->prm.db_curr_lim				=		IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_FNC, &utmp);	
		m_pwr->prm.fnc						=		IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PWR_PRM_TIC, &lutmp);
		m_pwr->prm.tic						=		IQSatLimit(lutmp, 0x70000000, 1);

		ltmp1								=		(int32)(m_pmsm->Ldm_1) * (int32)(m_pmsm->Imax_1);
		ltmp2								=		IQmpy(m_pwr->prm.fnc,IQ13(1.79907),9);					
		lltmp								=		((int64)(ltmp1) * (int64)(ltmp2)) >> 13;
		lltmp								=		lltmp / m_pmsm->Vmax_1;
		m_pwr->prm.kpc						=		IQSatLimit(lltmp, 32767, 0);

		ltmp1								=		((int32)(m_pwr->prm.kpc) * (int32)(m_pmsm->TS))/100;
		ltmp1								=		(ltmp1 << 4) / m_pwr->prm.tic;
		m_pwr->prm.kic						=		IQSatLimit(ltmp1,32767,0);
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_CO_ULIM, &utmp);			
		m_pwr->prm.co_ulim					=		(int16)(utmp);

		m_pwr->prm.co_llim					=		-m_pwr->prm.co_ulim;

		SclFramInit_Read32(n_axis, SEV_OBJ_CUR_PWR_PRM_CI_ULIM, &lutmp);	
		m_pwr->prm.ci_ulim					=		(int32)(lutmp) << 13;
		m_pwr->prm.ci_llim					=		-m_pwr->prm.ci_ulim;
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
		SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_VBUS_DETEC_TIM, &utmp);			
		m_pwr->prm.vbus_detec_tim			=		IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_DB_SOH_SW_TIM, &utmp);
        m_pwr->prm.db_soh_sw_tim            =       IQSatLimit(utmp, 32767, 1);
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
        SclFramInit_Read16(n_axis, SEV_OBJ_CUR_PWR_PRM_DB_CURR_DIR_LIM, &utmp);
        m_pwr->prm.db_curr_dir_lim          =       IQSatLimit(utmp, 15000, 0);
	}
	else
	{
		m_pwr->prm.k_lpf_vbus				=		IQ15(0.25);
		m_pwr->prm.k2_lpf_vbus				=		IQ15(0.25);

		m_pwr->prm.dv_lim					=		50;

		m_pwr->prm.mask_flag.all			=		0;

		if (n_axis == 0)
		{
			m_pwr->prm.mask_flag.bit.RELAY	=		0;
		}
		else
		{
			m_pwr->prm.mask_flag.bit.RELAY	=		1;
		}

		m_pwr->prm.soft_on_thd_2			=		450;
		m_pwr->prm.soft_off_thd_2			=		250;
//---------------------------------------------------------------------------------------------------------	
		m_pwr->prm.dyn_brak_wait_tim		=		1;
		m_pwr->prm.dyn_brak_hold_tim		=		1;

		m_pwr->prm.out_brak_delay_tim		=		1;
		m_pwr->prm.out_brak_wait_tim		=		1;
		m_pwr->prm.out_brake_hold_tim		=		1;

		m_pwr->prm.dyn_brake_lag_tim		=		1;
		m_pwr->prm.out_brake_lag_tim		=		1;
		m_pwr->prm.out_brake_spd_lim		=		(1 << 23);
// dynamic brake current control parameter initialization
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
		m_pwr->prm.db_curr_lim				=		5000;
		m_pwr->prm.fnc						=		100;
		m_pwr->prm.tic						=		2000;
		
		ltmp1								=		(int32)(m_pmsm->Ldm_1) * (int32)(m_pmsm->Imax_1);
		ltmp2								=		IQmpy(m_pwr->prm.fnc,IQ13(1.79907),9);					
		lltmp								=		((int64)(ltmp1) * (int64)(ltmp2)) >> 13;
		lltmp								=		lltmp / m_pmsm->Vmax_1;
		m_pwr->prm.kpc						=		IQSatLimit(lltmp, 32767, 0);

		ltmp1								=		((int32)(m_pwr->prm.kpc) * (int32)(m_pmsm->TS))/100;
		ltmp1								=		(ltmp1 << 4) / m_pwr->prm.tic;
		m_pwr->prm.kic						=		IQSatLimit(ltmp1,32767,0);
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
        m_pwr->prm.co_ulim					=		18000;
        m_pwr->prm.co_llim					=		-18000;

        m_pwr->prm.ci_ulim					=		((int32)(16384) << 13);
		m_pwr->prm.ci_llim					=		-m_pwr->prm.ci_ulim;
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
		m_pwr->prm.vbus_detec_tim			=		50;
        m_pwr->prm.db_soh_sw_tim            =       30;
        m_pwr->prm.db_curr_dir_lim          =       150;
	}

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_pwr->soft_start_flag			=		FALSE;
	m_pwr->vbus						=		0;
	m_pwr->vbus2					=		0;
// brake relevant variable define
	m_pwr->db_mod					=		IDLE_DB_MODE;
	m_pwr->safe_seq					=		IDLE_PWR_ST;
	m_pwr->db_on_flag				=		FALSE;

	m_pwr->dyn_brak_flag			=		FALSE;
	m_pwr->out_brak_flag			=		FALSE;
	m_pwr->delay_cnt				=		0;
// dynamic brake current control variable initialization
	m_pwr->idb_ref					=		0;
	m_pwr->idb						=		0;
	m_pwr->udb						=		0;

	m_pwr->idb_s					=		0;
	m_pwr->idbi_s					=		0;
// soft start relay bus voltage detect variable initialization
	m_pwr->vbus_detec_cnt			=		0;
    m_pwr->act_res_ob_flag          =       FALSE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_pwr->pfDrvPowerManage			=		KpiDrvPowerManage;
	m_pwr->pfInitPowerManageVar		=		KpiInitPowerManageVar;
	m_pwr->pfInitPowerManageModule	=		KpiInitPowerManageModule;	
	m_pwr->pfDynBrakPwmOutEnable	=		KpiDynBrakPwmOutEnable;
	m_pwr->pfDynBrakCurrClosedCtl	=		KpiDynBrakCurrClosedCtl;
	m_pwr->pfDynBrakWorkIsr			=		KpiDynBrakWorkIsr;

	return	TRUE;
}

//*********************************************************************************************************
//*                                   POWER MAGNAGE MODULE MANAGE
//*
//* Description: This function is used to power module manage in servo system
//*              
//*
//* Arguments  : m_proc		is a pointer to servo system power manage object
//*				 m_meas		is a pointer to servo system measure object
//*				 m_drv		is a pointer to servo system pwm drv module
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiDrvPowerManage(PWR_MAG * m_pwr, ADC_MEAS *m_meas, DRV_PWM * m_drv, int16 n_axis)
{
	int32	ltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	ltmp				=	IQmpy((m_meas->vdc - m_pwr->vbus), m_pwr->prm.k_lpf_vbus, 15);
	if (ltmp == 0)
	{
		ltmp			=	m_pwr->vbus	+ ((m_meas->vdc - m_pwr->vbus) > 0) - ((m_meas->vdc - m_pwr->vbus) < 0);
	}
	else
	{
		ltmp			=	m_pwr->vbus	+ ltmp;
	}
	m_pwr->vbus			=	IQSatLimit(ltmp, 32767, 0);
//----------------------------------------------------------------------------------------------------------
	m_pwr->vbus_detec_cnt++;
	if (m_pwr->vbus_detec_cnt >= m_pwr->prm.vbus_detec_tim)
	{
		ltmp					=	m_pwr->vbus - m_pwr->vbus2;
		ltmp					=	IQAbsCal(ltmp);

		m_pwr->vbus2			=	m_pwr->vbus;
		m_pwr->vbus_detec_cnt	=	0;
	}
	else
	{
		ltmp				=	20000;										// more than 1000V
	}
//----------------------------------------------------------------------------------------------------------
	if ((m_pwr->vbus > m_pwr->prm.soft_on_thd_2) && (ltmp <  m_pwr->prm.dv_lim))
	{
		m_pwr->soft_start_flag		=	TRUE;
	}
	else if (m_pwr->vbus < m_pwr->prm.soft_off_thd_2)
	{
		m_pwr->soft_start_flag		=	FALSE;
	}
	else
	{;}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
	if (m_pwr->prm.mask_flag.bit.RELAY == 0)
	{		
		if (m_pwr->soft_start_flag	==	TRUE)
		{
			m_drv->pfRelayOn(n_axis);
			m_drv->pfFanOn(n_axis);		  
		}
		else
		{
			m_drv->pfRelayOff(n_axis);		  
		}
	  
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (m_pwr->prm.mask_flag.bit.OBRA == 0)
	{
        if ((m_pwr->out_brak_flag == FALSE) && (m_pwr->act_res_ob_flag == FALSE))
		{
			HalOutsideBrakeHold(n_axis);
		}
		else
		{
			HalOutsideBrakeRelease(n_axis);
		}
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return TRUE;
}						

//*********************************************************************************************************
//*                                   POWER MAGNAGE MODULE MANAGE
//*
//* Description: This function is used to get soft start flag in servo system
//*              
//*
//* Arguments  : m_pwr		is a pointer to get servo system soft start flag
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiInitPowerManageVar(PWR_MAG * m_pwr)
{	
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_pwr->soft_start_flag			=		FALSE;
	m_pwr->vbus						=		0;
	m_pwr->vbus2					=		0;
// brake relevant variable define
	m_pwr->safe_seq					=		IDLE_PWR_ST;
	m_pwr->db_mod					=		IDLE_DB_MODE;
	m_pwr->db_on_flag				=		FALSE;

	m_pwr->dyn_brak_flag			=		FALSE;
	m_pwr->out_brak_flag			=		FALSE;
	m_pwr->delay_cnt				=		0;
// dynamic brake current control variable initialization
	m_pwr->idb_ref					=		0;
	m_pwr->idb						=		0;
	m_pwr->udb						=		0;

	m_pwr->idb_s					=		0;
	m_pwr->idbi_s					=		0;

	m_pwr->vbus_detec_cnt			=		0;
    m_pwr->act_res_ob_flag          =       FALSE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return TRUE;
}						// get soft start flag


//*********************************************************************************************************
//*                             DYNAMIC BRAKE PWM ENABLE OR DISABLE
//*
//* Description: This function is used to do dynamic brake pwm output enable or disable in servo system
//*              
//*
//* Arguments  : m_pwr		is a pointer to get servo system soft start flag
//*				 m_drv		is a pointer to pwm module				
//*				 m_en		1/enable dynamic brake pwm output, 0/disable dynamic brake pwm output
//*			     n_axis		current servo axis
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiDynBrakPwmOutEnable(PWR_MAG * m_pwr, DRV_PWM * m_drv, int16 m_en, int16 n_axis)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (m_en == ENABLE)
	{
		HalDisableHighEdgePowerDrv(n_axis);			
		HalEnableDynamicBrakePwm(n_axis);
		m_pwr->db_on_flag	=	TRUE;
	}
	else
	{
		HalDisableThreePhasePwm(n_axis);
		HalEnableHighEdgePowerDrv(n_axis);
		m_pwr->db_on_flag	=	FALSE;
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}

//*********************************************************************************************************
//*                             DYNAMIC BRAKE CURRENT CLOSED CONTROL
//*
//* Description: This function is used to do dynamic brake current closed control in servo system
//*              
//*
//* Arguments  : m_pwr		is a pointer to get servo system soft start flag
//*				 m_meas		is a pointer to adc measure module				
//*			     n_axis		current servo axis
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiDynBrakCurrClosedCtl(PWR_MAG * m_pwr, void * v_obj, int16 n_axis)
{
    int16	err, ua, ub, uc;
    Uint16  da, db, dc;
	int32	ltmp, ltmpa, ltmpb;
	Uint32	ultmp;
	int64	lltmp;

    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(v_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ltmpa			=	m_obj->cur.adc.ia;
    ltmpb			=	m_obj->cur.adc.ib;

	lltmp			=	(ltmpa * ltmpa) + (ltmpb * ltmpb) + (ltmpa * ltmpb); 
	ultmp			=	IQSatLimit(lltmp, 0x3fff0000, 0);

	m_pwr->idb		=	IQSqrtCal(ultmp);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	ltmp			=	m_pwr->idb - m_pwr->idb_ref;
	err				=	IQSatLimit(ltmp, 32767, -32767);

	ltmp			=	IQmpy(m_pwr->prm.kpc, err, 9);
	m_pwr->idb_s	=	IQSatLimit(ltmp, 32767, -32767);

	ltmp			=	m_pwr->idbi_s + (int32)(m_pwr->prm.kic) * (int32)(err);
	m_pwr->idbi_s	=	IQSatLimit(ltmp, m_pwr->prm.ci_ulim, m_pwr->prm.ci_llim);

	ltmp			=	m_pwr->idb_s + (m_pwr->idbi_s >> 13);
	m_pwr->udb		=	IQSatLimit(ltmp, m_pwr->prm.co_ulim, m_pwr->prm.co_llim);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_pwr->prm.mask_flag.bit.DBDIRBYCUR != TRUE)
    {
        ltmp        =   0;
    }
    else
    {
        ltmp        =   m_pwr->prm.db_curr_dir_lim;
    }

    ua				=	(m_obj->cur.adc.ia < ltmp) ? m_pwr->udb : m_pwr->prm.co_ulim;
    ub				=	(m_obj->cur.adc.ib < ltmp) ? m_pwr->udb : m_pwr->prm.co_ulim;
    uc				=	(m_obj->cur.adc.ic < ltmp) ? m_pwr->udb : m_pwr->prm.co_ulim;

    m_obj->cur.ovm.va           =   ua;
    m_obj->cur.ovm.vb           =   ub;
    m_obj->cur.ovm.vc           =   uc;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ltmp		=	((int32)(ua) * (int32)(m_obj->cur.ovm.prm.max_duty)) + (1<<14);
    ltmp		=	(ltmp >> 15) + m_obj->cur.ovm.prm.half_duty;
    da          =	IQSatLimit(ltmp, m_obj->cur.ovm.prm.max_duty, 0);

    ltmp		=	((int32)(ub) * (int32)(m_obj->cur.ovm.prm.max_duty)) + (1<<14);
    ltmp		=	(ltmp >> 15) + m_obj->cur.ovm.prm.half_duty;
    db          =	IQSatLimit(ltmp, m_obj->cur.ovm.prm.max_duty, 0);

    ltmp		=	((int32)(uc) * (int32)(m_obj->cur.ovm.prm.max_duty)) + (1<<14);
    ltmp		=	(ltmp >> 15) + m_obj->cur.ovm.prm.half_duty;
    dc          =	IQSatLimit(ltmp, m_obj->cur.ovm.prm.max_duty, 0);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    HalSetIgbtPwmDuty(&m_obj->cur.drv, &da, &db, &dc, n_axis);

    m_obj->cur.ovm.da           =   da;
    m_obj->cur.ovm.db           =   db;
    m_obj->cur.ovm.dc           =   dc;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}


//*********************************************************************************************************
//*                             DYNAMIC BRAKE WORK ROUTINE
//*
//* Description: This function is used to do dynamic brake current closed control in servo system
//*              
//*
//* Arguments  : m_pwr		is a pointer to get servo system soft start flag
//*				 m_meas		is a pointer to adc measure module				
//*			     n_axis		current servo axis
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiDynBrakWorkIsr(PWR_MAG * m_pwr, void * v_obj, int16 n_axis)
{
	SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(v_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	switch (m_pwr->db_mod)
	{
	case IDLE_DB_MODE:
		{
			if (m_pwr->db_on_flag	==	TRUE)
			{
				m_pwr->db_mod		=	CURR_CTL_DB_MODE;

				m_pwr->idb_ref		=	m_pwr->prm.db_curr_lim;
				m_pwr->idbi_s		=	0;
			}
			break;
		}
	case CURR_CTL_DB_MODE:
		{
			if (m_pwr->db_on_flag	==	FALSE)
			{
				m_pwr->db_mod		=	IDLE_DB_MODE;
			}
			else
			{
                m_pwr->pfDynBrakCurrClosedCtl(m_pwr, m_obj, n_axis);
			}
			break;
		}
	default:
		{
			m_pwr->db_mod		=	IDLE_DB_MODE;
			break;
		}
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}


////////////////////////////////////////////////// no more ///////////////////////////////////////////////////
