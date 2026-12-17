//=========================================================================================================
// project		:	servo system object dictionary table
// File			:	SevObjDictTbl.c
// discription	:	use in servo system object dictionary establish
//
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g
// date			:	2019/05/29
// copyright(C)	:	googoltech	(2020-2028)
//=========================================================================================================

#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include    "SevObjDictTbl.h"


Uint16  gSevPmtRamAdrMapTbl[SEV_PMT_OBJ_DICT_MAX];
Uint16  gSevPmtFlashAdrMapTbl[SEV_PMT_OBJ_DICT_MAX];
Uint16  gSysPmtRamAdrMapTbl[SYS_PMT_OBJ_DICT_MAX];
Uint16  gSysPmtFlashAdrMapTbl[SYS_PMT_OBJ_DICT_MAX];

Uint16  gSevVarRamAdrMapTbl[SEV_VAR_OBJ_DICT_MAX];


//######################################################################################################################################################
// object dictionary map relization
//######################################################################################################################################################
void	TpiInitObjMapTbl(void)
{
    TpiInitSevPmtRamAdrMapTbl(gSevPmtRamAdrMapTbl);
    TpiInitSevPmtFlashAdrMapTbl(gSevPmtFlashAdrMapTbl);

    TpiInitSysPmtRamAdrMapTbl(gSysPmtRamAdrMapTbl);
    TpiInitSysPmtFlashAdrMapTbl(gSysPmtFlashAdrMapTbl);

    TpiInitSevVarRamAdrMapTbl(gSevVarRamAdrMapTbl);  	
}

//******************************************************************************************************************************************************
//*                              SERVO SYSTEM PARAMETER RAM ADDRESS MAP TABLE
//*
//* Description: This function is used to do servo parameter ram address map table initialization
//*
//*
//* Arguments  : m_tbl		is a pointer to servo system parameter ram address map table
//*
//* Returns    : none
//******************************************************************************************************************************************************
void    TpiInitSevPmtRamAdrMapTbl(Uint16 * m_tbl)
{
    int16 i;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_MOT_IRAT_2000H]                       =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Irat_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_IMAX_2001H]                       =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Imax_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_SCT_2002H]                        =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Sct_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_SRAT_2003H]                       =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Srat_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_NOS_2004H]                        =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Nos_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_TQR_2005H]                        =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Tqr_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_PPN_2006H]                        =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.PPN_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_VMAX_2007H]                       =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Vmax_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_PHIM_2008H]                       =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.PHIm_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_LDM_2009H]                        =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Ldm_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_LQM_200AH]                        =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Lqm_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_RM_200BH]                         =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Rm_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_JM_200CH]                         =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Jm_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_JRAT_200DH]                       =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Jrat_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_FM_200EH]                         =    (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Fm_1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_MASK_FLAG_200FH]                  =    (((Uint32)(&(gSevDrv.sev_obj->cur.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIA_2010H]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kia))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIB_2011H]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kib))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIC_2012H]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kic))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_IA_OFST_2013H]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.ia_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_IB_OFST_2014H]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.ib_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_IC_OFST_2015H]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.ic_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_ISAMP_PHA_SEL_2016H]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.isamp_pha_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KVDC_2017H]                   =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kvdc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KV_UV_2018H]                  =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kv_uv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KV_VW_2019H]                  =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kv_vw))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_VDC_OFST_201AH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.vdc_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_VUV_OFST_201BH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.vuv_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_VVW_OFST_201CH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.vvw_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KPRE_201DH]                   =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kpre))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_PRE_OFST_201EH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.pre_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KLPF_PRE_FB_201FH]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.klpf_pre_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_RTF_2020H]                 =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kt_rtf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_IGBT_2021H]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kt_igbt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_T_RTF_OFST_2022H]             =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.t_rtf_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_T_IGBT_OFST_2023H]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.t_igbt_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_MOT_2024H]                 =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kt_mot))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_T_MOT_OFST_2025H]             =    (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.t_mot_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_RSV_PRM_CODER_TYP_2026H]              =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.coder_typ_3))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_MASK_FLAG_ALL_2027H]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_SEQ_DIR_2028H]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.seq_dir))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_ACC_NUM_2029H]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.acc_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_KLPF_SPD_FB_202AH]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.klpf_spd_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_POS_OFST_202BH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.pos_ofst_3))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_LINE_NUM_202CH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.line_num_3))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_RLINE_NUM_202DH]              =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.rline_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_ABS_TYPE_ALL_202EH]           =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.abs_type))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_FAIL_LIM_NUM_202FH]           =    (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.fail_lim_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_DRV_PRM_MAX_DUTY_2030H]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.drv.prm.max_duty))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_DRV_PRM_FRQ_2031H]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.drv.prm.frq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_DRV_PRM_OC_DUTY_2032H]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.drv.prm.oc_duty))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_DRV_PRM_READY_TIMES_2033H]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.drv.prm.ready_times))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_ALL_2034H]      =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.alm_mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_TS_2035H]                     =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_OC_TF_2036H]                  =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.oc_tf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_OL_TF_2037H]                  =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.ol_tf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff),
    m_tbl[SEV_OBJ_CUR_PRO_PRM_KG_OC_2038H]                  =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.kg_oc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_KG_OL_2039H]                  =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.kg_ol))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_VDC_203AH]              =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.k_lpf_vdc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_VDC_ULIM_203BH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.vdc_ulim_2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_VDC_LLIM_203CH]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.vdc_llim_2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_ULIM_203DH]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.bk_ulim_2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_LLIM_203EH]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.bk_llim_2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_RTF_TP_LIM_203FH]             =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.rtf_tp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_IGBT_TP_LIM_2040H]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.igbt_tp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_OT_2041H]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.k_lpf_ot))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FANT_ULIM_2042H]              =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.fant_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FANT_LLIM_2043H]              =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.fant_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_SPD_2044H]              =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.k_lpf_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_ULIM_2045H]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.pre_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PEAK_CURR_LIM_2046H]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.peak_curr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BRAKE_EN_2047H]               =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.brake_en))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_ULIM_2048H]        =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.sinc_ipeak_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_LLIM_2049H]        =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.sinc_ipeak_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MOT_TP_LIM_204AH]             =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.mot_tp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MPLB_IERR_LIM_204BH]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.mplb_ierr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MPLB_SPD_LIM_204CH]           =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.mplb_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_MPLB_204DH]             =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.k_lpf_mplb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_POS_ERR_LIM_204EH]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.pos_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_STO_DELAY_TIM_204FH]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.sto_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PHA_IN_BK_LIM_2050H]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.pha_in_bk_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SELF_CHECK_TIM_2051H]         =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.self_check_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_UV_DELAY_TIM_2052H]           =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.uv_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_I_RATE_RETRA_2053H]           =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.I_rate_retra))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_I_HOLD_TIM_2054H]             =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.I_hold_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_RETRA_2055H]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.k_lpf_retra))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SPD_ERR_LIM_2056H]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.spd_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SPD_ERR_WIN_TIM_2057H]        =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.spd_err_win_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_POS_ERR_WIN_TIM_2058H]        =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.pos_err_win_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PWR_PRM_K_LPF_VBUS_2059H]             =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.k_lpf_vbus))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_K2_LPF_VBUS_205AH]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.k2_lpf_vbus))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DV_LIM_205BH]                 =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.dv_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_SOFT_ON_THD_205CH]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.soft_on_thd_2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_SOFT_OFF_THD_205DH]           =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.soft_off_thd_2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_MASK_FLAG_ALL_205EH]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_WAIT_TIM_205FH]      =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.dyn_brak_wait_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_HOLD_TIM_2060H]      =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.dyn_brak_hold_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_DELAY_TIM_2061H]     =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brak_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_WAIT_TIM_2062H]      =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brak_wait_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_HOLD_TIM_2063H]     =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brake_hold_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DYN_BRAKE_LAG_TIM_2064H]      =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.dyn_brake_lag_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_LAG_TIM_2065H]      =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brake_lag_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_SPD_LIM_2066H]      =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.out_brake_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DB_CURR_LIM_2067H]            =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.db_curr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_FNC_2068H]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.fnc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_TIC_2069H]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.tic))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_CO_ULIM_206AH]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.co_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_CI_ULIM_206BH]                =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.ci_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PWR_PRM_VBUS_DETEC_TIM_206CH]         =    (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.vbus_detec_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_LPF_PRM_MASK_FLAG_ALL_206DH]          =    (((Uint32)(&(gSevDrv.sev_obj->cur.lpf.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_LPF_PRM_TFD_206EH]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.lpf.prm.tfd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_LPF_PRM_TFQ_206FH]                    =    (((Uint32)(&(gSevDrv.sev_obj->cur.lpf.prm.tfq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_CTL_PRM_TID_2070H]                    =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.prm.Tid_4))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_CTL_PRM_TIQ_2071H]                    =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.prm.Tiq_4))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_CTL_PRM_FND_2072H]                    =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.prm.fnd_4))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_CTL_PRM_FNQ_2073H]                    =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.prm.fnq_4))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_OVM_PRM_MAX_DUTY_2074H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.prm.max_duty))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_OVM_PRM_SPWM_ULIM_2075H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.prm.spwm_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_OVM_PRM_SPWM_LLIM_2076H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.prm.spwm_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_DCOP_PRM_CUR_SEL_2077H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dcop.prm.cur_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_IP_SW_2078H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.prm.ip_sw))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_IP_TRA_2079H]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.prm.ip_tra))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_K_ONDV_207AH]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.prm.k_ondv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_DT_ULIM_207BH]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.prm.dt_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_DT_LLIM_207CH]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.prm.dt_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_FWK_PRM_KP_207DH]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.kp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_FWK_PRM_KI_207EH]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.ki))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_FWK_PRM_FWO_ULIM_207FH]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.fwo_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_FWK_PRM_FWO_LLIM_2080H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.fwo_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_FWK_PRM_K_LPF_UDQ_2081H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.k_lpf_udq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_FWK_PRM_V_SAT_2082H]                  =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.v_sat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_VRF_PRM_UN_SEL_2083H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.un_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_MASK_FLAG_ALL_2084H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_TS_2085H]                     =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_TF_RMP_2086H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.tf_rmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FIT_SEL_2087H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN1_2088H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_TF1_2089H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN2_208AH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX2_208BH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN_NCH_208CH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX_NCH_208DH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_KN_NCH_208EH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[0].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FIT_SEL_208FH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN1_2090H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_TF1_2091H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN2_2092H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX2_2093H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN_NCH_2094H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX_NCH_2095H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_KN_NCH_2096H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.prm.prmf[1].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SEL_2097H]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_FN_FST_2098H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.fn_fst_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_TI_FST_2099H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.ti_fst_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_FN_SEC_209AH]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.fn_sec_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_TI_SEC_209BH]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.ti_sec_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_TS_209CH]                     =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_ABS_RAT_209DH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.abs_rat_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_POS_RAT_209EH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.pos_rat_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_NEG_RAT_209FH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.neg_rat_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_EN_20A0H]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_en))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_TIM_20A1H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_ULIM_20A2H]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_spd_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_LLIM_20A3H]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_spd_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_TRF_PRM_UN_SEL_20A4H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.un_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_TS_20A5H]                     =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FIT_SEL_20A6H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN1_20A7H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_TF1_20A8H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN2_20A9H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX2_20AAH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN_NCH_20ABH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX_NCH_20ACH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_KN_NCH_20ADH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[0].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FIT_SEL_20AEH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN1_20AFH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_TF1_20B0H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN2_20B1H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX2_20B2H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN_NCH_20B3H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX_NCH_20B4H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_KN_NCH_20B5H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[1].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FIT_SEL_20B6H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN1_20B7H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_TF1_20B8H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN2_20B9H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX2_20BAH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN_NCH_20BBH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX_NCH_20BCH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_KN_NCH_20BDH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[2].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FIT_SEL_20BEH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN1_20BFH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_TF1_20C0H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN2_20C1H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX2_20C2H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN_NCH_20C3H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX_NCH_20C4H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_KN_NCH_20C5H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[3].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FIT_SEL_20C6H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN1_20C7H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_TF1_20C8H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN2_20C9H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX2_20CAH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN_NCH_20CBH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX_NCH_20CCH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_KN_NCH_20CDH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[4].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FIT_SEL_20CEH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN1_20CFH]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_TF1_20D0H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN2_20D1H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX2_20D2H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN_NCH_20D3H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX_NCH_20D4H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_KN_NCH_20D5H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.prm.prmf[5].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGD_20D6H]                    =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.fgd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGN_20D7H]                    =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.fgn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGP_20D8H]                    =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.fgp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGI_20D9H]                    =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.fgi))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_MASK_FLAG_ALL_20DAH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_TS_20DBH]                     =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_ABS_RAT_20DCH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.abs_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_POS_RAT_20DDH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.pos_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_NEG_RAT_20DEH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.neg_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_FST_20DFH]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.ku_fst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SEC_20E0H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.ku_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_MODE_20E1H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.ku_sw_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_TIM_20E2H]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.ku_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_ULIM_20E3H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.ku_sw_spd_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_LLIM_20E4H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.ku_sw_spd_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FN_BP_20E5H]                  =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.fn_bp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_QX_BP_20E6H]                  =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.qx_bp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KN_BP_20E7H]                  =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.kn_bp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KAV_TO_PERR_20E8H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.prm.kav_to_perr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_ATN_PRM_START_DELAY_TIM_20E9H]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.start_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_REST_TIM_20EAH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.rest_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_DETER_TIM_20EBH]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.deter_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGD_STP_20ECH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgd_stp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGN_STP_20EDH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgn_stp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGP_STP_20EEH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgp_stp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGI_STP_20EFH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgi_stp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGD_ULIM_20F0H]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgd_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGN_ULIM_20F1H]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgn_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGP_ULIM_20F2H]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgp_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGI_ULIM_20F3H]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fgi_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_ADJ_RATE_20F4H]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.adj_rate))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_STAB_RATE_20F5H]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.stab_rate))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_TS_20F6H]                     =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FN2_20F7H]                    =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_QX2_20F8H]                    =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_STD_IQ_AMP_LIM_20F9H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.std_iq_amp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_DYN_IQ_AMP_LIM_20FAH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.dyn_iq_amp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_CFG_FLAG_ALL_20FBH]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.cfg_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_MOV_TIM_20FCH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.mov_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_JUDG_DELAY_TIM_20FDH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.judg_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_UN_STAB_TIM_20FEH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.un_stab_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_SPD_CMD_AMP_20FFH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.spd_cmd_amp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_ATN_PRM_IDF_MOV_TIM_2100H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.prm.idf_mov_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_IDF_PRM_WORK_MODE_2101H]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.work_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_KG_EXCI_2102H]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.kg_exci))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_KG_CMD_2103H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.kg_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_CURR_RMP_STEP_2104H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.curr_rmp_step))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_DELAY_TIM_2105H]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_MOV_FINISH_TIM_2106H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.mov_finish_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_PEROD_TIM_2107H]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.perod_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_FIT_PRM_UN_SEL_2108H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.un_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_MASK_FLAG_ALL_2109H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_TS_210AH]                     =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_MAF_NUM_210BH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.maf_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FIT_SEL_210CH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FN1_210DH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_TF1_210EH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FN2_210FH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2_2110H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FN_NCH_2111H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_QX_NCH_2112H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_KN_NCH_2113H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[0].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FIT_SEL_2114H]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FN1_2115H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_TF1_2116H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FN2_2117H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_QX2_2118H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FN_NCH_2119H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_QX_NCH_211AH]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_KN_NCH_211BH]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[1].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FIT_SEL_211CH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].fit_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FN1_211DH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].fn1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_TF1_211EH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].tf1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FN2_211FH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_QX2_2120H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FN_NCH_2121H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].fn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_QX_NCH_2122H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].qx_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_KN_NCH_2123H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.prm.prmf[2].kn_nch))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SEL_2124H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_FN_FST_2125H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.fn_fst_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_FN_SEC_2126H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.fn_sec_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_TS_2127H]                     =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_ABS_RAT_2128H]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.abs_rat_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_POS_RAT_2129H]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.pos_rat_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_NEG_RAT_212AH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.neg_rat_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_EN_212BH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_en))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_TIM_212CH]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_ULIM_212DH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_spd_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_LLIM_212EH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_spd_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL_212FH]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_KGV_6_2130H]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.kgv_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_KGA_6_2131H]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.kga_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_UN_SEL_2132H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.un_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_TS_2133H]                     =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_TFA_2134H]                    =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.tfa))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_TFV_2135H]                    =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.tfv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_MODE_2136H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.usr_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SEV_MODE_TMP_2137H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.sev_mode_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SEV_MODE_2138H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.sev_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_POV_MODE_2139H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pov_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PSRC_SEL_213AH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.psrc_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_POSR_DIR_213BH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.posr_dir))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_POS_213CH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fix_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_ZCAP_POS_213DH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.zcap_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_ERR_LIM_213EH]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fix_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_POS_TIMES_213FH]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fix_pos_times))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VSRC_SEL_2140H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vsrc_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VELR_DIR_2141H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.velr_dir))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VPACC_2142H]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vpacc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VPDEC_2143H]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vpdec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_INX_2144H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set_inx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_STOP_VEL_LIM_2145H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.stop_vel_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_0_2146H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[0]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_1_2147H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_2_2148H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[2]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_3_2149H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[3]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_4_214AH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[4]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_5_214BH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[5]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_6_214CH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[6]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_7_214DH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.vcmd_set[7]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_SEQ_PRM_CMD_SRC_SEL_214EH]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.cmd_src_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CSRC_SEL_214FH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.csrc_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CCMD_DIR_2150H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.ccmd_dir))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_MODE_FIXED_2151H]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.usr_mode_fixed))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_MODE_CFG_2152H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.usr_mode_cfg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MOVE_MODE_2153H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.move_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_REC_MOV_EN_2154H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.rec_mov_en))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MOVE_DELAY_TIMES_2155H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.move_delay_times))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MASK_FLAG_ALL_2156H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_MKR_PRM_PSHLX_2157H]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.pshlx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_MKR_PRM_ROT_RES_2158H]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.rot_res))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_MKR_PRM_TS_2159H]                     =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_MKR_PRM_INSEL_215AH]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.insel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_MKR_PRM_ACCRATE_215BH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.accrate))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_MKR_PRM_DECRATE_215CH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.decrate))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_MKR_PRM_MAXSPD_215DH]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.maxspd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_GEAR_PRM_SEL_215EH]                   =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GEAR_PRM_MASK_FLAG_ALL_215FH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GEAR_PRM_ANU_0_2160H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.anu[0]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GEAR_PRM_ANU_1_2161H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.anu[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GEAR_PRM_ANU_2_2162H]                 =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.anu[2]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GEAR_PRM_B_2163H]                     =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.b))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GEAR_PRM_C_2164H]                     =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.c))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GEAR_PRM_D_2165H]                     =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.prm.d))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_MASK_FLAG_ALL_2166H]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_START_IOI_MASK_2167H]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.start_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_STOP_IOI_MASK_2168H]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.stop_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_CLEAR_IOI_MASK_2169H]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.clear_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_MODE_SW_IOI_MASK_216AH]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.mode_sw_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_FIX_IOI_MASK_216BH]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.fix_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOME_IOI_MASK_216CH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.home_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_APIO_PRM_ALARM_IOO_MASK_216DH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.alarm_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_RUNNING_IOO_MASK_216EH]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.running_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_PLACE_IN_IOO_MASK_216FH]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.place_in_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_SPD_REACH_IOO_MASK_2170H]    =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.spd_reach_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_ZCAP_STS_IOO_MASK_2171H]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.zcap_sts_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_APIO_PRM_GRAD_SW_DELAY_TIM_2172H]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.grad_sw_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_SERVO_OFF_DELAY_TIM_2173H]   =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.servo_off_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_USR_OPTION_2174H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.usr_option))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_MIPA_CURR_CMD_2175H]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.mipa_curr_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_K_VADC_TO_CMD_2176H]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.k_vadc_to_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_K_VADC_OFST_2177H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.k_vadc_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_SPD_ERR_ULIM_2178H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.spd_err_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_SPD_ERR_LLIM_2179H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.spd_err_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_APIO_PRM_POS_LIM_SW_IOI_MASK_217AH]   =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pos_lim_sw_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_NEG_LIM_SW_IOI_MASK_217BH]   =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.neg_lim_sw_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOME_SW_IOI_MASK_217CH]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.home_sw_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_SERVO_READY_IOO_MASK_217DH]  =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.servo_ready_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOME_FINISH_IOO_MASK_217EH]  =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.home_finish_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_PHASE_FINDED_IOO_MASK_217FH] =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.phase_finded_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_RETRA_IOO_MASK_2180H]   =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.curr_retra_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_PTIP_PRM_MODE_2181H]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.prm.mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_PTIP_PRM_EFECT_NUM_2182H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.prm.efect_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_PTIP_PRM_INTERP_MS_TIM_2183H]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.prm.interp_ms_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_PTIP_PRM_STOP_TIM_2184H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.prm.stop_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_PTIP_PRM_ROUND_TIM_2185H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.prm.round_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_PTIP_PRM_CSPD_THD_2186H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.prm.cspd_thd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_2187H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pos_adj_tims))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_MES_TIMES_2188H]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pobk_mes_times))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_MES_LIM_2189H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pobk_mes_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_UD_ULIM_218AH]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pobk_ud_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_DELAY_TIM_218BH]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pobk_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_LIM_DIVS_218CH]              =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pobk_lim_divs))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_POS_ADJ_MOD_218DH]                =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pos_adj_mod))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_MASK_FLAG_ALL_218EH]              =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_CURR_CMD_218FH]                   =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.curr_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_ROT_TIM_2190H]                    =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.rot_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_CAP_VEL_CMD_2191H]                =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.cap_vel_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_MFJ_PRM_HFI_MEAS_TIM_ULIM_2192H]          =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.hfi_meas_tim_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_EPHI_ERROR_LIM_2193H]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.ephi_error_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_TYPE_2194H]                  =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_type))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_SW_SCH_VEL_CMD_2195H]        =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_sw_sch_vel_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_INDEX_SCH_VEL_CMD_2196H]     =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_index_sch_vel_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_START_DIR_2197H]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_start_dir))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_DELAY_TIM_2198H]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET_2199H]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_pos_offset))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MPD_PRM_MODE_219AH]                       =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_PM_LD_219BH]                      =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.pm.Ld))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_PM_JALL_219CH]                    =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.pm.Jall))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_CTL_KPC_REG_219DH]                =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ctl.kpc_reg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_CTL_KIC_REG_219EH]                =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ctl.kic_reg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_CTL_FNC_219FH]                    =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ctl.fnc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_CTL_TIC_21A0H]                    =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ctl.tic))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_CTL_FNV_21A1H]                    =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ctl.fnv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_CTL_TIV_21A2H]                    =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ctl.tiv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_MPD_PRM_REF_STYLE_21A3H]                  =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.style))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_LS_AMP_21A4H]             =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.icr_ls_amp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_RS_FST_21A5H]             =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.icr_rs_fst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_RS_SEC_21A6H]             =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.icr_rs_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_TF_21A7H]                 =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.icr_tf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_NUM_21A8H]                =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.icr_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_DELAY_TIM_21A9H]              =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_RS_AVG_NUM_21AAH]             =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.rs_avg_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_RS_DELAY_TIM_21ABH]           =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.rs_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_MPD_PRM_REF_VELR_AMP_21ACH]               =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.velr_amp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_VELR_TF_21ADH]                =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.velr_tf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_VELR_NUM_21AEH]               =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.velr_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_UQ_AVG_NUM_21AFH]             =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.uq_avg_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_REF_UQ_DELAY_TIM_21B0H]           =     (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.ref.uq_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_DOB_PRM_MASK_FLAG_ALL_21B1H]              =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_TS_21B2H]                         =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_FN_21B3H]                         =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.fn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_TI_21B4H]                         =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.ti))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_ALPHA_21B5H]                      =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.alpha))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_KG_21B6H]                         =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.kg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_WO_ULIM_21B7H]                    =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.wo_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_IQR_GRA_21B8H]                    =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.iqr_gra))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_IQGR_RMP_STEP_21B9H]              =     (((Uint32)(&(gSevDrv.sev_obj->dob.prm.iqgr_rmp_step))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VOB_PRM_MASK_FLAG_ALL_21BAH]              =     (((Uint32)(&(gSevDrv.sev_obj->vob.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VOB_PRM_TS_21BBH]                         =     (((Uint32)(&(gSevDrv.sev_obj->vob.prm.ts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VOB_PRM_FN_21BCH]                         =     (((Uint32)(&(gSevDrv.sev_obj->vob.prm.fn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VOB_PRM_TAU_21BDH]                        =     (((Uint32)(&(gSevDrv.sev_obj->vob.prm.tau))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VOB_PRM_WO_ULIM_21BEH]                    =     (((Uint32)(&(gSevDrv.sev_obj->vob.prm.wo_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[AUX_PRM_AUX_MASK_FLAG_ALL_21BFH]                  =     0xFFFF;
    m_tbl[PRM_BGMASKFLAG_ALL_21C0H]                         =     0xFFFF;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_ABS_ENC_CFG_ALL_21C1H]                        =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ENC_COMB_TYPE_21C2H]              =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_21C3H]            =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_AD_GAIN_ALL_21C4H]                =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ENC_MAX_ACC_JUMP_SET_21C5H]       =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_SIN_AMP_MAX_21C6H]                =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_SIN_AMP_MIN_21C7H]                =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_COS_AMP_MAX_21C8H]                =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_COS_AMP_MIN_21C9H]                =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW_21CAH]         =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH_21CBH]        =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_21CCH]           =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_21CDH]          =     0xFFFF;

    m_tbl[PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_21CEH]            =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_21CFH]        =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_21D0H]       =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_21D1H]            =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_AB_MODEL_21D2H]             =     0xFFFF;
    m_tbl[PRM_IO_CFG_DO_POLARITY_HIGH_21D3H]                =     0xFFFF;
    m_tbl[PRM_IO_CFG_DO_POLARITY_LOW_21D4H]                 =     0xFFFF;
    m_tbl[PRM_IO_CFG_DI_POLARITY_HIGH_21D5H]                =     0xFFFF;
    m_tbl[PRM_IO_CFG_DI_POLARITY_LOW_21D6H]                 =     0xFFFF;
    m_tbl[PRM_TRIG_CFG_TRIG_CFG_A_ALL_21D7H]                =     0xFFFF;
    m_tbl[PRM_TRIG_CFG_TRIG_CFG_B_ALL_21D8H]                =     0xFFFF;
    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_HIGH_21D9H]         =     0xFFFF;
    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_LOW_21DAH]          =     0xFFFF;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_HIGH_21DBH]           =     0xFFFF;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_LOW_21DCH]            =     0xFFFF;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_TASK_PRM_VOL_MODE_21DDH]                      =     (((Uint32)(&(gSevDrv.sev_task->prm.vol_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_PRM_SPD_STOP_LIM_21DEH]                  =     (((Uint32)(&(gSevDrv.sev_task->prm.spd_stop_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_STATION_USER_MODE_21DFH]                      =     0xFFFF;
    m_tbl[PRM_STATION_MOTOR_TYPE_21E0H]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.mot.mot_type))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[PRM_STATION_MOTOR_POLAR_DISTANCE_21E1H]           =     0xFFFF;

    m_tbl[SEV_OBJ_POS_APIO_PRM_BRAKE_ISON_IOO_MASK_21E2H]   =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.res1_out_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_POS_FFD_PRM_MAF_NUM_21E3H]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.maf_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	
	m_tbl[SEV_OBJ_CUR_PRM_KG_CGTC_21E4H]					=	  (((Uint32)(&(gSevDrv.sev_obj->cur.prm.kg_cgtc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	m_tbl[SEV_OBJ_CUR_PRM_CGTC_OFST_21E5H]					=	  (((Uint32)(&(gSevDrv.sev_obj->cur.prm.cgtc_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);	
	
	m_tbl[SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC_21E6H]			=	  (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.line_num_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);	
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_ABS_ENC_CFG_ALL_SEC_21E7H]                    =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ENC_COMB_TYPE_SEC_21E8H]          =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_SEC_21E9H]        =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC_21EAH]            =     0xFFFF;

    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW_SEC_21EBH]     =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH_SEC_21ECH]    =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_SEC_21EDH]       =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_SEC_21EEH]      =     0xFFFF;

    m_tbl[PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_SEC_21EFH]        =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_SEC_21F0H]    =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_SEC_21F1H]   =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_SEC_21F2H]        =     0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_AB_MODEL_SEC_21F3H]         =     0xFFFF;

    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_HIGH_SEC_21F4H]     =     0xFFFF;
    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_LOW_SEC_21F5H]      =     0xFFFF;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_HIGH_SEC_21F6H]       =     0xFFFF;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_LOW_SEC_21F7H]        =     0xFFFF;
 //-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_ERR_POS_INTV_21F8H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.err_pos_intv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_ERR_TBL_NUM_21F9H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.err_tbl_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_GTRY_PRM_MASK_FLAG_ALL_21FAH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GTRY_PRM_YAW_VEL_ABS_RAT_21FBH]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.prm.yaw_vel_abs_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_GTRY_PRM_YAW_TQR_ABS_RAT_21FCH]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.prm.yaw_tqr_abs_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
 //-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_INX_21FDH]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pcmd_set_inx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_MV_MODE_21FEH]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pcmd_set_mv_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    for (i = 0; i < 64; i++)
    {
        m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE0_21FFH + i]        =   (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pcmd_set[i]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    }
 //-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_IO_POINT_POS_BITS_223FH]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.io_point_pos_bits))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    for (i = 0; i < 6; i++)
    {
        m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOI_MASK_2240H + i]      =   (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pp_bit_ioi_mask[i]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    }

    m_tbl[SEV_OBJ_POS_APIO_PRM_PP_FINISHED_IOO_MASK_2246H]  =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pp_finished_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
	m_tbl[SEV_OBJ_CUR_RSV_PRM_HALL_SEL_2247H]				=	  (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.hall_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);		
//-------------------------------------------------------------------------------------------------------------------------------------------------------	
	m_tbl[PRM_FPGA_GANTRY_STATION_CFG_ALL_2248H]			=	  0xFFFF;	
	
	m_tbl[SEV_OBJ_POS_APIO_PRM_EN_OPERA_IOI_MASK_2249H]		=	  (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.en_opera_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	
    for (i = 0; i < 6; i++)
    {
        m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOO_MASK_224AH + i]      =   (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pp_bit_ioo_mask[i]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    }	

    m_tbl[SEV_OBJ_POS_APIO_PRM_GRAD_THREE_TASK_2250H]       =    (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.grad_three_task))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_MKR_PRM_MASK_FLAG_2251H]              =    (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	
	m_tbl[SEV_OBJ_MFJ_PRM_HALL_TBL_CFG_2252H]				=	  	(((Uint32)(&(gSevDrv.sev_obj->mfj.prm.hall_tbl_cfg.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	m_tbl[SEV_OBJ_MFJ_PRM_HALL_SCH_TIM_2253H]				=	  	(((Uint32)(&(gSevDrv.sev_obj->mfj.prm.hall_sch_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);	
//-------------------------------------------------------------------------------------------------------------------------------------------------------		
	m_tbl[SEV_OBJ_CUR_PRO_PRM_SYNC_POS_ERR_LIM_2254H]		=		(((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.sync_pos_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    for (i = 0; i < IO_POINT_POS_TASK_NUM; i++)
    {
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_PSET_2255H + (4 * i)]      =   (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.io_task_cfg[i].pos_set))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_MSPD_2256H + (4 * i)]      =   (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.io_task_cfg[i].max_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_ACC_2257H + (4 * i)]       =   (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.io_task_cfg[i].acc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_DEC_2258H + (4 * i)]       =   (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.io_task_cfg[i].dec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

        m_tbl[SEV_OBJ_POS_APIO_PRM_IO_TASK0_IOI_MASK_2265H + i]       =   (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.io_task_ioi_mask[i]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    }

    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_MV_MODE_2269H]            =          	(((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fix_mv_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	
	m_tbl[SEV_OBJ_POS_APIO_PRM_IOO_VISIT_BITS_MASK_226AH]	=			(((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ioo_visit_bits_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PC_PCMD_SET_OFST_226BH]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pc_pcmd_set_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_POS_226CH]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.soft_pos_lim_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_NEG_226DH]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.soft_pos_lim_neg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_UFFD_PRM_KG_UC_226EH]                 =           (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.prm.kg_uc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_UFFD_PRM_ACC_NUM_226FH]               =           (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.prm.acc_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_UFFD_PRM_UQC_DZ_LIM_2270H]            =           (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.prm.uqc_dz_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_DOB_PRM_CLB_FRC_2271H]                    =           (((Uint32)(&(gSevDrv.sev_obj->dob.prm.clb_frc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_CLBF_RMP_STEP_2272H]              =           (((Uint32)(&(gSevDrv.sev_obj->dob.prm.clbf_rmp_step))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_DOB_PRM_K_LPF_CLBF_2273H]                 =           (((Uint32)(&(gSevDrv.sev_obj->dob.prm.k_lpf_clbf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_MAX_SPD_2274H]            =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fix_max_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_ACC_2275H]                =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fix_acc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_DEC_2276H]                =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fix_dec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CFG_OPT_2277H]                =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.cfg_opt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_APIO_PRM_PAUSE_IOI_MASK_2278H]        =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pause_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_K_LPF_MCGC_2279H]                 =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.k_lpf_mcgc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_ENCOUT_PRM_MASK_FLAG_227AH]           =           (((Uint32)(&(gSevDrv.sev_obj->pos.enco.prm.mask_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_ENCOUT_PRM_A_DEN_227BH]               =           (((Uint32)(&(gSevDrv.sev_obj->pos.enco.prm.a))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_ENCOUT_PRM_B_NUM_227CH]               =           (((Uint32)(&(gSevDrv.sev_obj->pos.enco.prm.b))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_AMP_CGTC_SIN_227DH]               =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.amp_cgtc_sin))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_HARM_NUM_SIN_227EH]               =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.harm_num_sin))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_PRM_AMP_CGTC_SIN2_227FH]              =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.amp_cgtc_sin2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_CGTC_OFST2_2280H]                 =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.cgtc_ofst2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_RSV_PRM_ERR_COMP_OFST_2281H]          =           (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.err_comp_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_ENC_POS_2282H]           =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.muti_enc_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_USR_POS_2283H]           =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.muti_usr_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_POS_LINE_NUM_2284H]      =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.muti_pos_line_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_POS_CLR_NUM_2285H]       =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.muti_pos_clr_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MFJ_PRM_DPHIE_ACC_LIM_2286H]              =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.dphie_acc_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_DPHIE_VEL_LIM_2287H]              =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.dphie_vel_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_HALL_EPHI_OFST_2288H]             =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.hall_ephi_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_PRO_PRM_ALM_OPT_ALL_2289H]            =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.alm_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_IDF_PRM_SIN_HZ_START_228AH]           =           (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.sin_hz_start))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_SIN_HZ_STEP_228BH]            =           (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.sin_hz_step))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_IDF_PRM_SIN_HARM_NUM_228CH]           =           (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.sin_harm_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_ADC_PRM_CFG_OPT_ALL_228DH]            =           (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_FST_228EH]        =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.tqr_abs_lim_fst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_SEC_228FH]        =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.tqr_abs_lim_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_ULIM_2290H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.tqr_lim_sw_spd_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_LLIM_2291H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.tqr_lim_sw_spd_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_APIO_PRM_HWP_OPT_ALL_2292H]           =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.hwp_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_REACH_IOO_MASK_2293H]   =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.curr_reach_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_ULIM_2294H]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.curr_level_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_LLIM_2295H]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.curr_level_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_ABS_ENC_CFG_HIGH_2296H]                       =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_RSV_LOW_2297H]                    =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_RSV_HIGH_2298H]                   =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_2299H]           =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_229AH]          =           0xFFFF;

    m_tbl[PRM_ABS_ENC_CFG_HIGH_SEC_229BH]                   =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_RSV_LOW_SEC_229CH]                =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_RSV_HIGH_SEC_229DH]               =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_SEC_229EH]       =           0xFFFF;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_SEC_229FH]      =           0xFFFF;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_ILC_PRM_ITER_NUM_22A0H]                   =           (((Uint32)(&(gSevDrv.sev_obj->ilc.prm.iter_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_ILC_PRM_KPVE_22A1H]                       =           (((Uint32)(&(gSevDrv.sev_obj->ilc.prm.kpve))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_ILC_PRM_NQVE_22A2H]                       =           (((Uint32)(&(gSevDrv.sev_obj->ilc.prm.nqve))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_ILC_PRM_KPPE_22A3H]                       =           (((Uint32)(&(gSevDrv.sev_obj->ilc.prm.kppe))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_ILC_PRM_NQPE_22A4H]                       =           (((Uint32)(&(gSevDrv.sev_obj->ilc.prm.nqpe))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_ILC_PRM_LPF_FN2_22A5H]                    =           (((Uint32)(&(gSevDrv.sev_obj->ilc.prm.fn2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_ILC_PRM_LPF_QX2_22A6H]                    =           (((Uint32)(&(gSevDrv.sev_obj->ilc.prm.qx2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[PRM_ENC_CFG_RESOLUTION_SEC_22A7H]                 =           0xFFFF;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_SLV_SW_TIM_22A8H]         =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.mst_slv_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_SLV_HOME_ERR_LIM_22A9H]   =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.mst_slv_home_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_IQR_ABS_LIM_22AAH]            =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.iqr_abs_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_IQR_LIM_DELAY_TIM_22ABH]      =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.iqr_lim_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_CFG_22ACH]                =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.usr_cfg.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_SEC_ALL_22ADH]  =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.alm_mask_flag_sec.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_TFJ_22AEH]                    =           (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.tfj))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_FFD_PRM_KDTQ_TO_JERK_22AFH]           =           (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.prm.kdtq_to_jerk))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_IP_TIM_22B0H]            =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pcmd_ip_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_CFG_OPT_ALL_22B1H]                =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_CTL_PRM_CFG_OPT_ALL_22B2H]            =           (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CTL_PRM_SW_JUDG_22B3H]        =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.ctl_prm_sw_judg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_CTL_PRM_SW_IOI_MASK_22B4H]   =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ctl_prm_sw_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VEL_CTL_PRM_CFG_OPT_ALL_22B5H]            =           (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_APIO_PRM_LIM_SW_WARN_IOO_MASK_22B6H]  =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.lim_sw_warn_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_PREC_PRM_MASK_FLAG_ALL_22B7H]             =           (((Uint32)(&(gSevDrv.sev_obj->prec.prm.mask_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PREC_PRM_KPP_22B8H]                       =           (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kpp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PREC_PRM_KIP_22B9H]                       =           (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kip))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PREC_PRM_KLPF_PRE_REF_22BAH]              =           (((Uint32)(&(gSevDrv.sev_obj->prec.prm.klpf_pre_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PREC_PRM_TF_RMP_22BBH]                    =           (((Uint32)(&(gSevDrv.sev_obj->prec.prm.tf_rmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PREC_PRM_ABS_LIM_RAT_22BCH]               =           (((Uint32)(&(gSevDrv.sev_obj->prec.prm.abs_lim_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_MAX_22BDH]                   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pre_max))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_CFG_OPT_ALL_22BEH]               =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_QUA_INSP_OPT_ALL_22BFH]          =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_SET_VALUE_22C0H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[0].set_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_UPPER_LIM_22C1H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[0].upper_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_LOWER_LIM_22C2H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[0].lower_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_SET_VALUE_22C3H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[1].set_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_UPPER_LIM_22C4H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[1].upper_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_LOWER_LIM_22C5H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[1].lower_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_SET_VALUE_22C6H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[2].set_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_UPPER_LIM_22C7H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[2].upper_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_LOWER_LIM_22C8H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[2].lower_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_SET_VALUE_22C9H]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[3].set_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_UPPER_LIM_22CAH]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[3].upper_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_LOWER_LIM_22CBH]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[3].lower_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_SET_VALUE_22CCH]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[4].set_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_UPPER_LIM_22CDH]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[4].upper_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_LOWER_LIM_22CEH]   =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.qua_insp_cfg[4].lower_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_PROB_PRE_LIM_22CFH]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.prob_pre_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_TRACE_CMD_22D0H]             =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pre_trace_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_PRO_LIM_22D1H]               =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pre_pro_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PMV_PRO_LIM_22D2H]               =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pmv_pro_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_PRE_HOLD_CMD_22D3H]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pre_hold_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_HOLD_TIM_22D4H]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pre_hold_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PROB_POS_MAX_22D5H]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.prob_pos_max))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PROB_POS_MIN_22D6H]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.prob_pos_min))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_IFC_POS_MAX_22D7H]               =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.ifc_pos_max))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_IFC_POS_MIN_22D8H]               =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.ifc_pos_min))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_TERM_PRE_MAX_22D9H]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.term_pre_max))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_TERM_PRE_MIN_22DAH]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.term_pre_min))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_PRFT_PRM_TERM_POS_MAX_22DBH]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.term_pos_max))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_TERM_POS_MIN_22DCH]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.term_pos_min))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PFIT_POS_MAX_22DDH]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pfit_pos_max))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_PRFT_PRM_PFIT_POS_MIN_22DEH]              =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pfit_pos_min))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_ONE_22DFH]              =           0xFFFF;
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_TWO_22E0H]              =           0xFFFF;
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_THREE_22E1H]            =           0xFFFF;
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_FOUR_22E2H]             =           0xFFFF;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_ERR_LIM_22E3H]               =           (((Uint32)(&(gSevDrv.sev_obj->prft.prm.pre_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_POS_APIO_PRM_TQR_ABS_RAT_LIM_SEC_22E4H]   =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.tqr_abs_rat_lim_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_ABS_TQR_LIM_IOI_MASK_22E5H]  =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.abs_tqr_lim_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CFG_OPT2_ALL_22E6H]           =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.cfg_opt2.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_ABS_ENC_ORG_22E7H]        =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.mst_abs_enc_org))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SLV_ABS_ENC_ORG_22E8H]        =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.slv_abs_enc_org))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_CFG_OPT_ALL_22E9H]           =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_TQR_ULIM_RAT_22EAH]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.tqr_ulim_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_TQR_LLIM_RAT_22EBH]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.tqr_llim_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_CMD_22ECH]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.ffwd_pos_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_RETRA_POS_CMD_22EDH]         =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.retra_pos_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_VCMD_SW_POS_THD_22EEH]       =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.vcmd_sw_pos_thd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_MAX_SPD_22EFH]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_max_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_ACC_22F0H]              =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_acc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_DEC_22F1H]              =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_dec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_FST_22F2H]      =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_vel_cmd_fst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_SEC_22F3H]      =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.prof_vel_cmd_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM_22F4H]        =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_hold_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_STOP_JDG_TIM_22F5H]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.stop_jdg_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_VEL_ULIM_22F6H]   =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_stop_vel_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_POS_MV_LIM_22F7H]            =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pos_mv_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_PRM_APP_SEL_22F8H]                   =           (((Uint32)(&(gSevDrv.sev_obj->ebap.prm.app_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_PRM_APP_CMD_SRC_22F9H]               =           (((Uint32)(&(gSevDrv.sev_obj->ebap.prm.app_cmd_src))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_PRM_POS_SETTING_TIM_22FAH]           =           (((Uint32)(&(gSevDrv.sev_obj->ebap.prm.pos_setting_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_EN_OP_PCMD_LIM_22FBH]        =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.en_op_pcmd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_EBAP_APM_PRM_CFG_OPT_ALL_22FCH]           =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_APM_PRM_POS_TAG_SRC_SEL_22FDH]       =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.pos_tag_src_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_APM_PRM_MV_DIR_SEL_22FEH]            =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.mv_dir_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_APM_PRM_SIG_ABS_ENC_OFST_22FFH]      =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.sig_abs_enc_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_APM_PRM_MUTI_ABS_ENC_OFST_2300H]     =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.muti_abs_enc_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_APM_PRM_LOAD_CIRCLE_RES_2301H]       =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.load_circle_res))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_APM_PRM_LOAD_TRANS_CYCN_2302H]       =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.load_trans_cycn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_APM_PRM_MOT_TRANS_CYCN_2303H]        =           (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.mot_trans_cycn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_MFJ_PRM_HALL_ROT_STATE_INIT_2304H]        =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.hall_rot_state_init))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_ONE_2305H]               =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_TWO_2306H]               =           0xffff;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRM_DELT_UQR_RMP_2307H]               =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.delt_uqr_rmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;

    m_tbl[SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_N_2308H]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.prof_pcmd_gear_n))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_D_2309H]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.prof_pcmd_gear_d))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_K_PROF_VTRG_TO_VMD_230AH]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.k_prof_vtrg_to_vmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_ULIM_230BH]          =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.ccld_spd_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_LLIM_230CH]          =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.ccld_spd_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_ENC_MUTI_ORG_230DH]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.mst_enc_muti_org))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SLV_ENC_MUTI_ORG_230EH]       =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.slv_enc_muti_org))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT6_IOI_MASK_230FH]      =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pp_bit_ioi_mask[6]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT7_IOI_MASK_2310H]      =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pp_bit_ioi_mask[7]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    for (i = 0; i < 192; i++)
    {
        m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE64_2311H + i]        =   (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pcmd_set[64+i]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    }
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MFJ_PRM_TQR_ABS_RAT_23D1H]                =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.tqr_abs_rat))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_MFJ_PRM_STALL_JDG_TIM_23D2H]              =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.stall_jdg_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_MFJ_PRM_FORCE_STALL_VEL_ULIM_23D3H]       =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.force_stall_vel_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_THREE_23D4H]             =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_FOUR_23D5H]              =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_FIVE_23D6H]              =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_SIX_23D7H]               =           0xffff;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PRE_CMD_SET_23D8H]            =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.pre_cmd_set))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FSRC_SEL_23D9H]               =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.fsrc_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_23DAH]              =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pres_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_K_G_TO_TQR_23DBH]            =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.k_g_to_tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FTC_POS_INTV_23DCH]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.ftc_pos_intv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_G_CMD_23DDH]             =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_g_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_NUM_23DEH]           =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.ftc_tbl_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_EXT_MODE_23DFH]              =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.ext_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_ERR_WIN_TIM_23E0H]        =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.pre_err_win_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_ERR_LIM_23E1H]            =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.pre_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_RETRA_ERR_LIM_23E2H]         =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.retra_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_LIM_23E3H]         =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_reach_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_FOB_PRM_SPD_DIFF_NUM_23E4H]               =           (((Uint32)(&(gSevDrv.sev_obj->fob.prm.spd_diff_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_FOB_PRM_FNC_23E5H]                        =           (((Uint32)(&(gSevDrv.sev_obj->fob.prm.fnc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_FOB_PRM_TIC_23E6H]                        =           (((Uint32)(&(gSevDrv.sev_obj->fob.prm.Tic))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_FOB_PRM_TF_METC_23E7H]                    =           (((Uint32)(&(gSevDrv.sev_obj->fob.prm.tf_metc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_FOB_PRM_SPD_EST_SW_TIM_23E8H]             =           (((Uint32)(&(gSevDrv.sev_obj->fob.prm.spd_est_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_FOB_PRM_POS_EST_SW_TIM_23E9H]             =           (((Uint32)(&(gSevDrv.sev_obj->fob.prm.pos_est_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_FOB_PRM_TQR_CP_23EAH]                     =           (((Uint32)(&(gSevDrv.sev_obj->fob.prm.tqr_cp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_POS_CMP_FST_IOO_MASK_23EBH]  =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pos_cmp_fst_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_POS_CMP_SEC_IOO_MASK_23ECH]  =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pos_cmp_sec_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_STOP_SEC_IOI_MASK_23EDH]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.stop_sec_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_IQR_LIM_23EEH]    =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_stop_iqr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_PRO_PRM_STALL_VEL_LIM_23EFH]          =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.stall_vel_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_STALL_CURR_LIM_23F0H]         =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.stall_curr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_STALL_HOLD_TIM_23F1H]         =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.stall_hold_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_RES_POWER_23F2H]           =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.bk_res_power))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_RES_VALUE_23F3H]           =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.bk_res_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_RES_WIN_TIM_23F4H]         =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.bk_res_win_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP7_23F5H]                  =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP8_23F6H]                  =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP9_23F7H]                  =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP10_23F8H]                 =           0xffff;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP11_23F9H]                 =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP12_23FAH]                 =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP13_23FBH]                 =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP14_23FCH]                 =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP15_23FDH]                 =           0xffff;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP16_23FEH]                 =           0xffff;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_FWK_PRM_KG_IQR_LIM_23FFH]             =           (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.kg_iqr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_FWK_PRM_K_LPF_IQR_LIM_2400H]          =           (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.prm.k_lpf_iqr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_IMCPS_PRM_IMAX_SETF_2401H]                =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.imax_setf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_IMAX_SETV_2402H]                =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.imax_setv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_KPV_2403H]                      =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.kpv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_KIV_2404H]                      =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.kiv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_KPF_2405H]                      =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.kpf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_KIF_2406H]                      =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.kif))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_FO_ULIM_2407H]                  =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.fo_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_VO_ULIM_2408H]                  =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.vo_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMCPS_PRM_KG_FOC_2409H]                   =           (((Uint32)(&(gSevDrv.sev_obj->imcps.prm.kg_foc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_MOT_LIR_240AH]                        =           (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Llr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_MOT_RR_240BH]                         =           (((Uint32)(&(gSevDrv.sev_obj->cur.mot.Rr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRM_IM_CTL_MODE_240CH]                =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.im_ctl_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_IM_VF_TYPE_240DH]                 =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.im_vf_type))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_PRM_V0_VF_SEG_240EH]                  =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.v0_vf_seg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_V1_VF_SEG_240FH]                  =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.v1_vf_seg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_V2_VF_SEG_2410H]                  =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.v2_vf_seg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_V3_VF_SEG_2411H]                  =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.v3_vf_seg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_PRM_F1_VF_SEG_2412H]                  =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.f1_vf_seg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_F2_VF_SEG_2413H]                  =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.f2_vf_seg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRM_F3_VF_SEG_2414H]                  =           (((Uint32)(&(gSevDrv.sev_obj->cur.prm.f3_vf_seg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_CMD_SRC_2415H]            =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.usr_cmd_src))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DB_SOH_SW_TIM_2416H]          =           (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.db_soh_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM2_2417H]       =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.force_hold_tim2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_DELTA_POS_MV_LIM_2418H]      =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.delta_pos_mv_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FLUX_ID_CMD_2419H]            =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.flux_id_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;

    m_tbl[SEV_OBJ_MPD_PRM_IMMI_VOLT_CMD_L0_241AH]           =           (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.volt_cmd_l0))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_L0_241BH]            =           (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.fre_cmd_l0))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_L0_DEC_TIM_241CH]            =           (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.l0_dec_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_MPD_PRM_IMMI_IA_CMD_LM_RR_241DH]          =           (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.ia_cmd_lm_rr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_LM_RR_241EH]         =           (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.fre_cmd_lm_rr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_INTEG_CYC_TIM_241FH]         =           (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.integ_cyc_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_IMFOB_PRM_KPM_2420H]                      =           (((Uint32)(&(gSevDrv.sev_obj->imfob.prm.kpm))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMFOB_PRM_KIM_2421H]                      =           (((Uint32)(&(gSevDrv.sev_obj->imfob.prm.kim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_IMFOB_PRM_SPD_DIFF_NUM_2422H]             =           (((Uint32)(&(gSevDrv.sev_obj->imfob.prm.spd_diff_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KLPF_TEMPR_2423H]             =           (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.klpf_tempr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_FAIL_OUT_TIM_2424H]          =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_fail_out_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_OFST_2425H]         =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pres_cmd_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_OFST_2426H]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.ftc_tbl_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_DOB_PRM_ZERO_SPDR_TIM_2427H]              =           (((Uint32)(&(gSevDrv.sev_obj->dob.prm.zero_spdr_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_EX_2428H]            =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.pos_adj_tims_ex))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VEL_IDF_PRM_PRBS_UPD_NUM_2429H]           =           (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.prbs_upd_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_RISE_LIM_242AH]          =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_rise_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SPO_ALM_HOLD_TIM_242BH]       =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.spo_alm_hold_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_IOO_MASK_242CH]  =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.homed_pulse_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_WD_TIM_242DH]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.homed_pulse_wd_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_MFJ_PRM_KPF_242EH]                        =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.kpf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_KIF_242FH]                        =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.kif))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_KDF_2430H]                        =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.kdf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_MFJ_PRM_DO_FP_LIM_2431H]                  =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.do_fp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_PO_FP_LIM_2432H]                  =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.po_fp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_MFJ_PRM_DFPE_LIM_2433H]                   =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.dfpe_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_FP_ERR_LIM_2434H]                 =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.fp_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_KLPF_DFPE_2435H]                  =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.klpf_dfpe))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_FPSTOP_SPD_LIM_2436H]             =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.fpstop_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_MFJ_PRM_FPEST_DELAY_TIM_2437H]            =           (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.fpest_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);                                               // flux position estimate delay time | unit[TS]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_RSV_PRM_CFG_OPT_ALL_2438H]            =           (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_ULIM_2439H]      =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.ctlp_sw_curr_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_LLIM_243AH]      =           (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.ctlp_sw_curr_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_LLIM_243BH]              =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.pre_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[PRM_CMP1_REG_CTRL_LOW_243CH]                      =          0xFFFF;
     m_tbl[PRM_CMP1_REG_CTRL_HIGH_243DH]                     =          0xFFFF;
     m_tbl[PRM_CMP1_POS_NUM_243EH]                           =          0xFFFF;
     m_tbl[PRM_CMP1_PULSE_CTRL_243FH]                        =          0xFFFF;
     m_tbl[PRM_CMP1_POS_START_LOW_2440H]                     =          0xFFFF;
     m_tbl[PRM_CMP1_POS_START_HIGH_2441H]                    =          0xFFFF;
     m_tbl[PRM_CMP1_POS_INIT_LOW_2442H]                      =          0xFFFF;
     m_tbl[PRM_CMP1_POS_INIT_HIGH_2443H]                     =          0xFFFF;

     m_tbl[PRM_CMP2_REG_CTRL_LOW_2444H]                      =          0xFFFF;
     m_tbl[PRM_CMP2_REG_CTRL_HIGH_2445H]                     =          0xFFFF;
     m_tbl[PRM_CMP2_POS_NUM_2446H]                           =          0xFFFF;
     m_tbl[PRM_CMP2_PULSE_CTRL_2447H]                        =          0xFFFF;
     m_tbl[PRM_CMP2_POS_START_LOW_2448H]                     =          0xFFFF;
     m_tbl[PRM_CMP2_POS_START_HIGH_2449H]                    =          0xFFFF;
     m_tbl[PRM_CMP2_POS_INIT_LOW_244AH]                      =          0xFFFF;
     m_tbl[PRM_CMP2_POS_INIT_HIGH_244BH]                     =          0xFFFF;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_APIO_PRM_EXT_FALT_IOI_MASK_244CH]     =          (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ext_falt_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_PREC_PRM_KDP_244DH]                       =          (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kdp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_PREC_PRM_KLPF_DPO_244EH]                  =          (((Uint32)(&(gSevDrv.sev_obj->prec.prm.klpf_dpo))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_CTL_PRM_KPD_244FH]                    =          (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kpd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_CTL_PRM_KPI_2450H]                    =          (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kpi))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_CTL_PRM_KLPF_DPERR_2451H]             =          (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.klpf_dperr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_ICONT_245AH]           =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_icont))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_IPEAK_245BH]           =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_ipeak))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_IFAULT_245CH]          =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_ifault))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_IWARN_245DH]           =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_iwarn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_RMP_STEP_245EH]        =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_rmp_step))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_KG_RECV_245FH]         =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_kg_recv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_DELAY_TIM_2460H]       =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_TF_TIM_2461H]          =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_tf_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_RECOVER_TIM_2462H]     =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.foldbk_recover_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_CUR_PWR_PRM_DB_CURR_DIR_LIM_2463H]        =          (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.prm.db_curr_dir_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_APIO_PRM_CFG_OPT_ALL_2464H]           =          (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
     m_tbl[SEV_OBJ_POS_APIO_PRM_KCMD_TO_DAC_2465H]           =          (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.k_cmd_to_dac))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
     m_tbl[SEV_OBJ_POS_APIO_PRM_VDAC_OFST_2466H]             =          (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.vdac_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_VEL_IDF_PRM_SQUARE_DELAY_TIM_2467H]       =          (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prm.square_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_HOLD_DELAY_TIM_2468H]    =          (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_hold_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_SPACE_2469H]        =          (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.ffwd_pos_space))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_EBAP_FPC_PRM_VSW_POS_SPACE_246AH]         =          (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.vsw_pos_space))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_APIO_PRM_VADC_OFST2_246BH]            =          (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.vadc_ofst2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_ADC_SFPL_ULIM_246CH]         =          (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.adc_sfpl_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_ADC_SFPL_LLIM_246DH]         =          (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.adc_sfpl_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
 //=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_WIN_TIM_246EH]     =          (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_reach_win_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_EBAP_APM_PRM_POS_REACH_FLAG_TIM_246FH]    =          (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.prm.pos_reach_flag_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_CUR_PRO_PRM_MOT_WARN_TP_LIM_2470H]        =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.mot_warn_tp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_HEV_TP_LIM_2471H]             =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.hev_tp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRO_PRM_HEV_WARN_TP_LIM_2472H]        =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.hev_warn_tp_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_HW_ENV_2473H]              =          (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kt_hw_env))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_ADC_PRM_T_HW_ENV_OFST_2474H]          =          (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.t_hw_env_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_SEQ_PRM_IDR_HEAT_COMP_2475H]          =          (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.idr_heat_comp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_SEQ_PRM_IDR_RMP_DETA_2476H]           =          (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.idr_rmp_deta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_SEQ_PRM_CFG_OPT3_ALL_2477H]           =          (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.cfg_opt3.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_SEQ_PRM_ZCAP_SPD_LIM_2478H]           =          (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.zcap_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_CUR_PRM_KG_CGTC_TBL_2479H]                =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.kg_cgtc_tbl))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_CUR_PRM_CGTBL_OFST_247AH]                 =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.cgtbl_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRM_CGTBL_OFST2_247BH]                =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.cgtbl_ofst2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRM_CGTC_SIN_OFST2_247CH]             =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.cgtc_sin_ofst2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRM_CGTC_SIN2_OFST2_247DH]            =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.cgtc_sin2_ofst2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN_247EH]              =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.amp2_cgtc_sin))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN2_247FH]             =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.amp2_cgtc_sin2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRM_OFST_SW_SPD_LIM_2480H]            =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.ofst_sw_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_CUR_PRM_OFST_SW_TIM_2481H]                =          (((Uint32)(&(gSevDrv.sev_obj->cur.prm.ofst_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_PREC_PRM_KG_FST_2482H]                    =          (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kg_fst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_PREC_PRM_KG_SEC_2483H]                    =          (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kg_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_PREC_PRM_KG_SW_TIM_2484H]                 =          (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kg_sw_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_PREC_PRM_KG_SW_PERR_ULIM_2485H]           =          (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kg_sw_perr_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_PREC_PRM_KG_SW_PERR_LLIM_2486H]           =          (((Uint32)(&(gSevDrv.sev_obj->prec.prm.kg_sw_perr_llim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_EBAP_FPC_PRM_CFG_OPT2_ALL_2487H]          =          (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.cfg_opt2.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_CUR_PRO_PRM_DEFS_ERR_LIM_2488H]           =          (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.defs_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_CTL_PRM_FN_THD_2489H]                 =          (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.fn_thd_6))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_DT_SPD_248AH]           =          (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp_sw_dt_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_VEL_CTL_PRM_FN_THD_248BH]                =           (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.fn_thd_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_VEL_CTL_PRM_TI_THD_248CH]                =           (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.ti_thd_5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_DT_SPD_248DH]         =           (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.kvi_sw_dt_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);;
 //=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_POS_APIO_PRM_SS1_CMD_IOI_MASK_248EH]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ss1_cmd_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SS2_CMD_IOI_MASK_248FH]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ss2_cmd_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS1_CMD_IOI_MASK_2490H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls1_cmd_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS2_CMD_IOI_MASK_2491H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls2_cmd_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS3_CMD_IOI_MASK_2492H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls3_cmd_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS4_CMD_IOI_MASK_2493H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls4_cmd_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_POS_APIO_PRM_ACK_CMD_IOI_MASK_2494H]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ack_cmd_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_POS_APIO_PRM_SS1_ACT_IOO_MASK_2495H]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ss1_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SS2_ACT_IOO_MASK_2496H]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.ss2_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS1_ACT_IOO_MASK_2497H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls1_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS2_ACT_IOO_MASK_2498H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls2_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS3_ACT_IOO_MASK_2499H]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls3_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_SLS4_ACT_IOO_MASK_249AH]    =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sls4_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_POS_APIO_PRM_SOS_ACT_IOO_MASK_249BH]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sos_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_POS_APIO_PRM_STO_ACT_IOO_MASK_249CH]     =           (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.sto_act_ioo_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
 //=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_SAFE_PRM_CFG_OPT_ALL_249DH]              =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.cfg_opt.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SS_TO_STO_TIM_249EH]            =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.ss_to_sto_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SS_ZSPD_LIM_249FH]              =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.ss_zspd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SS_ZSPD_WIN_TIM_24A0H]          =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.ss_zspd_win_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_SAFE_PRM_SS_DELAY_TIM_24A1H]             =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.ss_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SS_RMP_ALM_TIM_24A2H]           =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.ss_rmp_alm_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SS_RMP_SPD_ERR_LIM_24A3H]       =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.ss_rmp_spd_err_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_SAFE_PRM_SOS_SPD_CHG_LIM_24A4H]          =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sos_spd_chg_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SOS_POS_CHG_LIM_24A5H]          =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sos_pos_chg_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SOS_ALM_WIN_TIM_24A6H]          =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sos_alm_win_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_SAFE_PRM_SLS_DELAY_TIM_24A7H]            =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sls_delay_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SLS_FILT_TIM_24A8H]             =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sls_filt_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

     m_tbl[SEV_OBJ_SAFE_PRM_SLS1_SPD_LIM_24A9H]             =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sls1_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SLS2_SPD_LIM_24AAH]             =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sls2_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SLS3_SPD_LIM_24ABH]             =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sls3_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_SAFE_PRM_SLS4_SPD_LIM_24ACH]             =           (((Uint32)(&(gSevDrv.sev_obj->safe.prm.sls4_spd_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_tbl[SEV_OBJ_EBAP_FPC_PRM_K_POS_TO_PRE_24ADH]         =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.k_pos_to_pre))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
     m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_OBS_OFST_24AEH]         =           (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.prm.pre_obs_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//******************************************************************************************************************************************************
//*                                 SYSTEM PARAMETER RAM ADDRESS MAP TABLE
//*
//* Description: This function is used to do servo parameter ram address map table initialization
//*
//*
//* Arguments  : m_tbl		is a pointer to system parameter ram address map table
//*
//* Returns    : none
//******************************************************************************************************************************************************
void    TpiInitSysPmtRamAdrMapTbl(Uint16 * m_tbl)
{
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_MOT_TS_2800H]                         =           (((Uint32)(&(gSevDrv.sev_obj->cur.mot.TS))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[PRM_STATION_STATION_ID_2801H]                     =           0xFFFF;
    m_tbl[PRM_STATION_AUTO_MODE_ID_2802H]                   =           0xFFFF;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_DRV_OL_TF_2803H]              =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.drv_ol_tf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_PRO_PRM_DRV_I_RATE_2804H]             =           (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.drv_i_rate))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIA_ADJ_2805H]                =           (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kia_adj))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIB_ADJ_2806H]                =           (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kib_adj))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIC_ADJ_2807H]                =           (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.kic_adj))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_ADC_PRM_ADC_IN_SEL_2808H]             =           (((Uint32)(&(gSevDrv.sev_obj->cur.adc.prm.adc_in_sel))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
}


//******************************************************************************************************************************************************
//*                              SERVO SYSTEM PARAMETER FLASH ADDRESS MAP TABLE
//*
//* Description: This function is used to do servo parameter flash address map table initialization
//*
//*
//* Arguments  : m_tbl		is a pointer to servo system parameter flash address map table
//*
//* Returns    : none
//******************************************************************************************************************************************************
void    TpiInitSevPmtFlashAdrMapTbl(Uint16 * m_tbl)
{
   int16    i;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
// motor parameter map table initialization
    m_tbl[SEV_OBJ_CUR_MOT_IRAT_2000H]                       =    SEV_OBJ_CUR_MOT_IRAT_1;
    m_tbl[SEV_OBJ_CUR_MOT_IMAX_2001H]                       =    SEV_OBJ_CUR_MOT_IMAX_1;
    m_tbl[SEV_OBJ_CUR_MOT_SCT_2002H]                        =    SEV_OBJ_CUR_MOT_SCT_1;
    m_tbl[SEV_OBJ_CUR_MOT_SRAT_2003H]                       =    SEV_OBJ_CUR_MOT_SRAT_1;
    m_tbl[SEV_OBJ_CUR_MOT_NOS_2004H]                        =    SEV_OBJ_CUR_MOT_NOS_1;
    m_tbl[SEV_OBJ_CUR_MOT_TQR_2005H]                        =    SEV_OBJ_CUR_MOT_TQR_1;
    m_tbl[SEV_OBJ_CUR_MOT_PPN_2006H]                        =    SEV_OBJ_CUR_MOT_PPN_1;
    m_tbl[SEV_OBJ_CUR_MOT_VMAX_2007H]                       =    SEV_OBJ_CUR_MOT_VMAX_1;
    m_tbl[SEV_OBJ_CUR_MOT_PHIM_2008H]                       =    SEV_OBJ_CUR_MOT_PHIM_1;
    m_tbl[SEV_OBJ_CUR_MOT_LDM_2009H]                        =    SEV_OBJ_CUR_MOT_LDM_1;
    m_tbl[SEV_OBJ_CUR_MOT_LQM_200AH]                        =    SEV_OBJ_CUR_MOT_LQM_1;
    m_tbl[SEV_OBJ_CUR_MOT_RM_200BH]                         =    SEV_OBJ_CUR_MOT_RM_1;
    m_tbl[SEV_OBJ_CUR_MOT_JM_200CH]                         =    SEV_OBJ_CUR_MOT_JM_1;
    m_tbl[SEV_OBJ_CUR_MOT_JRAT_200DH]                       =    SEV_OBJ_CUR_MOT_JRAT_1;
    m_tbl[SEV_OBJ_CUR_MOT_FM_200EH]                         =    SEV_OBJ_CUR_MOT_FM_1;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_MASK_FLAG_200FH]                  =    SEV_OBJ_CUR_PRM_MASK_FLAG_ALL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIA_2010H]                    =    SEV_OBJ_CUR_ADC_PRM_KIA;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIB_2011H]                    =    SEV_OBJ_CUR_ADC_PRM_KIB;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIC_2012H]                    =    SEV_OBJ_CUR_ADC_PRM_KIC;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_IA_OFST_2013H]                =    SEV_OBJ_CUR_ADC_PRM_IA_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_IB_OFST_2014H]                =    SEV_OBJ_CUR_ADC_PRM_IB_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_IC_OFST_2015H]                =    SEV_OBJ_CUR_ADC_PRM_IC_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_ISAMP_PHA_SEL_2016H]          =    SEV_OBJ_CUR_ADC_PRM_ISAMP_PHA_SEL;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KVDC_2017H]                   =    SEV_OBJ_CUR_ADC_PRM_KVDC;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KV_UV_2018H]                  =    SEV_OBJ_CUR_ADC_PRM_KV_UV;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KV_VW_2019H]                  =    SEV_OBJ_CUR_ADC_PRM_KV_VW;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_VDC_OFST_201AH]               =    SEV_OBJ_CUR_ADC_PRM_VDC_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_VUV_OFST_201BH]               =    SEV_OBJ_CUR_ADC_PRM_VUV_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_VVW_OFST_201CH]               =    SEV_OBJ_CUR_ADC_PRM_VVW_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KPRE_201DH]                   =    SEV_OBJ_CUR_ADC_PRM_KPRE;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_PRE_OFST_201EH]               =    SEV_OBJ_CUR_ADC_PRM_PRE_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KLPF_PRE_FB_201FH]            =    SEV_OBJ_CUR_ADC_PRM_KLPF_PRE_FB;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_RTF_2020H]                 =    SEV_OBJ_CUR_ADC_PRM_KT_RTF;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_IGBT_2021H]                =    SEV_OBJ_CUR_ADC_PRM_KT_IGBT;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_T_RTF_OFST_2022H]             =    SEV_OBJ_CUR_ADC_PRM_T_RTF_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_T_IGBT_OFST_2023H]            =    SEV_OBJ_CUR_ADC_PRM_T_IGBT_OFST;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_MOT_2024H]                 =    SEV_OBJ_CUR_ADC_PRM_KT_MOT;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_T_MOT_OFST_2025H]             =    SEV_OBJ_CUR_ADC_PRM_T_MOT_OFST;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_RSV_PRM_CODER_TYP_2026H]              =    SEV_OBJ_CUR_RSV_PRM_CODER_TYP_3;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_MASK_FLAG_ALL_2027H]          =    SEV_OBJ_CUR_RSV_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_SEQ_DIR_2028H]                =    SEV_OBJ_CUR_RSV_PRM_SEQ_DIR;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_ACC_NUM_2029H]                =    SEV_OBJ_CUR_RSV_PRM_ACC_NUM;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_KLPF_SPD_FB_202AH]            =    SEV_OBJ_CUR_RSV_PRM_KLPF_SPD_FB;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_POS_OFST_202BH]               =    SEV_OBJ_CUR_RSV_PRM_POS_OFST_3;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_LINE_NUM_202CH]               =    SEV_OBJ_CUR_RSV_PRM_LINE_NUM_3;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_RLINE_NUM_202DH]              =    SEV_OBJ_CUR_RSV_PRM_RLINE_NUM;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_ABS_TYPE_ALL_202EH]           =    SEV_OBJ_CUR_RSV_PRM_ABS_TYPE_ALL;
    m_tbl[SEV_OBJ_CUR_RSV_PRM_FAIL_LIM_NUM_202FH]           =    SEV_OBJ_CUR_RSV_PRM_FAIL_LIM_NUM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_DRV_PRM_MAX_DUTY_2030H]               =    SEV_OBJ_CUR_DRV_PRM_MAX_DUTY;
    m_tbl[SEV_OBJ_CUR_DRV_PRM_FRQ_2031H]                    =    SEV_OBJ_CUR_DRV_PRM_FRQ;
    m_tbl[SEV_OBJ_CUR_DRV_PRM_OC_DUTY_2032H]                =    SEV_OBJ_CUR_DRV_PRM_OC_DUTY;
    m_tbl[SEV_OBJ_CUR_DRV_PRM_READY_TIMES_2033H]            =    SEV_OBJ_CUR_DRV_PRM_READY_TIMES;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_ALL_2034H]      =     SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_TS_2035H]                     =     SEV_OBJ_CUR_PRO_PRM_TS;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_OC_TF_2036H]                  =     SEV_OBJ_CUR_PRO_PRM_OC_TF;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_OL_TF_2037H]                  =     SEV_OBJ_CUR_PRO_PRM_OL_TF,
    m_tbl[SEV_OBJ_CUR_PRO_PRM_KG_OC_2038H]                  =     SEV_OBJ_CUR_PRO_PRM_KG_OC;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_KG_OL_2039H]                  =     SEV_OBJ_CUR_PRO_PRM_KG_OL;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_VDC_203AH]              =     SEV_OBJ_CUR_PRO_PRM_K_LPF_VDC;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_VDC_ULIM_203BH]               =     SEV_OBJ_CUR_PRO_PRM_VDC_ULIM_2;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_VDC_LLIM_203CH]               =     SEV_OBJ_CUR_PRO_PRM_VDC_LLIM_2;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_ULIM_203DH]                =     SEV_OBJ_CUR_PRO_PRM_BK_ULIM_2;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_LLIM_203EH]                =     SEV_OBJ_CUR_PRO_PRM_BK_LLIM_2;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_RTF_TP_LIM_203FH]             =     SEV_OBJ_CUR_PRO_PRM_RTF_TP_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_IGBT_TP_LIM_2040H]            =     SEV_OBJ_CUR_PRO_PRM_IGBT_TP_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_OT_2041H]               =     SEV_OBJ_CUR_PRO_PRM_K_LPF_OT;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FANT_ULIM_2042H]              =     SEV_OBJ_CUR_PRO_PRM_FANT_ULIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FANT_LLIM_2043H]              =     SEV_OBJ_CUR_PRO_PRM_FANT_LLIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_SPD_2044H]              =     SEV_OBJ_CUR_PRO_PRM_K_LPF_SPD;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_ULIM_2045H]               =     SEV_OBJ_CUR_PRO_PRM_PRE_ULIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PEAK_CURR_LIM_2046H]          =     SEV_OBJ_CUR_PRO_PRM_PEAK_CURR_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BRAKE_EN_2047H]               =     SEV_OBJ_CUR_PRO_PRM_BRAKE_EN;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_ULIM_2048H]        =     SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_ULIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_LLIM_2049H]        =     SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_LLIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MOT_TP_LIM_204AH]             =     SEV_OBJ_CUR_PRO_PRM_MOT_TP_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MPLB_IERR_LIM_204BH]          =     SEV_OBJ_CUR_PRO_PRM_MPLB_IERR_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MPLB_SPD_LIM_204CH]           =     SEV_OBJ_CUR_PRO_PRM_MPLB_SPD_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_MPLB_204DH]             =     SEV_OBJ_CUR_PRO_PRM_K_LPF_MPLB;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_POS_ERR_LIM_204EH]            =     SEV_OBJ_CUR_PRO_PRM_POS_ERR_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_STO_DELAY_TIM_204FH]          =     SEV_OBJ_CUR_PRO_PRM_STO_DELAY_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PHA_IN_BK_LIM_2050H]          =     SEV_OBJ_CUR_PRO_PRM_PHA_IN_BK_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SELF_CHECK_TIM_2051H]         =     SEV_OBJ_CUR_PRO_PRM_SELF_CHECK_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_UV_DELAY_TIM_2052H]           =     SEV_OBJ_CUR_PRO_PRM_UV_DELAY_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_I_RATE_RETRA_2053H]           =     SEV_OBJ_CUR_PRO_PRM_I_RATE_RETRA;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_I_HOLD_TIM_2054H]             =     SEV_OBJ_CUR_PRO_PRM_I_HOLD_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_K_LPF_RETRA_2055H]            =     SEV_OBJ_CUR_PRO_PRM_K_LPF_RETRA;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SPD_ERR_LIM_2056H]            =     SEV_OBJ_CUR_PRO_PRM_SPD_ERR_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SPD_ERR_WIN_TIM_2057H]        =     SEV_OBJ_CUR_PRO_PRM_SPD_ERR_WIN_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_POS_ERR_WIN_TIM_2058H]        =     SEV_OBJ_CUR_PRO_PRM_POS_ERR_WIN_TIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PWR_PRM_K_LPF_VBUS_2059H]             =     SEV_OBJ_CUR_PWR_PRM_K_LPF_VBUS;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_K2_LPF_VBUS_205AH]            =     SEV_OBJ_CUR_PWR_PRM_K2_LPF_VBUS;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DV_LIM_205BH]                 =     SEV_OBJ_CUR_PWR_PRM_DV_LIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_SOFT_ON_THD_205CH]            =     SEV_OBJ_CUR_PWR_PRM_SOFT_ON_THD_2;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_SOFT_OFF_THD_205DH]           =     SEV_OBJ_CUR_PWR_PRM_SOFT_OFF_THD_2;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_MASK_FLAG_ALL_205EH]          =     SEV_OBJ_CUR_PWR_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_WAIT_TIM_205FH]      =     SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_WAIT_TIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_HOLD_TIM_2060H]      =     SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_HOLD_TIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_DELAY_TIM_2061H]     =     SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_DELAY_TIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_WAIT_TIM_2062H]      =     SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_WAIT_TIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_HOLD_TIM_2063H]     =     SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_HOLD_TIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DYN_BRAKE_LAG_TIM_2064H]      =     SEV_OBJ_CUR_PWR_PRM_DYN_BRAKE_LAG_TIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_LAG_TIM_2065H]      =     SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_LAG_TIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_SPD_LIM_2066H]      =     SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_SPD_LIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DB_CURR_LIM_2067H]            =     SEV_OBJ_CUR_PWR_PRM_DB_CURR_LIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_FNC_2068H]                    =     SEV_OBJ_CUR_PWR_PRM_FNC;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_TIC_2069H]                    =     SEV_OBJ_CUR_PWR_PRM_TIC;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_CO_ULIM_206AH]                =     SEV_OBJ_CUR_PWR_PRM_CO_ULIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_CI_ULIM_206BH]                =     SEV_OBJ_CUR_PWR_PRM_CI_ULIM;
    m_tbl[SEV_OBJ_CUR_PWR_PRM_VBUS_DETEC_TIM_206CH]         =     SEV_OBJ_CUR_PWR_PRM_VBUS_DETEC_TIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_LPF_PRM_MASK_FLAG_ALL_206DH]          =     SEV_OBJ_CUR_LPF_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_CUR_LPF_PRM_TFD_206EH]                    =     SEV_OBJ_CUR_LPF_PRM_TFD;
    m_tbl[SEV_OBJ_CUR_LPF_PRM_TFQ_206FH]                    =     SEV_OBJ_CUR_LPF_PRM_TFQ;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_CTL_PRM_TID_2070H]                    =     SEV_OBJ_CUR_CTL_PRM_TID_4;
    m_tbl[SEV_OBJ_CUR_CTL_PRM_TIQ_2071H]                    =     SEV_OBJ_CUR_CTL_PRM_TIQ_4;
    m_tbl[SEV_OBJ_CUR_CTL_PRM_FND_2072H]                    =     SEV_OBJ_CUR_CTL_PRM_FND_4;
    m_tbl[SEV_OBJ_CUR_CTL_PRM_FNQ_2073H]                    =     SEV_OBJ_CUR_CTL_PRM_FNQ_4;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_OVM_PRM_MAX_DUTY_2074H]               =     SEV_OBJ_CUR_OVM_PRM_MAX_DUTY;
    m_tbl[SEV_OBJ_CUR_OVM_PRM_SPWM_ULIM_2075H]              =     SEV_OBJ_CUR_OVM_PRM_SPWM_ULIM;
    m_tbl[SEV_OBJ_CUR_OVM_PRM_SPWM_LLIM_2076H]              =     SEV_OBJ_CUR_OVM_PRM_SPWM_LLIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_DCOP_PRM_CUR_SEL_2077H]               =     SEV_OBJ_CUR_DCOP_PRM_CUR_SEL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_IP_SW_2078H]                 =     SEV_OBJ_CUR_DTCP_PRM_IP_SW;
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_IP_TRA_2079H]                =     SEV_OBJ_CUR_DTCP_PRM_IP_TRA;
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_K_ONDV_207AH]                =     SEV_OBJ_CUR_DTCP_PRM_K_ONDV;
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_DT_ULIM_207BH]               =     SEV_OBJ_CUR_DTCP_PRM_DT_ULIM;
    m_tbl[SEV_OBJ_CUR_DTCP_PRM_DT_LLIM_207CH]               =     SEV_OBJ_CUR_DTCP_PRM_DT_LLIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_FWK_PRM_KP_207DH]                     =     SEV_OBJ_CUR_FWK_PRM_KP;
    m_tbl[SEV_OBJ_CUR_FWK_PRM_KI_207EH]                     =     SEV_OBJ_CUR_FWK_PRM_KI;
    m_tbl[SEV_OBJ_CUR_FWK_PRM_FWO_ULIM_207FH]               =     SEV_OBJ_CUR_FWK_PRM_FWO_ULIM;
    m_tbl[SEV_OBJ_CUR_FWK_PRM_FWO_LLIM_2080H]               =     SEV_OBJ_CUR_FWK_PRM_FWO_LLIM;
    m_tbl[SEV_OBJ_CUR_FWK_PRM_K_LPF_UDQ_2081H]              =     SEV_OBJ_CUR_FWK_PRM_K_LPF_UDQ;
    m_tbl[SEV_OBJ_CUR_FWK_PRM_V_SAT_2082H]                  =     SEV_OBJ_CUR_FWK_PRM_V_SAT;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_VRF_PRM_UN_SEL_2083H]                 =     SEV_OBJ_VEL_VRF_PRM_UN_SEL;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_MASK_FLAG_ALL_2084H]          =     SEV_OBJ_VEL_VRF_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_TS_2085H]                     =     SEV_OBJ_VEL_VRF_PRM_TS;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_TF_RMP_2086H]                 =     SEV_OBJ_VEL_VRF_PRM_TF_RMP;

    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FIT_SEL_2087H]         =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN1_2088H]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN1;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_TF1_2089H]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_TF1;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN2_208AH]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN2;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX2_208BH]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX2;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN_NCH_208CH]          =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN_NCH;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX_NCH_208DH]          =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX_NCH;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_0_KN_NCH_208EH]          =     SEV_OBJ_VEL_VRF_PRM_PRMF_0_KN_NCH;

    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FIT_SEL_208FH]         =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN1_2090H]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN1;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_TF1_2091H]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_TF1;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN2_2092H]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN2;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX2_2093H]             =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX2;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN_NCH_2094H]          =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN_NCH;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX_NCH_2095H]          =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX_NCH;
    m_tbl[SEV_OBJ_VEL_VRF_PRM_PRMF_1_KN_NCH_2096H]          =     SEV_OBJ_VEL_VRF_PRM_PRMF_1_KN_NCH;
 //-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SEL_2097H]                =     SEV_OBJ_VEL_CTL_PRM_KVI_SEL;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_FN_FST_2098H]                 =     SEV_OBJ_VEL_CTL_PRM_FN_FST_5;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_TI_FST_2099H]                 =     SEV_OBJ_VEL_CTL_PRM_TI_FST_5;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_FN_SEC_209AH]                 =     SEV_OBJ_VEL_CTL_PRM_FN_SEC_5;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_TI_SEC_209BH]                 =     SEV_OBJ_VEL_CTL_PRM_TI_SEC_5;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_TS_209CH]                     =     SEV_OBJ_VEL_CTL_PRM_TS;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_ABS_RAT_209DH]                =     SEV_OBJ_VEL_CTL_PRM_ABS_RAT_5;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_POS_RAT_209EH]                =     SEV_OBJ_VEL_CTL_PRM_POS_RAT_5;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_NEG_RAT_209FH]                =     SEV_OBJ_VEL_CTL_PRM_NEG_RAT_5;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_EN_20A0H]              =     SEV_OBJ_VEL_CTL_PRM_KVI_SW_EN;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_TIM_20A1H]             =     SEV_OBJ_VEL_CTL_PRM_KVI_SW_TIM;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_ULIM_20A2H]        =     SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_ULIM;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_LLIM_20A3H]        =     SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_LLIM;
 //-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_TRF_PRM_UN_SEL_20A4H]                 =     SEV_OBJ_VEL_TRF_PRM_UN_SEL;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_TS_20A5H]                     =     SEV_OBJ_VEL_TRF_PRM_TS;

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FIT_SEL_20A6H]         =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN1_20A7H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_TF1_20A8H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_TF1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN2_20A9H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX2_20AAH]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN_NCH_20ABH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX_NCH_20ACH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_0_KN_NCH_20ADH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_0_KN_NCH;

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FIT_SEL_20AEH]         =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN1_20AFH]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_TF1_20B0H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_TF1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN2_20B1H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX2_20B2H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN_NCH_20B3H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX_NCH_20B4H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_1_KN_NCH_20B5H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_1_KN_NCH;

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FIT_SEL_20B6H]         =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN1_20B7H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_TF1_20B8H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_TF1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN2_20B9H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX2_20BAH]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN_NCH_20BBH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX_NCH_20BCH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_2_KN_NCH_20BDH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_2_KN_NCH;

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FIT_SEL_20BEH]         =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN1_20BFH]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_TF1_20C0H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_TF1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN2_20C1H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX2_20C2H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN_NCH_20C3H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX_NCH_20C4H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_3_KN_NCH_20C5H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_3_KN_NCH;

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FIT_SEL_20C6H]         =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN1_20C7H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_TF1_20C8H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_TF1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN2_20C9H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX2_20CAH]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN_NCH_20CBH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX_NCH_20CCH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_4_KN_NCH_20CDH]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_4_KN_NCH;

    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FIT_SEL_20CEH]         =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_FIT_SEL;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN1_20CFH]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_TF1_20D0H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_TF1;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN2_20D1H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX2_20D2H]             =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX2;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN_NCH_20D3H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX_NCH_20D4H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX_NCH;
    m_tbl[SEV_OBJ_VEL_TRF_PRM_PRMF_5_KN_NCH_20D5H]          =     SEV_OBJ_VEL_TRF_PRM_PRMF_5_KN_NCH;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGD_20D6H]                    =     SEV_OBJ_VEL_NLC_PRM_FGD;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGN_20D7H]                    =     SEV_OBJ_VEL_NLC_PRM_FGN;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGP_20D8H]                    =     SEV_OBJ_VEL_NLC_PRM_FGP;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FGI_20D9H]                    =     SEV_OBJ_VEL_NLC_PRM_FGI;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_MASK_FLAG_ALL_20DAH]          =     SEV_OBJ_VEL_NLC_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_TS_20DBH]                     =     SEV_OBJ_VEL_NLC_PRM_TS;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_ABS_RAT_20DCH]                =     SEV_OBJ_VEL_NLC_PRM_ABS_RAT;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_POS_RAT_20DDH]                =     SEV_OBJ_VEL_NLC_PRM_POS_RAT;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_NEG_RAT_20DEH]                =     SEV_OBJ_VEL_NLC_PRM_NEG_RAT;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_FST_20DFH]                 =     SEV_OBJ_VEL_NLC_PRM_KU_FST;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SEC_20E0H]                 =     SEV_OBJ_VEL_NLC_PRM_KU_SEC;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_MODE_20E1H]             =     SEV_OBJ_VEL_NLC_PRM_KU_SW_MODE;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_TIM_20E2H]              =     SEV_OBJ_VEL_NLC_PRM_KU_SW_TIM;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_ULIM_20E3H]         =     SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_ULIM;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_LLIM_20E4H]         =     SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_LLIM;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_FN_BP_20E5H]                  =     SEV_OBJ_VEL_NLC_PRM_FN_BP;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_QX_BP_20E6H]                  =     SEV_OBJ_VEL_NLC_PRM_QX_BP;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KN_BP_20E7H]                  =     SEV_OBJ_VEL_NLC_PRM_KN_BP;
    m_tbl[SEV_OBJ_VEL_NLC_PRM_KAV_TO_PERR_20E8H]            =     SEV_OBJ_VEL_NLC_PRM_KAV_TO_PERR;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_ATN_PRM_START_DELAY_TIM_20E9H]        =     SEV_OBJ_VEL_ATN_PRM_START_DELAY_TIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_REST_TIM_20EAH]               =     SEV_OBJ_VEL_ATN_PRM_REST_TIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_DETER_TIM_20EBH]              =     SEV_OBJ_VEL_ATN_PRM_DETER_TIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGD_STP_20ECH]                =     SEV_OBJ_VEL_ATN_PRM_FGD_STP;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGN_STP_20EDH]                =     SEV_OBJ_VEL_ATN_PRM_FGN_STP;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGP_STP_20EEH]                =     SEV_OBJ_VEL_ATN_PRM_FGP_STP;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGI_STP_20EFH]                =     SEV_OBJ_VEL_ATN_PRM_FGI_STP;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGD_ULIM_20F0H]               =     SEV_OBJ_VEL_ATN_PRM_FGD_ULIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGN_ULIM_20F1H]               =     SEV_OBJ_VEL_ATN_PRM_FGN_ULIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGP_ULIM_20F2H]               =     SEV_OBJ_VEL_ATN_PRM_FGP_ULIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FGI_ULIM_20F3H]               =     SEV_OBJ_VEL_ATN_PRM_FGI_ULIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_ADJ_RATE_20F4H]               =     SEV_OBJ_VEL_ATN_PRM_ADJ_RATE;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_STAB_RATE_20F5H]              =     SEV_OBJ_VEL_ATN_PRM_STAB_RATE;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_TS_20F6H]                     =     SEV_OBJ_VEL_ATN_PRM_TS;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_FN2_20F7H]                    =     SEV_OBJ_VEL_ATN_PRM_FN2;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_QX2_20F8H]                    =     SEV_OBJ_VEL_ATN_PRM_QX2;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_STD_IQ_AMP_LIM_20F9H]         =     SEV_OBJ_VEL_ATN_PRM_STD_IQ_AMP_LIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_DYN_IQ_AMP_LIM_20FAH]         =     SEV_OBJ_VEL_ATN_PRM_DYN_IQ_AMP_LIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_CFG_FLAG_ALL_20FBH]           =     SEV_OBJ_VEL_ATN_PRM_CFG_FLAG_ALL;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_MOV_TIM_20FCH]                =     SEV_OBJ_VEL_ATN_PRM_MOV_TIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_JUDG_DELAY_TIM_20FDH]         =     SEV_OBJ_VEL_ATN_PRM_JUDG_DELAY_TIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_UN_STAB_TIM_20FEH]            =     SEV_OBJ_VEL_ATN_PRM_UN_STAB_TIM;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_SPD_CMD_AMP_20FFH]            =     SEV_OBJ_VEL_ATN_PRM_SPD_CMD_AMP;
    m_tbl[SEV_OBJ_VEL_ATN_PRM_IDF_MOV_TIM_2100H]            =     SEV_OBJ_VEL_ATN_PRM_IDF_MOV_TIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_IDF_PRM_WORK_MODE_2101H]              =     SEV_OBJ_VEL_IDF_PRM_WORK_MODE;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_KG_EXCI_2102H]                =     SEV_OBJ_VEL_IDF_PRM_KG_EXCI;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_KG_CMD_2103H]                 =     SEV_OBJ_VEL_IDF_PRM_KG_CMD;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_CURR_RMP_STEP_2104H]          =     SEV_OBJ_VEL_IDF_PRM_CURR_RMP_STEP;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_DELAY_TIM_2105H]              =     SEV_OBJ_VEL_IDF_PRM_DELAY_TIM;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_MOV_FINISH_TIM_2106H]         =     SEV_OBJ_VEL_IDF_PRM_MOV_FINISH_TIM;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_PEROD_TIM_2107H]              =     SEV_OBJ_VEL_IDF_PRM_PEROD_TIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_FIT_PRM_UN_SEL_2108H]                 =     SEV_OBJ_POS_FIT_PRM_UN_SEL;
    m_tbl[SEV_OBJ_POS_FIT_PRM_MASK_FLAG_ALL_2109H]          =     SEV_OBJ_POS_FIT_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_POS_FIT_PRM_TS_210AH]                     =     SEV_OBJ_POS_FIT_PRM_TS;
    m_tbl[SEV_OBJ_POS_FIT_PRM_MAF_NUM_210BH]                =     SEV_OBJ_POS_FIT_PRM_MAF_NUM;

    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FIT_SEL_210CH]         =     SEV_OBJ_POS_FIT_PRM_PRMF_0_FIT_SEL;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FN1_210DH]             =     SEV_OBJ_POS_FIT_PRM_PRMF_0_FN1;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_TF1_210EH]             =     SEV_OBJ_POS_FIT_PRM_PRMF_0_TF1;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FN2_210FH]             =     SEV_OBJ_POS_FIT_PRM_PRMF_0_FN2;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2_2110H]             =     SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_FN_NCH_2111H]          =     SEV_OBJ_POS_FIT_PRM_PRMF_0_FN_NCH;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_QX_NCH_2112H]          =     SEV_OBJ_POS_FIT_PRM_PRMF_0_QX_NCH;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_0_KN_NCH_2113H]          =     SEV_OBJ_POS_FIT_PRM_PRMF_0_KN_NCH;

    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FIT_SEL_2114H]         =     SEV_OBJ_POS_FIT_PRM_PRMF_1_FIT_SEL;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FN1_2115H]             =     SEV_OBJ_POS_FIT_PRM_PRMF_1_FN1;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_TF1_2116H]             =     SEV_OBJ_POS_FIT_PRM_PRMF_1_TF1;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FN2_2117H]             =     SEV_OBJ_POS_FIT_PRM_PRMF_1_FN2;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_QX2_2118H]             =     SEV_OBJ_POS_FIT_PRM_PRMF_1_QX2;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_FN_NCH_2119H]          =     SEV_OBJ_POS_FIT_PRM_PRMF_1_FN_NCH;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_QX_NCH_211AH]          =     SEV_OBJ_POS_FIT_PRM_PRMF_1_QX_NCH;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_1_KN_NCH_211BH]          =     SEV_OBJ_POS_FIT_PRM_PRMF_1_KN_NCH;

    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FIT_SEL_211CH]         =     SEV_OBJ_POS_FIT_PRM_PRMF_2_FIT_SEL;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FN1_211DH]             =     SEV_OBJ_POS_FIT_PRM_PRMF_2_FN1;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_TF1_211EH]             =     SEV_OBJ_POS_FIT_PRM_PRMF_2_TF1;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FN2_211FH]             =     SEV_OBJ_POS_FIT_PRM_PRMF_2_FN2;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_QX2_2120H]             =     SEV_OBJ_POS_FIT_PRM_PRMF_2_QX2;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_FN_NCH_2121H]          =     SEV_OBJ_POS_FIT_PRM_PRMF_2_FN_NCH;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_QX_NCH_2122H]          =     SEV_OBJ_POS_FIT_PRM_PRMF_2_QX_NCH;
    m_tbl[SEV_OBJ_POS_FIT_PRM_PRMF_2_KN_NCH_2123H]          =     SEV_OBJ_POS_FIT_PRM_PRMF_2_KN_NCH;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SEL_2124H]                 =     SEV_OBJ_POS_CTL_PRM_KP_SEL;
    m_tbl[SEV_OBJ_POS_CTL_PRM_FN_FST_2125H]                 =     SEV_OBJ_POS_CTL_PRM_FN_FST_6;
    m_tbl[SEV_OBJ_POS_CTL_PRM_FN_SEC_2126H]                 =     SEV_OBJ_POS_CTL_PRM_FN_SEC_6;
    m_tbl[SEV_OBJ_POS_CTL_PRM_TS_2127H]                     =     SEV_OBJ_POS_CTL_PRM_TS;
    m_tbl[SEV_OBJ_POS_CTL_PRM_ABS_RAT_2128H]                =     SEV_OBJ_POS_CTL_PRM_ABS_RAT_6;
    m_tbl[SEV_OBJ_POS_CTL_PRM_POS_RAT_2129H]                =     SEV_OBJ_POS_CTL_PRM_POS_RAT_6;
    m_tbl[SEV_OBJ_POS_CTL_PRM_NEG_RAT_212AH]                =     SEV_OBJ_POS_CTL_PRM_NEG_RAT_6;
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_EN_212BH]               =     SEV_OBJ_POS_CTL_PRM_KP_SW_EN;
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_TIM_212CH]              =     SEV_OBJ_POS_CTL_PRM_KP_SW_TIM;
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_ULIM_212DH]         =     SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_ULIM;
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_LLIM_212EH]         =     SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_LLIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL_212FH]          =     SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_POS_FFD_PRM_KGV_6_2130H]                  =     SEV_OBJ_POS_FFD_PRM_KGV_6;
    m_tbl[SEV_OBJ_POS_FFD_PRM_KGA_6_2131H]                  =     SEV_OBJ_POS_FFD_PRM_KGA_6;
    m_tbl[SEV_OBJ_POS_FFD_PRM_UN_SEL_2132H]                 =     SEV_OBJ_POS_FFD_PRM_UN_SEL;
    m_tbl[SEV_OBJ_POS_FFD_PRM_TS_2133H]                     =     SEV_OBJ_POS_FFD_PRM_TS;
    m_tbl[SEV_OBJ_POS_FFD_PRM_TFA_2134H]                    =     SEV_OBJ_POS_FFD_PRM_TFA;
    m_tbl[SEV_OBJ_POS_FFD_PRM_TFV_2135H]                    =     SEV_OBJ_POS_FFD_PRM_TFV;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_MODE_2136H]               =     SEV_OBJ_POS_SEQ_PRM_USR_MODE;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SEV_MODE_TMP_2137H]           =     SEV_OBJ_POS_SEQ_PRM_SEV_MODE_TMP;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SEV_MODE_2138H]               =     SEV_OBJ_POS_SEQ_PRM_SEV_MODE;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_POV_MODE_2139H]               =     SEV_OBJ_POS_SEQ_PRM_POV_MODE;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PSRC_SEL_213AH]               =     SEV_OBJ_POS_SEQ_PRM_PSRC_SEL;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_POSR_DIR_213BH]               =     SEV_OBJ_POS_SEQ_PRM_POSR_DIR;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_POS_213CH]                =     SEV_OBJ_POS_SEQ_PRM_FIX_POS;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_ZCAP_POS_213DH]               =     SEV_OBJ_POS_SEQ_PRM_ZCAP_POS;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_ERR_LIM_213EH]            =     SEV_OBJ_POS_SEQ_PRM_FIX_ERR_LIM;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_POS_TIMES_213FH]          =     SEV_OBJ_POS_SEQ_PRM_FIX_POS_TIMES;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VSRC_SEL_2140H]               =     SEV_OBJ_POS_SEQ_PRM_VSRC_SEL;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VELR_DIR_2141H]               =     SEV_OBJ_POS_SEQ_PRM_VELR_DIR;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VPACC_2142H]                  =     SEV_OBJ_POS_SEQ_PRM_VPACC;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VPDEC_2143H]                  =     SEV_OBJ_POS_SEQ_PRM_VPDEC;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_INX_2144H]           =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_INX;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_STOP_VEL_LIM_2145H]           =     SEV_OBJ_POS_SEQ_PRM_STOP_VEL_LIM;

    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_0_2146H]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_0;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_1_2147H]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_1;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_2_2148H]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_2;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_3_2149H]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_3;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_4_214AH]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_4;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_5_214BH]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_5;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_6_214CH]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_6;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_VCMD_SET_7_214DH]             =     SEV_OBJ_POS_SEQ_PRM_VCMD_SET_7;

    m_tbl[SEV_OBJ_POS_SEQ_PRM_CMD_SRC_SEL_214EH]            =     SEV_OBJ_POS_SEQ_PRM_CMD_SRC_SEL;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CSRC_SEL_214FH]               =     SEV_OBJ_POS_SEQ_PRM_CSRC_SEL;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CCMD_DIR_2150H]               =     SEV_OBJ_POS_SEQ_PRM_CCMD_DIR;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_MODE_FIXED_2151H]         =     SEV_OBJ_POS_SEQ_PRM_USR_MODE_FIXED;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_MODE_CFG_2152H]           =     SEV_OBJ_POS_SEQ_PRM_USR_MODE_CFG;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MOVE_MODE_2153H]              =     SEV_OBJ_POS_SEQ_PRM_MOVE_MODE;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_REC_MOV_EN_2154H]             =     SEV_OBJ_POS_SEQ_PRM_REC_MOV_EN;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MOVE_DELAY_TIMES_2155H]       =     SEV_OBJ_POS_SEQ_PRM_MOVE_DELAY_TIMES;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MASK_FLAG_ALL_2156H]          =     SEV_OBJ_POS_SEQ_PRM_MASK_FLAG_ALL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_MKR_PRM_PSHLX_2157H]                  =     SEV_OBJ_POS_MKR_PRM_PSHLX;
    m_tbl[SEV_OBJ_POS_MKR_PRM_ROT_RES_2158H]                =     SEV_OBJ_POS_MKR_PRM_ROT_RES;
    m_tbl[SEV_OBJ_POS_MKR_PRM_TS_2159H]                     =     SEV_OBJ_POS_MKR_PRM_TS;
    m_tbl[SEV_OBJ_POS_MKR_PRM_INSEL_215AH]                  =     SEV_OBJ_POS_MKR_PRM_INSEL;
    m_tbl[SEV_OBJ_POS_MKR_PRM_ACCRATE_215BH]                =     SEV_OBJ_POS_MKR_PRM_ACCRATE;
    m_tbl[SEV_OBJ_POS_MKR_PRM_DECRATE_215CH]                =     SEV_OBJ_POS_MKR_PRM_DECRATE;
    m_tbl[SEV_OBJ_POS_MKR_PRM_MAXSPD_215DH]                 =     SEV_OBJ_POS_MKR_PRM_MAXSPD;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_GEAR_PRM_SEL_215EH]                   =     SEV_OBJ_POS_GEAR_PRM_SEL;
    m_tbl[SEV_OBJ_POS_GEAR_PRM_MASK_FLAG_ALL_215FH]         =     SEV_OBJ_POS_GEAR_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_POS_GEAR_PRM_ANU_0_2160H]                 =     SEV_OBJ_POS_GEAR_PRM_ANU_0;
    m_tbl[SEV_OBJ_POS_GEAR_PRM_ANU_1_2161H]                 =     SEV_OBJ_POS_GEAR_PRM_ANU_1;
    m_tbl[SEV_OBJ_POS_GEAR_PRM_ANU_2_2162H]                 =     SEV_OBJ_POS_GEAR_PRM_ANU_2;
    m_tbl[SEV_OBJ_POS_GEAR_PRM_B_2163H]                     =     SEV_OBJ_POS_GEAR_PRM_B;
    m_tbl[SEV_OBJ_POS_GEAR_PRM_C_2164H]                     =     SEV_OBJ_POS_GEAR_PRM_C;
    m_tbl[SEV_OBJ_POS_GEAR_PRM_D_2165H]                     =     SEV_OBJ_POS_GEAR_PRM_D;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_MASK_FLAG_ALL_2166H]         =     SEV_OBJ_POS_APIO_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_POS_APIO_PRM_START_IOI_MASK_2167H]        =     SEV_OBJ_POS_APIO_PRM_START_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_STOP_IOI_MASK_2168H]         =     SEV_OBJ_POS_APIO_PRM_STOP_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_CLEAR_IOI_MASK_2169H]        =     SEV_OBJ_POS_APIO_PRM_CLEAR_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_MODE_SW_IOI_MASK_216AH]      =     SEV_OBJ_POS_APIO_PRM_MODE_SW_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_FIX_IOI_MASK_216BH]          =     SEV_OBJ_POS_APIO_PRM_FIX_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOME_IOI_MASK_216CH]         =     SEV_OBJ_POS_APIO_PRM_HOME_IOI_MASK;

    m_tbl[SEV_OBJ_POS_APIO_PRM_ALARM_IOO_MASK_216DH]        =     SEV_OBJ_POS_APIO_PRM_ALARM_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_RUNNING_IOO_MASK_216EH]      =     SEV_OBJ_POS_APIO_PRM_RUNNING_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_PLACE_IN_IOO_MASK_216FH]     =     SEV_OBJ_POS_APIO_PRM_PLACE_IN_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SPD_REACH_IOO_MASK_2170H]    =     SEV_OBJ_POS_APIO_PRM_SPD_REACH_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_ZCAP_STS_IOO_MASK_2171H]     =     SEV_OBJ_POS_APIO_PRM_ZCAP_STS_IOO_MASK;

    m_tbl[SEV_OBJ_POS_APIO_PRM_GRAD_SW_DELAY_TIM_2172H]     =     SEV_OBJ_POS_APIO_PRM_GRAD_SW_DELAY_TIM;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SERVO_OFF_DELAY_TIM_2173H]   =     SEV_OBJ_POS_APIO_PRM_SERVO_OFF_DELAY_TIM;
    m_tbl[SEV_OBJ_POS_APIO_PRM_USR_OPTION_2174H]            =     SEV_OBJ_POS_APIO_PRM_USR_OPTION;
    m_tbl[SEV_OBJ_POS_APIO_PRM_MIPA_CURR_CMD_2175H]         =     SEV_OBJ_POS_APIO_PRM_MIPA_CURR_CMD;
    m_tbl[SEV_OBJ_POS_APIO_PRM_K_VADC_TO_CMD_2176H]         =     SEV_OBJ_POS_APIO_PRM_K_VADC_TO_CMD;
    m_tbl[SEV_OBJ_POS_APIO_PRM_K_VADC_OFST_2177H]           =     SEV_OBJ_POS_APIO_PRM_K_VADC_OFST;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SPD_ERR_ULIM_2178H]          =     SEV_OBJ_POS_APIO_PRM_SPD_ERR_ULIM;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SPD_ERR_LLIM_2179H]          =     SEV_OBJ_POS_APIO_PRM_SPD_ERR_LLIM;

    m_tbl[SEV_OBJ_POS_APIO_PRM_POS_LIM_SW_IOI_MASK_217AH]   =     SEV_OBJ_POS_APIO_PRM_POS_LIM_SW_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_NEG_LIM_SW_IOI_MASK_217BH]   =     SEV_OBJ_POS_APIO_PRM_NEG_LIM_SW_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOME_SW_IOI_MASK_217CH]      =     SEV_OBJ_POS_APIO_PRM_HOME_SW_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SERVO_READY_IOO_MASK_217DH]  =     SEV_OBJ_POS_APIO_PRM_SERVO_READY_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOME_FINISH_IOO_MASK_217EH]  =     SEV_OBJ_POS_APIO_PRM_HOME_FINISH_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_PHASE_FINDED_IOO_MASK_217FH] =     SEV_OBJ_POS_APIO_PRM_PHASE_FINDED_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_RETRA_IOO_MASK_2180H]   =     SEV_OBJ_POS_APIO_PRM_CURR_RETRA_IOO_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_PTIP_PRM_MODE_2181H]                  =     SEV_OBJ_POS_PTIP_PRM_MODE;
    m_tbl[SEV_OBJ_POS_PTIP_PRM_EFECT_NUM_2182H]             =     SEV_OBJ_POS_PTIP_PRM_EFECT_NUM;
    m_tbl[SEV_OBJ_POS_PTIP_PRM_INTERP_MS_TIM_2183H]         =     SEV_OBJ_POS_PTIP_PRM_INTERP_MS_TIM;
    m_tbl[SEV_OBJ_POS_PTIP_PRM_STOP_TIM_2184H]              =     SEV_OBJ_POS_PTIP_PRM_STOP_TIM;
    m_tbl[SEV_OBJ_POS_PTIP_PRM_ROUND_TIM_2185H]             =     SEV_OBJ_POS_PTIP_PRM_ROUND_TIM;
    m_tbl[SEV_OBJ_POS_PTIP_PRM_CSPD_THD_2186H]              =     SEV_OBJ_POS_PTIP_PRM_CSPD_THD;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_2187H]               =     SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS;
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_MES_TIMES_2188H]             =     SEV_OBJ_MFJ_PRM_POBK_MES_TIMES;
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_MES_LIM_2189H]               =     SEV_OBJ_MFJ_PRM_POBK_MES_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_UD_ULIM_218AH]               =     SEV_OBJ_MFJ_PRM_POBK_UD_ULIM;
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_DELAY_TIM_218BH]             =     SEV_OBJ_MFJ_PRM_POBK_DELAY_TIM;
    m_tbl[SEV_OBJ_MFJ_PRM_POBK_LIM_DIVS_218CH]              =     SEV_OBJ_MFJ_PRM_POBK_LIM_DIVS;
    m_tbl[SEV_OBJ_MFJ_PRM_POS_ADJ_MOD_218DH]                =     SEV_OBJ_MFJ_PRM_POS_ADJ_MOD;
    m_tbl[SEV_OBJ_MFJ_PRM_MASK_FLAG_ALL_218EH]              =     SEV_OBJ_MFJ_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_MFJ_PRM_CURR_CMD_218FH]                   =     SEV_OBJ_MFJ_PRM_CURR_CMD;
    m_tbl[SEV_OBJ_MFJ_PRM_ROT_TIM_2190H]                    =     SEV_OBJ_MFJ_PRM_ROT_TIM;
    m_tbl[SEV_OBJ_MFJ_PRM_CAP_VEL_CMD_2191H]                =     SEV_OBJ_MFJ_PRM_CAP_VEL_CMD;

    m_tbl[SEV_OBJ_MFJ_PRM_HFI_MEAS_TIM_ULIM_2192H]          =     SEV_OBJ_MFJ_PRM_HFI_MEAS_TIM_ULIM;
    m_tbl[SEV_OBJ_MFJ_PRM_EPHI_ERROR_LIM_2193H]             =     SEV_OBJ_MFJ_PRM_EPHI_ERROR_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_TYPE_2194H]                  =     SEV_OBJ_MFJ_PRM_HOME_TYPE;
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_SW_SCH_VEL_CMD_2195H]        =     SEV_OBJ_MFJ_PRM_HOME_SW_SCH_VEL_CMD;
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_INDEX_SCH_VEL_CMD_2196H]     =     SEV_OBJ_MFJ_PRM_HOME_INDEX_SCH_VEL_CMD;
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_START_DIR_2197H]             =     SEV_OBJ_MFJ_PRM_HOME_START_DIR;
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_DELAY_TIM_2198H]             =     SEV_OBJ_MFJ_PRM_HOME_DELAY_TIM;
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET_2199H]            =     SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MPD_PRM_MODE_219AH]                       =     SEV_OBJ_MPD_PRM_MODE;
    m_tbl[SEV_OBJ_MPD_PRM_PM_LD_219BH]                      =     SEV_OBJ_MPD_PRM_PM_LD;
    m_tbl[SEV_OBJ_MPD_PRM_PM_JALL_219CH]                    =     SEV_OBJ_MPD_PRM_PM_JALL;
    m_tbl[SEV_OBJ_MPD_PRM_CTL_KPC_REG_219DH]                =     SEV_OBJ_MPD_PRM_CTL_KPC_REG;
    m_tbl[SEV_OBJ_MPD_PRM_CTL_KIC_REG_219EH]                =     SEV_OBJ_MPD_PRM_CTL_KIC_REG;
    m_tbl[SEV_OBJ_MPD_PRM_CTL_FNC_219FH]                    =     SEV_OBJ_MPD_PRM_CTL_FNC;
    m_tbl[SEV_OBJ_MPD_PRM_CTL_TIC_21A0H]                    =     SEV_OBJ_MPD_PRM_CTL_TIC;
    m_tbl[SEV_OBJ_MPD_PRM_CTL_FNV_21A1H]                    =     SEV_OBJ_MPD_PRM_CTL_FNV;
    m_tbl[SEV_OBJ_MPD_PRM_CTL_TIV_21A2H]                    =     SEV_OBJ_MPD_PRM_CTL_TIV;

    m_tbl[SEV_OBJ_MPD_PRM_REF_STYLE_21A3H]                  =     SEV_OBJ_MPD_PRM_REF_STYLE;
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_LS_AMP_21A4H]             =     SEV_OBJ_MPD_PRM_REF_ICR_LS_AMP;
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_RS_FST_21A5H]             =     SEV_OBJ_MPD_PRM_REF_ICR_RS_FST;
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_RS_SEC_21A6H]             =     SEV_OBJ_MPD_PRM_REF_ICR_RS_SEC;
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_TF_21A7H]                 =     SEV_OBJ_MPD_PRM_REF_ICR_TF;
    m_tbl[SEV_OBJ_MPD_PRM_REF_ICR_NUM_21A8H]                =     SEV_OBJ_MPD_PRM_REF_ICR_NUM;
    m_tbl[SEV_OBJ_MPD_PRM_REF_DELAY_TIM_21A9H]              =     SEV_OBJ_MPD_PRM_REF_DELAY_TIM;
    m_tbl[SEV_OBJ_MPD_PRM_REF_RS_AVG_NUM_21AAH]             =     SEV_OBJ_MPD_PRM_REF_RS_AVG_NUM;
    m_tbl[SEV_OBJ_MPD_PRM_REF_RS_DELAY_TIM_21ABH]           =     SEV_OBJ_MPD_PRM_REF_RS_DELAY_TIM;

    m_tbl[SEV_OBJ_MPD_PRM_REF_VELR_AMP_21ACH]               =     SEV_OBJ_MPD_PRM_REF_VELR_AMP;
    m_tbl[SEV_OBJ_MPD_PRM_REF_VELR_TF_21ADH]                =     SEV_OBJ_MPD_PRM_REF_VELR_TF;
    m_tbl[SEV_OBJ_MPD_PRM_REF_VELR_NUM_21AEH]               =     SEV_OBJ_MPD_PRM_REF_VELR_NUM;
    m_tbl[SEV_OBJ_MPD_PRM_REF_UQ_AVG_NUM_21AFH]             =     SEV_OBJ_MPD_PRM_REF_UQ_AVG_NUM;
    m_tbl[SEV_OBJ_MPD_PRM_REF_UQ_DELAY_TIM_21B0H]           =     SEV_OBJ_MPD_PRM_REF_UQ_DELAY_TIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_DOB_PRM_MASK_FLAG_ALL_21B1H]              =     SEV_OBJ_DOB_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_DOB_PRM_TS_21B2H]                         =     SEV_OBJ_DOB_PRM_TS;
    m_tbl[SEV_OBJ_DOB_PRM_FN_21B3H]                         =     SEV_OBJ_DOB_PRM_FN;
    m_tbl[SEV_OBJ_DOB_PRM_TI_21B4H]                         =     SEV_OBJ_DOB_PRM_TI;
    m_tbl[SEV_OBJ_DOB_PRM_ALPHA_21B5H]                      =     SEV_OBJ_DOB_PRM_ALPHA;
    m_tbl[SEV_OBJ_DOB_PRM_KG_21B6H]                         =     SEV_OBJ_DOB_PRM_KG;
    m_tbl[SEV_OBJ_DOB_PRM_WO_ULIM_21B7H]                    =     SEV_OBJ_DOB_PRM_WO_ULIM;
    m_tbl[SEV_OBJ_DOB_PRM_IQR_GRA_21B8H]                    =     SEV_OBJ_DOB_PRM_IQR_GRA;
    m_tbl[SEV_OBJ_DOB_PRM_IQGR_RMP_STEP_21B9H]              =     SEV_OBJ_DOB_PRM_IQGR_RMP_STEP;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VOB_PRM_MASK_FLAG_ALL_21BAH]              =     SEV_OBJ_VOB_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_VOB_PRM_TS_21BBH]                         =     SEV_OBJ_VOB_PRM_TS;
    m_tbl[SEV_OBJ_VOB_PRM_FN_21BCH]                         =     SEV_OBJ_VOB_PRM_FN;
    m_tbl[SEV_OBJ_VOB_PRM_TAU_21BDH]                        =     SEV_OBJ_VOB_PRM_TAU;
    m_tbl[SEV_OBJ_VOB_PRM_WO_ULIM_21BEH]                    =     SEV_OBJ_VOB_PRM_WO_ULIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[AUX_PRM_AUX_MASK_FLAG_ALL_21BFH]                  =     AUX_PRM_AUX_MASK_FLAG_ALL;
    m_tbl[PRM_BGMASKFLAG_ALL_21C0H]                         =     PRM_BGMASKFLAG_ALL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_ABS_ENC_CFG_ALL_21C1H]                        =     PRM_ABS_ENC_CFG_ALL;
    m_tbl[PRM_ENC_CFG_EXT_ENC_COMB_TYPE_21C2H]              =     PRM_ENC_CFG_EXT_ENC_COMB_TYPE;
    m_tbl[PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_21C3H]            =     PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL;
    m_tbl[PRM_ENC_CFG_EXT_AD_GAIN_ALL_21C4H]                =     PRM_ENC_CFG_EXT_AD_GAIN_ALL;
    m_tbl[PRM_ENC_CFG_EXT_ENC_MAX_ACC_JUMP_SET_21C5H]       =     PRM_ENC_CFG_EXT_ENC_MAX_ACC_JUMP_SET;
    m_tbl[PRM_ENC_CFG_EXT_SIN_AMP_MAX_21C6H]                =     PRM_ENC_CFG_EXT_SIN_AMP_MAX;
    m_tbl[PRM_ENC_CFG_EXT_SIN_AMP_MIN_21C7H]                =     PRM_ENC_CFG_EXT_SIN_AMP_MIN;
    m_tbl[PRM_ENC_CFG_EXT_COS_AMP_MAX_21C8H]                =     PRM_ENC_CFG_EXT_COS_AMP_MAX;
    m_tbl[PRM_ENC_CFG_EXT_COS_AMP_MIN_21C9H]                =     PRM_ENC_CFG_EXT_COS_AMP_MIN;
    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW_21CAH]         =     PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW;
    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH_21CBH]        =     PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_21CCH]           =     PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_21CDH]          =     PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH;

    m_tbl[PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_21CEH]            =     PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_21CFH]        =     PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_21D0H]       =     PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_21D1H]            =     PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_AB_MODEL_21D2H]             =     PRM_ENC_CFG_EXT_PULSE_AB_MODEL;
    m_tbl[PRM_IO_CFG_DO_POLARITY_HIGH_21D3H]                =     PRM_IO_CFG_DO_POLARITY_HIGH;
    m_tbl[PRM_IO_CFG_DO_POLARITY_LOW_21D4H]                 =     PRM_IO_CFG_DO_POLARITY_LOW;
    m_tbl[PRM_IO_CFG_DI_POLARITY_HIGH_21D5H]                =     PRM_IO_CFG_DI_POLARITY_HIGH;
    m_tbl[PRM_IO_CFG_DI_POLARITY_LOW_21D6H]                 =     PRM_IO_CFG_DI_POLARITY_LOW;
    m_tbl[PRM_TRIG_CFG_TRIG_CFG_A_ALL_21D7H]                =     PRM_TRIG_CFG_TRIG_CFG_A_ALL;
    m_tbl[PRM_TRIG_CFG_TRIG_CFG_B_ALL_21D8H]                =     PRM_TRIG_CFG_TRIG_CFG_B_ALL;
    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_HIGH_21D9H]         =     PRM_PULSE_SCALING_DENOMINATOR_HIGH;
    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_LOW_21DAH]          =     PRM_PULSE_SCALING_DENOMINATOR_LOW;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_HIGH_21DBH]           =     PRM_PULSE_SCALING_NUMERATOR_HIGH;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_LOW_21DCH]            =     PRM_PULSE_SCALING_NUMERATOR_LOW;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_TASK_PRM_VOL_MODE_21DDH]                      =     SEV_TASK_PRM_VOL_MODE;
    m_tbl[SEV_TASK_PRM_SPD_STOP_LIM_21DEH]                  =     SEV_TASK_PRM_SPD_STOP_LIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_STATION_USER_MODE_21DFH]                      =     PRM_STATION_USER_MODE;
    m_tbl[PRM_STATION_MOTOR_TYPE_21E0H]                     =     PRM_STATION_MOTOR_TYPE;
    m_tbl[PRM_STATION_MOTOR_POLAR_DISTANCE_21E1H]           =     PRM_STATION_MOTOR_POLAR_DISTANCE;
    m_tbl[SEV_OBJ_POS_APIO_PRM_BRAKE_ISON_IOO_MASK_21E2H]   =     SEV_OBJ_POS_APIO_PRM_RES1_OUT_IOO_MASK;
    m_tbl[SEV_OBJ_POS_FFD_PRM_MAF_NUM_21E3H]                =     SEV_OBJ_POS_FFD_PRM_MAF_NUM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
	m_tbl[SEV_OBJ_CUR_PRM_KG_CGTC_21E4H]					=	  SEV_OBJ_CUR_PRM_KGCGTC;
	m_tbl[SEV_OBJ_CUR_PRM_CGTC_OFST_21E5H]					=	  SEV_OBJ_CUR_PRM_CGTC_OFST;		
	
	m_tbl[SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC_21E6H]			=	  SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC; 	
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_ABS_ENC_CFG_ALL_SEC_21E7H]                    =     PRM_ABS_ENC_CFG_ALL_SEC;
    m_tbl[PRM_ENC_CFG_EXT_ENC_COMB_TYPE_SEC_21E8H]          =     PRM_ENC_CFG_EXT_ENC_COMB_TYPE_SEC;
    m_tbl[PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_SEC_21E9H]        =     PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_SEC;
    m_tbl[PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC_21EAH]            =     PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC;

    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW_SEC_21EBH]     =     PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW_SEC;
    m_tbl[PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH_SEC_21ECH]    =     PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH_SEC;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_SEC_21EDH]       =     PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_SEC;
    m_tbl[PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_SEC_21EEH]      =     PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_SEC;

    m_tbl[PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_SEC_21EFH]        =     PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_SEC;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_SEC_21F0H]    =     PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_SEC;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_SEC_21F1H]   =     PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_SEC;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_SEC_21F2H]        =     PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_SEC;
    m_tbl[PRM_ENC_CFG_EXT_PULSE_AB_MODEL_SEC_21F3H]         =     PRM_ENC_CFG_EXT_PULSE_AB_MODEL_SEC;

    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_HIGH_SEC_21F4H]     =     PRM_PULSE_SCALING_DENOMINATOR_HIGH_SEC;
    m_tbl[PRM_PULSE_SCALING_DENOMINATOR_LOW_SEC_21F5H]      =     PRM_PULSE_SCALING_DENOMINATOR_LOW_SEC;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_HIGH_SEC_21F6H]       =     PRM_PULSE_SCALING_NUMERATOR_HIGH_SEC;
    m_tbl[PRM_PULSE_SCALING_NUMERATOR_LOW_SEC_21F7H]        =     PRM_PULSE_SCALING_NUMERATOR_LOW_SEC;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_ERR_POS_INTV_21F8H]           =     SEV_OBJ_POS_SEQ_PRM_ERR_POS_INTV;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_ERR_TBL_NUM_21F9H]            =     SEV_OBJ_POS_SEQ_PRM_ERR_TBL_NUM;

    m_tbl[SEV_OBJ_POS_GTRY_PRM_MASK_FLAG_ALL_21FAH]         =     SEV_OBJ_POS_GTRY_PRM_MASK_FLAG;
    m_tbl[SEV_OBJ_POS_GTRY_PRM_YAW_VEL_ABS_RAT_21FBH]       =     SEV_OBJ_POS_GTRY_PRM_YAW_VEL_ABS_RAT;
    m_tbl[SEV_OBJ_POS_GTRY_PRM_YAW_TQR_ABS_RAT_21FCH]       =     SEV_OBJ_POS_GTRY_PRM_YAW_TQR_ABS_RAT;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_INX_21FDH]           =     SEV_OBJ_POS_SEQ_PRM_PCMD_SET_INX;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_MV_MODE_21FEH]       =     SEV_OBJ_POS_SEQ_PRM_PCMD_SET_MV_MODE;

    for (i = 0; i < 64; i++)
    {
        m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE0_21FFH + i]        =   SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE0 + i*2;
    }
 //-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_IO_POINT_POS_BITS_223FH]     =     SEV_OBJ_POS_APIO_PRM_IO_POINT_POS_BITS;

    for (i = 0; i < 6; i++)
    {
        m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOI_MASK_2240H + i]      =   SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOI_MASK + i;
    }

    m_tbl[SEV_OBJ_POS_APIO_PRM_PP_FINISHED_IOO_MASK_2246H]  =     SEV_OBJ_POS_APIO_PRM_PP_FINISHED_IOO_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
	m_tbl[SEV_OBJ_CUR_RSV_PRM_HALL_SEL_2247H]				=	  SEV_OBJ_CUR_RSV_PRM_HALL_SEL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------	  
	m_tbl[PRM_FPGA_GANTRY_STATION_CFG_ALL_2248H]			=	  PRM_FPGA_GANTRY_STATION_CFG_ALL;			
//-------------------------------------------------------------------------------------------------------------------------------------------------------	
	m_tbl[SEV_OBJ_POS_APIO_PRM_EN_OPERA_IOI_MASK_2249H]     =     SEV_OBJ_POS_APIO_PRM_EN_OPERA_IOI_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------	
    for (i = 0; i < 6; i++)
    {
        m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOO_MASK_224AH + i]      =   SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOO_MASK + i;

    }	

    m_tbl[SEV_OBJ_POS_APIO_PRM_GRAD_THREE_TASK_2250H]       =     SEV_OBJ_POS_APIO_PRM_GRAD_THREE_TASK;

    m_tbl[SEV_OBJ_POS_MKR_PRM_MASK_FLAG_2251H]              =     SEV_OBJ_POS_MKR_PRM_MASK_FLAG;
	
	m_tbl[SEV_OBJ_MFJ_PRM_HALL_TBL_CFG_2252H]				=	  SEV_OBJ_MFJ_PRM_HALL_TBL_CFG;
	m_tbl[SEV_OBJ_MFJ_PRM_HALL_SCH_TIM_2253H]				=	  SEV_OBJ_MFJ_PRM_HALL_SCH_TIM;	
	
	m_tbl[SEV_OBJ_CUR_PRO_PRM_SYNC_POS_ERR_LIM_2254H]		=     SEV_OBJ_CUR_PRO_PRM_SYNC_POS_ERR_LIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------	
    for (i = 0; i < IO_POINT_POS_TASK_NUM; i++)
    {
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_PSET_2255H + (4 * i)]      =   SEV_OBJ_POS_SEQ_PRM_IO_TASK0_PSET + i*8;
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_MSPD_2256H + (4 * i)]      =   SEV_OBJ_POS_SEQ_PRM_IO_TASK0_MSPD + i*8;
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_ACC_2257H + (4 * i)]       =   SEV_OBJ_POS_SEQ_PRM_IO_TASK0_ACC  + i*8;
        m_tbl[SEV_OBJ_POS_SEQ_PRM_IO_TASK0_DEC_2258H + (4 * i)]       =   SEV_OBJ_POS_SEQ_PRM_IO_TASK0_DEC + i*8;

        m_tbl[SEV_OBJ_POS_APIO_PRM_IO_TASK0_IOI_MASK_2265H + i]       =   SEV_OBJ_POS_APIO_PRM_IO_TASK0_IOI_MASK + i;
    }
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_MV_MODE_2269H]            =     	SEV_OBJ_POS_SEQ_PRM_FIX_MV_MODE;
	
	m_tbl[SEV_OBJ_POS_APIO_PRM_IOO_VISIT_BITS_MASK_226AH]	=		SEV_OBJ_POS_APIO_PRM_IOO_VISIT_BITS_MASK;

    m_tbl[SEV_OBJ_POS_SEQ_PRM_PC_PCMD_SET_OFST_226BH]       =       SEV_OBJ_POS_SEQ_PRM_PC_PCMD_SET_OFST;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_POS_226CH]       =       SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_POS;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_NEG_226DH]       =       SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_NEG;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_UFFD_PRM_KG_UC_226EH]                 =       SEV_OBJ_CUR_UFFD_PRM_KG_UC;
    m_tbl[SEV_OBJ_CUR_UFFD_PRM_ACC_NUM_226FH]               =       SEV_OBJ_CUR_UFFD_PRM_ACC_NUM;
    m_tbl[SEV_OBJ_CUR_UFFD_PRM_UQC_DZ_LIM_2270H]            =       SEV_OBJ_CUR_UFFD_PRM_UQC_DZ_LIM;

    m_tbl[SEV_OBJ_DOB_PRM_CLB_FRC_2271H]                    =       SEV_OBJ_DOB_PRM_CLB_FRC;
    m_tbl[SEV_OBJ_DOB_PRM_CLBF_RMP_STEP_2272H]              =       SEV_OBJ_DOB_PRM_CLBF_RMP_STEP;
    m_tbl[SEV_OBJ_DOB_PRM_K_LPF_CLBF_2273H]                 =       SEV_OBJ_DOB_PRM_K_LPF_CLBF;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_MAX_SPD_2274H]            =       SEV_OBJ_POS_SEQ_PRM_FIX_MAX_SPD;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_ACC_2275H]                =       SEV_OBJ_POS_SEQ_PRM_FIX_ACC;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FIX_DEC_2276H]                =       SEV_OBJ_POS_SEQ_PRM_FIX_DEC;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CFG_OPT_2277H]                =       SEV_OBJ_POS_SEQ_PRM_CFG_OPT;

    m_tbl[SEV_OBJ_POS_APIO_PRM_PAUSE_IOI_MASK_2278H]        =       SEV_OBJ_POS_APIO_PRM_PAUSE_IOI_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_K_LPF_MCGC_2279H]                 =       SEV_OBJ_CUR_PRM_K_LPF_MCGC;

    m_tbl[SEV_OBJ_POS_ENCOUT_PRM_MASK_FLAG_227AH]           =       SEV_OBJ_POS_ENCOUT_PRM_MASK_FLAG;
    m_tbl[SEV_OBJ_POS_ENCOUT_PRM_A_DEN_227BH]               =       SEV_OBJ_POS_ENCOUT_PRM_A_DEN;
    m_tbl[SEV_OBJ_POS_ENCOUT_PRM_B_NUM_227CH]               =       SEV_OBJ_POS_ENCOUT_PRM_B_NUM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_AMP_CGTC_SIN_227DH]               =        SEV_OBJ_CUR_PRM_AMP_CGTC_SIN;
    m_tbl[SEV_OBJ_CUR_PRM_HARM_NUM_SIN_227EH]               =        SEV_OBJ_CUR_PRM_HARM_NUM_SIN;

    m_tbl[SEV_OBJ_CUR_PRM_AMP_CGTC_SIN2_227FH]              =        SEV_OBJ_CUR_PRM_AMP_CGTC_SIN2;
    m_tbl[SEV_OBJ_CUR_PRM_CGTC_OFST2_2280H]                 =        SEV_OBJ_CUR_PRM_CGTC_OFST2;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_RSV_PRM_ERR_COMP_OFST_2281H]          =        SEV_OBJ_CUR_RSV_PRM_ERR_COMP_OFST;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_ENC_POS_2282H]           =        SEV_OBJ_CUR_PRO_PRM_MUTI_ENC_POS;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_USR_POS_2283H]           =        SEV_OBJ_CUR_PRO_PRM_MUTI_USR_POS;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_POS_LINE_NUM_2284H]      =        SEV_OBJ_CUR_PRO_PRM_MUTI_POS_LINE_NUM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MUTI_POS_CLR_NUM_2285H]       =        SEV_OBJ_CUR_PRO_PRM_MUTI_POS_CLR_NUM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MFJ_PRM_DPHIE_ACC_LIM_2286H]              =        SEV_OBJ_MFJ_PRM_DPHIE_ACC_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_DPHIE_VEL_LIM_2287H]              =        SEV_OBJ_MFJ_PRM_DPHIE_VEL_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_HALL_EPHI_OFST_2288H]             =        SEV_OBJ_MFJ_PRM_HALL_EPHI_OFST;

    m_tbl[SEV_OBJ_CUR_PRO_PRM_ALM_OPT_ALL_2289H]            =        SEV_OBJ_CUR_PRO_PRM_ALM_OPT_ALL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VEL_IDF_PRM_SIN_HZ_START_228AH]           =        SEV_OBJ_VEL_IDF_PRM_SIN_HZ_START;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_SIN_HZ_STEP_228BH]            =        SEV_OBJ_VEL_IDF_PRM_SIN_HZ_STEP;
    m_tbl[SEV_OBJ_VEL_IDF_PRM_SIN_HARM_NUM_228CH]           =        SEV_OBJ_VEL_IDF_PRM_SIN_HARM_NUM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_ADC_PRM_CFG_OPT_ALL_228DH]            =        SEV_OBJ_CUR_ADC_PRM_CFG_OPT_ALL;

    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_FST_228EH]        =        SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_FST;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_SEC_228FH]        =        SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_SEC;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_ULIM_2290H]    =        SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_ULIM;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_LLIM_2291H]    =        SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_LLIM;

    m_tbl[SEV_OBJ_POS_APIO_PRM_HWP_OPT_ALL_2292H]           =        SEV_OBJ_POS_APIO_PRM_HWP_CFG_OPT_ALL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_REACH_IOO_MASK_2293H]   =        SEV_OBJ_POS_APIO_PRM_CURR_REACH_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_ULIM_2294H]       =        SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_ULIM;
    m_tbl[SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_LLIM_2295H]       =        SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_LLIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PRM_ABS_ENC_CFG_HIGH_2296H]                       =        PRM_ABS_ENC_CFG_HIGH;
    m_tbl[PRM_ENC_CFG_EXT_RSV_LOW_2297H]                    =        PRM_ENC_CFG_EXT_RSV_LOW;
    m_tbl[PRM_ENC_CFG_EXT_RSV_HIGH_2298H]                   =        PRM_ENC_CFG_EXT_RSV_HIGH;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_2299H]           =        PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_229AH]          =        PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH;

    m_tbl[PRM_ABS_ENC_CFG_HIGH_SEC_229BH]                   =        PRM_ABS_ENC_CFG_HIGH_SEC;
    m_tbl[PRM_ENC_CFG_EXT_RSV_LOW_SEC_229CH]                =        PRM_ENC_CFG_EXT_RSV_LOW_SEC;
    m_tbl[PRM_ENC_CFG_EXT_RSV_HIGH_SEC_229DH]               =        PRM_ENC_CFG_EXT_RSV_HIGH_SEC;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_SEC_229EH]       =        PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_SEC;
    m_tbl[PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_SEC_229FH]      =        PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_SEC;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_ILC_PRM_ITER_NUM_22A0H]                   =        SEV_OBJ_ILC_PRM_ITER_NUM;
    m_tbl[SEV_OBJ_ILC_PRM_KPVE_22A1H]                       =        SEV_OBJ_ILC_PRM_KPVE;
    m_tbl[SEV_OBJ_ILC_PRM_NQVE_22A2H]                       =        SEV_OBJ_ILC_PRM_NQVE;
    m_tbl[SEV_OBJ_ILC_PRM_KPPE_22A3H]                       =        SEV_OBJ_ILC_PRM_KPPE;
    m_tbl[SEV_OBJ_ILC_PRM_NQPE_22A4H]                       =        SEV_OBJ_ILC_PRM_NQPE;

    m_tbl[SEV_OBJ_ILC_PRM_LPF_FN2_22A5H]                    =        SEV_OBJ_ILC_PRM_LPF_FN2;
    m_tbl[SEV_OBJ_ILC_PRM_LPF_QX2_22A6H]                    =        SEV_OBJ_ILC_PRM_LPF_QX2;
    m_tbl[PRM_ENC_CFG_RESOLUTION_SEC_22A7H]                 =        PRM_ENC_CFG_RESOLUTION_SEC;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_SLV_SW_TIM_22A8H]         =        SEV_OBJ_POS_SEQ_PRM_MST_SLV_SW_TIM;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_SLV_HOME_ERR_LIM_22A9H]   =        SEV_OBJ_POS_SEQ_PRM_MST_SLV_HOME_ERR_LIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_IQR_ABS_LIM_22AAH]            =        SEV_OBJ_POS_SEQ_PRM_IQR_ABS_LIM;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_IQR_LIM_DELAY_TIM_22ABH]      =        SEV_OBJ_POS_SEQ_PRM_IQR_LIM_DELAY_TIM;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_CFG_22ACH]                =        SEV_OBJ_POS_SEQ_PRM_USR_CFG;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_SEC_ALL_22ADH]  =        SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_SEC_ALL;
    m_tbl[SEV_OBJ_POS_FFD_PRM_TFJ_22AEH]                    =        SEV_OBJ_POS_FFD_PRM_TFJ;
    m_tbl[SEV_OBJ_POS_FFD_PRM_KDTQ_TO_JERK_22AFH]           =        SEV_OBJ_POS_FFD_PRM_KDTQ_TO_JERK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_IP_TIM_22B0H]            =        SEV_OBJ_POS_SEQ_PRM_PCMD_IP_TIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRM_CFG_OPT_ALL_22B1H]                =        SEV_OBJ_CUR_PRM_CFG_OPT_ALL;
    m_tbl[SEV_OBJ_POS_CTL_PRM_CFG_OPT_ALL_22B2H]            =        SEV_OBJ_POS_CTL_PRM_CFG_OPT_ALL;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CTL_PRM_SW_JUDG_22B3H]        =        SEV_OBJ_POS_SEQ_PRM_CTL_PRM_SW_JUDG;
    m_tbl[SEV_OBJ_POS_APIO_PRM_CTL_PRM_SW_IOI_MASK_22B4H]   =        SEV_OBJ_POS_APIO_PRM_CTL_PRM_SW_IOI_MASK;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_CFG_OPT_ALL_22B5H]            =        SEV_OBJ_VEL_CTL_PRM_CFG_OPT_ALL;

    m_tbl[SEV_OBJ_POS_APIO_PRM_LIM_SW_WARN_IOO_MASK_22B6H]  =        SEV_OBJ_POS_APIO_PRM_LIM_SW_WARN_IOO_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_PREC_PRM_MASK_FLAG_ALL_22B7H]             =        SEV_OBJ_PREC_PRM_MASK_FLAG_ALL;
    m_tbl[SEV_OBJ_PREC_PRM_KPP_22B8H]                       =        SEV_OBJ_PREC_PRM_KPP;
    m_tbl[SEV_OBJ_PREC_PRM_KIP_22B9H]                       =        SEV_OBJ_PREC_PRM_KIP;
    m_tbl[SEV_OBJ_PREC_PRM_KLPF_PRE_REF_22BAH]              =        SEV_OBJ_PREC_PRM_KLPF_PRE_REF;
    m_tbl[SEV_OBJ_PREC_PRM_TF_RMP_22BBH]                    =        SEV_OBJ_PREC_PRM_TF_RMP;
    m_tbl[SEV_OBJ_PREC_PRM_ABS_LIM_RAT_22BCH]               =        SEV_OBJ_PREC_PRM_ABS_LIM_RAT;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_MAX_22BDH]                   =        SEV_OBJ_PRFT_PRM_PRE_MAX;
    m_tbl[SEV_OBJ_PRFT_PRM_CFG_OPT_ALL_22BEH]               =        SEV_OBJ_PRFT_PRM_CFG_OPT_ALL;
    m_tbl[SEV_OBJ_PRFT_PRM_QUA_INSP_OPT_ALL_22BFH]          =        SEV_OBJ_PRFT_PRM_QUA_INSP_OPT_ALL;

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_SET_VALUE_22C0H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_SET_VALUE;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_UPPER_LIM_22C1H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_UPPER_LIM;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_LOWER_LIM_22C2H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_LOWER_LIM;

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_SET_VALUE_22C3H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_SET_VALUE;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_UPPER_LIM_22C4H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_UPPER_LIM;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_LOWER_LIM_22C5H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_LOWER_LIM;

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_SET_VALUE_22C6H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_SET_VALUE;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_UPPER_LIM_22C7H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_UPPER_LIM;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_LOWER_LIM_22C8H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_LOWER_LIM;

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_SET_VALUE_22C9H]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_SET_VALUE;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_UPPER_LIM_22CAH]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_UPPER_LIM;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_LOWER_LIM_22CBH]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_LOWER_LIM;

    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_SET_VALUE_22CCH]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_SET_VALUE;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_UPPER_LIM_22CDH]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_UPPER_LIM;
    m_tbl[SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_LOWER_LIM_22CEH]   =        SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_LOWER_LIM;

    m_tbl[SEV_OBJ_PRFT_PRM_PROB_PRE_LIM_22CFH]              =        SEV_OBJ_PRFT_PRM_PROB_PRE_LIM;
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_TRACE_CMD_22D0H]             =        SEV_OBJ_PRFT_PRM_PRE_TRACE_CMD;
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_PRO_LIM_22D1H]               =        SEV_OBJ_PRFT_PRM_PRE_PRO_LIM;
    m_tbl[SEV_OBJ_PRFT_PRM_PMV_PRO_LIM_22D2H]               =        SEV_OBJ_PRFT_PRM_PMV_PRO_LIM;

    m_tbl[SEV_OBJ_PRFT_PRM_PRE_HOLD_CMD_22D3H]              =        SEV_OBJ_PRFT_PRM_PRE_HOLD_CMD;
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_HOLD_TIM_22D4H]              =        SEV_OBJ_PRFT_PRM_PRE_HOLD_TIM;
    m_tbl[SEV_OBJ_PRFT_PRM_PROB_POS_MAX_22D5H]              =        SEV_OBJ_PRFT_PRM_PROB_POS_MAX;
    m_tbl[SEV_OBJ_PRFT_PRM_PROB_POS_MIN_22D6H]              =        SEV_OBJ_PRFT_PRM_PROB_POS_MIN;

    m_tbl[SEV_OBJ_PRFT_PRM_IFC_POS_MAX_22D7H]               =        SEV_OBJ_PRFT_PRM_IFC_POS_MAX;
    m_tbl[SEV_OBJ_PRFT_PRM_IFC_POS_MIN_22D8H]               =        SEV_OBJ_PRFT_PRM_IFC_POS_MIN;
    m_tbl[SEV_OBJ_PRFT_PRM_TERM_PRE_MAX_22D9H]              =        SEV_OBJ_PRFT_PRM_TERM_PRE_MAX;
    m_tbl[SEV_OBJ_PRFT_PRM_TERM_PRE_MIN_22DAH]              =        SEV_OBJ_PRFT_PRM_TERM_PRE_MIN;

    m_tbl[SEV_OBJ_PRFT_PRM_TERM_POS_MAX_22DBH]              =        SEV_OBJ_PRFT_PRM_TERM_POS_MAX;
    m_tbl[SEV_OBJ_PRFT_PRM_TERM_POS_MIN_22DCH]              =        SEV_OBJ_PRFT_PRM_TERM_POS_MIN;
    m_tbl[SEV_OBJ_PRFT_PRM_PFIT_POS_MAX_22DDH]              =        SEV_OBJ_PRFT_PRM_PFIT_POS_MAX;
    m_tbl[SEV_OBJ_PRFT_PRM_PFIT_POS_MIN_22DEH]              =        SEV_OBJ_PRFT_PRM_PFIT_POS_MIN;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_ONE_22DFH]              =        PC_PRM_RESERVE_AS_STANDBY_ONE;
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_TWO_22E0H]              =        PC_PRM_RESERVE_AS_STANDBY_TWO;
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_THREE_22E1H]            =        PC_PRM_RESERVE_AS_STANDBY_THREE;
    m_tbl[PC_PRM_RESERVE_AS_STANDBY_FOUR_22E2H]             =        PC_PRM_RESERVE_AS_STANDBY_FOUR;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_PRFT_PRM_PRE_ERR_LIM_22E3H]               =        SEV_OBJ_PRFT_PRM_PRE_ERR_LIM;
    m_tbl[SEV_OBJ_POS_APIO_PRM_TQR_ABS_RAT_LIM_SEC_22E4H]   =        SEV_OBJ_POS_APIO_PRM_TQR_ABS_RAT_LIM_SEC;
    m_tbl[SEV_OBJ_POS_APIO_PRM_ABS_TQR_LIM_IOI_MASK_22E5H]  =        SEV_OBJ_POS_APIO_PRM_ABS_TQR_LIM_IOI_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CFG_OPT2_ALL_22E6H]           =        SEV_OBJ_POS_SEQ_PRM_CFG_OPT2_ALL;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_ABS_ENC_ORG_22E7H]        =        SEV_OBJ_POS_SEQ_PRM_MST_ABS_ENC_ORG;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SLV_ABS_ENC_ORG_22E8H]        =        SEV_OBJ_POS_SEQ_PRM_SLV_ABS_ENC_ORG;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_CFG_OPT_ALL_22E9H]           =        SEV_OBJ_EBAP_FPC_PRM_CFG_OPT_ALL;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_TQR_ULIM_RAT_22EAH]          =        SEV_OBJ_EBAP_FPC_PRM_TQR_ULIM_RAT;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_TQR_LLIM_RAT_22EBH]          =        SEV_OBJ_EBAP_FPC_PRM_TQR_LLIM_RAT;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_CMD_22ECH]          =        SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_CMD;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_RETRA_POS_CMD_22EDH]         =        SEV_OBJ_EBAP_FPC_PRM_RETRA_POS_CMD;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_VCMD_SW_POS_THD_22EEH]       =        SEV_OBJ_EBAP_FPC_PRM_VCMD_SW_POS_THD;

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_MAX_SPD_22EFH]          =        SEV_OBJ_EBAP_FPC_PRM_PROF_MAX_SPD;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_ACC_22F0H]              =        SEV_OBJ_EBAP_FPC_PRM_PROF_ACC;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_DEC_22F1H]              =        SEV_OBJ_EBAP_FPC_PRM_PROF_DEC;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_FST_22F2H]      =        SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_FST;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_SEC_22F3H]      =        SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_SEC;

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM_22F4H]        =        SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_STOP_JDG_TIM_22F5H]          =        SEV_OBJ_EBAP_FPC_PRM_STOP_JDG_TIM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_VEL_ULIM_22F6H]   =        SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_VEL_ULIM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_POS_MV_LIM_22F7H]            =        SEV_OBJ_EBAP_FPC_PRM_POS_MV_LIM;

    m_tbl[SEV_OBJ_EBAP_PRM_APP_SEL_22F8H]                   =        SEV_OBJ_EBAP_PRM_APP_SEL;
    m_tbl[SEV_OBJ_EBAP_PRM_APP_CMD_SRC_22F9H]               =        SEV_OBJ_EBAP_PRM_APP_CMD_SRC;
    m_tbl[SEV_OBJ_EBAP_PRM_POS_SETTING_TIM_22FAH]           =        SEV_OBJ_EBAP_PRM_POS_SETTING_TIM;

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_EN_OP_PCMD_LIM_22FBH]        =        SEV_OBJ_EBAP_FPC_PRM_EN_OP_PCMD_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_EBAP_APM_PRM_CFG_OPT_ALL_22FCH]           =        SEV_OBJ_EBAP_APM_PRM_CFG_OPT_ALL;
    m_tbl[SEV_OBJ_EBAP_APM_PRM_POS_TAG_SRC_SEL_22FDH]       =        SEV_OBJ_EBAP_APM_PRM_POS_TAG_SRC_SEL;
    m_tbl[SEV_OBJ_EBAP_APM_PRM_MV_DIR_SEL_22FEH]            =        SEV_OBJ_EBAP_APM_PRM_MV_DIR_SEL;
    m_tbl[SEV_OBJ_EBAP_APM_PRM_SIG_ABS_ENC_OFST_22FFH]      =        SEV_OBJ_EBAP_APM_PRM_SIG_ABS_ENC_OFST;
    m_tbl[SEV_OBJ_EBAP_APM_PRM_MUTI_ABS_ENC_OFST_2300H]     =        SEV_OBJ_EBAP_APM_PRM_MUTI_ABS_ENC_OFST;

    m_tbl[SEV_OBJ_EBAP_APM_PRM_LOAD_CIRCLE_RES_2301H]       =        SEV_OBJ_EBAP_APM_PRM_LOAD_CIRCLE_RES;
    m_tbl[SEV_OBJ_EBAP_APM_PRM_LOAD_TRANS_CYCN_2302H]       =        SEV_OBJ_EBAP_APM_PRM_LOAD_TRANS_CYCN;
    m_tbl[SEV_OBJ_EBAP_APM_PRM_MOT_TRANS_CYCN_2303H]        =        SEV_OBJ_EBAP_APM_PRM_MOT_TRANS_CYCN;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_MFJ_PRM_HALL_ROT_STATE_INIT_2304H]        =        SEV_OBJ_MFJ_PRM_HALL_ROT_STATE_INIT;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_ONE_2305H]               =        ETH_PRM_RESERVE_FOR_DEVP_ONE;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_TWO_2306H]               =        ETH_PRM_RESERVE_FOR_DEVP_TWO;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRM_DELT_UQR_RMP_2307H]               =        SEV_OBJ_CUR_PRM_DELT_UQR_RMP;

    m_tbl[SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_N_2308H]       =        SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_N;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_D_2309H]       =        SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_D;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_K_PROF_VTRG_TO_VMD_230AH]     =        SEV_OBJ_POS_SEQ_PRM_K_PROF_VTRG_TO_VMD;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_ULIM_230BH]          =        SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_ULIM;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_LLIM_230CH]          =        SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_LLIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_MST_ENC_MUTI_ORG_230DH]       =        SEV_OBJ_POS_SEQ_PRM_MST_ENC_MUTI_ORG;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_SLV_ENC_MUTI_ORG_230EH]       =        SEV_OBJ_POS_SEQ_PRM_SLV_ENC_MUTI_ORG;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT6_IOI_MASK_230FH]      =        SEV_OBJ_POS_APIO_PRM_PP_BIT6_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_PP_BIT7_IOI_MASK_2310H]      =        SEV_OBJ_POS_APIO_PRM_PP_BIT7_IOI_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    for (i = 0; i < 192; i++)
    {
        m_tbl[SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE64_2311H + i]        =   SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE64 + i*2;
    }
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_MFJ_PRM_TQR_ABS_RAT_23D1H]                =       SEV_OBJ_MFJ_PRM_TQR_ABS_RAT;
    m_tbl[SEV_OBJ_MFJ_PRM_STALL_JDG_TIM_23D2H]              =       SEV_OBJ_MFJ_PRM_STALL_JDG_TIM;
    m_tbl[SEV_OBJ_MFJ_PRM_FORCE_STALL_VEL_ULIM_23D3H]       =       SEV_OBJ_MFJ_PRM_FORCE_STALL_VEL_ULIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_THREE_23D4H]             =       ETH_PRM_RESERVE_FOR_DEVP_THREE;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_FOUR_23D5H]              =       ETH_PRM_RESERVE_FOR_DEVP_FOUR;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_FIVE_23D6H]              =       ETH_PRM_RESERVE_FOR_DEVP_FIVE;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP_SIX_23D7H]               =       ETH_PRM_RESERVE_FOR_DEVP_SIX;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_SEQ_PRM_PRE_CMD_SET_23D8H]            =       SEV_OBJ_POS_SEQ_PRM_PRE_CMD_SET;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FSRC_SEL_23D9H]               =       SEV_OBJ_POS_SEQ_PRM_FSRC_SEL;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_23DAH]              =       SEV_OBJ_EBAP_FPC_PRM_PRES_CMD;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_K_G_TO_TQR_23DBH]            =       SEV_OBJ_EBAP_FPC_PRM_K_G_TO_TQR;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FTC_POS_INTV_23DCH]          =       SEV_OBJ_EBAP_FPC_PRM_FTC_POS_INTV;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_G_CMD_23DDH]             =       SEV_OBJ_EBAP_FPC_PRM_PRE_G_CMD;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_NUM_23DEH]           =       SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_NUM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_EXT_MODE_23DFH]              =       SEV_OBJ_EBAP_FPC_PRM_EXT_MODE;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_ERR_WIN_TIM_23E0H]        =       SEV_OBJ_CUR_PRO_PRM_PRE_ERR_WIN_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_ERR_LIM_23E1H]            =       SEV_OBJ_CUR_PRO_PRM_PRE_ERR_LIM;

    m_tbl[SEV_OBJ_EBAP_FPC_PRM_RETRA_ERR_LIM_23E2H]         =       SEV_OBJ_EBAP_FPC_PRM_RETRA_ERR_LIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_LIM_23E3H]         =       SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_LIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_FOB_PRM_SPD_DIFF_NUM_23E4H]               =       SEV_OBJ_FOB_PRM_SPD_DIFF_NUM;
    m_tbl[SEV_OBJ_FOB_PRM_FNC_23E5H]                        =       SEV_OBJ_FOB_PRM_FNC;
    m_tbl[SEV_OBJ_FOB_PRM_TIC_23E6H]                        =       SEV_OBJ_FOB_PRM_TIC;
    m_tbl[SEV_OBJ_FOB_PRM_TF_METC_23E7H]                    =       SEV_OBJ_FOB_PRM_TF_METC;

    m_tbl[SEV_OBJ_FOB_PRM_SPD_EST_SW_TIM_23E8H]             =       SEV_OBJ_FOB_PRM_SPD_EST_SW_TIM;
    m_tbl[SEV_OBJ_FOB_PRM_POS_EST_SW_TIM_23E9H]             =       SEV_OBJ_FOB_PRM_POS_EST_SW_TIM;
    m_tbl[SEV_OBJ_FOB_PRM_TQR_CP_23EAH]                     =       SEV_OBJ_FOB_PRM_TQR_CP;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_PRM_POS_CMP_FST_IOO_MASK_23EBH]  =       SEV_OBJ_POS_APIO_PRM_POS_CMP_FST_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_POS_CMP_SEC_IOO_MASK_23ECH]  =       SEV_OBJ_POS_APIO_PRM_POS_CMP_SEC_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_STOP_SEC_IOI_MASK_23EDH]     =       SEV_OBJ_POS_APIO_PRM_STOP_SEC_IOI_MASK;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_IQR_LIM_23EEH]    =       SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_IQR_LIM;

    m_tbl[SEV_OBJ_CUR_PRO_PRM_STALL_VEL_LIM_23EFH]          =       SEV_OBJ_CUR_PRO_PRM_STALL_VEL_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_STALL_CURR_LIM_23F0H]         =       SEV_OBJ_CUR_PRO_PRM_STALL_CURR_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_STALL_HOLD_TIM_23F1H]         =       SEV_OBJ_CUR_PRO_PRM_STALL_HOLD_TIM;

    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_RES_POWER_23F2H]           =       SEV_OBJ_CUR_PRO_PRM_BK_RES_POWER;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_RES_VALUE_23F3H]           =       SEV_OBJ_CUR_PRO_PRM_BK_RES_VALUE;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_BK_RES_WIN_TIM_23F4H]         =       SEV_OBJ_CUR_PRO_PRM_BK_RES_WIN_TIM;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP7_23F5H]                  =       ETH_PRM_RESERVE_FOR_DEVP_7;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP8_23F6H]                  =       ETH_PRM_RESERVE_FOR_DEVP_8;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP9_23F7H]                  =       ETH_PRM_RESERVE_FOR_DEVP_9;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP10_23F8H]                 =       ETH_PRM_RESERVE_FOR_DEVP_10;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP11_23F9H]                 =       ETH_PRM_RESERVE_FOR_DEVP_11;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP12_23FAH]                 =       ETH_PRM_RESERVE_FOR_DEVP_12;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP13_23FBH]                 =       ETH_PRM_RESERVE_FOR_DEVP_13;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP14_23FCH]                 =       ETH_PRM_RESERVE_FOR_DEVP_14;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP15_23FDH]                 =       ETH_PRM_RESERVE_FOR_DEVP_15;
    m_tbl[ETH_PRM_RESERVE_FOR_DEVP16_23FEH]                 =       ETH_PRM_RESERVE_FOR_DEVP_16;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_FWK_PRM_KG_IQR_LIM_23FFH]             =       SEV_OBJ_CUR_FWK_PRM_KG_IQR_LIM;
    m_tbl[SEV_OBJ_CUR_FWK_PRM_K_LPF_IQR_LIM_2400H]          =       SEV_OBJ_CUR_FWK_PRM_K_LPF_IQR_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_IMCPS_PRM_IMAX_SETF_2401H]                =       SEV_OBJ_IMCPS_PRM_IMAX_SETF;
    m_tbl[SEV_OBJ_IMCPS_PRM_IMAX_SETV_2402H]                =       SEV_OBJ_IMCPS_PRM_IMAX_SETV;
    m_tbl[SEV_OBJ_IMCPS_PRM_KPV_2403H]                      =       SEV_OBJ_IMCPS_PRM_KPV;
    m_tbl[SEV_OBJ_IMCPS_PRM_KIV_2404H]                      =       SEV_OBJ_IMCPS_PRM_KIV;
    m_tbl[SEV_OBJ_IMCPS_PRM_KPF_2405H]                      =       SEV_OBJ_IMCPS_PRM_KPF;
    m_tbl[SEV_OBJ_IMCPS_PRM_KIF_2406H]                      =       SEV_OBJ_IMCPS_PRM_KIF;
    m_tbl[SEV_OBJ_IMCPS_PRM_FO_ULIM_2407H]                  =       SEV_OBJ_IMCPS_PRM_FO_ULIM;
    m_tbl[SEV_OBJ_IMCPS_PRM_VO_ULIM_2408H]                  =       SEV_OBJ_IMCPS_PRM_VO_ULIM;
    m_tbl[SEV_OBJ_IMCPS_PRM_KG_FOC_2409H]                   =       SEV_OBJ_IMCPS_PRM_KG_FOC;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_MOT_LIR_240AH]                        =       SEV_OBJ_CUR_MOT_LIR;
    m_tbl[SEV_OBJ_CUR_MOT_RR_240BH]                         =       SEV_OBJ_CUR_MOT_RR;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRM_IM_CTL_MODE_240CH]                =       SEV_OBJ_CUR_PRM_IM_CTL_MODE;
    m_tbl[SEV_OBJ_CUR_PRM_IM_VF_TYPE_240DH]                 =       SEV_OBJ_CUR_PRM_IM_VF_TYPE;

    m_tbl[SEV_OBJ_CUR_PRM_V0_VF_SEG_240EH]                  =       SEV_OBJ_CUR_PRM_V0_VF_SEG;
    m_tbl[SEV_OBJ_CUR_PRM_V1_VF_SEG_240FH]                  =       SEV_OBJ_CUR_PRM_V1_VF_SEG;
    m_tbl[SEV_OBJ_CUR_PRM_V2_VF_SEG_2410H]                  =       SEV_OBJ_CUR_PRM_V2_VF_SEG;
    m_tbl[SEV_OBJ_CUR_PRM_V3_VF_SEG_2411H]                  =       SEV_OBJ_CUR_PRM_V3_VF_SEG;

    m_tbl[SEV_OBJ_CUR_PRM_F1_VF_SEG_2412H]                  =       SEV_OBJ_CUR_PRM_F1_VF_SEG;
    m_tbl[SEV_OBJ_CUR_PRM_F2_VF_SEG_2413H]                  =       SEV_OBJ_CUR_PRM_F2_VF_SEG;
    m_tbl[SEV_OBJ_CUR_PRM_F3_VF_SEG_2414H]                  =       SEV_OBJ_CUR_PRM_F3_VF_SEG;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_USR_CMD_SRC_2415H]            =       SEV_OBJ_POS_SEQ_PRM_USR_CMD_SRC;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DB_SOH_SW_TIM_2416H]          =       SEV_OBJ_CUR_PWR_PRM_DB_SOH_SW_TIM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM2_2417H]       =       SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM2;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_DELTA_POS_MV_LIM_2418H]      =       SEV_OBJ_EBAP_FPC_PRM_DELTA_POS_MV_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_FLUX_ID_CMD_2419H]            =       SEV_OBJ_POS_SEQ_PRM_FLUX_ID_CMD;

    m_tbl[SEV_OBJ_MPD_PRM_IMMI_VOLT_CMD_L0_241AH]           =       SEV_OBJ_MPD_PRM_IMMI_VOLT_CMD_L0;
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_L0_241BH]            =       SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_L0;
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_L0_DEC_TIM_241CH]            =       SEV_OBJ_MPD_PRM_IMMI_L0_DEC_TIM;

    m_tbl[SEV_OBJ_MPD_PRM_IMMI_IA_CMD_LM_RR_241DH]          =       SEV_OBJ_MPD_PRM_IMMI_IA_CMD_LM_RR;
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_LM_RR_241EH]         =       SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_LM_RR;
    m_tbl[SEV_OBJ_MPD_PRM_IMMI_INTEG_CYC_TIM_241FH]         =       SEV_OBJ_MPD_PRM_IMMI_INTEG_CYC_TIM;

    m_tbl[SEV_OBJ_IMFOB_PRM_KPM_2420H]                      =       SEV_OBJ_IMFOB_PRM_KPM;
    m_tbl[SEV_OBJ_IMFOB_PRM_KIM_2421H]                      =       SEV_OBJ_IMFOB_PRM_KIM;
    m_tbl[SEV_OBJ_IMFOB_PRM_SPD_DIFF_NUM_2422H]             =       SEV_OBJ_IMFOB_PRM_SPD_DIFF_NUM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KLPF_TEMPR_2423H]             =       SEV_OBJ_CUR_ADC_PRM_KLPF_TEMPR;

    m_tbl[SEV_OBJ_MFJ_PRM_HOME_FAIL_OUT_TIM_2424H]          =       SEV_OBJ_MFJ_PRM_HOME_FAIL_OUT_TIM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_OFST_2425H]         =       SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_OFST;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_OFST_2426H]          =       SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_OFST;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_DOB_PRM_ZERO_SPDR_TIM_2427H]              =       SEV_OBJ_DOB_PRM_ZERO_SPDR_TIM;
    m_tbl[SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_EX_2428H]            =       SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_EX;

    m_tbl[SEV_OBJ_VEL_IDF_PRM_PRBS_UPD_NUM_2429H]           =       SEV_OBJ_VEL_IDF_PRM_PRBS_UPD_NUM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_RISE_LIM_242AH]          =       SEV_OBJ_EBAP_FPC_PRM_PRE_RISE_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRO_PRM_SPO_ALM_HOLD_TIM_242BH]       =       SEV_OBJ_CUR_PRO_PRM_SPO_ALM_HOLD_TIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_IOO_MASK_242CH]  =       SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_WD_TIM_242DH]    =       SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_WD_TIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_MFJ_PRM_KPF_242EH]                        =       SEV_OBJ_MFJ_PRM_KPF;
    m_tbl[SEV_OBJ_MFJ_PRM_KIF_242FH]                        =       SEV_OBJ_MFJ_PRM_KIF;
    m_tbl[SEV_OBJ_MFJ_PRM_KDF_2430H]                        =       SEV_OBJ_MFJ_PRM_KDF;

    m_tbl[SEV_OBJ_MFJ_PRM_DO_FP_LIM_2431H]                  =       SEV_OBJ_MFJ_PRM_DO_FP_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_PO_FP_LIM_2432H]                  =       SEV_OBJ_MFJ_PRM_PO_FP_LIM;

    m_tbl[SEV_OBJ_MFJ_PRM_DFPE_LIM_2433H]                   =       SEV_OBJ_MFJ_PRM_DFPE_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_FP_ERR_LIM_2434H]                 =       SEV_OBJ_MFJ_PRM_FP_ERR_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_KLPF_DFPE_2435H]                  =       SEV_OBJ_MFJ_PRM_KLPF_DFPE;
    m_tbl[SEV_OBJ_MFJ_PRM_FPSTOP_SPD_LIM_2436H]             =       SEV_OBJ_MFJ_PRM_FPSTOP_SPD_LIM;
    m_tbl[SEV_OBJ_MFJ_PRM_FPEST_DELAY_TIM_2437H]            =       SEV_OBJ_MFJ_PRM_FPEST_DELAY_TIM;                                                // flux position estimate delay time | unit[TS]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_RSV_PRM_CFG_OPT_ALL_2438H]            =       SEV_OBJ_CUR_RSV_PRM_CFG_OPT_ALL;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_ULIM_2439H]      =       SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_ULIM;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_LLIM_243AH]      =       SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_LLIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRO_PRM_PRE_LLIM_243BH]               =       SEV_OBJ_CUR_PRO_PRM_PRE_LLIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[PRM_CMP1_REG_CTRL_LOW_243CH]                      =       PRM_CMP1_REG_CTRL_LOW;
    m_tbl[PRM_CMP1_REG_CTRL_HIGH_243DH]                     =       PRM_CMP1_REG_CTRL_HIGH;
    m_tbl[PRM_CMP1_POS_NUM_243EH]                           =       PRM_CMP1_POS_NUM;
    m_tbl[PRM_CMP1_PULSE_CTRL_243FH]                        =       PRM_CMP1_PULSE_CTRL;
    m_tbl[PRM_CMP1_POS_START_LOW_2440H]                     =       PRM_CMP1_POS_START_LOW;
    m_tbl[PRM_CMP1_POS_START_HIGH_2441H]                    =       PRM_CMP1_POS_START_HIGH;
    m_tbl[PRM_CMP1_POS_INIT_LOW_2442H]                      =       PRM_CMP1_POS_INIT_LOW;
    m_tbl[PRM_CMP1_POS_INIT_HIGH_2443H]                     =       PRM_CMP1_POS_INIT_HIGH;

    m_tbl[PRM_CMP2_REG_CTRL_LOW_2444H]                      =       PRM_CMP2_REG_CTRL_LOW;
    m_tbl[PRM_CMP2_REG_CTRL_HIGH_2445H]                     =       PRM_CMP2_REG_CTRL_HIGH;
    m_tbl[PRM_CMP2_POS_NUM_2446H]                           =       PRM_CMP2_POS_NUM;
    m_tbl[PRM_CMP2_PULSE_CTRL_2447H]                        =       PRM_CMP2_PULSE_CTRL;
    m_tbl[PRM_CMP2_POS_START_LOW_2448H]                     =       PRM_CMP2_POS_START_LOW;
    m_tbl[PRM_CMP2_POS_START_HIGH_2449H]                    =       PRM_CMP2_POS_START_HIGH;
    m_tbl[PRM_CMP2_POS_INIT_LOW_244AH]                      =       PRM_CMP2_POS_INIT_LOW;
    m_tbl[PRM_CMP2_POS_INIT_HIGH_244BH]                     =       PRM_CMP2_POS_INIT_HIGH;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_APIO_PRM_EXT_FALT_IOI_MASK_244CH]     =       SEV_OBJ_POS_APIO_PRM_EXT_FALT_IOI_MASK;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_PREC_PRM_KDP_244DH]                       =       SEV_OBJ_PREC_PRM_KDP;
    m_tbl[SEV_OBJ_PREC_PRM_KLPF_DPO_244EH]                  =       SEV_OBJ_PREC_PRM_KLPF_DPO;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_CTL_PRM_KPD_244FH]                    =       SEV_OBJ_POS_CTL_PRM_KPD;
    m_tbl[SEV_OBJ_POS_CTL_PRM_KPI_2450H]                    =       SEV_OBJ_POS_CTL_PRM_KPI;
    m_tbl[SEV_OBJ_POS_CTL_PRM_KLPF_DPERR_2451H]             =       SEV_OBJ_POS_CTL_PRM_KLPF_DPERR;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[PRM_PULSE_SCALING2_DENOMINATOR_HIGH_2452H]        =       PRM_PULSE_SCALING2_DENOMINATOR_HIGH;
    m_tbl[PRM_PULSE_SCALING2_DENOMINATOR_LOW_2453H]         =       PRM_PULSE_SCALING2_DENOMINATOR_LOW;
    m_tbl[PRM_PULSE_SCALING2_NUMERATOR_HIGH_2454H]          =       PRM_PULSE_SCALING2_NUMERATOR_HIGH;
    m_tbl[PRM_PULSE_SCALING2_NUMERATOR_LOW_2455H]           =       PRM_PULSE_SCALING2_NUMERATOR_LOW;

    m_tbl[PRM_PULSE_SCALING2_DENOMINATOR_HIGH_SEC_2456H]    =       PRM_PULSE_SCALING2_DENOMINATOR_HIGH_SEC;
    m_tbl[PRM_PULSE_SCALING2_DENOMINATOR_LOW_SEC_2457H]     =       PRM_PULSE_SCALING2_DENOMINATOR_LOW_SEC;
    m_tbl[PRM_PULSE_SCALING2_NUMERATOR_HIGH_SEC_2458H]      =       PRM_PULSE_SCALING2_NUMERATOR_HIGH_SEC;
    m_tbl[PRM_PULSE_SCALING2_NUMERATOR_LOW_SEC_2459H]       =       PRM_PULSE_SCALING2_NUMERATOR_LOW_SEC;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_ICONT_245AH]           =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_ICONT;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_IPEAK_245BH]           =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_IPEAK;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_IFAULT_245CH]          =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_IFAULT;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_IWARN_245DH]           =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_IWARN;

    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_RMP_STEP_245EH]        =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_RMP_STEP;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_KG_RECV_245FH]         =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_KG_RECV;

    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_DELAY_TIM_2460H]       =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_DELAY_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_TF_TIM_2461H]          =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_TF_TIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_FOLDBK_RECOVER_TIM_2462H]     =       SEV_OBJ_CUR_PRO_PRM_FOLDBK_RECOVER_TIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PWR_PRM_DB_CURR_DIR_LIM_2463H]        =       SEV_OBJ_CUR_PWR_PRM_DB_CURR_DIR_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_APIO_PRM_CFG_OPT_ALL_2464H]           =       SEV_OBJ_POS_APIO_PRM_CFG_OPT_ALL;
    m_tbl[SEV_OBJ_POS_APIO_PRM_KCMD_TO_DAC_2465H]           =       SEV_OBJ_POS_APIO_PRM_KCMD_TO_DAC;
    m_tbl[SEV_OBJ_POS_APIO_PRM_VDAC_OFST_2466H]             =       SEV_OBJ_POS_APIO_PRM_VDAC_OFST;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VEL_IDF_PRM_SQUARE_DELAY_TIM_2467H]       =       SEV_OBJ_VEL_IDF_PRM_SQUARE_DELAY_TIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_HOLD_DELAY_TIM_2468H]    =       SEV_OBJ_EBAP_FPC_PRM_PRE_HOLD_DELAY_TIM;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_SPACE_2469H]        =       SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_SPACE;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_VSW_POS_SPACE_246AH]         =       SEV_OBJ_EBAP_FPC_PRM_VSW_POS_SPACE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_APIO_PRM_VADC_OFST2_246BH]            =       SEV_OBJ_POS_APIO_PRM_VADC_OFST2;
    m_tbl[SEV_OBJ_POS_APIO_PRM_ADC_SFPL_ULIM_246CH]         =       SEV_OBJ_POS_APIO_PRM_ADC_SFPL_ULIM;
    m_tbl[SEV_OBJ_POS_APIO_PRM_ADC_SFPL_LLIM_246DH]         =       SEV_OBJ_POS_APIO_PRM_ADC_SFPL_LLIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_WIN_TIM_246EH]     =       SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_WIN_TIM;
    m_tbl[SEV_OBJ_EBAP_APM_PRM_POS_REACH_FLAG_TIM_246FH]    =       SEV_OBJ_EBAP_APM_PRM_POS_REACH_FLAG_TIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRO_PRM_MOT_WARN_TP_LIM_2470H]        =       SEV_OBJ_CUR_PRO_PRM_MOT_WARN_TP_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_HEV_TP_LIM_2471H]             =       SEV_OBJ_CUR_PRO_PRM_HEV_TP_LIM;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_HEV_WARN_TP_LIM_2472H]        =       SEV_OBJ_CUR_PRO_PRM_HEV_WARN_TP_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KT_HW_ENV_2473H]              =       SEV_OBJ_CUR_ADC_PRM_KT_HW_ENV;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_T_HW_ENV_OFST_2474H]          =       SEV_OBJ_CUR_ADC_PRM_T_HW_ENV_OFST;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_IDR_HEAT_COMP_2475H]          =       SEV_OBJ_POS_SEQ_PRM_IDR_HEAT_COMP;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_IDR_RMP_DETA_2476H]           =       SEV_OBJ_POS_SEQ_PRM_IDR_RMP_DETA;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_SEQ_PRM_CFG_OPT3_ALL_2477H]           =       SEV_OBJ_POS_SEQ_PRM_CFG_OPT3_ALL;
    m_tbl[SEV_OBJ_POS_SEQ_PRM_ZCAP_SPD_LIM_2478H]           =       SEV_OBJ_POS_SEQ_PRM_ZCAP_SPD_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRM_KG_CGTC_TBL_2479H]                =       SEV_OBJ_CUR_PRM_KG_CGTC_TBL;
    m_tbl[SEV_OBJ_CUR_PRM_CGTBL_OFST_247AH]                 =       SEV_OBJ_CUR_PRM_CGTBL_OFST;
    m_tbl[SEV_OBJ_CUR_PRM_CGTBL_OFST2_247BH]                =       SEV_OBJ_CUR_PRM_CGTBL_OFST2;
    m_tbl[SEV_OBJ_CUR_PRM_CGTC_SIN_OFST2_247CH]             =       SEV_OBJ_CUR_PRM_CGTC_SIN_OFST2;
    m_tbl[SEV_OBJ_CUR_PRM_CGTC_SIN2_OFST2_247DH]            =       SEV_OBJ_CUR_PRM_CGTC_SIN2_OFST2;

    m_tbl[SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN_247EH]              =       SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN;
    m_tbl[SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN2_247FH]             =       SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN2;
    m_tbl[SEV_OBJ_CUR_PRM_OFST_SW_SPD_LIM_2480H]            =       SEV_OBJ_CUR_PRM_OFST_SW_SPD_LIM;
    m_tbl[SEV_OBJ_CUR_PRM_OFST_SW_TIM_2481H]                =       SEV_OBJ_CUR_PRM_OFST_SW_TIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_PREC_PRM_KG_FST_2482H]                    =       SEV_OBJ_PREC_PRM_KG_FST;
    m_tbl[SEV_OBJ_PREC_PRM_KG_SEC_2483H]                    =       SEV_OBJ_PREC_PRM_KG_SEC;

    m_tbl[SEV_OBJ_PREC_PRM_KG_SW_TIM_2484H]                 =       SEV_OBJ_PREC_PRM_KG_SW_TIM;
    m_tbl[SEV_OBJ_PREC_PRM_KG_SW_PERR_ULIM_2485H]           =       SEV_OBJ_PREC_PRM_KG_SW_PERR_ULIM;
    m_tbl[SEV_OBJ_PREC_PRM_KG_SW_PERR_LLIM_2486H]           =       SEV_OBJ_PREC_PRM_KG_SW_PERR_LLIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_CFG_OPT2_ALL_2487H]          =       SEV_OBJ_EBAP_FPC_PRM_CFG_OPT2_ALL;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_PRO_PRM_DEFS_ERR_LIM_2488H]           =       SEV_OBJ_CUR_PRO_PRM_DEFS_ERR_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_CTL_PRM_FN_THD_2489H]                =        SEV_OBJ_POS_CTL_PRM_FN_THD;
    m_tbl[SEV_OBJ_POS_CTL_PRM_KP_SW_DT_SPD_248AH]          =        SEV_OBJ_POS_CTL_PRM_KP_SW_DT_SPD;

    m_tbl[SEV_OBJ_VEL_CTL_PRM_FN_THD_248BH]                =        SEV_OBJ_VEL_CTL_PRM_FN_THD;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_TI_THD_248CH]                =        SEV_OBJ_VEL_CTL_PRM_TI_THD;
    m_tbl[SEV_OBJ_VEL_CTL_PRM_KVI_SW_DT_SPD_248DH]         =        SEV_OBJ_VEL_CTL_PRM_KVI_SW_DT_SPD;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_POS_APIO_PRM_SS1_CMD_IOI_MASK_248EH]     =        SEV_OBJ_POS_APIO_PRM_SS1_CMD_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SS2_CMD_IOI_MASK_248FH]     =        SEV_OBJ_POS_APIO_PRM_SS2_CMD_IOI_MASK;

    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS1_CMD_IOI_MASK_2490H]    =        SEV_OBJ_POS_APIO_PRM_SLS1_CMD_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS2_CMD_IOI_MASK_2491H]    =        SEV_OBJ_POS_APIO_PRM_SLS2_CMD_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS3_CMD_IOI_MASK_2492H]    =        SEV_OBJ_POS_APIO_PRM_SLS3_CMD_IOI_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS4_CMD_IOI_MASK_2493H]    =        SEV_OBJ_POS_APIO_PRM_SLS4_CMD_IOI_MASK;

    m_tbl[SEV_OBJ_POS_APIO_PRM_ACK_CMD_IOI_MASK_2494H]     =        SEV_OBJ_POS_APIO_PRM_ACK_CMD_IOI_MASK;

    m_tbl[SEV_OBJ_POS_APIO_PRM_SS1_ACT_IOO_MASK_2495H]     =        SEV_OBJ_POS_APIO_PRM_SS1_ACT_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SS2_ACT_IOO_MASK_2496H]     =        SEV_OBJ_POS_APIO_PRM_SS2_ACT_IOO_MASK;

    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS1_ACT_IOO_MASK_2497H]    =        SEV_OBJ_POS_APIO_PRM_SLS1_ACT_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS2_ACT_IOO_MASK_2498H]    =        SEV_OBJ_POS_APIO_PRM_SLS2_ACT_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS3_ACT_IOO_MASK_2499H]    =        SEV_OBJ_POS_APIO_PRM_SLS3_ACT_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_SLS4_ACT_IOO_MASK_249AH]    =        SEV_OBJ_POS_APIO_PRM_SLS4_ACT_IOO_MASK;

    m_tbl[SEV_OBJ_POS_APIO_PRM_SOS_ACT_IOO_MASK_249BH]     =        SEV_OBJ_POS_APIO_PRM_SOS_ACT_IOO_MASK;
    m_tbl[SEV_OBJ_POS_APIO_PRM_STO_ACT_IOO_MASK_249CH]     =        SEV_OBJ_POS_APIO_PRM_STO_ACT_IOO_MASK;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_SAFE_PRM_CFG_OPT_ALL_249DH]              =        SEV_OBJ_SAFE_PRM_CFG_OPT_ALL;
    m_tbl[SEV_OBJ_SAFE_PRM_SS_TO_STO_TIM_249EH]            =        SEV_OBJ_SAFE_PRM_SS_TO_STO_TIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SS_ZSPD_LIM_249FH]              =        SEV_OBJ_SAFE_PRM_SS_ZSPD_LIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SS_ZSPD_WIN_TIM_24A0H]          =        SEV_OBJ_SAFE_PRM_SS_ZSPD_WIN_TIM;

    m_tbl[SEV_OBJ_SAFE_PRM_SS_DELAY_TIM_24A1H]             =        SEV_OBJ_SAFE_PRM_SS_DELAY_TIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SS_RMP_ALM_TIM_24A2H]           =        SEV_OBJ_SAFE_PRM_SS_RMP_ALM_TIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SS_RMP_SPD_ERR_LIM_24A3H]       =        SEV_OBJ_SAFE_PRM_SS_RMP_SPD_ERR_LIM;

    m_tbl[SEV_OBJ_SAFE_PRM_SOS_SPD_CHG_LIM_24A4H]          =        SEV_OBJ_SAFE_PRM_SOS_SPD_CHG_LIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SOS_POS_CHG_LIM_24A5H]          =        SEV_OBJ_SAFE_PRM_SOS_POS_CHG_LIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SOS_ALM_WIN_TIM_24A6H]          =        SEV_OBJ_SAFE_PRM_SOS_ALM_WIN_TIM;

    m_tbl[SEV_OBJ_SAFE_PRM_SLS_DELAY_TIM_24A7H]            =        SEV_OBJ_SAFE_PRM_SLS_DELAY_TIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SLS_FILT_TIM_24A8H]             =        SEV_OBJ_SAFE_PRM_SLS_FILT_TIM;

    m_tbl[SEV_OBJ_SAFE_PRM_SLS1_SPD_LIM_24A9H]             =        SEV_OBJ_SAFE_PRM_SLS1_SPD_LIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SLS2_SPD_LIM_24AAH]             =        SEV_OBJ_SAFE_PRM_SLS2_SPD_LIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SLS3_SPD_LIM_24ABH]             =        SEV_OBJ_SAFE_PRM_SLS3_SPD_LIM;
    m_tbl[SEV_OBJ_SAFE_PRM_SLS4_SPD_LIM_24ACH]             =        SEV_OBJ_SAFE_PRM_SLS4_SPD_LIM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_K_POS_TO_PRE_24ADH]         =        SEV_OBJ_EBAP_FPC_PRM_K_POS_TO_PRE;
    m_tbl[SEV_OBJ_EBAP_FPC_PRM_PRE_OBS_OFST_24AEH]         =        SEV_OBJ_EBAP_FPC_PRM_PRE_OBS_OFST;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//******************************************************************************************************************************************************
//*                                     SYSTEM PARAMETER FLASH ADDRESS MAP TABLE
//*
//* Description: This function is used to do system parameter flash address map table initialization
//*
//*
//* Arguments  : m_tbl		is a pointer to servo system parameter flash address map table
//*
//* Returns    : none
//******************************************************************************************************************************************************
void    TpiInitSysPmtFlashAdrMapTbl(Uint16 * m_tbl)
{
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_MOT_TS_2800H]                         =       SEV_OBJ_CUR_MOT_TS;
    m_tbl[PRM_STATION_STATION_ID_2801H]                     =       PRM_STATION_STATION_ID;
    m_tbl[PRM_STATION_AUTO_MODE_ID_2802H]                   =       PRM_STATION_A;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_DRV_OL_TF_2803H]              =       SEV_OBJ_CUR_PRO_PRM_DRV_OL_TF;
    m_tbl[SEV_OBJ_CUR_PRO_PRM_DRV_I_RATE_2804H]             =       SEV_OBJ_CUR_PRO_PRM_DRV_I_RATED;

    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIA_ADJ_2805H]                =       SEV_OBJ_CUR_ADC_PRM_KIA_ADJ;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIB_ADJ_2806H]                =       SEV_OBJ_CUR_ADC_PRM_KIB_ADJ;
    m_tbl[SEV_OBJ_CUR_ADC_PRM_KIC_ADJ_2807H]                =       SEV_OBJ_CUR_ADC_PRM_KIC_ADJ;

    m_tbl[SEV_OBJ_CUR_ADC_PRM_ADC_IN_SEL_2808H]             =       SEV_OBJ_CUR_ADC_PRM_ADC_IN_SEL;
//-------------------------------------------------------------------------------------------------------------------------------------------------------
}




//******************************************************************************************************************************************************
//*                              SERVO SYSTEM VARIABLE RAM ADDRESS MAP TABLE
//*
//* Description: This function is used to do servo variable ram address map table initialization
//*
//*
//* Arguments  : m_tbl		is a pointer to servo system variable ram address map table
//*
//* Returns    : none
//******************************************************************************************************************************************************
void    TpiInitSevVarRamAdrMapTbl(Uint16 * m_tbl)
{
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_CHD_VAR_ACT_ON_3000H]                     =     (((Uint32)(&(gSevDrv.sev_chd->act_on))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_SEC_ON_3001H]                     =     (((Uint32)(&(gSevDrv.sev_chd->sec_on))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_SOFT_ST_ON_3002H]                 =     (((Uint32)(&(gSevDrv.sev_chd->sof_st_on))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_SERVO_READY_3003H]                =     (((Uint32)(&(gSevDrv.sev_chd->serv_ready))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_CURR_ID_3004H]                    =     (((Uint32)(&(gSevDrv.sev_chd->curr_id))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_CMD_ID_3005H]                     =     (((Uint32)(&(gSevDrv.sev_chd->cmd_id))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_CURR_STATE_3006H]                 =     (((Uint32)(&(gSevDrv.sev_chd->curr_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_IDR_TMP_3007H]                    =     (((Uint32)(&(gSevDrv.sev_chd->idr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_IQR_TMP_3008H]                    =     (((Uint32)(&(gSevDrv.sev_chd->iqr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_SPDR_TMP_3009H]                   =     (((Uint32)(&(gSevDrv.sev_chd->spdr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_CHD_VAR_POSR_TMP_300AH]                   =     (((Uint32)(&(gSevDrv.sev_chd->posr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_UDR_TMP_300BH]                    =     (((Uint32)(&(gSevDrv.sev_chd->udr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_UQR_TMP_300CH]                    =     (((Uint32)(&(gSevDrv.sev_chd->uqr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_UAR_TMP_300DH]                    =     (((Uint32)(&(gSevDrv.sev_chd->uar_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_UBR_TMP_300EH]                    =     (((Uint32)(&(gSevDrv.sev_chd->ubr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_UCR_TMP_300FH]                    =     (((Uint32)(&(gSevDrv.sev_chd->ucr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_POS_ADJR_TMP_3010H]               =     (((Uint32)(&(gSevDrv.sev_chd->pos_adjr_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_ACT_ON_TMP_3011H]                 =     (((Uint32)(&(gSevDrv.sev_chd->act_on_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_CMD_ID_TMP_3012H]                 =     (((Uint32)(&(gSevDrv.sev_chd->cmd_id_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_CHD_VAR_REF_UPD_FLAG_3013H]               =     (((Uint32)(&(gSevDrv.sev_chd->ref_upd_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_TASK_VAR_ID_REF_3014H]                    =     (((Uint32)(&(gSevDrv.sev_task->id_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_IQ_REF_3015H]                    =     (((Uint32)(&(gSevDrv.sev_task->iq_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_SPD_REF_3016H]                   =     (((Uint32)(&(gSevDrv.sev_task->spd_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_POS_REF_3017H]                   =     (((Uint32)(&(gSevDrv.sev_task->pos_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_UD_REF_3018H]                    =     (((Uint32)(&(gSevDrv.sev_task->ud_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_UQ_REF_3019H]                    =     (((Uint32)(&(gSevDrv.sev_task->uq_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_UA_REF_301AH]                    =     (((Uint32)(&(gSevDrv.sev_task->ua_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_UB_REF_301BH]                    =     (((Uint32)(&(gSevDrv.sev_task->ub_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_UC_REF_301CH]                    =     (((Uint32)(&(gSevDrv.sev_task->uc_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_POS_ADJ_REF_301DH]               =     (((Uint32)(&(gSevDrv.sev_task->pos_adj_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_PWM_EN_FLAG_301EH]               =     (((Uint32)(&(gSevDrv.sev_task->pwm_en_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_CLR_STS_301FH]                   =     (((Uint32)(&(gSevDrv.sev_task->clr_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_IDLE_CNT_3020H]                  =     (((Uint32)(&(gSevDrv.sev_task->idle_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_ADC_IA_3021H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.ia))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_IB_3022H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.ib))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_IC_3023H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.ic))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_IA_IN_3024H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.ia_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_IB_IN_3025H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.ib_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_IC_IN_3026H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.ic_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_CURR_ADJ_FLAG_3027H]      =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.curr_adj_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_VDC_3028H]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.vdc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_VDC_IN_3029H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.vdc_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_ADC_PRE_302AH]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.pre))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_PRE_IN_302BH]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.pre_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_RTF_302CH]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_rtf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_IGBT_302DH]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_igbt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_RTF_IN_302EH]           =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_rtf_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_IGBT_IN_302FH]          =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_igbt_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_MOT_3030H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_mot))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_MOT_IN_3031H]           =     (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_mot_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_RSV_SPD_3032H]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_DIF_SPD_3033H]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.dif_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_MOT_SPD_3034H]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.mot_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_DPOS_3035H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.dpos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_ACC_POS_3036H]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.acc_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS_CNT_3037H]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS_CNT_LAST_3038H]       =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos_cnt_last))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS_IN_3039H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS_303AH]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS_LST_303BH]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS_ELEC_303CH]           =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos_elec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS_ELEC2_303DH]          =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos_elec2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_DPULR_303EH]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.dpulr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_PULR_CNT_303FH]           =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pulr_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_PULR_CNT_LAST_3040H]      =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pulr_cnt_last))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_PULR_3041H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pulr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_STS_FLAG_ALL_3042H]       =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.sts_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_FAIL_CNT_3043H]           =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.fail_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_PRO_ALM_FLAG_3044H]           =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.alm_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_ALM_CODE_ALL_3045H]       =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.alm_code.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_ENC_INFO_ALL_3046H]       =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.enc_info.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_OL_OUT_3047H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.ol_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_OC_OUT_3048H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.oc_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_VDC_OUT_3049H]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.vdc_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_BK_FLAG_304AH]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.bk_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_T_IGBT_OUT_304BH]         =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.t_igbt_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_T_RTF_OUT_304CH]          =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.t_rtf_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_T_MOT_OUT_304DH]          =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.t_mot_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_SPD_OUT_304EH]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.spd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_IQ_ERR_304FH]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.iq_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_IQ_ERR_OUT_3050H]         =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.iq_err_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_POWER_ALM_INF_ALL_3051H]  =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.power_alm_inf.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_PHA_IN_BK_VALUE_3052H]    =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.pha_in_bk_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_SELF_CHECK_FLAG_3053H]    =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.self_check_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_WARN_CODE_ALL_3054H]      =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.warn_code.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_RETRA_FLAG_3055H]         =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.retra_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_RETRA_CURR_LIM_3056H]     =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.retra_curr_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_SPD_ERR_ABS_3057H]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.pro.spd_err_abs))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_PWR_VBUS_3058H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.vbus))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_VBUS2_3059H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.vbus2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_SOFT_START_FLAG_305AH]    =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.soft_start_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_SAFE_SEQ_305BH]           =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.safe_seq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_DB_MOD_305CH]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.db_mod))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_DB_ON_FLAG_305DH]         =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.db_on_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_DYN_BRAK_FLAG_305EH]      =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.dyn_brak_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_OUT_BRAK_FLAG_305FH]      =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.out_brak_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_IDB_3060H]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.idb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_IDB_REF_3061H]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.idb_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_UDB_3062H]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.udb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_IDB_S_3063H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.idb_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_IDBI_S_3064H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.idbi_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PWR_ACT_RES_OB_FLAG_3065H]    =     (((Uint32)(&(gSevDrv.sev_obj->cur.pwr.act_res_ob_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_CTL_ID_3066H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.id))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_IQ_3067H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.iq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_ID_REF_3068H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.id_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_IQ_REF_3069H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.iq_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_UD_306AH]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.ud))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_UQ_306BH]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.uq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_ID_S_306CH]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.id_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_IQ_S_306DH]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.iq_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_IDI_S_306EH]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.idi_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_CTL_IQI_S_306FH]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.ctl.iqi_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_OVM_VA_3070H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.va))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_VB_3071H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.vb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_VC_3072H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.vc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_DA_3073H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.da))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_DB_3074H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.db))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_DC_3075H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.dc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_TA_3076H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.ta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_TB_3077H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.tb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_TC_3078H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.tc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_VOLT_S_3079H]             =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.volt_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_THETA_E_307AH]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.theta_e))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_OVM_SEC_NUM_307BH]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.ovm.sec_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_DCOP_VPHI_307CH]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.dcop.vphi))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_DCOP_VLWD_307DH]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.dcop.vlwd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_DCOP_VLWQ_307EH]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.dcop.vlwq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_DCOP_VRD_307FH]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dcop.vrd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_DCOP_VRQ_3080H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dcop.vrq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_DTCP_DCU_3081H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.dcu))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_DTCP_DCV_3082H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.dcv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_DTCP_DCW_3083H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.dtcp.dcw))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_FWK_UD_3084H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.ud))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_FWK_UQ_3085H]                 =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.uq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_FWK_V_R_3086H]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.v_r))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_FWK_IDC_3087H]                =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.idc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_FWK_FW_S_3088H]               =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.fw_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_FWK_FWI_S_3089H]              =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.fwi_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_FWK_IQR_MAX_308AH]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.iqr_max))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_FWK_IQC_TMP_308BH]            =     (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.iqc_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_UD_308CH]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.ud))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UQ_308DH]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.uq))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UA_308EH]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.ua))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UB_308FH]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.ub))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UC_3090H]                     =     (((Uint32)(&(gSevDrv.sev_obj->cur.uc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_VRF_VAR0_IN_3091H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.var[0].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_VRF_VAR0_OUT_3092H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.var[0].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_VRF_VAR1_IN_3093H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.var[1].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_VRF_VAR1_OUT_3094H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.var[1].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_VRF_VAR0_X1_3095H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.var[0].x1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_VRF_VAR1_X1_3096H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.var[1].x1))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_VRF_RMP_OUT_3097H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.vrf.rmp_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_CTL_SPD_FB_3098H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.spd_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_SPD_REF_3099H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.spd_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_SPD_ERR_309AH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.spd_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_XWKP_309BH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.xwkp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_XWKI_309CH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.xwki))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_TQR_309DH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR0_IN_309EH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[0].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR0_OUT_309FH]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[0].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR1_IN_30A0H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[1].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR1_OUT_30A1H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[1].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR2_IN_30A2H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[2].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR2_OUT_30A3H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[2].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR3_IN_30A4H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[3].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR3_OUT_30A5H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[3].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR4_IN_30A6H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[4].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR4_OUT_30A7H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[4].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR5_IN_30A8H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[5].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_TRF_VAR5_OUT_30A9H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.trf.var[5].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_NLC_XWKD_30AAH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.xwkd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_XWKN_30ABH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.xwkn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_XWKP_30ACH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.xwkp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_XWKI_30ADH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.xwki))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_XWKU_30AEH]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.xwku))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_KU_30AFH]                 =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.ku))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_KU_LST_30B0H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.ku_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_KU_DETA_30B1H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.ku_deta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_KU_CMD_30B2H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.ku_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_TQR_30B3H]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_AV_POS_ERR_30B4H]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.av_pos_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_AV_POS_ERR_LST_30B5H]     =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.av_pos_err_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_BP_OUT_30B6H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.bp_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_AV_COMP_30B7H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.av_comp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_ATN_IQR_HPF_OUT_30B8H]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.iqr_hpf_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_MOV_DELAY_CNT_30B9H]      =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.mov_delay_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_RT_PCMD_30BAH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.rt_pcmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_DPCMD_30BBH]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.dpcmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FORB_STATE_30BCH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.forb_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_UPD_STATE_30BDH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.upd_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_SORD_STATE_30BEH]         =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.sord_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FGD_30BFH]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.fgd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FGN_30C0H]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.fgn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FGP_30C1H]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.fgp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FGI_30C2H]                =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.fgi))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FINISH_FLAG_30C3H]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_JUDG_FLAG_30C4H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.judg_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_UPD_FLAG_30C5H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.upd_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_UN_STAB_FLAG_ALL_30C6H]   =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.un_stab_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FNV_UPD_STATE_30C7H]      =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.fnv_upd_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_FNV_RT_30C8H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.fnv_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_UN_STAB_CNT_30C9H]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.un_stab_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_SPD_CMD_30CAH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.spd_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_JM_IDF_STATE_30CBH]       =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.jm_idf_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_JM_IDF_FINISH_FLAG_30CCH] =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.jm_idf_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_DELAY_CNT_30CDH]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.delay_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_SPD_RMP_OUT_30CEH]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.spd_rmp_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_JRATE_30CFH]              =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.jrate))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_JALL_30D0H]               =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.jall))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_ATN_IQ_SUM_30D1H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.atn.iq_sum))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_IDF_EXCI_INX_30D2H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.exci_inx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_CURR_CMD_30D3H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.curr_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_CURR_REF_30D4H]           =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.curr_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_ID_REF_30D5H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.id_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_IQ_REF_30D6H]             =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.iq_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_DELAY_CNT_30D7H]          =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.delay_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_DELAY_FINISH_FLAG_30D8H]  =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.delay_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_MOV_FINISH_FLAG_30D9H]    =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.mov_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_SPD_CMD_30DAH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.spd_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_SPD_REF_30DBH]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.spd_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_MOV_PERIOD_CNT_30DCH]     =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.mov_period_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_MOV_TOTAL_CNT_30DDH]      =     (((Uint32)(&(gSevDrv.sev_obj->vel.idf.mov_total_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_FIT_IDX_30DEH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.idx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_KSUB_30DFH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.ksub))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_SUMX_30E0H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.sumx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_REMX_30E1H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.remx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_ZCNTX_30E2H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.zcntx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_VAR0_IN_30E3H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.var[0].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_VAR0_OUT_30E4H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.var[0].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_VAR1_IN_30E5H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.var[1].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_VAR1_OUT_30E6H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.var[1].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_VAR2_IN_30E7H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.var[2].in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FIT_VAR2_OUT_30E8H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.fit.var[2].out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_CTL_ERR_30E9H]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_XWKP_30EAH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.xwkp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_SPDR_30EBH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.spdr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_MOT_POS_30ECH]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.mot_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_MOT_POS_LST_30EDH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.mot_pos_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_DPOS_30EEH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.dpos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_KP_DETA_30EFH]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.kp_deta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_KP_CMD_30F0H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.kp_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_POS_ERR_30F1H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.pos_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_POS_ERR_LST_30F2H]        =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.pos_err_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_SPD_ERR_30F3H]            =     (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.spd_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_FFD_SPDR_30F4H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.spdr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FFD_SPDR_LST_30F5H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.spdr_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FFD_TQR_30F6H]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_STOP_FLAG_30F7H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.stop_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_VCMD_IN_30F8H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.vcmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ABS_SPD_30F9H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.abs_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_FIX_POS_FLAG_30FAH]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.fix_pos_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_IN_30FBH]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_IN_LST_30FCH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_in_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_FIX_30FDH]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_fix))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_FIX_POS_ERR_30FEH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.fix_pos_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_DPCMD_IN_30FFH]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.dpcmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_DPCMD_3100H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.dpcmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_OUT_3101H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_OUT_LST_3102H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_out_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_CCMD_IN_3103H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.ccmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_CCMD_OUT_3104H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.ccmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_IQ_CMD_3105H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.iq_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_CTL_WORD_ALL_3106H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.ctl_word.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_STS_WORD_ALL_3107H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.sts_word.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_MOV_REC_STATE_3108H]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.mov_rec_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_MKR_ENDF_3109H]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.endf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_MKR_VPX_310AH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.vpx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_MKR_VPXREM_310BH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.vpxrem))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_MKR_AVP_310CH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.avp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_MKR_N_310DH]                  =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.n))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_MKR_REM_310EH]                =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.rem))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_MKR_PCMD_OUT_310FH]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.pcmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_MKR_PCMD_ERR_3110H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.mkr.var.pcmd_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PCMDA_3111H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pcmda))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PCMDB_3112H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pcmdb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PCMD_REM_3113H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pcmd_rem))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PLS_REM_3114H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pls_rem))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PFBK_REM_3115H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pfbk_rem))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PERA_3116H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pera))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PERB_3117H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.perb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PFBC_3118H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pfbc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PFBD_3119H]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pfbd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GEAR_PFB_REM_311AH]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.gear.pfb_rem))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_APIO_IO_IN_REG_311BH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.io_in_reg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_IO_OUT_REG_311CH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.io_out_reg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_CURR_STAGE_311DH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.curr_stage))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_STAGE_DELAY_CNT_311EH]   =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.stage_delay_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_SERVO_ACT_ON_311FH]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.servo_act_on))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_OFF_DELAY_CNT_3120H]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.servo_off_delay_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_TASK_MODE_CMD_3121H]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.task_mode_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_TASK_MODE_OUT_3122H]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.task_mode_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_VADC_IN_3123H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.vadc_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_VADC_OUT_3124H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.vadc_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_MOT_PHA_FIND_FLAG_3125H] =     (((Uint32)(&(gSevDrv.sev_obj->pos.apio.mot_pha_find_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_PTIP_FLAG_ALL_3126H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_WT_INX_3127H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.wt_inx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_RD_INX_3128H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.rd_inx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_READ_PT_FLAG_3129H]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.read_pt_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_RES_COUNT_312AH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.res_count))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_INTERP_TIM_312BH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.interp_tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_INTERP_CNT_312CH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.interp_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_POS_312DH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_TIM_312EH]               =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.tim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_DDPOS_312FH]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.ddpos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_AVG_DPOS_3130H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.avg_dpos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_AVG_DPOS_LST_3131H]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.avg_dpos_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_POS_REMD_3132H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.pos_remd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_DPCMD_3133H]             =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.dpcmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_MFJ_CURR_REF_3134H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.curr_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POS_ADJ_FLAG_3135H]           =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_adj_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POS_DP_3136H]                 =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_dp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POS_DN_3137H]                 =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_dn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POS_QP_3138H]                 =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_qp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POS_QN_3139H]                 =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_qn))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POS_ADJ_CNT_313AH]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_adj_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POBK_MES_FLAG_313BH]          =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pobk_mes_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POBK_HOLD_FLAG_313CH]         =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pobk_hold_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POBK_MES_CNT_313DH]           =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pobk_mes_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POBK_MES_UD_313EH]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pobk_mes_ud))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_IB_PHA_OUT_313FH]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.ib_pha_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_IC_PHA_OUT_3140H]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.ic_pha_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_MFJ_CURR_RMP_STEP_3141H]          =     (((Uint32)(&(gSevDrv.sev_obj->mfj.curr_rmp_step))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_ROT_EPHI_STEP_3142H]          =     (((Uint32)(&(gSevDrv.sev_obj->mfj.rot_ephi_step))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_EPHI_OFST_3143H]              =     (((Uint32)(&(gSevDrv.sev_obj->mfj.ephi_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_ROT_POS_CNT_3144H]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.rot_pos_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HFI_INX_CNT_3145H]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.hfi_inx_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_ROT_EPHI_3146H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.rot_ephi))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_MAX_POS_EPHI_3147H]           =     (((Uint32)(&(gSevDrv.sev_obj->mfj.max_pos_ephi))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_MIN_POS_EPHI_3148H]           =     (((Uint32)(&(gSevDrv.sev_obj->mfj.min_pos_ephi))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_MAX_POS_SUM_3149H]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.max_pos_sum))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_MIN_POS_SUM_314AH]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.min_pos_sum))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_ACC_POS_314BH]                =     (((Uint32)(&(gSevDrv.sev_obj->mfj.acc_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_ZPCAP_FLAG_314CH]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.zpcap_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_VEL_CMD_OUT_314DH]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.vel_cmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_ACC_POS_PERD_314EH]           =     (((Uint32)(&(gSevDrv.sev_obj->mfj.acc_pos_perd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_POS_IN_INIT_314FH]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_in_init))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_CURR_DF_POS_3150H]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.curr_drift_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HFI_MEAS_CNT_3151H]           =     (((Uint32)(&(gSevDrv.sev_obj->mfj.hfi_meas_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_EPHI_RT_3152H]                =     (((Uint32)(&(gSevDrv.sev_obj->mfj.ephi_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_EPHI_LST_3153H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.ephi_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_EPHI_SEC_3154H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.ephi_sec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_EPHI_AVG_3155H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.ephi_avg))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HFI_ADJ_FLAG_3156H]           =     (((Uint32)(&(gSevDrv.sev_obj->mfj.hfi_adj_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_MFJ_HOME_STATE_3157H]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HOME_FINISH_FLAG_3158H]       =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HOME_FAIL_FLAG_3159H]         =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_fail_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HOME_SEARCH_CNT_315AH]        =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_search_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_NLSW_IO_STS_315BH]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.neg_lim_sw_io_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_PLSW_IO_STS_315CH]            =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_lim_sw_io_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HSW_IO_STS_315DH]             =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_sw_io_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_NLSW_IO_STS_LST_315EH]        =     (((Uint32)(&(gSevDrv.sev_obj->mfj.neg_lim_sw_io_sts_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_PLSW_IO_STS_LST_315FH]        =     (((Uint32)(&(gSevDrv.sev_obj->mfj.pos_lim_sw_io_sts_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HSW_IO_STS_LST_3160H]         =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_sw_io_sts_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HOME_POS_3161H]               =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_H_SW_VEL_CMD_IN_3162H]        =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_sw_vel_cmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_H_INX_VEL_CMD_IN_3163H]       =     (((Uint32)(&(gSevDrv.sev_obj->mfj.home_inx_vel_cmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_MPD_EXCI_OUT_3164H]               =     (((Uint32)(&(gSevDrv.sev_obj->mpd.exci_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_EXCI_END_FLAG_3165H]          =     (((Uint32)(&(gSevDrv.sev_obj->mpd.exci_end_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IA_3166H]                     =     (((Uint32)(&(gSevDrv.sev_obj->mpd.ia))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IA_REF_3167H]                 =     (((Uint32)(&(gSevDrv.sev_obj->mpd.ia_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_UA_3168H]                     =     (((Uint32)(&(gSevDrv.sev_obj->mpd.ua))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IA_S_3169H]                   =     (((Uint32)(&(gSevDrv.sev_obj->mpd.ia_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IAI_S_316AH]                  =     (((Uint32)(&(gSevDrv.sev_obj->mpd.iai_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_LRP_STATE_316BH]              =     (((Uint32)(&(gSevDrv.sev_obj->mpd.lrp_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_UA_SUM_316CH]                 =     (((Uint32)(&(gSevDrv.sev_obj->mpd.ua_sum))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_JDP_STATE_316DH]              =     (((Uint32)(&(gSevDrv.sev_obj->mpd.jdp_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IQ_SUM_316EH]                 =     (((Uint32)(&(gSevDrv.sev_obj->mpd.iq_sum))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_UQ_SUM_316FH]                 =     (((Uint32)(&(gSevDrv.sev_obj->mpd.uq_sum))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IQ_UR_SUM_3170H]              =     (((Uint32)(&(gSevDrv.sev_obj->mpd.iq_ur_sum))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_PHIM_TMP_3171H]               =     (((Uint32)(&(gSevDrv.sev_obj->mpd.phim_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_FINISH_FLAG_3172H]            =     (((Uint32)(&(gSevDrv.sev_obj->mpd.finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_DOB_TQR_3173H]                    =     (((Uint32)(&(gSevDrv.sev_obj->dob.tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_TDR_3174H]                    =     (((Uint32)(&(gSevDrv.sev_obj->dob.tdr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_TDR_EST_3175H]                =     (((Uint32)(&(gSevDrv.sev_obj->dob.tdr_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_WM_3176H]                     =     (((Uint32)(&(gSevDrv.sev_obj->dob.wm))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_WM_EST_3177H]                 =     (((Uint32)(&(gSevDrv.sev_obj->dob.wm_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_WM_ERR_3178H]                 =     (((Uint32)(&(gSevDrv.sev_obj->dob.wm_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_XWKP_3179H]                   =     (((Uint32)(&(gSevDrv.sev_obj->dob.xwkp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_XWKI_317AH]                   =     (((Uint32)(&(gSevDrv.sev_obj->dob.xwki))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_IQRG_CMP_317BH]               =     (((Uint32)(&(gSevDrv.sev_obj->dob.iqrg_cmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_IQ_TD_317CH]                  =     (((Uint32)(&(gSevDrv.sev_obj->dob.iq_td))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_SPDR_LST_317DH]               =     (((Uint32)(&(gSevDrv.sev_obj->dob.spdr_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_SPDR_317EH]                   =     (((Uint32)(&(gSevDrv.sev_obj->dob.spdr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VOB_AQR_317FH]                    =     (((Uint32)(&(gSevDrv.sev_obj->vob.aqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_ADR_3180H]                    =     (((Uint32)(&(gSevDrv.sev_obj->vob.adr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_WM_SENS_3181H]                =     (((Uint32)(&(gSevDrv.sev_obj->vob.wm_sens))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_WM_SENS_EST_3182H]            =     (((Uint32)(&(gSevDrv.sev_obj->vob.wm_sens_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_WM_ERR_3183H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vob.wm_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_WM_EST_3184H]                 =     (((Uint32)(&(gSevDrv.sev_obj->vob.wm_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_SPD_EST_3185H]                =     (((Uint32)(&(gSevDrv.sev_obj->vob.spd_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_XWKD_3186H]                   =     (((Uint32)(&(gSevDrv.sev_obj->vob.xwkd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_XWKP_3187H]                   =     (((Uint32)(&(gSevDrv.sev_obj->vob.xwkp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VOB_XWKI_3188H]                   =     (((Uint32)(&(gSevDrv.sev_obj->vob.xwki))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_MFJ_IDR_OUT_3189H]                =     (((Uint32)(&(gSevDrv.sev_obj->mfj.idr_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_IQR_OUT_318AH]                =     (((Uint32)(&(gSevDrv.sev_obj->mfj.iqr_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB_318BH]         =     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.acc_enc_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_PTIP_DPCMD_ACC_318CH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.ptip.dpcmd_acc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_ACC_POS_REF_318DH]        =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.acc_pos_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_ACC_POS_FB_318EH]         =     (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.acc_pos_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff),

    m_tbl[SEV_OBJ_VAR_POS_FFD_ACC_TQR_318FH]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.acc_tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FFD_TQR_BUF0_3190H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.tqr_buf[0]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FFD_TQR_BUF1_3191H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.tqr_buf[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FFD_MAF_CNT_3192H]            =     (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.maf_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_PCMD_3193H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_pcmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	m_tbl[SEV_OBJ_VAR_CUR_CGTQC_3194H]					=	  (((Uint32)(&(gSevDrv.sev_obj->cur.cgtqc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);	
//-------------------------------------------------------------------------------------------------------------------------------------------------------
	m_tbl[SEV_OBJ_VAR_CUR_RSV_POS2_3195H]				=	  (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);	
	m_tbl[SEV_OBJ_VAR_CUR_RSV_POS2_CNT_3196H]			=	  (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos2_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	m_tbl[SEV_OBJ_VAR_CUR_RSV_POS2_CNT_LST_3197H]		=	  (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos2_cnt_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	
	m_tbl[SEV_OBJ_VAR_CUR_RSV_DPOS2_3198H]				=	  (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.dpos2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	m_tbl[SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB2_3199H]		=     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.acc_enc_fb2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	m_tbl[SEV_OBJ_VAR_CUR_RSV_ACC_ENC_CAP_319AH]		=     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.acc_enc_cap))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
	m_tbl[SEV_OBJ_VAR_CUR_RSV_AUX_ENC_STS_319BH]		=     (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.aux_enc_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);	
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_PCMD_EC_319CH]		=     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_pcmd_ec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_PCMD_EC_LST_319DH]	=     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_pcmd_ec_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_DPCMD_TMP_319EH]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.seq.dpcmd_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_GTRY_PRM_SLV_CTL_WORD_319FH]  =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.prm.slv_ctl_word))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_PRM_SLV_STS_WORD_31A0H]  =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.prm.slv_sts_word))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_GTRY_CENT_SPD_31A1H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.cent_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_SPD_31A2H]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_CENT_POS_ERR_31A3H]      =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.cent_pos_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_POS_ERR_31A4H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_pos_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_XWKP_31A5H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_xwkp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_SPDR_31A6H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_spdr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_SPD_ERR_31A7H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_spd_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_XWKV_31A8H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_xwkv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_XWKI_31A9H]          =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_xwki))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_YAW_TQR_31AAH]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.yaw_tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_SLV_POS_31ABH]           =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.slv_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_SLV_POS_LST_31ACH]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.slv_pos_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_DELTA_SLV_POS_31ADH]     =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.delta_slv_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_GTRY_TQRM_31AEH]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.tqrm))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_TQRS_31AFH]              =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.tqrs))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_ACC_POS_MST_31B0H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.acc_pos_mst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_ACC_POS_SLV_31B1H]       =     (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.acc_pos_slv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_SET_REAL_31B2H]      =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_set_real))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_SET_REAL_LST_31B3H]  =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_set_real_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_SEQ_CNT_31B4H]                =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_SET_REACHED_FLAG_31B5H]                =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_set_reached_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_APIO_PP_IO_INX_31B6H]         =    (((Uint32)(&(gSevDrv.sev_obj->pos.apio.pp_io_inx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
	m_tbl[SEV_OBJ_VAR_CUR_RSV_MAF_PFB_CNT_31B7H]		=	 (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.maf_pfb_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff); 		
	m_tbl[SEV_OBJ_VAR_CUR_RSV_HALL_IN_31B8H]			=	 (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.hall_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff); 	  
	m_tbl[SEV_OBJ_VAR_CUR_RSV_HALL_OUT_31B9H]			=	 (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.hall_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);  
	
	m_tbl[SEV_OBJ_VAR_POS_APIO_OPERA_EN_FLAG_31BAH]		=	 (((Uint32)(&(gSevDrv.sev_obj->pos.apio.opera_en_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------	
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_MPFB_EC_31BBH]        =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_mpfb_ec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_MPFB_EC_LST_31BCH]    =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_mpfb_ec_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_SPFB_EC_31BDH]        =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_spfb_ec))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_SPFB_EC_LST_31BEH]    =    (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_spfb_ec_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_PRO_PRM_DRV_OL_ULIM_31BFH]    =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.drv_ol_ulim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_DRV_OL_OUT_31C0H]         =    (((Uint32)(&(gSevDrv.sev_obj->cur.pro.drv_ol_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_CURR_IO_TASK_31C1H]           =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.curr_io_task))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_IO_TASK_EN_FLAG_31C2H]        =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.io_task_en_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_APIO_IO_TASK_IO_FLAG_31C3H]       =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.io_task_io_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_IO_TASK_IO_FLAG_LST_31C4H]   =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.io_task_io_flag_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_IO_TASK_EN_FLAG_31C5H]       =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.io_task_en_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PRM_KLN_ENC_TO_MKR_31C6H]     =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.prm.kln_enc_to_mkr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_SOFT_POS_LIM_FLAG_31C7H]      =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.soft_pos_lim_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PC_PCMD_SET_IN_31C8H]         =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pc_pcmd_set_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PC_PCMD_SET_31C9H]            =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pc_pcmd_set))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_UFFD_PRM_KUFF_31CAH]              =      (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.prm.kuff))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UFFD_IQR_LST_31CBH]               =      (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.iqr_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UFFD_UFFC_31CCH]                  =      (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.uffc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UFFD_MAF_CNT_31CDH]               =      (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.maf_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_UFFD_ACC_DIQR_31CEH]              =      (((Uint32)(&(gSevDrv.sev_obj->cur.uffd.acc_diqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_RSV_DPOS_IN_31CFH]                =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.dpos_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_DOB_CLBF_RMP_OUT_31D0H]               =      (((Uint32)(&(gSevDrv.sev_obj->dob.clbf_rmp_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_CLBF_LPF_OUT_31D1H]               =      (((Uint32)(&(gSevDrv.sev_obj->dob.clbf_lpf_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_VISF_OUT_31D2H]                   =      (((Uint32)(&(gSevDrv.sev_obj->dob.visf_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_DOB_NOLF_OUT_31D3H]                   =      (((Uint32)(&(gSevDrv.sev_obj->dob.nolf_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_IQR_EXP_31D4H]                    =      (((Uint32)(&(gSevDrv.sev_obj->cur.iqr_exp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_PRM_KG_TCS_31D5H]                 =      (((Uint32)(&(gSevDrv.sev_obj->cur.prm.kg_tcs))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PAUSE_PCMD_IN_31D6H]          =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pause_pcmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PAUSE_FINISH_FLAG_31D7H]      =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pause_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_RSV_MULTI_POS_IN_31D8H]           =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.multi_pos_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_IQR_TQC_EST_31D9H]                =      (((Uint32)(&(gSevDrv.sev_obj->cur.iqr_tqc_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_TQC_LPF_ACC_31DAH]                =      (((Uint32)(&(gSevDrv.sev_obj->cur.tqc_lpf_acc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_ENCO_ENC_CNT_OUT_31DBH]           =      (((Uint32)(&(gSevDrv.sev_obj->pos.enco.enc_cnt_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_ENCO_ENC_CNT_IN_31DCH]            =      (((Uint32)(&(gSevDrv.sev_obj->pos.enco.enc_cnt_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_ENCO_DELTA_ENC_IN_31DDH]          =      (((Uint32)(&(gSevDrv.sev_obj->pos.enco.delta_enc_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_ENCO_DELTA_ENC_OUT_31DEH]         =      (((Uint32)(&(gSevDrv.sev_obj->pos.enco.delta_enc_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_ENCO_ENC_OUT_DATA_31DFH]          =      (((Uint32)(&(gSevDrv.sev_obj->pos.enco.enc_out_data))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_SIN_CGTQC_31E0H]                  =      (((Uint32)(&(gSevDrv.sev_obj->cur.sin_cgtqc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_SIN_CGTQC2_31E1H]                 =      (((Uint32)(&(gSevDrv.sev_obj->cur.sin_cgtqc2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_IDF_REAL_SIN_HZ_31E2H]            =      (((Uint32)(&(gSevDrv.sev_obj->vel.idf.real_sin_hz))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_ACC_SIN_PHA_31E3H]            =      (((Uint32)(&(gSevDrv.sev_obj->vel.idf.acc_sin_pha))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_ACC_SIN_TBL_31E4H]            =      (((Uint32)(&(gSevDrv.sev_obj->vel.idf.acc_sin_tbl))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_RSV_SENC_CFG_31E5H]               =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.senc_cfg.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_HOME_N35_EN_FLAG_31E6H]      =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.home_n35_en_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ILC_IQRC_31E7H]               =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.ilc_iqrc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_ILC_LEARN_FLAG_31E8H]                 =      (((Uint32)(&(gSevDrv.sev_obj->ilc.learn_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_ILC_LEARN_FINISH_FLAG_31E9H]          =      (((Uint32)(&(gSevDrv.sev_obj->ilc.learn_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_ILC_LEARN_STATE_31EAH]                =      (((Uint32)(&(gSevDrv.sev_obj->ilc.learn_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_ILC_SPD_ERR_RT_31EBH]                 =      (((Uint32)(&(gSevDrv.sev_obj->ilc.spd_err_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_ILC_ITER_CNT_31ECH]                   =      (((Uint32)(&(gSevDrv.sev_obj->ilc.iter_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_ILC_DATA_INX_31EDH]                   =      (((Uint32)(&(gSevDrv.sev_obj->ilc.data_inx))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_ILC_DATA_LTH_31EEH]                   =      (((Uint32)(&(gSevDrv.sev_obj->ilc.data_lth))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_MFJ_HOME_POS_SLAVE_31EFH]             =      (((Uint32)(&(gSevDrv.sev_obj->mfj.home_pos_slave))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS3_CNT_31F0H]               =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos3_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_POS3_CNT_LST_31F1H]           =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.pos3_cnt_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_DPOS3_31F2H]                  =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.dpos3))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB3_31F3H]            =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.acc_enc_fb3))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ERR_CMP_MASK_FLAG_31F4H]      =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.enc_err_cmp_msk_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_GTY_DB_HOME_STATE_31F5H]      =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.gty_db_home_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_DB_HOME_CNT_31F6H]            =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.db_home_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_MST_HOME_ERR_31F7H]           =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.mst_home_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_SLV_HOME_ERR_31F8H]           =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.slv_home_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_MST_SLV_DELT_ERR_31F9H]       =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.mst_slv_delt_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_IQR_LIM_CNT_31FAH]            =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.iqr_lim_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_IQR_ABS_LIM_FLAG_31FBH]       =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.iqr_abs_lim_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR0_31FCH]          =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.usr_test_var[0]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR1_31FDH]          =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.usr_test_var[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR2_31FEH]          =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.usr_test_var[2]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR3_31FFH]          =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.usr_test_var[3]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_PRO_ALM_CODE_SEC_ALL_3200H]       =      (((Uint32)(&(gSevDrv.sev_obj->cur.pro.alm_code_sec.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FFD_TQR_LST_3201H]                =      (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.tqr_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_FFD_TQ_JERK_3202H]                =      (((Uint32)(&(gSevDrv.sev_obj->pos.ffd.tq_jerk))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_CLEAR_SLV_FLAG_3203H]        =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.clear_slv_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_IP_CNT_3204H]            =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_ip_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCMD_IP_REMD_3205H]           =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pcmd_ip_remd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_DPCMD_IP_IN_3206H]            =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.dpcmd_ip_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_DPCMD_IP_OUT_3207H]           =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.dpcmd_ip_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_CTL_KP_SW_FLAG_3208H]             =      (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.kp_sw_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_CTL_PRM_SW_FLAG_3209H]       =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.ctl_prm_sw_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_KVI_SW_FLAG_320AH]            =      (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.kvi_sw_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_NLC_KU_SW_FLAG_320BH]             =      (((Uint32)(&(gSevDrv.sev_obj->vel.nlc.ku_sw_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_SEQ_DPCMD_OUT_320CH]              =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.dpcmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_POS_LIM_IO_FLAG_320DH]       =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.pos_lim_io_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_NEG_LIM_IO_FLAG_320EH]       =      (((Uint32)(&(gSevDrv.sev_obj->pos.apio.neg_lim_io_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_PREC_PRE_REF_320FH]                   =      (((Uint32)(&(gSevDrv.sev_obj->prec.pre_ref))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PRE_FB_3210H]                    =      (((Uint32)(&(gSevDrv.sev_obj->prec.pre_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PRE_ERR_3211H]                   =      (((Uint32)(&(gSevDrv.sev_obj->prec.pre_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PO_X_3212H]                      =      (((Uint32)(&(gSevDrv.sev_obj->prec.po_x))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PI_X_3213H]                      =      (((Uint32)(&(gSevDrv.sev_obj->prec.pi_x))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PRE_CTL_OUT_3214H]               =      (((Uint32)(&(gSevDrv.sev_obj->prec.pre_ctl_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PRE_CMD_3215H]                   =      (((Uint32)(&(gSevDrv.sev_obj->prec.pre_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PRE_CMD_RMP_3216H]               =      (((Uint32)(&(gSevDrv.sev_obj->prec.pre_cmd_rmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PRE_CMD_LPF_3217H]               =      (((Uint32)(&(gSevDrv.sev_obj->prec.pre_cmd_lpf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_PRFT_AUTO_MODE_3218H]                 =      (((Uint32)(&(gSevDrv.sev_obj->prft.auto_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_PFIT_SEV_MODE_3219H]             =      (((Uint32)(&(gSevDrv.sev_obj->prft.pfit_sev_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_PFIT_SEV_MODE_TMP_321AH]         =      (((Uint32)(&(gSevDrv.sev_obj->prft.pfit_sev_mode_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_PFIT_PVP_MODE_321BH]             =      (((Uint32)(&(gSevDrv.sev_obj->prft.pvp_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_PFIT_STS_321CH]                  =      (((Uint32)(&(gSevDrv.sev_obj->prft.pfit_sts.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_ACC_POS_COOD_321DH]              =      (((Uint32)(&(gSevDrv.sev_obj->prft.acc_pos_cood))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_ACC_POS_COOD_LST_321EH]          =      (((Uint32)(&(gSevDrv.sev_obj->prft.acc_pos_cood_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_PRE_FB_LST_321FH]                =      (((Uint32)(&(gSevDrv.sev_obj->prft.pre_fb_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_PRE_CMD_IN_3220H]                =      (((Uint32)(&(gSevDrv.sev_obj->prft.pre_cmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_PRFT_QUA_INSP_DATA0_3221H]            =      (((Uint32)(&(gSevDrv.sev_obj->prft.qua_insp_data[0]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_QUA_INSP_DATA1_3222H]            =      (((Uint32)(&(gSevDrv.sev_obj->prft.qua_insp_data[1]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_QUA_INSP_DATA2_3223H]            =      (((Uint32)(&(gSevDrv.sev_obj->prft.qua_insp_data[2]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_QUA_INSP_DATA3_3224H]            =      (((Uint32)(&(gSevDrv.sev_obj->prft.qua_insp_data[3]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_QUA_INSP_DATA4_3225H]            =      (((Uint32)(&(gSevDrv.sev_obj->prft.qua_insp_data[4]))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_PRFT_PROB_POS_3226H]                  =      (((Uint32)(&(gSevDrv.sev_obj->prft.prob_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_IFC_POS_3227H]                   =      (((Uint32)(&(gSevDrv.sev_obj->prft.ifc_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_TERM_POS_3228H]                  =      (((Uint32)(&(gSevDrv.sev_obj->prft.term_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_TERM_PRE_3229H]                  =      (((Uint32)(&(gSevDrv.sev_obj->prft.term_pre))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_PFIT_POS_322AH]                  =      (((Uint32)(&(gSevDrv.sev_obj->prft.pfit_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_PRFT_PFIT_STS_SEC_322BH]              =      (((Uint32)(&(gSevDrv.sev_obj->prft.pfit_sts_sec.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_AUTO_RUN_EN_FLAG_322CH]          =      (((Uint32)(&(gSevDrv.sev_obj->prft.auto_run_en_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_QUA_NG_FLAG_322DH]               =      (((Uint32)(&(gSevDrv.sev_obj->prft.qua_ng_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_QUA_OK_FLAG_322EH]               =      (((Uint32)(&(gSevDrv.sev_obj->prft.qua_ok_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PRFT_IO_OUT_STS_322FH]                =      (((Uint32)(&(gSevDrv.sev_obj->prft.io_out_sts.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_PRE_FB_3230H]                 =      (((Uint32)(&(gSevDrv.sev_obj->cur.adc.pre_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ABS_POS_OFST_3231H]           =      (((Uint32)(&(gSevDrv.sev_obj->pos.seq.abs_pos_ofst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_RSV_MST_ENC_RT_3232H]             =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.mst_enc_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_SLV_ENC_RT_3233H]             =      (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.slv_enc_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_WORK_MODE_3234H]             =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.work_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_STOP_FLAG_3235H]             =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.stop_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_ACC_COOD_POS_RT_3236H]       =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.acc_cood_pos_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_EBAP_CTL_WORD_ALL_3237H]              =       (((Uint32)(&(gSevDrv.sev_obj->ebap.ctl_word.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_CTL_WORD_LST_ALL_3238H]          =       (((Uint32)(&(gSevDrv.sev_obj->ebap.ctl_word_lst.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_STS_WORD_ALL_3239H]              =       (((Uint32)(&(gSevDrv.sev_obj->ebap.sts_word.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_APP_STATE_323AH]                 =       (((Uint32)(&(gSevDrv.sev_obj->ebap.app_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_PCMD_REACH_FLAG_323BH]           =       (((Uint32)(&(gSevDrv.sev_obj->ebap.pcmd_reach_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_EBAP_TASK_MODE_OUT_323CH]             =       (((Uint32)(&(gSevDrv.sev_obj->ebap.task_mode_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_ACT_ON_OUT_323DH]                =       (((Uint32)(&(gSevDrv.sev_obj->ebap.act_on_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_POS_TARGET_323EH]                =       (((Uint32)(&(gSevDrv.sev_obj->ebap.pos_target))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_VEL_TARGET_323FH]                =       (((Uint32)(&(gSevDrv.sev_obj->ebap.vel_target))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_TQR_TARGET_3240H]                =       (((Uint32)(&(gSevDrv.sev_obj->ebap.tqr_target))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_EN_OPERA_FLAG_3241H]         =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.en_opera_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_EBAP_APM_WORK_STATE_3242H]            =       (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.work_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_APM_EN_MOTION_FLAG_3243H]        =       (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.en_motion_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_APM_PCMD_SET_TMP_3244H]          =       (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.pcmd_set_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_APM_PCMD_SET_RT_3245H]           =       (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.pcmd_set_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_APM_INIT_COOD_POS_CMD_3246H]     =       (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.init_cood_pos_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_APM_PCMD_SET_OUT_3247H]          =       (((Uint32)(&(gSevDrv.sev_obj->ebap.apm.pcmd_set_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_MFJ_HALL_ROT_STATE_RT_3248H]          =       (((Uint32)(&(gSevDrv.sev_obj->mfj.hall_rot_state_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_DPCMD_OUT_3249H]          =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_dpcmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_ACC_DPCMD_324AH]              =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.acc_dpcmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_CUR_UQR_ACC_324BH]                        =       (((Uint32)(&(gSevDrv.sev_obj->cur.uqr_acc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_SEQ_IQC_CMP_SPL_324CH]            =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.iqc_cmp_spl))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_POS_APIO_POS_LIM_REAL_IOI_MASK_324DH]     =       (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.pos_lim_real_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_POS_APIO_NEG_LIM_REAL_IOI_MASK_324EH]     =       (((Uint32)(&(gSevDrv.sev_obj->pos.apio.prm.neg_lim_real_ioi_mask))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_RSV_MST_MUTI_ENC_RT_324FH]        =       (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.mst_muti_enc_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_SLV_MUTI_ENC_RT_3250H]        =       (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.slv_muti_enc_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_MFJ_STALL_FLAG_3251H]                 =       (((Uint32)(&(gSevDrv.sev_obj->mfj.stall_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_PRO_WARN_CODE_SEC_ALL_3252H]      =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.warn_code_sec.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PRE_CMD_OUT_3253H]            =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pre_cmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_PML_FLAG_3254H]              =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.pml_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_PRE_TRAGET_3255H]                =       (((Uint32)(&(gSevDrv.sev_obj->ebap.pre_target))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_COMP_TQR_3256H]              =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.comp_tqr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_TQR_CMD_3257H]               =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.tqr_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_IQR_COMP_LEFT_3258H]         =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.iqr_comp_left))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_IQR_COMP_RIGHT_3259H]        =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.iqr_comp_right))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_VEL_IDF_PRBS_FLAG_ALL_325AH]          =       (((Uint32)(&(gSevDrv.sev_obj->vel.idf.prbs_flag.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_EXCI_STATE_325BH]             =       (((Uint32)(&(gSevDrv.sev_obj->vel.idf.exci_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_IDF_EXCI_SIG_OUT_325CH]           =       (((Uint32)(&(gSevDrv.sev_obj->vel.idf.exci_sig_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_USR_RETRA_FLAG_325DH]        =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.usr_retra_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_PRE_REACH_FLAG_325EH]        =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.pre_reach_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_FOB_IALP_EST_325FH]                   =       (((Uint32)(&(gSevDrv.sev_obj->fob.ialp_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_IBETA_EST_3260H]                  =       (((Uint32)(&(gSevDrv.sev_obj->fob.ibeta_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_IALP_FB_3261H]                    =       (((Uint32)(&(gSevDrv.sev_obj->fob.ialp_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_IBETA_FB_3262H]                   =       (((Uint32)(&(gSevDrv.sev_obj->fob.ibeta_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_IALP_ERR_3263H]                   =       (((Uint32)(&(gSevDrv.sev_obj->fob.ialp_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_IBETA_ERR_3264H]                  =       (((Uint32)(&(gSevDrv.sev_obj->fob.ibeta_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_FOB_IALP_S_3265H]                     =       (((Uint32)(&(gSevDrv.sev_obj->fob.ialp_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_IBETA_S_3266H]                    =       (((Uint32)(&(gSevDrv.sev_obj->fob.ibeta_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_UALP_EMF_3267H]                   =       (((Uint32)(&(gSevDrv.sev_obj->fob.ualp_emf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_UBETA_EMF_3268H]                  =       (((Uint32)(&(gSevDrv.sev_obj->fob.ubeta_emf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_UALP_3269H]                       =       (((Uint32)(&(gSevDrv.sev_obj->fob.ualp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_UBETA_326AH]                      =       (((Uint32)(&(gSevDrv.sev_obj->fob.ubeta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_FOB_THETA_326BH]                      =       (((Uint32)(&(gSevDrv.sev_obj->fob.theta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_POS_ELEC_EST_326CH]               =       (((Uint32)(&(gSevDrv.sev_obj->fob.pos_elec_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_ACC_POS_IN_326DH]                 =       (((Uint32)(&(gSevDrv.sev_obj->fob.acc_pos_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_DIFF_SPD_EST_326EH]               =       (((Uint32)(&(gSevDrv.sev_obj->fob.diff_spd_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_FOB_SPD_EST_326FH]                    =       (((Uint32)(&(gSevDrv.sev_obj->fob.spd_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_SEQ_SELES_RUN_STATE_3270H]        =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.seles_run_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_POS_ELEC_TMP_3271H]           =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pos_elec_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_POS_APIO_POMPF_FINISH_FLAG_3272H]     =       (((Uint32)(&(gSevDrv.sev_obj->pos.apio.pompf_finish_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_PRO_STALL_CNT_3273H]              =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.stall_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_CUR_PRO_PRM_BK_PERIOD_NUM_3274H]      =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.bk_period_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_PRM_BK_RES_PRO_NUM_3275H]     =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.prm.bk_res_pro_num))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_BK_CNT_3276H]                 =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.bk_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_BK_CNT_START_FALG_3277H]      =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.bk_cnt_start_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//-------------------------------------------------------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_CUR_FWK_IQR_MAX_OUT_3278H]            =       (((Uint32)(&(gSevDrv.sev_obj->cur.fwk.iqr_max_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_IMCPS_IACT_3279H]                     =       (((Uint32)(&(gSevDrv.sev_obj->imcps.iact))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_IERRF_327AH]                    =       (((Uint32)(&(gSevDrv.sev_obj->imcps.ierrf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_IERRV_327BH]                    =       (((Uint32)(&(gSevDrv.sev_obj->imcps.ierrv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_FO_S_327CH]                     =       (((Uint32)(&(gSevDrv.sev_obj->imcps.fo_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_FI_S_327DH]                     =       (((Uint32)(&(gSevDrv.sev_obj->imcps.fi_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_VO_S_327EH]                     =       (((Uint32)(&(gSevDrv.sev_obj->imcps.vo_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_VI_S_327FH]                     =       (((Uint32)(&(gSevDrv.sev_obj->imcps.vi_s))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_IMCPS_VEL_CP_3280H]                   =       (((Uint32)(&(gSevDrv.sev_obj->imcps.vel_cp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_DVRMP_CP_3281H]                 =       (((Uint32)(&(gSevDrv.sev_obj->imcps.dvrmp_cp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMCPS_VOLT_CP_3282H]                  =       (((Uint32)(&(gSevDrv.sev_obj->imcps.volt_cp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_FRE_OUT_3283H]                    =       (((Uint32)(&(gSevDrv.sev_obj->cur.fre_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_IACT_VF_3284H]                    =       (((Uint32)(&(gSevDrv.sev_obj->cur.iact_vf))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_SEQ_IMC_MODE_TMP_3285H]           =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.imc_mode_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_IMC_MODE_3286H]               =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.imc_mode))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_SEQ_USR_CTL_WORD_ALL_3287H]       =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.usr_ctl_word.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_USR_CTL_WORD_LST_ALL_3288H]   =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.usr_ctl_word_lst.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_USR_STS_WORD_ALL_3289H]       =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.usr_sts_word.all))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_VCMD_OUT_328AH]               =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.vcmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_HOLD_PRE_POS_328BH]          =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.hold_pre_pos))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_FORCE_HOLD_CNT2_328CH]       =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.force_hold_cnt2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_DPML_FLAG_328DH]             =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.dpml_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_MPD_PRM_IMMI_L0_328EH]                =       (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.L0))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_PRM_IMMI_LM_328FH]                =       (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.Lm))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_PRM_IMMI_RS_3290H]                =       (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.Rs))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_PRM_IMMI_RR_3291H]                =       (((Uint32)(&(gSevDrv.sev_obj->mpd.prm.immi.Rr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_MPD_IMMI_L0_DEC_STATE_3292H]          =       (((Uint32)(&(gSevDrv.sev_obj->mpd.l0_im_dec_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IMMI_RS_DEC_STATE_3293H]          =       (((Uint32)(&(gSevDrv.sev_obj->mpd.rs_im_dec_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IMMI_LM_RR_DEC_STATE_3294H]       =       (((Uint32)(&(gSevDrv.sev_obj->mpd.lm_rr_im_dec_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_MPD_IMMI_IA_MAX_VALUE_3295H]          =       (((Uint32)(&(gSevDrv.sev_obj->mpd.ia_max_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IMMI_IA_MIN_VALUE_3296H]          =       (((Uint32)(&(gSevDrv.sev_obj->mpd.ia_min_value))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_MPD_IMMI_COS_THETA_RT_3297H]          =       (((Uint32)(&(gSevDrv.sev_obj->mpd.cos_theta_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IMMI_SIN_THETA_RT_3298H]          =       (((Uint32)(&(gSevDrv.sev_obj->mpd.sin_theta_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IMMI_Z_RE_LM_RR_3299H]            =       (((Uint32)(&(gSevDrv.sev_obj->mpd.z_re_lm_rr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MPD_IMMI_Z_IM_LM_RR_329AH]            =       (((Uint32)(&(gSevDrv.sev_obj->mpd.z_im_lm_rr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_IMFOB_UALP_329BH]                     =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ualp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_UBETA_329CH]                    =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ubeta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_IALP_329DH]                     =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ialp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_IBETA_329EH]                    =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ibeta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_ISM_329FH]                      =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ism))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_IMFOB_POS_ELEC_EST_32A0H]             =       (((Uint32)(&(gSevDrv.sev_obj->imfob.pos_elec_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_DIFF_WE_32A1H]                  =       (((Uint32)(&(gSevDrv.sev_obj->imfob.diff_we))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_WS_EST_32A2H]                   =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ws_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_SPD_EST_32A3H]                  =       (((Uint32)(&(gSevDrv.sev_obj->imfob.spd_est))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_IMFOB_ALP_TMP_32A4H]                  =       (((Uint32)(&(gSevDrv.sev_obj->imfob.alp_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_BETA_TMP_32A5H]                 =       (((Uint32)(&(gSevDrv.sev_obj->imfob.beta_tmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_PHIR_ALP_I_32A6H]               =       (((Uint32)(&(gSevDrv.sev_obj->imfob.phir_alp_i))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_PHIR_BETA_I_32A7H]              =       (((Uint32)(&(gSevDrv.sev_obj->imfob.phir_beta_i))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_PHIR_ALP_U_32A8H]               =       (((Uint32)(&(gSevDrv.sev_obj->imfob.phir_alp_u))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_PHIR_BETA_U_32A9H]              =       (((Uint32)(&(gSevDrv.sev_obj->imfob.phir_beta_u))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_IMFOB_MO_S_ALP_32AAH]                 =       (((Uint32)(&(gSevDrv.sev_obj->imfob.mo_s_alp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_MO_S_BETA_32ABH]                =       (((Uint32)(&(gSevDrv.sev_obj->imfob.mo_s_beta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_UCMP_ALP_32ACH]                 =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ucmp_alp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_UCMP_BETA_32ADH]                =       (((Uint32)(&(gSevDrv.sev_obj->imfob.ucmp_beta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_DU_ALP_32AEH]                   =       (((Uint32)(&(gSevDrv.sev_obj->imfob.du_alp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_DU_BETA_32AFH]                  =       (((Uint32)(&(gSevDrv.sev_obj->imfob.du_beta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_IMFOB_ACC_PHIR_ALP_32B0H]             =       (((Uint32)(&(gSevDrv.sev_obj->imfob.acc_phir_alp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_IMFOB_ACC_PHIR_BETA_32B1H]            =       (((Uint32)(&(gSevDrv.sev_obj->imfob.acc_phir_beta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_SEQ_EAP_PROF_BYPAS_FLAG_32B2H]    =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.eap_prof_bypas_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_DOB_ZERO_SPD_CNT_32B3H]               =       (((Uint32)(&(gSevDrv.sev_obj->dob.zero_spd_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_HOME_FAIL_CNT_32B4H]              =       (((Uint32)(&(gSevDrv.sev_obj->mfj.home_fail_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_PRO_SPO_HOLD_CNT_32B5H]           =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.spo_hold_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_APIO_HOMED_DELAY_CNT_32B6H]       =       (((Uint32)(&(gSevDrv.sev_obj->pos.apio.homed_delay_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_PRO_PRE_MAX_RECOD_32B7H]          =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.pre_max_recod))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_MFJ_DFPE_32B8H]                       =       (((Uint32)(&(gSevDrv.sev_obj->mfj.dfpe))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_FPERR_32B9H]                      =       (((Uint32)(&(gSevDrv.sev_obj->mfj.fperr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_MFJ_DFPE_O_32BAH]                     =       (((Uint32)(&(gSevDrv.sev_obj->mfj.dfpe_o))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_PFPE_O_32BBH]                     =       (((Uint32)(&(gSevDrv.sev_obj->mfj.pfpe_o))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_IFPE_O_32BCH]                     =       (((Uint32)(&(gSevDrv.sev_obj->mfj.ifpe_o))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_POS_SEQ_SOFT_NEG_LIM_FLAG_32BDH]      =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.soft_neg_lim_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_CTLP_SW_FLAG_32BEH]           =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.ctlp_sw_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_PRO_PRE_MIN_RECOD_32BFH]          =       (((Uint32)(&(gSevDrv.sev_obj->cur.pro.pre_min_recod))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_PREC_PD_X_32C0H]                      =        (((Uint32)(&(gSevDrv.sev_obj->prec.pd_x))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_PRE_ERR_LST_32C1H]               =        (((Uint32)(&(gSevDrv.sev_obj->prec.pre_err_lst))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_DPRE_ERR_32C2H]                  =        (((Uint32)(&(gSevDrv.sev_obj->prec.dpre_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_CTL_DPERR_32C3H]                  =        (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.dperr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_DPE_SPDR_32C4H]               =        (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.dpe_spdr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_ITG_SPDR_32C5H]               =        (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.itg_spdr))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_XWKDP_32C6H]                  =        (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.xwkdp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_CTL_XWKIP_32C7H]                  =        (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.xwkip))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_VEL_CTL_IQR_ABS_32C8H]                =        (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.iqr_abs))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_PRO_IRT_MFC_32C9H]                =        (((Uint32)(&(gSevDrv.sev_obj->cur.pro.irt_mfc))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_MCFB_STATE_32CAH]             =        (((Uint32)(&(gSevDrv.sev_obj->cur.pro.mcfb_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_CUR_FOLDBK_FLAG_32CBH]        =        (((Uint32)(&(gSevDrv.sev_obj->cur.pro.cur_foldbk_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_PRO_IRT_FOLDBK_LIM_32CCH]         =        (((Uint32)(&(gSevDrv.sev_obj->cur.pro.irt_foldbk_lim))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_APIO_VDAC_IN_32CDH]               =        (((Uint32)(&(gSevDrv.sev_obj->pos.apio.vdac_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_VDAC_OUT_32CEH]              =        (((Uint32)(&(gSevDrv.sev_obj->pos.apio.vdac_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET_INIT_32CFH]       =        (((Uint32)(&(gSevDrv.sev_obj->mfj.prm.home_pos_offset_init))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_RSV_PRM_ERR_COMP_OFST_INIT_32D0H]     =        (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.prm.err_comp_ofst_init))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_VEL_IDF_SQUARE_WAVE_STATE_32D1H]      =        (((Uint32)(&(gSevDrv.sev_obj->vel.idf.square_wave_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB4_32D2H]            =       (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.acc_enc_fb4))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_TASK_VAR_IQR_DOB_32D3H]                       =       (((Uint32)(&(gSevDrv.sev_task->iqr_dob))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_PRE_HOLD_FLAG_32D4H]         =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.pre_hold_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_APIO_VADC_IN2_32D5H]              =       (((Uint32)(&(gSevDrv.sev_obj->pos.apio.vadc_in2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_APIO_VADC_OUT2_32D6H]             =       (((Uint32)(&(gSevDrv.sev_obj->pos.apio.vadc_out2))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_HW_ENV_IN_32D7H]            =       (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_hw_env_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_ADC_T_HW_ENV_32D8H]               =       (((Uint32)(&(gSevDrv.sev_obj->cur.adc.t_hw_env))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_SEQ_IDR_COMP_RT_32D9H]            =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.idr_comp_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCTL_CMP_STATE_32DAH]         =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pctl_cmp_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_SEQ_PCTL_OUT_32DBH]               =       (((Uint32)(&(gSevDrv.sev_obj->pos.seq.pctl_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_CUR_TBL_OFST_RT_32DCH]                    =       (((Uint32)(&(gSevDrv.sev_obj->cur.tbl_ofst_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_SIN_OFST_RT_32DDH]                    =       (((Uint32)(&(gSevDrv.sev_obj->cur.sin_ofst_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_SIN2_OFST_RT_32DEH]                   =       (((Uint32)(&(gSevDrv.sev_obj->cur.sin2_ofst_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_CUR_OFST_SW_CNT_32DFH]                    =       (((Uint32)(&(gSevDrv.sev_obj->cur.ofst_sw_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_CUR_POS_NEG_FLAG_32E0H]                   =       (((Uint32)(&(gSevDrv.sev_obj->cur.pos_neg_flag))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_RSV_SLV_MOT_SPD_32E1H]            =       (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.slv_mot_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_GTRY_MST_SPD_32E2H]               =       (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.mst_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_POS_GTRY_SLV_SPD_32E3H]               =       (((Uint32)(&(gSevDrv.sev_obj->pos.gtry.slv_spd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_PREC_PRE_ERR_RT_32E4H]                =       (((Uint32)(&(gSevDrv.sev_obj->prec.pre_err_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_KG_CMD_32E5H]                    =       (((Uint32)(&(gSevDrv.sev_obj->prec.kg_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_KG_RT_32E6H]                     =       (((Uint32)(&(gSevDrv.sev_obj->prec.kg_rt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_PREC_KG_DETA_32E7H]                   =       (((Uint32)(&(gSevDrv.sev_obj->prec.kg_deta))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_CUR_RSV_FST_SEC_ENC_ERR_32E8H]        =       (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.fst_sec_enc_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB5_32E9H]            =       (((Uint32)(&(gSevDrv.sev_obj->cur.rsv.acc_enc_fb5))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_MFJ_FAJ_QUATY_32EAH]                  =       (((Uint32)(&(gSevDrv.sev_obj->mfj.faj_quaty))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_VEL_CTL_KV_CMD_32EBH]                 =       (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.kv_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_KI_CMD_32ECH]                 =       (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.ki_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_KV_32EDH]                     =       (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.kv))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_VEL_CTL_KI_32EEH]                     =       (((Uint32)(&(gSevDrv.sev_obj->vel.ctl.prm.ki))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_POS_CTL_KP_32EFH]                     =       (((Uint32)(&(gSevDrv.sev_obj->pos.ctl.prm.kp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_SAFE_ALM_CODE_ALL_32F0H]              =       (((Uint32)(&(gSevDrv.sev_obj->safe.safe_alm_code))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_FUNC_STATE_32F1H]                =       (((Uint32)(&(gSevDrv.sev_obj->safe.safe_func_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_SAFE_STO_STATE_32F2H]                 =       (((Uint32)(&(gSevDrv.sev_obj->safe.sto_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SS1_STATE_32F3H]                 =       (((Uint32)(&(gSevDrv.sev_obj->safe.ss1_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SS2_STATE_32F4H]                 =       (((Uint32)(&(gSevDrv.sev_obj->safe.ss2_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SOS_STATE_32F5H]                 =       (((Uint32)(&(gSevDrv.sev_obj->safe.sos_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SLS_STATE_32F6H]                 =       (((Uint32)(&(gSevDrv.sev_obj->safe.sls_state))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//---------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_SAFE_STO_CMD_32F7H]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.sto_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SS1_CMD_32F8H]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.ss1_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SS2_CMD_32F9H]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.ss2_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SLS_CMD_32FAH]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.sls_cmd))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_SAFE_STO_STS_32FBH]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.sto_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SS1_STS_32FCH]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.ss1_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SS2_STS_32FDH]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.ss2_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SOS_STS_32FEH]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.sos_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SLS_STS_32FFH]                   =       (((Uint32)(&(gSevDrv.sev_obj->safe.sls_sts))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_SAFE_CNT_3300H]                       =       (((Uint32)(&(gSevDrv.sev_obj->safe.cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_DELAY_CNT_3301H]                 =       (((Uint32)(&(gSevDrv.sev_obj->safe.delay_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_HOLD_CNT_3302H]                  =       (((Uint32)(&(gSevDrv.sev_obj->safe.hold_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SLS3_CNT_3303H]                  =       (((Uint32)(&(gSevDrv.sev_obj->safe.sls3_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SLS4_CNT_3304H]                  =       (((Uint32)(&(gSevDrv.sev_obj->safe.sls4_cnt))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//--------------------------------------------------------------------------------------------------------
    m_tbl[SEV_OBJ_VAR_SAFE_TASK_CMD_IN_3305H]               =       (((Uint32)(&(gSevDrv.sev_obj->safe.task_cmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_TASK_CMD_OUT_3306H]              =       (((Uint32)(&(gSevDrv.sev_obj->safe.task_cmd_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_ACT_ON_IN_3307H]                 =       (((Uint32)(&(gSevDrv.sev_obj->safe.act_on_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_ACT_ON_OUT_3308H]                =       (((Uint32)(&(gSevDrv.sev_obj->safe.act_on_out))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);

    m_tbl[SEV_OBJ_VAR_SAFE_SOS_POS_ERR_3309H]               =       (((Uint32)(&(gSevDrv.sev_obj->safe.sos_pos_err))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_SOS_POS_FB_330AH]                =       (((Uint32)(&(gSevDrv.sev_obj->safe.sos_pos_fb))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_SAFE_CMD_IN_330BH]                    =       (((Uint32)(&(gSevDrv.sev_obj->safe.cmd_in))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_PRE_OBS_330CH]               =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.pre_obs))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
    m_tbl[SEV_OBJ_VAR_EBAP_FPC_PRE_OBS_CMP_330DH]           =       (((Uint32)(&(gSevDrv.sev_obj->ebap.fpc.pre_obs_cmp))) & 0xffffffff) - ((Uint32)(&gSevDrv) & 0xffffffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


