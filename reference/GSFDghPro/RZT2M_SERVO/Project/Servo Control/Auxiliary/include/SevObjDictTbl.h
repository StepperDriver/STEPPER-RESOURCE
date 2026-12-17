//////////////////////////////////////////////////////////////////////////////////////////
//	summary				:	Servo system object dictionary define   					//
//	file				:	SevObjDictTbl.h 											//
//	Description			:	use for SERVO system dictionary define              		//
//	lib					:	none														//
//																						//
//======================================================================================//
//		programmer:		|	date:		|	Corporation:	|		copyright(C):		//
//--------------------------------------------------------------------------------------//
//		liu.g(1487)		|	2019/05/28	|	googoltech		|		2020 - 2030			//
//--------------------------------------------------------------------------------------//
//////////////////////////////////////////////////////////////////////////////////////////

#ifndef __SEVOBJDICTTBL_H__
#define __SEVOBJDICTTBL_H__

//#########################################################################################################
// servo parameter macro enum define
//#########################################################################################################
typedef enum
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// pmsm parameter macro define
    SEV_OBJ_CUR_MOT_IRAT_2000H                      =     0,
    SEV_OBJ_CUR_MOT_IMAX_2001H                      =     1,
    SEV_OBJ_CUR_MOT_SCT_2002H                       =     2,
    SEV_OBJ_CUR_MOT_SRAT_2003H                      =     3,
    SEV_OBJ_CUR_MOT_NOS_2004H                       =     4,
    SEV_OBJ_CUR_MOT_TQR_2005H                       =     5,
    SEV_OBJ_CUR_MOT_PPN_2006H                       =     6,
    SEV_OBJ_CUR_MOT_VMAX_2007H                      =     7,
    SEV_OBJ_CUR_MOT_PHIM_2008H                      =     8,
    SEV_OBJ_CUR_MOT_LDM_2009H                       =     9,
    SEV_OBJ_CUR_MOT_LQM_200AH                       =     10,
    SEV_OBJ_CUR_MOT_RM_200BH                        =     11,
    SEV_OBJ_CUR_MOT_JM_200CH                        =     12,
    SEV_OBJ_CUR_MOT_JRAT_200DH                      =     13,
    SEV_OBJ_CUR_MOT_FM_200EH                        =     14,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRM_MASK_FLAG_200FH                 =     15,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_ADC_PRM_KIA_2010H                   =     16,
    SEV_OBJ_CUR_ADC_PRM_KIB_2011H                   =     17,
    SEV_OBJ_CUR_ADC_PRM_KIC_2012H                   =     18,
    SEV_OBJ_CUR_ADC_PRM_IA_OFST_2013H               =     19,
    SEV_OBJ_CUR_ADC_PRM_IB_OFST_2014H               =     20,
    SEV_OBJ_CUR_ADC_PRM_IC_OFST_2015H               =     21,
    SEV_OBJ_CUR_ADC_PRM_ISAMP_PHA_SEL_2016H         =     22,
    SEV_OBJ_CUR_ADC_PRM_KVDC_2017H                  =     23,
    SEV_OBJ_CUR_ADC_PRM_KV_UV_2018H                 =     24,
    SEV_OBJ_CUR_ADC_PRM_KV_VW_2019H                 =     25,
    SEV_OBJ_CUR_ADC_PRM_VDC_OFST_201AH              =     26,
    SEV_OBJ_CUR_ADC_PRM_VUV_OFST_201BH              =     27,
    SEV_OBJ_CUR_ADC_PRM_VVW_OFST_201CH              =     28,
    SEV_OBJ_CUR_ADC_PRM_KPRE_201DH                  =     29,
    SEV_OBJ_CUR_ADC_PRM_PRE_OFST_201EH              =     30,
    SEV_OBJ_CUR_ADC_PRM_KLPF_PRE_FB_201FH           =     31,
    SEV_OBJ_CUR_ADC_PRM_KT_RTF_2020H                =     32,
    SEV_OBJ_CUR_ADC_PRM_KT_IGBT_2021H               =     33,
    SEV_OBJ_CUR_ADC_PRM_T_RTF_OFST_2022H            =     34,
    SEV_OBJ_CUR_ADC_PRM_T_IGBT_OFST_2023H           =     35,
    SEV_OBJ_CUR_ADC_PRM_KT_MOT_2024H                =     36,
    SEV_OBJ_CUR_ADC_PRM_T_MOT_OFST_2025H            =     37,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_RSV_PRM_CODER_TYP_2026H             =     38,
    SEV_OBJ_CUR_RSV_PRM_MASK_FLAG_ALL_2027H         =     39,
    SEV_OBJ_CUR_RSV_PRM_SEQ_DIR_2028H               =     40,
    SEV_OBJ_CUR_RSV_PRM_ACC_NUM_2029H               =     41,
    SEV_OBJ_CUR_RSV_PRM_KLPF_SPD_FB_202AH           =     42,
    SEV_OBJ_CUR_RSV_PRM_POS_OFST_202BH              =     43,
    SEV_OBJ_CUR_RSV_PRM_LINE_NUM_202CH              =     44,
    SEV_OBJ_CUR_RSV_PRM_RLINE_NUM_202DH             =     45,
    SEV_OBJ_CUR_RSV_PRM_ABS_TYPE_ALL_202EH          =     46,
    SEV_OBJ_CUR_RSV_PRM_FAIL_LIM_NUM_202FH          =     47,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_DRV_PRM_MAX_DUTY_2030H              =     48,
    SEV_OBJ_CUR_DRV_PRM_FRQ_2031H                   =     49,
    SEV_OBJ_CUR_DRV_PRM_OC_DUTY_2032H               =     50,
    SEV_OBJ_CUR_DRV_PRM_READY_TIMES_2033H           =     51,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_ALL_2034H     =     52,
    SEV_OBJ_CUR_PRO_PRM_TS_2035H                    =     53,
    SEV_OBJ_CUR_PRO_PRM_OC_TF_2036H                 =     54,
    SEV_OBJ_CUR_PRO_PRM_OL_TF_2037H                 =     55,
    SEV_OBJ_CUR_PRO_PRM_KG_OC_2038H                 =     56,
    SEV_OBJ_CUR_PRO_PRM_KG_OL_2039H                 =     57,
    SEV_OBJ_CUR_PRO_PRM_K_LPF_VDC_203AH             =     58,
    SEV_OBJ_CUR_PRO_PRM_VDC_ULIM_203BH              =     59,
    SEV_OBJ_CUR_PRO_PRM_VDC_LLIM_203CH              =     60,
    SEV_OBJ_CUR_PRO_PRM_BK_ULIM_203DH               =     61,
    SEV_OBJ_CUR_PRO_PRM_BK_LLIM_203EH               =     62,
    SEV_OBJ_CUR_PRO_PRM_RTF_TP_LIM_203FH            =     63,
    SEV_OBJ_CUR_PRO_PRM_IGBT_TP_LIM_2040H           =     64,
    SEV_OBJ_CUR_PRO_PRM_K_LPF_OT_2041H              =     65,
    SEV_OBJ_CUR_PRO_PRM_FANT_ULIM_2042H             =     66,
    SEV_OBJ_CUR_PRO_PRM_FANT_LLIM_2043H             =     67,
    SEV_OBJ_CUR_PRO_PRM_K_LPF_SPD_2044H             =     68,
    SEV_OBJ_CUR_PRO_PRM_PRE_ULIM_2045H              =     69,
    SEV_OBJ_CUR_PRO_PRM_PEAK_CURR_LIM_2046H         =     70,
    SEV_OBJ_CUR_PRO_PRM_BRAKE_EN_2047H              =     71,
    SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_ULIM_2048H       =     72,
    SEV_OBJ_CUR_PRO_PRM_SINC_IPEAK_LLIM_2049H       =     73,
    SEV_OBJ_CUR_PRO_PRM_MOT_TP_LIM_204AH            =     74,
    SEV_OBJ_CUR_PRO_PRM_MPLB_IERR_LIM_204BH         =     75,
    SEV_OBJ_CUR_PRO_PRM_MPLB_SPD_LIM_204CH          =     76,
    SEV_OBJ_CUR_PRO_PRM_K_LPF_MPLB_204DH            =     77,
    SEV_OBJ_CUR_PRO_PRM_POS_ERR_LIM_204EH           =     78,
    SEV_OBJ_CUR_PRO_PRM_STO_DELAY_TIM_204FH         =     79,
    SEV_OBJ_CUR_PRO_PRM_PHA_IN_BK_LIM_2050H         =     80,
    SEV_OBJ_CUR_PRO_PRM_SELF_CHECK_TIM_2051H        =     81,
    SEV_OBJ_CUR_PRO_PRM_UV_DELAY_TIM_2052H          =     82,
    SEV_OBJ_CUR_PRO_PRM_I_RATE_RETRA_2053H          =     83,
    SEV_OBJ_CUR_PRO_PRM_I_HOLD_TIM_2054H            =     84,
    SEV_OBJ_CUR_PRO_PRM_K_LPF_RETRA_2055H           =     85,
    SEV_OBJ_CUR_PRO_PRM_SPD_ERR_LIM_2056H           =     86,
    SEV_OBJ_CUR_PRO_PRM_SPD_ERR_WIN_TIM_2057H       =     87,
    SEV_OBJ_CUR_PRO_PRM_POS_ERR_WIN_TIM_2058H       =     88,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PWR_PRM_K_LPF_VBUS_2059H            =     89,
    SEV_OBJ_CUR_PWR_PRM_K2_LPF_VBUS_205AH           =     90,
    SEV_OBJ_CUR_PWR_PRM_DV_LIM_205BH                =     91,
    SEV_OBJ_CUR_PWR_PRM_SOFT_ON_THD_205CH           =     92,
    SEV_OBJ_CUR_PWR_PRM_SOFT_OFF_THD_205DH          =     93,
    SEV_OBJ_CUR_PWR_PRM_MASK_FLAG_ALL_205EH         =     94,
    SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_WAIT_TIM_205FH     =     95,
    SEV_OBJ_CUR_PWR_PRM_DYN_BRAK_HOLD_TIM_2060H     =     96,
    SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_DELAY_TIM_2061H    =     97,
    SEV_OBJ_CUR_PWR_PRM_OUT_BRAK_WAIT_TIM_2062H     =     98,
    SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_HOLD_TIM_2063H    =     99,
    SEV_OBJ_CUR_PWR_PRM_DYN_BRAKE_LAG_TIM_2064H     =     100,
    SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_LAG_TIM_2065H     =     101,
    SEV_OBJ_CUR_PWR_PRM_OUT_BRAKE_SPD_LIM_2066H     =     102,
    SEV_OBJ_CUR_PWR_PRM_DB_CURR_LIM_2067H           =     103,
    SEV_OBJ_CUR_PWR_PRM_FNC_2068H                   =     104,
    SEV_OBJ_CUR_PWR_PRM_TIC_2069H                   =     105,
    SEV_OBJ_CUR_PWR_PRM_CO_ULIM_206AH               =     106,
    SEV_OBJ_CUR_PWR_PRM_CI_ULIM_206BH               =     107,
    SEV_OBJ_CUR_PWR_PRM_VBUS_DETEC_TIM_206CH        =     108,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_LPF_PRM_MASK_FLAG_ALL_206DH         =     109,
    SEV_OBJ_CUR_LPF_PRM_TFD_206EH                   =     110,
    SEV_OBJ_CUR_LPF_PRM_TFQ_206FH                   =     111,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_CTL_PRM_TID_2070H                   =     112,
    SEV_OBJ_CUR_CTL_PRM_TIQ_2071H                   =     113,
    SEV_OBJ_CUR_CTL_PRM_FND_2072H                   =     114,
    SEV_OBJ_CUR_CTL_PRM_FNQ_2073H                   =     115,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_OVM_PRM_MAX_DUTY_2074H              =     116,
    SEV_OBJ_CUR_OVM_PRM_SPWM_ULIM_2075H             =     117,
    SEV_OBJ_CUR_OVM_PRM_SPWM_LLIM_2076H             =     118,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_DCOP_PRM_CUR_SEL_2077H              =     119,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_DTCP_PRM_IP_SW_2078H                =     120,
    SEV_OBJ_CUR_DTCP_PRM_IP_TRA_2079H               =     121,
    SEV_OBJ_CUR_DTCP_PRM_K_ONDV_207AH               =     122,
    SEV_OBJ_CUR_DTCP_PRM_DT_ULIM_207BH              =     123,
    SEV_OBJ_CUR_DTCP_PRM_DT_LLIM_207CH              =     124,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_FWK_PRM_KP_207DH                    =     125,
    SEV_OBJ_CUR_FWK_PRM_KI_207EH                    =     126,
    SEV_OBJ_CUR_FWK_PRM_FWO_ULIM_207FH              =     127,
    SEV_OBJ_CUR_FWK_PRM_FWO_LLIM_2080H              =     128,
    SEV_OBJ_CUR_FWK_PRM_K_LPF_UDQ_2081H             =     129,
    SEV_OBJ_CUR_FWK_PRM_V_SAT_2082H                 =     130,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_VRF_PRM_UN_SEL_2083H                =     131,
    SEV_OBJ_VEL_VRF_PRM_MASK_FLAG_ALL_2084H         =     132,
    SEV_OBJ_VEL_VRF_PRM_TS_2085H                    =     133,
    SEV_OBJ_VEL_VRF_PRM_TF_RMP_2086H                =     134,

    SEV_OBJ_VEL_VRF_PRM_PRMF_0_FIT_SEL_2087H        =     135,
    SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN1_2088H            =     136,
    SEV_OBJ_VEL_VRF_PRM_PRMF_0_TF1_2089H            =     137,
    SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN2_208AH            =     138,
    SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX2_208BH            =     139,
    SEV_OBJ_VEL_VRF_PRM_PRMF_0_FN_NCH_208CH         =     140,
    SEV_OBJ_VEL_VRF_PRM_PRMF_0_QX_NCH_208DH         =     141,
    SEV_OBJ_VEL_VRF_PRM_PRMF_0_KN_NCH_208EH         =     142,

    SEV_OBJ_VEL_VRF_PRM_PRMF_1_FIT_SEL_208FH        =     143,
    SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN1_2090H            =     144,
    SEV_OBJ_VEL_VRF_PRM_PRMF_1_TF1_2091H            =     145,
    SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN2_2092H            =     146,
    SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX2_2093H            =     147,
    SEV_OBJ_VEL_VRF_PRM_PRMF_1_FN_NCH_2094H         =     148,
    SEV_OBJ_VEL_VRF_PRM_PRMF_1_QX_NCH_2095H         =     149,
    SEV_OBJ_VEL_VRF_PRM_PRMF_1_KN_NCH_2096H         =     150,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_CTL_PRM_KVI_SEL_2097H               =     151,
    SEV_OBJ_VEL_CTL_PRM_FN_FST_2098H                =     152,
    SEV_OBJ_VEL_CTL_PRM_TI_FST_2099H                =     153,
    SEV_OBJ_VEL_CTL_PRM_FN_SEC_209AH                =     154,
    SEV_OBJ_VEL_CTL_PRM_TI_SEC_209BH                =     155,
    SEV_OBJ_VEL_CTL_PRM_TS_209CH                    =     156,
    SEV_OBJ_VEL_CTL_PRM_ABS_RAT_209DH               =     157,
    SEV_OBJ_VEL_CTL_PRM_POS_RAT_209EH               =     158,
    SEV_OBJ_VEL_CTL_PRM_NEG_RAT_209FH               =     159,
    SEV_OBJ_VEL_CTL_PRM_KVI_SW_EN_20A0H             =     160,
    SEV_OBJ_VEL_CTL_PRM_KVI_SW_TIM_20A1H            =     161,
    SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_ULIM_20A2H       =     162,
    SEV_OBJ_VEL_CTL_PRM_KVI_SW_SPD_LLIM_20A3H       =     163,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_TRF_PRM_UN_SEL_20A4H                =     164,
    SEV_OBJ_VEL_TRF_PRM_TS_20A5H                    =     165,

    SEV_OBJ_VEL_TRF_PRM_PRMF_0_FIT_SEL_20A6H        =     166,
    SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN1_20A7H            =     167,
    SEV_OBJ_VEL_TRF_PRM_PRMF_0_TF1_20A8H            =     168,
    SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN2_20A9H            =     169,
    SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX2_20AAH            =     170,
    SEV_OBJ_VEL_TRF_PRM_PRMF_0_FN_NCH_20ABH         =     171,
    SEV_OBJ_VEL_TRF_PRM_PRMF_0_QX_NCH_20ACH         =     172,
    SEV_OBJ_VEL_TRF_PRM_PRMF_0_KN_NCH_20ADH         =     173,

    SEV_OBJ_VEL_TRF_PRM_PRMF_1_FIT_SEL_20AEH        =     174,
    SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN1_20AFH            =     175,
    SEV_OBJ_VEL_TRF_PRM_PRMF_1_TF1_20B0H            =     176,
    SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN2_20B1H            =     177,
    SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX2_20B2H            =     178,
    SEV_OBJ_VEL_TRF_PRM_PRMF_1_FN_NCH_20B3H         =     179,
    SEV_OBJ_VEL_TRF_PRM_PRMF_1_QX_NCH_20B4H         =     180,
    SEV_OBJ_VEL_TRF_PRM_PRMF_1_KN_NCH_20B5H         =     181,

    SEV_OBJ_VEL_TRF_PRM_PRMF_2_FIT_SEL_20B6H        =     182,
    SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN1_20B7H            =     183,
    SEV_OBJ_VEL_TRF_PRM_PRMF_2_TF1_20B8H            =     184,
    SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN2_20B9H            =     185,
    SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX2_20BAH            =     186,
    SEV_OBJ_VEL_TRF_PRM_PRMF_2_FN_NCH_20BBH         =     187,
    SEV_OBJ_VEL_TRF_PRM_PRMF_2_QX_NCH_20BCH         =     188,
    SEV_OBJ_VEL_TRF_PRM_PRMF_2_KN_NCH_20BDH         =     189,

    SEV_OBJ_VEL_TRF_PRM_PRMF_3_FIT_SEL_20BEH        =     190,
    SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN1_20BFH            =     191,
    SEV_OBJ_VEL_TRF_PRM_PRMF_3_TF1_20C0H            =     192,
    SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN2_20C1H            =     193,
    SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX2_20C2H            =     194,
    SEV_OBJ_VEL_TRF_PRM_PRMF_3_FN_NCH_20C3H         =     195,
    SEV_OBJ_VEL_TRF_PRM_PRMF_3_QX_NCH_20C4H         =     196,
    SEV_OBJ_VEL_TRF_PRM_PRMF_3_KN_NCH_20C5H         =     197,

    SEV_OBJ_VEL_TRF_PRM_PRMF_4_FIT_SEL_20C6H        =     198,
    SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN1_20C7H            =     199,
    SEV_OBJ_VEL_TRF_PRM_PRMF_4_TF1_20C8H            =     200,
    SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN2_20C9H            =     201,
    SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX2_20CAH            =     202,
    SEV_OBJ_VEL_TRF_PRM_PRMF_4_FN_NCH_20CBH         =     203,
    SEV_OBJ_VEL_TRF_PRM_PRMF_4_QX_NCH_20CCH         =     204,
    SEV_OBJ_VEL_TRF_PRM_PRMF_4_KN_NCH_20CDH         =     205,

    SEV_OBJ_VEL_TRF_PRM_PRMF_5_FIT_SEL_20CEH        =     206,
    SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN1_20CFH            =     207,
    SEV_OBJ_VEL_TRF_PRM_PRMF_5_TF1_20D0H            =     208,
    SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN2_20D1H            =     209,
    SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX2_20D2H            =     210,
    SEV_OBJ_VEL_TRF_PRM_PRMF_5_FN_NCH_20D3H         =     211,
    SEV_OBJ_VEL_TRF_PRM_PRMF_5_QX_NCH_20D4H         =     212,
    SEV_OBJ_VEL_TRF_PRM_PRMF_5_KN_NCH_20D5H         =     213,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_NLC_PRM_FGD_20D6H                   =     214,
    SEV_OBJ_VEL_NLC_PRM_FGN_20D7H                   =     215,
    SEV_OBJ_VEL_NLC_PRM_FGP_20D8H                   =     216,
    SEV_OBJ_VEL_NLC_PRM_FGI_20D9H                   =     217,
    SEV_OBJ_VEL_NLC_PRM_MASK_FLAG_ALL_20DAH         =     218,
    SEV_OBJ_VEL_NLC_PRM_TS_20DBH                    =     219,
    SEV_OBJ_VEL_NLC_PRM_ABS_RAT_20DCH               =     220,
    SEV_OBJ_VEL_NLC_PRM_POS_RAT_20DDH               =     221,
    SEV_OBJ_VEL_NLC_PRM_NEG_RAT_20DEH               =     222,
    SEV_OBJ_VEL_NLC_PRM_KU_FST_20DFH                =     223,
    SEV_OBJ_VEL_NLC_PRM_KU_SEC_20E0H                =     224,
    SEV_OBJ_VEL_NLC_PRM_KU_SW_MODE_20E1H            =     225,
    SEV_OBJ_VEL_NLC_PRM_KU_SW_TIM_20E2H             =     226,
    SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_ULIM_20E3H        =     227,
    SEV_OBJ_VEL_NLC_PRM_KU_SW_SPD_LLIM_20E4H        =     228,
    SEV_OBJ_VEL_NLC_PRM_FN_BP_20E5H                 =     229,
    SEV_OBJ_VEL_NLC_PRM_QX_BP_20E6H                 =     230,
    SEV_OBJ_VEL_NLC_PRM_KN_BP_20E7H                 =     231,
    SEV_OBJ_VEL_NLC_PRM_KAV_TO_PERR_20E8H           =     232,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_ATN_PRM_START_DELAY_TIM_20E9H       =     233,
    SEV_OBJ_VEL_ATN_PRM_REST_TIM_20EAH              =     234,
    SEV_OBJ_VEL_ATN_PRM_DETER_TIM_20EBH             =     235,
    SEV_OBJ_VEL_ATN_PRM_FGD_STP_20ECH               =     236,
    SEV_OBJ_VEL_ATN_PRM_FGN_STP_20EDH               =     237,
    SEV_OBJ_VEL_ATN_PRM_FGP_STP_20EEH               =     238,
    SEV_OBJ_VEL_ATN_PRM_FGI_STP_20EFH               =     239,
    SEV_OBJ_VEL_ATN_PRM_FGD_ULIM_20F0H              =     240,
    SEV_OBJ_VEL_ATN_PRM_FGN_ULIM_20F1H              =     241,
    SEV_OBJ_VEL_ATN_PRM_FGP_ULIM_20F2H              =     242,
    SEV_OBJ_VEL_ATN_PRM_FGI_ULIM_20F3H              =     243,
    SEV_OBJ_VEL_ATN_PRM_ADJ_RATE_20F4H              =     244,
    SEV_OBJ_VEL_ATN_PRM_STAB_RATE_20F5H             =     245,
    SEV_OBJ_VEL_ATN_PRM_TS_20F6H                    =     246,
    SEV_OBJ_VEL_ATN_PRM_FN2_20F7H                   =     247,
    SEV_OBJ_VEL_ATN_PRM_QX2_20F8H                   =     248,
    SEV_OBJ_VEL_ATN_PRM_STD_IQ_AMP_LIM_20F9H        =     249,
    SEV_OBJ_VEL_ATN_PRM_DYN_IQ_AMP_LIM_20FAH        =     250,
    SEV_OBJ_VEL_ATN_PRM_CFG_FLAG_ALL_20FBH          =     251,
    SEV_OBJ_VEL_ATN_PRM_MOV_TIM_20FCH               =     252,
    SEV_OBJ_VEL_ATN_PRM_JUDG_DELAY_TIM_20FDH        =     253,
    SEV_OBJ_VEL_ATN_PRM_UN_STAB_TIM_20FEH           =     254,
    SEV_OBJ_VEL_ATN_PRM_SPD_CMD_AMP_20FFH           =     255,
    SEV_OBJ_VEL_ATN_PRM_IDF_MOV_TIM_2100H           =     256,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_IDF_PRM_WORK_MODE_2101H             =     257,
    SEV_OBJ_VEL_IDF_PRM_KG_EXCI_2102H               =     258,
    SEV_OBJ_VEL_IDF_PRM_KG_CMD_2103H                =     259,
    SEV_OBJ_VEL_IDF_PRM_CURR_RMP_STEP_2104H         =     260,
    SEV_OBJ_VEL_IDF_PRM_DELAY_TIM_2105H             =     261,
    SEV_OBJ_VEL_IDF_PRM_MOV_FINISH_TIM_2106H        =     262,
    SEV_OBJ_VEL_IDF_PRM_PEROD_TIM_2107H             =     263,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_FIT_PRM_UN_SEL_2108H                =     264,
    SEV_OBJ_POS_FIT_PRM_MASK_FLAG_ALL_2109H         =     265,
    SEV_OBJ_POS_FIT_PRM_TS_210AH                    =     266,
    SEV_OBJ_POS_FIT_PRM_MAF_NUM_210BH               =     267,

    SEV_OBJ_POS_FIT_PRM_PRMF_0_FIT_SEL_210CH        =     268,
    SEV_OBJ_POS_FIT_PRM_PRMF_0_FN1_210DH            =     269,
    SEV_OBJ_POS_FIT_PRM_PRMF_0_TF1_210EH            =     270,
    SEV_OBJ_POS_FIT_PRM_PRMF_0_FN2_210FH            =     271,
    SEV_OBJ_POS_FIT_PRM_PRMF_0_QX2_2110H            =     272,
    SEV_OBJ_POS_FIT_PRM_PRMF_0_FN_NCH_2111H         =     273,
    SEV_OBJ_POS_FIT_PRM_PRMF_0_QX_NCH_2112H         =     274,
    SEV_OBJ_POS_FIT_PRM_PRMF_0_KN_NCH_2113H         =     275,

    SEV_OBJ_POS_FIT_PRM_PRMF_1_FIT_SEL_2114H        =     276,
    SEV_OBJ_POS_FIT_PRM_PRMF_1_FN1_2115H            =     277,
    SEV_OBJ_POS_FIT_PRM_PRMF_1_TF1_2116H            =     278,
    SEV_OBJ_POS_FIT_PRM_PRMF_1_FN2_2117H            =     279,
    SEV_OBJ_POS_FIT_PRM_PRMF_1_QX2_2118H            =     280,
    SEV_OBJ_POS_FIT_PRM_PRMF_1_FN_NCH_2119H         =     281,
    SEV_OBJ_POS_FIT_PRM_PRMF_1_QX_NCH_211AH         =     282,
    SEV_OBJ_POS_FIT_PRM_PRMF_1_KN_NCH_211BH         =     283,

    SEV_OBJ_POS_FIT_PRM_PRMF_2_FIT_SEL_211CH        =     284,
    SEV_OBJ_POS_FIT_PRM_PRMF_2_FN1_211DH            =     285,
    SEV_OBJ_POS_FIT_PRM_PRMF_2_TF1_211EH            =     286,
    SEV_OBJ_POS_FIT_PRM_PRMF_2_FN2_211FH            =     287,
    SEV_OBJ_POS_FIT_PRM_PRMF_2_QX2_2120H            =     288,
    SEV_OBJ_POS_FIT_PRM_PRMF_2_FN_NCH_2121H         =     289,
    SEV_OBJ_POS_FIT_PRM_PRMF_2_QX_NCH_2122H         =     290,
    SEV_OBJ_POS_FIT_PRM_PRMF_2_KN_NCH_2123H         =     291,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_CTL_PRM_KP_SEL_2124H                =     292,
    SEV_OBJ_POS_CTL_PRM_FN_FST_2125H                =     293,
    SEV_OBJ_POS_CTL_PRM_FN_SEC_2126H                =     294,
    SEV_OBJ_POS_CTL_PRM_TS_2127H                    =     295,
    SEV_OBJ_POS_CTL_PRM_ABS_RAT_2128H               =     296,
    SEV_OBJ_POS_CTL_PRM_POS_RAT_2129H               =     297,
    SEV_OBJ_POS_CTL_PRM_NEG_RAT_212AH               =     298,
    SEV_OBJ_POS_CTL_PRM_KP_SW_EN_212BH              =     299,
    SEV_OBJ_POS_CTL_PRM_KP_SW_TIM_212CH             =     300,
    SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_ULIM_212DH        =     301,
    SEV_OBJ_POS_CTL_PRM_KP_SW_SPD_LLIM_212EH        =     302,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_FFD_PRM_MASK_FLAG_ALL_212FH         =     303,
    SEV_OBJ_POS_FFD_PRM_KGV_6_2130H                 =     304,
    SEV_OBJ_POS_FFD_PRM_KGA_6_2131H                 =     305,
    SEV_OBJ_POS_FFD_PRM_UN_SEL_2132H                =     306,
    SEV_OBJ_POS_FFD_PRM_TS_2133H                    =     307,
    SEV_OBJ_POS_FFD_PRM_TFA_2134H                   =     308,
    SEV_OBJ_POS_FFD_PRM_TFV_2135H                   =     309,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_USR_MODE_2136H              =     310,
    SEV_OBJ_POS_SEQ_PRM_SEV_MODE_TMP_2137H          =     311,
    SEV_OBJ_POS_SEQ_PRM_SEV_MODE_2138H              =     312,
    SEV_OBJ_POS_SEQ_PRM_POV_MODE_2139H              =     313,
    SEV_OBJ_POS_SEQ_PRM_PSRC_SEL_213AH              =     314,
    SEV_OBJ_POS_SEQ_PRM_POSR_DIR_213BH              =     315,
    SEV_OBJ_POS_SEQ_PRM_FIX_POS_213CH               =     316,
    SEV_OBJ_POS_SEQ_PRM_ZCAP_POS_213DH              =     317,
    SEV_OBJ_POS_SEQ_PRM_FIX_ERR_LIM_213EH           =     318,
    SEV_OBJ_POS_SEQ_PRM_FIX_POS_TIMES_213FH         =     319,
    SEV_OBJ_POS_SEQ_PRM_VSRC_SEL_2140H              =     320,
    SEV_OBJ_POS_SEQ_PRM_VELR_DIR_2141H              =     321,
    SEV_OBJ_POS_SEQ_PRM_VPACC_2142H                 =     322,
    SEV_OBJ_POS_SEQ_PRM_VPDEC_2143H                 =     323,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_INX_2144H          =     324,
    SEV_OBJ_POS_SEQ_PRM_STOP_VEL_LIM_2145H          =     325,

    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_0_2146H            =     326,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_1_2147H            =     327,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_2_2148H            =     328,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_3_2149H            =     329,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_4_214AH            =     330,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_5_214BH            =     331,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_6_214CH            =     332,
    SEV_OBJ_POS_SEQ_PRM_VCMD_SET_7_214DH            =     333,

    SEV_OBJ_POS_SEQ_PRM_CMD_SRC_SEL_214EH           =     334,
    SEV_OBJ_POS_SEQ_PRM_CSRC_SEL_214FH              =     335,
    SEV_OBJ_POS_SEQ_PRM_CCMD_DIR_2150H              =     336,
    SEV_OBJ_POS_SEQ_PRM_USR_MODE_FIXED_2151H        =     337,
    SEV_OBJ_POS_SEQ_PRM_USR_MODE_CFG_2152H          =     338,
    SEV_OBJ_POS_SEQ_PRM_MOVE_MODE_2153H             =     339,
    SEV_OBJ_POS_SEQ_PRM_REC_MOV_EN_2154H            =     340,
    SEV_OBJ_POS_SEQ_PRM_MOVE_DELAY_TIMES_2155H      =     341,
    SEV_OBJ_POS_SEQ_PRM_MASK_FLAG_ALL_2156H         =     342,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_MKR_PRM_PSHLX_2157H                 =     343,
    SEV_OBJ_POS_MKR_PRM_ROT_RES_2158H               =     344,
    SEV_OBJ_POS_MKR_PRM_TS_2159H                    =     345,
    SEV_OBJ_POS_MKR_PRM_INSEL_215AH                 =     346,
    SEV_OBJ_POS_MKR_PRM_ACCRATE_215BH               =     347,
    SEV_OBJ_POS_MKR_PRM_DECRATE_215CH               =     348,
    SEV_OBJ_POS_MKR_PRM_MAXSPD_215DH                =     349,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_GEAR_PRM_SEL_215EH                  =     350,
    SEV_OBJ_POS_GEAR_PRM_MASK_FLAG_ALL_215FH        =     351,
    SEV_OBJ_POS_GEAR_PRM_ANU_0_2160H                =     352,
    SEV_OBJ_POS_GEAR_PRM_ANU_1_2161H                =     353,
    SEV_OBJ_POS_GEAR_PRM_ANU_2_2162H                =     354,
    SEV_OBJ_POS_GEAR_PRM_B_2163H                    =     355,
    SEV_OBJ_POS_GEAR_PRM_C_2164H                    =     356,
    SEV_OBJ_POS_GEAR_PRM_D_2165H                    =     357,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_MASK_FLAG_ALL_2166H        =     358,
    SEV_OBJ_POS_APIO_PRM_START_IOI_MASK_2167H       =     359,
    SEV_OBJ_POS_APIO_PRM_STOP_IOI_MASK_2168H        =     360,
    SEV_OBJ_POS_APIO_PRM_CLEAR_IOI_MASK_2169H       =     361,
    SEV_OBJ_POS_APIO_PRM_MODE_SW_IOI_MASK_216AH     =     362,
    SEV_OBJ_POS_APIO_PRM_FIX_IOI_MASK_216BH         =     363,
    SEV_OBJ_POS_APIO_PRM_HOME_IOI_MASK_216CH        =     364,

    SEV_OBJ_POS_APIO_PRM_ALARM_IOO_MASK_216DH       =     365,
    SEV_OBJ_POS_APIO_PRM_RUNNING_IOO_MASK_216EH     =     366,
    SEV_OBJ_POS_APIO_PRM_PLACE_IN_IOO_MASK_216FH    =     367,
    SEV_OBJ_POS_APIO_PRM_SPD_REACH_IOO_MASK_2170H   =     368,
    SEV_OBJ_POS_APIO_PRM_ZCAP_STS_IOO_MASK_2171H    =     369,

    SEV_OBJ_POS_APIO_PRM_GRAD_SW_DELAY_TIM_2172H    =     370,
    SEV_OBJ_POS_APIO_PRM_SERVO_OFF_DELAY_TIM_2173H  =     371,
    SEV_OBJ_POS_APIO_PRM_USR_OPTION_2174H           =     372,
    SEV_OBJ_POS_APIO_PRM_MIPA_CURR_CMD_2175H        =     373,
    SEV_OBJ_POS_APIO_PRM_K_VADC_TO_CMD_2176H        =     374,
    SEV_OBJ_POS_APIO_PRM_K_VADC_OFST_2177H          =     375,
    SEV_OBJ_POS_APIO_PRM_SPD_ERR_ULIM_2178H         =     376,
    SEV_OBJ_POS_APIO_PRM_SPD_ERR_LLIM_2179H         =     377,

    SEV_OBJ_POS_APIO_PRM_POS_LIM_SW_IOI_MASK_217AH  =     378,
    SEV_OBJ_POS_APIO_PRM_NEG_LIM_SW_IOI_MASK_217BH  =     379,
    SEV_OBJ_POS_APIO_PRM_HOME_SW_IOI_MASK_217CH     =     380,
    SEV_OBJ_POS_APIO_PRM_SERVO_READY_IOO_MASK_217DH =     381,
    SEV_OBJ_POS_APIO_PRM_HOME_FINISH_IOO_MASK_217EH =     382,
    SEV_OBJ_POS_APIO_PRM_PHASE_FINDED_IOO_MASK_217FH=     383,
    SEV_OBJ_POS_APIO_PRM_CURR_RETRA_IOO_MASK_2180H  =     384,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_PTIP_PRM_MODE_2181H                 =     385,
    SEV_OBJ_POS_PTIP_PRM_EFECT_NUM_2182H            =     386,
    SEV_OBJ_POS_PTIP_PRM_INTERP_MS_TIM_2183H        =     387,
    SEV_OBJ_POS_PTIP_PRM_STOP_TIM_2184H             =     388,
    SEV_OBJ_POS_PTIP_PRM_ROUND_TIM_2185H            =     389,
    SEV_OBJ_POS_PTIP_PRM_CSPD_THD_2186H             =     390,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_2187H              =     391,
    SEV_OBJ_MFJ_PRM_POBK_MES_TIMES_2188H            =     392,
    SEV_OBJ_MFJ_PRM_POBK_MES_LIM_2189H              =     393,
    SEV_OBJ_MFJ_PRM_POBK_UD_ULIM_218AH              =     394,
    SEV_OBJ_MFJ_PRM_POBK_DELAY_TIM_218BH            =     395,
    SEV_OBJ_MFJ_PRM_POBK_LIM_DIVS_218CH             =     396,
    SEV_OBJ_MFJ_PRM_POS_ADJ_MOD_218DH               =     397,
    SEV_OBJ_MFJ_PRM_MASK_FLAG_ALL_218EH             =     398,
    SEV_OBJ_MFJ_PRM_CURR_CMD_218FH                  =     399,
    SEV_OBJ_MFJ_PRM_ROT_TIM_2190H                   =     400,
    SEV_OBJ_MFJ_PRM_CAP_VEL_CMD_2191H               =     401,

    SEV_OBJ_MFJ_PRM_HFI_MEAS_TIM_ULIM_2192H         =     402,
    SEV_OBJ_MFJ_PRM_EPHI_ERROR_LIM_2193H            =     403,
    SEV_OBJ_MFJ_PRM_HOME_TYPE_2194H                 =     404,
    SEV_OBJ_MFJ_PRM_HOME_SW_SCH_VEL_CMD_2195H       =     405,
    SEV_OBJ_MFJ_PRM_HOME_INDEX_SCH_VEL_CMD_2196H    =     406,
    SEV_OBJ_MFJ_PRM_HOME_START_DIR_2197H            =     407,
    SEV_OBJ_MFJ_PRM_HOME_DELAY_TIM_2198H            =     408,
    SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET_2199H           =     409,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_MPD_PRM_MODE_219AH                      =     410,
    SEV_OBJ_MPD_PRM_PM_LD_219BH                     =     411,
    SEV_OBJ_MPD_PRM_PM_JALL_219CH                   =     412,
    SEV_OBJ_MPD_PRM_CTL_KPC_REG_219DH               =     413,
    SEV_OBJ_MPD_PRM_CTL_KIC_REG_219EH               =     414,
    SEV_OBJ_MPD_PRM_CTL_FNC_219FH                   =     415,
    SEV_OBJ_MPD_PRM_CTL_TIC_21A0H                   =     416,
    SEV_OBJ_MPD_PRM_CTL_FNV_21A1H                   =     417,
    SEV_OBJ_MPD_PRM_CTL_TIV_21A2H                   =     418,

    SEV_OBJ_MPD_PRM_REF_STYLE_21A3H                 =     419,
    SEV_OBJ_MPD_PRM_REF_ICR_LS_AMP_21A4H            =     420,
    SEV_OBJ_MPD_PRM_REF_ICR_RS_FST_21A5H            =     421,
    SEV_OBJ_MPD_PRM_REF_ICR_RS_SEC_21A6H            =     422,
    SEV_OBJ_MPD_PRM_REF_ICR_TF_21A7H                =     423,
    SEV_OBJ_MPD_PRM_REF_ICR_NUM_21A8H               =     424,
    SEV_OBJ_MPD_PRM_REF_DELAY_TIM_21A9H             =     425,
    SEV_OBJ_MPD_PRM_REF_RS_AVG_NUM_21AAH            =     426,
    SEV_OBJ_MPD_PRM_REF_RS_DELAY_TIM_21ABH          =     427,

    SEV_OBJ_MPD_PRM_REF_VELR_AMP_21ACH              =     428,
    SEV_OBJ_MPD_PRM_REF_VELR_TF_21ADH               =     429,
    SEV_OBJ_MPD_PRM_REF_VELR_NUM_21AEH              =     430,
    SEV_OBJ_MPD_PRM_REF_UQ_AVG_NUM_21AFH            =     431,
    SEV_OBJ_MPD_PRM_REF_UQ_DELAY_TIM_21B0H          =     432,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_DOB_PRM_MASK_FLAG_ALL_21B1H             =     433,
    SEV_OBJ_DOB_PRM_TS_21B2H                        =     434,
    SEV_OBJ_DOB_PRM_FN_21B3H                        =     435,
    SEV_OBJ_DOB_PRM_TI_21B4H                        =     436,
    SEV_OBJ_DOB_PRM_ALPHA_21B5H                     =     437,
    SEV_OBJ_DOB_PRM_KG_21B6H                        =     438,
    SEV_OBJ_DOB_PRM_WO_ULIM_21B7H                   =     439,
    SEV_OBJ_DOB_PRM_IQR_GRA_21B8H                   =     440,
    SEV_OBJ_DOB_PRM_IQGR_RMP_STEP_21B9H             =     441,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VOB_PRM_MASK_FLAG_ALL_21BAH             =     442,
    SEV_OBJ_VOB_PRM_TS_21BBH                        =     443,
    SEV_OBJ_VOB_PRM_FN_21BCH                        =     444,
    SEV_OBJ_VOB_PRM_TAU_21BDH                       =     445,
    SEV_OBJ_VOB_PRM_WO_ULIM_21BEH                   =     446,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    AUX_PRM_AUX_MASK_FLAG_ALL_21BFH                 =     447,
    PRM_BGMASKFLAG_ALL_21C0H                        =     448,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    PRM_ABS_ENC_CFG_ALL_21C1H                       =     449,
    PRM_ENC_CFG_EXT_ENC_COMB_TYPE_21C2H             =     450,
    PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_21C3H           =     451,
    PRM_ENC_CFG_EXT_AD_GAIN_ALL_21C4H               =     452,
    PRM_ENC_CFG_EXT_ENC_MAX_ACC_JUMP_SET_21C5H      =     453,
    PRM_ENC_CFG_EXT_SIN_AMP_MAX_21C6H               =     454,
    PRM_ENC_CFG_EXT_SIN_AMP_MIN_21C7H               =     455,
    PRM_ENC_CFG_EXT_COS_AMP_MAX_21C8H               =     456,
    PRM_ENC_CFG_EXT_COS_AMP_MIN_21C9H               =     457,
    PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW_21CAH        =     458,
    PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH_21CBH       =     459,
    PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_21CCH          =     460,
    PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_21CDH         =     461,

    PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_21CEH           =     462,
    PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_21CFH       =     463,
    PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_21D0H      =     464,
    PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_21D1H           =     465,
    PRM_ENC_CFG_EXT_PULSE_AB_MODEL_21D2H            =     466,
    PRM_IO_CFG_DO_POLARITY_HIGH_21D3H               =     467,
    PRM_IO_CFG_DO_POLARITY_LOW_21D4H                =     468,
    PRM_IO_CFG_DI_POLARITY_HIGH_21D5H               =     469,
    PRM_IO_CFG_DI_POLARITY_LOW_21D6H                =     470,
    PRM_TRIG_CFG_TRIG_CFG_A_ALL_21D7H               =     471,
    PRM_TRIG_CFG_TRIG_CFG_B_ALL_21D8H               =     472,
    PRM_PULSE_SCALING_DENOMINATOR_HIGH_21D9H        =     473,
    PRM_PULSE_SCALING_DENOMINATOR_LOW_21DAH         =     474,
    PRM_PULSE_SCALING_NUMERATOR_HIGH_21DBH          =     475,
    PRM_PULSE_SCALING_NUMERATOR_LOW_21DCH           =     476,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_TASK_PRM_VOL_MODE_21DDH                     =     477,
    SEV_TASK_PRM_SPD_STOP_LIM_21DEH                 =     478,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    PRM_STATION_USER_MODE_21DFH                     =     479,
    PRM_STATION_MOTOR_TYPE_21E0H                    =     480,
    PRM_STATION_MOTOR_POLAR_DISTANCE_21E1H          =     481,
    SEV_OBJ_POS_APIO_PRM_BRAKE_ISON_IOO_MASK_21E2H  =     482,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_FFD_PRM_MAF_NUM_21E3H               =     483,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
	SEV_OBJ_CUR_PRM_KG_CGTC_21E4H					=	  484,
	SEV_OBJ_CUR_PRM_CGTC_OFST_21E5H					=	  485,
	
	SEV_OBJ_CUR_RSV_PRM_LINE_NUM_SEC_21E6H			=	  486,	
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    PRM_ABS_ENC_CFG_ALL_SEC_21E7H                   =     487,
    PRM_ENC_CFG_EXT_ENC_COMB_TYPE_SEC_21E8H         =     488,
    PRM_ENC_CFG_EXT_SIN_COS_CFG_ALL_SEC_21E9H       =     489,
    PRM_ENC_CFG_EXT_AD_GAIN_ALL_SEC_21EAH           =     490,

    PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_LOW_SEC_21EBH    =     491,
    PRM_ENC_CFG_EXT_SINCOS_ABS_DIV_HIGH_SEC_21ECH   =     492,
    PRM_ENC_CFG_EXT_ABS_LINE_NUM_LOW_SEC_21EDH      =     493,
    PRM_ENC_CFG_EXT_ABS_LINE_NUM_HIGH_SEC_21EEH     =     494,

    PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL_SEC_21EFH       =     495,
    PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_LOW_SEC_21F0H   =     496,
    PRM_ENC_CFG_EXT_PULSE_Z_GEN_CNT_HIGH_SEC_21F1H  =     497,
    PRM_ENC_CFG_EXT_PULSE_SHIFT_NUM_SEC_21F2H       =     498,
    PRM_ENC_CFG_EXT_PULSE_AB_MODEL_SEC_21F3H        =     499,

    PRM_PULSE_SCALING_DENOMINATOR_HIGH_SEC_21F4H    =     500,
    PRM_PULSE_SCALING_DENOMINATOR_LOW_SEC_21F5H     =     501,
    PRM_PULSE_SCALING_NUMERATOR_HIGH_SEC_21F6H      =     502,
    PRM_PULSE_SCALING_NUMERATOR_LOW_SEC_21F7H       =     503,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_ERR_POS_INTV_21F8H          =     504,
    SEV_OBJ_POS_SEQ_PRM_ERR_TBL_NUM_21F9H           =     505,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_GTRY_PRM_MASK_FLAG_ALL_21FAH        =     506,
    SEV_OBJ_POS_GTRY_PRM_YAW_VEL_ABS_RAT_21FBH      =     507,
    SEV_OBJ_POS_GTRY_PRM_YAW_TQR_ABS_RAT_21FCH      =     508,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_INX_21FDH          =     509,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_MV_MODE_21FEH      =     510,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE0_21FFH       =     511,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE1_2200H       =     512,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE2_2201H       =     513,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE3_2202H       =     514,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE4_2203H       =     515,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE5_2204H       =     516,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE6_2205H       =     517,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE7_2206H       =     518,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE8_2207H       =     519,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE9_2208H       =     520,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE10_2209H      =     521,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE11_220AH      =     522,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE12_220BH      =     523,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE13_220CH      =     524,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE14_220DH      =     525,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE15_220EH      =     526,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE16_220FH      =     527,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE17_2210H      =     528,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE18_2211H      =     529,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE19_2212H      =     530,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE20_2213H      =     531,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE21_2214H      =     532,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE22_2215H      =     533,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE23_2216H      =     534,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE24_2217H      =     535,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE25_2218H      =     536,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE26_2219H      =     537,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE27_221AH      =     538,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE28_221BH      =     539,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE29_221CH      =     540,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE30_221DH      =     541,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE31_221EH      =     542,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE32_221FH      =     543,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE33_2220H      =     544,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE34_2221H      =     545,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE35_2222H      =     546,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE36_2223H      =     547,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE37_2224H      =     548,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE38_2225H      =     549,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE39_2226H      =     550,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE40_2227H      =     551,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE41_2228H      =     552,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE42_2229H      =     553,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE43_222AH      =     554,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE44_222BH      =     555,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE45_222CH      =     556,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE46_222DH      =     557,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE47_222EH      =     558,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE48_222FH      =     559,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE49_2230H      =     560,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE50_2231H      =     561,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE51_2232H      =     562,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE52_2233H      =     563,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE53_2234H      =     564,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE54_2235H      =     565,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE55_2236H      =     566,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE56_2237H      =     567,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE57_2238H      =     568,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE58_2239H      =     569,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE59_223AH      =     570,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE60_223BH      =     571,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE61_223CH      =     572,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE62_223DH      =     573,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE63_223EH      =     574,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_IO_POINT_POS_BITS_223FH    =     575,

    SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOI_MASK_2240H     =     576,
    SEV_OBJ_POS_APIO_PRM_PP_BIT1_IOI_MASK_2241H     =     577,
    SEV_OBJ_POS_APIO_PRM_PP_BIT2_IOI_MASK_2242H     =     578,
    SEV_OBJ_POS_APIO_PRM_PP_BIT3_IOI_MASK_2243H     =     579,
    SEV_OBJ_POS_APIO_PRM_PP_BIT4_IOI_MASK_2244H     =     580,
    SEV_OBJ_POS_APIO_PRM_PP_BIT5_IOI_MASK_2245H     =     581,

    SEV_OBJ_POS_APIO_PRM_PP_FINISHED_IOO_MASK_2246H =     582,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	SEV_OBJ_CUR_RSV_PRM_HALL_SEL_2247H				=	  583,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
	PRM_FPGA_GANTRY_STATION_CFG_ALL_2248H			=	  584,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=		
    SEV_OBJ_POS_APIO_PRM_EN_OPERA_IOI_MASK_2249H	=	  585,
	
	SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOO_MASK_224AH     =     586,
    SEV_OBJ_POS_APIO_PRM_PP_BIT1_IOO_MASK_224BH     =     587,
    SEV_OBJ_POS_APIO_PRM_PP_BIT2_IOO_MASK_224CH     =     588,
    SEV_OBJ_POS_APIO_PRM_PP_BIT3_IOO_MASK_224DH     =     589,
    SEV_OBJ_POS_APIO_PRM_PP_BIT4_IOO_MASK_224EH     =     590,
    SEV_OBJ_POS_APIO_PRM_PP_BIT5_IOO_MASK_224FH     =     591,	

    SEV_OBJ_POS_APIO_PRM_GRAD_THREE_TASK_2250H      =     592,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_MKR_PRM_MASK_FLAG_2251H             =     593,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// hall search parameter
	SEV_OBJ_MFJ_PRM_HALL_TBL_CFG_2252H				=	  594,
	SEV_OBJ_MFJ_PRM_HALL_SCH_TIM_2253H				=	  595,
	
	SEV_OBJ_CUR_PRO_PRM_SYNC_POS_ERR_LIM_2254H		=	  596,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// IO task parameter
    SEV_OBJ_POS_SEQ_PRM_IO_TASK0_PSET_2255H         =     597,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK0_MSPD_2256H         =     598,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK0_ACC_2257H          =     599,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK0_DEC_2258H          =     600,

    SEV_OBJ_POS_SEQ_PRM_IO_TASK1_PSET_2259H         =     601,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK1_MSPD_225AH         =     602,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK1_ACC_225BH          =     603,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK1_DEC_225CH          =     604,

    SEV_OBJ_POS_SEQ_PRM_IO_TASK2_PSET_225DH         =     605,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK2_MSPD_225EH         =     606,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK2_ACC_225FH          =     607,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK2_DEC_2260H          =     608,

    SEV_OBJ_POS_SEQ_PRM_IO_TASK3_PSET_2261H         =     609,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK3_MSPD_2262H         =     610,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK3_ACC_2263H          =     611,
    SEV_OBJ_POS_SEQ_PRM_IO_TASK3_DEC_2264H          =     612,

    SEV_OBJ_POS_APIO_PRM_IO_TASK0_IOI_MASK_2265H    =     613,
    SEV_OBJ_POS_APIO_PRM_IO_TASK1_IOI_MASK_2266H    =     614,
    SEV_OBJ_POS_APIO_PRM_IO_TASK2_IOI_MASK_2267H    =     615,
    SEV_OBJ_POS_APIO_PRM_IO_TASK3_IOI_MASK_2268H    =     616,

    SEV_OBJ_POS_SEQ_PRM_FIX_MV_MODE_2269H           =     617,
	
	SEV_OBJ_POS_APIO_PRM_IOO_VISIT_BITS_MASK_226AH	=	  618,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
    SEV_OBJ_POS_SEQ_PRM_PC_PCMD_SET_OFST_226BH      =     619,
    SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_POS_226CH      =     620,
    SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_NEG_226DH      =     621,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_UFFD_PRM_KG_UC_226EH                =     622,
    SEV_OBJ_CUR_UFFD_PRM_ACC_NUM_226FH              =     623,
    SEV_OBJ_CUR_UFFD_PRM_UQC_DZ_LIM_2270H           =     624,

    SEV_OBJ_DOB_PRM_CLB_FRC_2271H                   =     625,
    SEV_OBJ_DOB_PRM_CLBF_RMP_STEP_2272H             =     626,
    SEV_OBJ_DOB_PRM_K_LPF_CLBF_2273H                =     627,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_FIX_MAX_SPD_2274H           =     628,
    SEV_OBJ_POS_SEQ_PRM_FIX_ACC_2275H               =     629,
    SEV_OBJ_POS_SEQ_PRM_FIX_DEC_2276H               =     630,
    SEV_OBJ_POS_SEQ_PRM_CFG_OPT_2277H               =     631,

    SEV_OBJ_POS_APIO_PRM_PAUSE_IOI_MASK_2278H       =     632,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRM_K_LPF_MCGC_2279H                =     633,

    SEV_OBJ_POS_ENCOUT_PRM_MASK_FLAG_227AH          =     634,
    SEV_OBJ_POS_ENCOUT_PRM_A_DEN_227BH              =     635,
    SEV_OBJ_POS_ENCOUT_PRM_B_NUM_227CH              =     636,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRM_AMP_CGTC_SIN_227DH              =     637,
    SEV_OBJ_CUR_PRM_HARM_NUM_SIN_227EH              =     638,
    SEV_OBJ_CUR_PRM_AMP_CGTC_SIN2_227FH             =     639,
    SEV_OBJ_CUR_PRM_CGTC_OFST2_2280H                =     640,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_RSV_PRM_ERR_COMP_OFST_2281H         =     641,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_MUTI_ENC_POS_2282H          =     642,
    SEV_OBJ_CUR_PRO_PRM_MUTI_USR_POS_2283H          =     643,
    SEV_OBJ_CUR_PRO_PRM_MUTI_POS_LINE_NUM_2284H     =     644,
    SEV_OBJ_CUR_PRO_PRM_MUTI_POS_CLR_NUM_2285H      =     645,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_MFJ_PRM_DPHIE_ACC_LIM_2286H             =     646,
    SEV_OBJ_MFJ_PRM_DPHIE_VEL_LIM_2287H             =     647,
    SEV_OBJ_MFJ_PRM_HALL_EPHI_OFST_2288H            =     648,

    SEV_OBJ_CUR_PRO_PRM_ALM_OPT_ALL_2289H           =     649,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_IDF_PRM_SIN_HZ_START_228AH          =     650,
    SEV_OBJ_VEL_IDF_PRM_SIN_HZ_STEP_228BH           =     651,
    SEV_OBJ_VEL_IDF_PRM_SIN_HARM_NUM_228CH          =     652,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=  
    SEV_OBJ_CUR_ADC_PRM_CFG_OPT_ALL_228DH           =     653,

    SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_FST_228EH       =     654,
    SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_SEC_228FH       =     655,
    SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_ULIM_2290H   =     656,
    SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_LLIM_2291H   =     657,
    SEV_OBJ_POS_APIO_PRM_HWP_OPT_ALL_2292H          =     658,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_CURR_REACH_IOO_MASK_2293H  =     659,
    SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_ULIM_2294H      =     660,
    SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_LLIM_2295H      =     661,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    PRM_ABS_ENC_CFG_HIGH_2296H                      =     662,
    PRM_ENC_CFG_EXT_RSV_LOW_2297H                   =     663,
    PRM_ENC_CFG_EXT_RSV_HIGH_2298H                  =     664,
    PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_2299H          =     665,
    PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_229AH         =     666,

    PRM_ABS_ENC_CFG_HIGH_SEC_229BH                  =     667,
    PRM_ENC_CFG_EXT_RSV_LOW_SEC_229CH               =     668,
    PRM_ENC_CFG_EXT_RSV_HIGH_SEC_229DH              =     669,
    PRM_ENC_CFG_EXT_ENC_CTRL_EXT_LOW_SEC_229EH      =     670,
    PRM_ENC_CFG_EXT_ENC_CTRL_EXT_HIGH_SEC_229FH     =     671,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_ILC_PRM_ITER_NUM_22A0H                  =     672,
    SEV_OBJ_ILC_PRM_KPVE_22A1H                      =     673,
    SEV_OBJ_ILC_PRM_NQVE_22A2H                      =     674,
    SEV_OBJ_ILC_PRM_KPPE_22A3H                      =     675,
    SEV_OBJ_ILC_PRM_NQPE_22A4H                      =     676,

    SEV_OBJ_ILC_PRM_LPF_FN2_22A5H                   =     677,
    SEV_OBJ_ILC_PRM_LPF_QX2_22A6H                   =     678,
    PRM_ENC_CFG_RESOLUTION_SEC_22A7H                =     679,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_MST_SLV_SW_TIM_22A8H        =     680,
    SEV_OBJ_POS_SEQ_PRM_MST_SLV_HOME_ERR_LIM_22A9H  =     681,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=   
    SEV_OBJ_POS_SEQ_PRM_IQR_ABS_LIM_22AAH           =     682,
    SEV_OBJ_POS_SEQ_PRM_IQR_LIM_DELAY_TIM_22ABH     =     683,
    SEV_OBJ_POS_SEQ_PRM_USR_CFG_22ACH               =     684,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_ALM_MASK_FLAG_SEC_ALL_22ADH =     685,
    SEV_OBJ_POS_FFD_PRM_TFJ_22AEH                   =     686,
    SEV_OBJ_POS_FFD_PRM_KDTQ_TO_JERK_22AFH          =     687,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_PCMD_IP_TIM_22B0H           =     688,

    SEV_OBJ_CUR_PRM_CFG_OPT_ALL_22B1H               =     689,
    SEV_OBJ_POS_CTL_PRM_CFG_OPT_ALL_22B2H           =     690,
    SEV_OBJ_POS_SEQ_PRM_CTL_PRM_SW_JUDG_22B3H       =     691,
    SEV_OBJ_POS_APIO_PRM_CTL_PRM_SW_IOI_MASK_22B4H  =     692,
    SEV_OBJ_VEL_CTL_PRM_CFG_OPT_ALL_22B5H           =     693,

    SEV_OBJ_POS_APIO_PRM_LIM_SW_WARN_IOO_MASK_22B6H =     694,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_PREC_PRM_MASK_FLAG_ALL_22B7H            =     695,
    SEV_OBJ_PREC_PRM_KPP_22B8H                      =     696,
    SEV_OBJ_PREC_PRM_KIP_22B9H                      =     697,
    SEV_OBJ_PREC_PRM_KLPF_PRE_REF_22BAH             =     698,
    SEV_OBJ_PREC_PRM_TF_RMP_22BBH                   =     699,
    SEV_OBJ_PREC_PRM_ABS_LIM_RAT_22BCH              =     700,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_PRFT_PRM_PRE_MAX_22BDH                  =     701,
    SEV_OBJ_PRFT_PRM_CFG_OPT_ALL_22BEH              =     702,
    SEV_OBJ_PRFT_PRM_QUA_INSP_OPT_ALL_22BFH         =     703,

    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_SET_VALUE_22C0H  =     704,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_UPPER_LIM_22C1H  =     705,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_LOWER_LIM_22C2H  =     706,

    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_SET_VALUE_22C3H  =     707,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_UPPER_LIM_22C4H  =     708,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_LOWER_LIM_22C5H  =     709,

    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_SET_VALUE_22C6H  =     710,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_UPPER_LIM_22C7H  =     711,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_LOWER_LIM_22C8H  =     712,

    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_SET_VALUE_22C9H  =     713,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_UPPER_LIM_22CAH  =     714,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_LOWER_LIM_22CBH  =     715,

    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_SET_VALUE_22CCH  =     716,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_UPPER_LIM_22CDH  =     717,
    SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_LOWER_LIM_22CEH  =     718,

    SEV_OBJ_PRFT_PRM_PROB_PRE_LIM_22CFH             =     719,
    SEV_OBJ_PRFT_PRM_PRE_TRACE_CMD_22D0H            =     720,
    SEV_OBJ_PRFT_PRM_PRE_PRO_LIM_22D1H              =     721,
    SEV_OBJ_PRFT_PRM_PMV_PRO_LIM_22D2H              =     722,

    SEV_OBJ_PRFT_PRM_PRE_HOLD_CMD_22D3H             =     723,
    SEV_OBJ_PRFT_PRM_PRE_HOLD_TIM_22D4H             =     724,
    SEV_OBJ_PRFT_PRM_PROB_POS_MAX_22D5H             =     725,
    SEV_OBJ_PRFT_PRM_PROB_POS_MIN_22D6H             =     726,

    SEV_OBJ_PRFT_PRM_IFC_POS_MAX_22D7H              =     727,
    SEV_OBJ_PRFT_PRM_IFC_POS_MIN_22D8H              =     728,
    SEV_OBJ_PRFT_PRM_TERM_PRE_MAX_22D9H             =     729,
    SEV_OBJ_PRFT_PRM_TERM_PRE_MIN_22DAH             =     730,

    SEV_OBJ_PRFT_PRM_TERM_POS_MAX_22DBH             =     731,
    SEV_OBJ_PRFT_PRM_TERM_POS_MIN_22DCH             =     732,
    SEV_OBJ_PRFT_PRM_PFIT_POS_MAX_22DDH             =     733,
    SEV_OBJ_PRFT_PRM_PFIT_POS_MIN_22DEH             =     734,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    PC_PRM_RESERVE_AS_STANDBY_ONE_22DFH             =     735,
    PC_PRM_RESERVE_AS_STANDBY_TWO_22E0H             =     736,
    PC_PRM_RESERVE_AS_STANDBY_THREE_22E1H           =     737,
    PC_PRM_RESERVE_AS_STANDBY_FOUR_22E2H            =     738,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_PRFT_PRM_PRE_ERR_LIM_22E3H              =     739,
    SEV_OBJ_POS_APIO_PRM_TQR_ABS_RAT_LIM_SEC_22E4H  =     740,
    SEV_OBJ_POS_APIO_PRM_ABS_TQR_LIM_IOI_MASK_22E5H =     741,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_CFG_OPT2_ALL_22E6H          =     742,
    SEV_OBJ_POS_SEQ_PRM_MST_ABS_ENC_ORG_22E7H       =     743,
    SEV_OBJ_POS_SEQ_PRM_SLV_ABS_ENC_ORG_22E8H       =     744,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_CFG_OPT_ALL_22E9H          =     745,
    SEV_OBJ_EBAP_FPC_PRM_TQR_ULIM_RAT_22EAH         =     746,
    SEV_OBJ_EBAP_FPC_PRM_TQR_LLIM_RAT_22EBH         =     747,
    SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_CMD_22ECH         =     748,
    SEV_OBJ_EBAP_FPC_PRM_RETRA_POS_CMD_22EDH        =     749,
    SEV_OBJ_EBAP_FPC_PRM_VCMD_SW_POS_THD_22EEH      =     750,

    SEV_OBJ_EBAP_FPC_PRM_PROF_MAX_SPD_22EFH         =     751,
    SEV_OBJ_EBAP_FPC_PRM_PROF_ACC_22F0H             =     752,
    SEV_OBJ_EBAP_FPC_PRM_PROF_DEC_22F1H             =     753,
    SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_FST_22F2H     =     754,
    SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_SEC_22F3H     =     755,

    SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM_22F4H       =     756,
    SEV_OBJ_EBAP_FPC_PRM_STOP_JDG_TIM_22F5H         =     757,
    SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_VEL_ULIM_22F6H  =     758,
    SEV_OBJ_EBAP_FPC_PRM_POS_MV_LIM_22F7H           =     759,

    SEV_OBJ_EBAP_PRM_APP_SEL_22F8H                  =     760,
    SEV_OBJ_EBAP_PRM_APP_CMD_SRC_22F9H              =     761,
    SEV_OBJ_EBAP_PRM_POS_SETTING_TIM_22FAH          =     762,

    SEV_OBJ_EBAP_FPC_PRM_EN_OP_PCMD_LIM_22FBH       =     763,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_APM_PRM_CFG_OPT_ALL_22FCH          =     764,
    SEV_OBJ_EBAP_APM_PRM_POS_TAG_SRC_SEL_22FDH      =     765,
    SEV_OBJ_EBAP_APM_PRM_MV_DIR_SEL_22FEH           =     766,
    SEV_OBJ_EBAP_APM_PRM_SIG_ABS_ENC_OFST_22FFH     =     767,
    SEV_OBJ_EBAP_APM_PRM_MUTI_ABS_ENC_OFST_2300H    =     768,

    SEV_OBJ_EBAP_APM_PRM_LOAD_CIRCLE_RES_2301H      =     769,
    SEV_OBJ_EBAP_APM_PRM_LOAD_TRANS_CYCN_2302H      =     770,
    SEV_OBJ_EBAP_APM_PRM_MOT_TRANS_CYCN_2303H       =     771,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_MFJ_PRM_HALL_ROT_STATE_INIT_2304H       =     772,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ETH_PRM_RESERVE_FOR_DEVP_ONE_2305H              =     773,
    ETH_PRM_RESERVE_FOR_DEVP_TWO_2306H              =     774,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRM_DELT_UQR_RMP_2307H              =     775,

    SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_N_2308H      =     776,
    SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_D_2309H      =     777,
    SEV_OBJ_POS_SEQ_PRM_K_PROF_VTRG_TO_VMD_230AH    =     778,
    SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_ULIM_230BH         =     779,
    SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_LLIM_230CH         =     780,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_MST_ENC_MUTI_ORG_230DH      =     781,
    SEV_OBJ_POS_SEQ_PRM_SLV_ENC_MUTI_ORG_230EH      =     782,

    SEV_OBJ_POS_APIO_PRM_PP_BIT6_IOI_MASK_230FH     =     783,
    SEV_OBJ_POS_APIO_PRM_PP_BIT7_IOI_MASK_2310H     =     784,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE64_2311H      =     785,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE65_2312H      =     786,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE66_2313H      =     787,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE67_2314H      =     788,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE68_2315H      =     789,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE69_2316H      =     790,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE70_2317H      =     791,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE71_2318H      =     792,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE72_2319H      =     793,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE73_231AH      =     794,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE74_231BH      =     795,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE75_231CH      =     796,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE76_231DH      =     797,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE77_231EH      =     798,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE78_231FH      =     799,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE79_2320H      =     800,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE80_2321H      =     801,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE81_2322H      =     802,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE82_2323H      =     803,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE83_2324H      =     804,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE84_2325H      =     805,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE85_2326H      =     806,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE86_2327H      =     807,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE87_2328H      =     808,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE88_2329H      =     809,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE89_232AH      =     810,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE90_232BH      =     811,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE91_232CH      =     812,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE92_232DH      =     813,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE93_232EH      =     814,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE94_232FH      =     815,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE95_2330H      =     816,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE96_2331H      =     817,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE97_2332H      =     818,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE98_2333H      =     819,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE99_2334H      =     820,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE100_2335H     =     821,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE101_2336H     =     822,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE102_2337H     =     823,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE103_2338H     =     824,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE104_2339H     =     825,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE105_233AH     =     826,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE106_233BH     =     827,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE107_233CH     =     828,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE108_233DH     =     829,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE109_233EH     =     830,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE110_233FH     =     831,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE111_2340H     =     832,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE112_2341H     =     833,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE113_2342H     =     834,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE114_2343H     =     835,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE115_2344H     =     836,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE116_2345H     =     837,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE117_2346H     =     838,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE118_2347H     =     839,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE119_2348H     =     840,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE120_2349H     =     841,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE121_234AH     =     842,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE122_234BH     =     843,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE123_234CH     =     844,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE124_234DH     =     845,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE125_234EH     =     846,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE126_234FH     =     847,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE127_2350H     =     848,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE128_2351H     =     849,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE129_2352H     =     850,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE130_2353H     =     851,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE131_2354H     =     852,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE132_2355H     =     853,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE133_2356H     =     854,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE134_2357H     =     855,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE135_2358H     =     856,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE136_2359H     =     857,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE137_235AH     =     858,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE138_235BH     =     859,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE139_235CH     =     860,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE140_235DH     =     861,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE141_235EH     =     862,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE142_235FH     =     863,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE143_2360H     =     864,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE144_2361H     =     865,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE145_2362H     =     866,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE146_2363H     =     867,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE147_2364H     =     868,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE148_2365H     =     869,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE149_2366H     =     870,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE150_2367H     =     871,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE151_2368H     =     872,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE152_2369H     =     873,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE153_236AH     =     874,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE154_236BH     =     875,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE155_236CH     =     876,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE156_236DH     =     877,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE157_236EH     =     878,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE158_236FH     =     879,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE159_2370H     =     880,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE160_2371H     =     881,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE161_2372H     =     882,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE162_2373H     =     883,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE163_2374H     =     884,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE164_2375H     =     885,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE165_2376H     =     886,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE166_2377H     =     887,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE167_2378H     =     888,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE168_2379H     =     889,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE169_237AH     =     890,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE170_237BH     =     891,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE171_237CH     =     892,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE172_237DH     =     893,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE173_237EH     =     894,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE174_237FH     =     895,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE175_2380H     =     896,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE176_2381H     =     897,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE177_2382H     =     898,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE178_2383H     =     899,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE179_2384H     =     900,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE180_2385H     =     901,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE181_2386H     =     902,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE182_2387H     =     903,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE183_2388H     =     904,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE184_2389H     =     905,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE185_238AH     =     906,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE186_238BH     =     907,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE187_238CH     =     908,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE188_238DH     =     909,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE189_238EH     =     910,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE190_238FH     =     911,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE191_2390H     =     912,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE192_2391H     =     913,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE193_2392H     =     914,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE194_2393H     =     915,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE195_2394H     =     916,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE196_2395H     =     917,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE197_2396H     =     918,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE198_2397H     =     919,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE199_2398H     =     920,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE200_2399H     =     921,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE201_239AH     =     922,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE202_239BH     =     923,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE203_239CH     =     924,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE204_239DH     =     925,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE205_239EH     =     926,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE206_239FH     =     927,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE207_23A0H     =     928,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE208_23A1H     =     929,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE209_23A2H     =     930,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE210_23A3H     =     931,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE211_23A4H     =     932,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE212_23A5H     =     933,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE213_23A6H     =     934,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE214_23A7H     =     935,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE215_23A8H     =     936,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE216_23A9H     =     937,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE217_23AAH     =     938,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE218_23ABH     =     939,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE219_23ACH     =     940,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE220_23ADH     =     941,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE221_23AEH     =     942,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE222_23AFH     =     943,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE223_23B0H     =     944,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE224_23B1H     =     945,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE225_23B2H     =     946,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE226_23B3H     =     947,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE227_23B4H     =     948,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE228_23B5H     =     949,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE229_23B6H     =     950,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE230_23B7H     =     951,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE231_23B8H     =     952,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE232_23B9H     =     953,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE233_23BAH     =     954,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE234_23BBH     =     955,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE235_23BCH     =     956,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE236_23BDH     =     957,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE237_23BEH     =     958,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE238_23BFH     =     959,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE239_23C0H     =     960,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE240_23C1H     =     961,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE241_23C2H     =     962,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE242_23C3H     =     963,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE243_23C4H     =     964,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE244_23C5H     =     965,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE245_23C6H     =     966,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE246_23C7H     =     967,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE247_23C8H     =     968,

    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE248_23C9H     =     969,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE249_23CAH     =     970,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE250_23CBH     =     971,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE251_23CCH     =     972,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE252_23CDH     =     973,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE253_23CEH     =     974,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE254_23CFH     =     975,
    SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE255_23D0H     =     976,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_MFJ_PRM_TQR_ABS_RAT_23D1H               =     977,
    SEV_OBJ_MFJ_PRM_STALL_JDG_TIM_23D2H             =     978,
    SEV_OBJ_MFJ_PRM_FORCE_STALL_VEL_ULIM_23D3H      =     979,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ETH_PRM_RESERVE_FOR_DEVP_THREE_23D4H            =     980,
    ETH_PRM_RESERVE_FOR_DEVP_FOUR_23D5H             =     981,
    ETH_PRM_RESERVE_FOR_DEVP_FIVE_23D6H             =     982,
    ETH_PRM_RESERVE_FOR_DEVP_SIX_23D7H              =     983,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_PRE_CMD_SET_23D8H           =     984,
    SEV_OBJ_POS_SEQ_PRM_FSRC_SEL_23D9H              =     985,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_23DAH             =     986,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_K_G_TO_TQR_23DBH           =     987,
    SEV_OBJ_EBAP_FPC_PRM_FTC_POS_INTV_23DCH         =     988,
    SEV_OBJ_EBAP_FPC_PRM_PRE_G_CMD_23DDH            =     989,
    SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_NUM_23DEH          =     990,

    SEV_OBJ_EBAP_FPC_PRM_EXT_MODE_23DFH             =     991,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_PRE_ERR_WIN_TIM_23E0H       =     992,
    SEV_OBJ_CUR_PRO_PRM_PRE_ERR_LIM_23E1H           =     993,

    SEV_OBJ_EBAP_FPC_PRM_RETRA_ERR_LIM_23E2H        =     994,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_LIM_23E3H        =     995,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_FOB_PRM_SPD_DIFF_NUM_23E4H              =     996,
    SEV_OBJ_FOB_PRM_FNC_23E5H                       =     997,
    SEV_OBJ_FOB_PRM_TIC_23E6H                       =     998,
    SEV_OBJ_FOB_PRM_TF_METC_23E7H                   =     999,

    SEV_OBJ_FOB_PRM_SPD_EST_SW_TIM_23E8H            =     1000,
    SEV_OBJ_FOB_PRM_POS_EST_SW_TIM_23E9H            =     1001,
    SEV_OBJ_FOB_PRM_TQR_CP_23EAH                    =     1002,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_POS_CMP_FST_IOO_MASK_23EBH =     1003,
    SEV_OBJ_POS_APIO_PRM_POS_CMP_SEC_IOO_MASK_23ECH =     1004,
    SEV_OBJ_POS_APIO_PRM_STOP_SEC_IOI_MASK_23EDH    =     1005,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_IQR_LIM_23EEH   =     1006,

    SEV_OBJ_CUR_PRO_PRM_STALL_VEL_LIM_23EFH         =     1007,
    SEV_OBJ_CUR_PRO_PRM_STALL_CURR_LIM_23F0H        =     1008,
    SEV_OBJ_CUR_PRO_PRM_STALL_HOLD_TIM_23F1H        =     1009,

    SEV_OBJ_CUR_PRO_PRM_BK_RES_POWER_23F2H          =     1010,
    SEV_OBJ_CUR_PRO_PRM_BK_RES_VALUE_23F3H          =     1011,
    SEV_OBJ_CUR_PRO_PRM_BK_RES_WIN_TIM_23F4H        =     1012,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ETH_PRM_RESERVE_FOR_DEVP7_23F5H                 =     1013,
    ETH_PRM_RESERVE_FOR_DEVP8_23F6H                 =     1014,
    ETH_PRM_RESERVE_FOR_DEVP9_23F7H                 =     1015,
    ETH_PRM_RESERVE_FOR_DEVP10_23F8H                =     1016,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ETH_PRM_RESERVE_FOR_DEVP11_23F9H                =     1017,
    ETH_PRM_RESERVE_FOR_DEVP12_23FAH                =     1018,
    ETH_PRM_RESERVE_FOR_DEVP13_23FBH                =     1019,
    ETH_PRM_RESERVE_FOR_DEVP14_23FCH                =     1020,
    ETH_PRM_RESERVE_FOR_DEVP15_23FDH                =     1021,
    ETH_PRM_RESERVE_FOR_DEVP16_23FEH                =     1022,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_FWK_PRM_KG_IQR_LIM_23FFH            =     1023,
    SEV_OBJ_CUR_FWK_PRM_K_LPF_IQR_LIM_2400H         =     1024,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_IMCPS_PRM_IMAX_SETF_2401H               =     1025,
    SEV_OBJ_IMCPS_PRM_IMAX_SETV_2402H               =     1026,
    SEV_OBJ_IMCPS_PRM_KPV_2403H                     =     1027,
    SEV_OBJ_IMCPS_PRM_KIV_2404H                     =     1028,
    SEV_OBJ_IMCPS_PRM_KPF_2405H                     =     1029,
    SEV_OBJ_IMCPS_PRM_KIF_2406H                     =     1030,
    SEV_OBJ_IMCPS_PRM_FO_ULIM_2407H                 =     1031,
    SEV_OBJ_IMCPS_PRM_VO_ULIM_2408H                 =     1032,
    SEV_OBJ_IMCPS_PRM_KG_FOC_2409H                  =     1033,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_MOT_LIR_240AH                       =     1034,
    SEV_OBJ_CUR_MOT_RR_240BH                        =     1035,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRM_IM_CTL_MODE_240CH               =     1036,
    SEV_OBJ_CUR_PRM_IM_VF_TYPE_240DH                =     1037,

    SEV_OBJ_CUR_PRM_V0_VF_SEG_240EH                 =     1038,
    SEV_OBJ_CUR_PRM_V1_VF_SEG_240FH                 =     1039,
    SEV_OBJ_CUR_PRM_V2_VF_SEG_2410H                 =     1040,
    SEV_OBJ_CUR_PRM_V3_VF_SEG_2411H                 =     1041,

    SEV_OBJ_CUR_PRM_F1_VF_SEG_2412H                 =     1042,
    SEV_OBJ_CUR_PRM_F2_VF_SEG_2413H                 =     1043,
    SEV_OBJ_CUR_PRM_F3_VF_SEG_2414H                 =     1044,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_USR_CMD_SRC_2415H           =     1045,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PWR_PRM_DB_SOH_SW_TIM_2416H         =     1046,
    SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM2_2417H      =     1047,
    SEV_OBJ_EBAP_FPC_PRM_DELTA_POS_MV_LIM_2418H     =     1048,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_FLUX_ID_CMD_2419H           =     1049,

    SEV_OBJ_MPD_PRM_IMMI_VOLT_CMD_L0_241AH          =     1050,
    SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_L0_241BH           =     1051,
    SEV_OBJ_MPD_PRM_IMMI_L0_DEC_TIM_241CH           =     1052,

    SEV_OBJ_MPD_PRM_IMMI_IA_CMD_LM_RR_241DH         =     1053,
    SEV_OBJ_MPD_PRM_IMMI_FRE_CMD_LM_RR_241EH        =     1054,
    SEV_OBJ_MPD_PRM_IMMI_INTEG_CYC_TIM_241FH        =     1055,

    SEV_OBJ_IMFOB_PRM_KPM_2420H                     =     1056,
    SEV_OBJ_IMFOB_PRM_KIM_2421H                     =     1057,
    SEV_OBJ_IMFOB_PRM_SPD_DIFF_NUM_2422H            =     1058,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_ADC_PRM_KLPF_TEMPR_2423H            =     1059,

    SEV_OBJ_MFJ_PRM_HOME_FAIL_OUT_TIM_2424H         =     1060,
    SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_OFST_2425H        =     1061,
    SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_OFST_2426H         =     1062,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_DOB_PRM_ZERO_SPDR_TIM_2427H             =     1063,
    SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_EX_2428H           =     1064,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_IDF_PRM_PRBS_UPD_NUM_2429H          =     1065,
    SEV_OBJ_EBAP_FPC_PRM_PRE_RISE_LIM_242AH         =     1066,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_SPO_ALM_HOLD_TIM_242BH      =     1067,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_IOO_MASK_242CH =     1068,
    SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_WD_TIM_242DH   =     1069,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_MFJ_PRM_KPF_242EH                       =     1070,
    SEV_OBJ_MFJ_PRM_KIF_242FH                       =     1071,
    SEV_OBJ_MFJ_PRM_KDF_2430H                       =     1072,

    SEV_OBJ_MFJ_PRM_DO_FP_LIM_2431H                 =     1073,
    SEV_OBJ_MFJ_PRM_PO_FP_LIM_2432H                 =     1074,

    SEV_OBJ_MFJ_PRM_DFPE_LIM_2433H                  =     1075,
    SEV_OBJ_MFJ_PRM_FP_ERR_LIM_2434H                =     1076,
    SEV_OBJ_MFJ_PRM_KLPF_DFPE_2435H                 =     1077,
    SEV_OBJ_MFJ_PRM_FPSTOP_SPD_LIM_2436H            =     1078,
    SEV_OBJ_MFJ_PRM_FPEST_DELAY_TIM_2437H           =     1079,                                                // flux position estimate delay time | unit[TS]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_RSV_PRM_CFG_OPT_ALL_2438H           =     1080,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_ULIM_2439H     =     1081,
    SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_LLIM_243AH     =     1082,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_PRE_LLIM_243BH              =     1083,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    PRM_CMP1_REG_CTRL_LOW_243CH                     =     1084,
    PRM_CMP1_REG_CTRL_HIGH_243DH                    =     1085,
    PRM_CMP1_POS_NUM_243EH                          =     1086,
    PRM_CMP1_PULSE_CTRL_243FH                       =     1087,
    PRM_CMP1_POS_START_LOW_2440H                    =     1088,
    PRM_CMP1_POS_START_HIGH_2441H                   =     1089,
    PRM_CMP1_POS_INIT_LOW_2442H                     =     1090,
    PRM_CMP1_POS_INIT_HIGH_2443H                    =     1091,

    PRM_CMP2_REG_CTRL_LOW_2444H                     =     1092,
    PRM_CMP2_REG_CTRL_HIGH_2445H                    =     1093,
    PRM_CMP2_POS_NUM_2446H                          =     1094,
    PRM_CMP2_PULSE_CTRL_2447H                       =     1095,
    PRM_CMP2_POS_START_LOW_2448H                    =     1096,
    PRM_CMP2_POS_START_HIGH_2449H                   =     1097,
    PRM_CMP2_POS_INIT_LOW_244AH                     =     1098,
    PRM_CMP2_POS_INIT_HIGH_244BH                    =     1099,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_EXT_FALT_IOI_MASK_244CH    =     1100,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_PREC_PRM_KDP_244DH                      =     1101,
    SEV_OBJ_PREC_PRM_KLPF_DPO_244EH                 =     1102,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_CTL_PRM_KPD_244FH                   =     1103,
    SEV_OBJ_POS_CTL_PRM_KPI_2450H                   =     1104,
    SEV_OBJ_POS_CTL_PRM_KLPF_DPERR_2451H            =     1105,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    PRM_PULSE_SCALING2_DENOMINATOR_HIGH_2452H       =     1106,
    PRM_PULSE_SCALING2_DENOMINATOR_LOW_2453H        =     1107,
    PRM_PULSE_SCALING2_NUMERATOR_HIGH_2454H         =     1108,
    PRM_PULSE_SCALING2_NUMERATOR_LOW_2455H          =     1109,

    PRM_PULSE_SCALING2_DENOMINATOR_HIGH_SEC_2456H   =     1110,
    PRM_PULSE_SCALING2_DENOMINATOR_LOW_SEC_2457H    =     1111,
    PRM_PULSE_SCALING2_NUMERATOR_HIGH_SEC_2458H     =     1112,
    PRM_PULSE_SCALING2_NUMERATOR_LOW_SEC_2459H      =     1113,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_FOLDBK_ICONT_245AH          =     1114,
    SEV_OBJ_CUR_PRO_PRM_FOLDBK_IPEAK_245BH          =     1115,
    SEV_OBJ_CUR_PRO_PRM_FOLDBK_IFAULT_245CH         =     1116,
    SEV_OBJ_CUR_PRO_PRM_FOLDBK_IWARN_245DH          =     1117,

    SEV_OBJ_CUR_PRO_PRM_FOLDBK_RMP_STEP_245EH       =     1118,
    SEV_OBJ_CUR_PRO_PRM_FOLDBK_KG_RECV_245FH        =     1119,

    SEV_OBJ_CUR_PRO_PRM_FOLDBK_DELAY_TIM_2460H      =     1120,
    SEV_OBJ_CUR_PRO_PRM_FOLDBK_TF_TIM_2461H         =     1121,
    SEV_OBJ_CUR_PRO_PRM_FOLDBK_RECOVER_TIM_2462H    =     1122,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PWR_PRM_DB_CURR_DIR_LIM_2463H       =     1123,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_CFG_OPT_ALL_2464H          =     1124,
    SEV_OBJ_POS_APIO_PRM_KCMD_TO_DAC_2465H          =     1125,
    SEV_OBJ_POS_APIO_PRM_VDAC_OFST_2466H            =     1126,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VEL_IDF_PRM_SQUARE_DELAY_TIM_2467H      =     1127,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_PRE_HOLD_DELAY_TIM_2468H   =     1128,
    SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_SPACE_2469H       =     1129,
    SEV_OBJ_EBAP_FPC_PRM_VSW_POS_SPACE_246AH        =     1130,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_VADC_OFST2_246BH           =     1131,
    SEV_OBJ_POS_APIO_PRM_ADC_SFPL_ULIM_246CH        =     1132,
    SEV_OBJ_POS_APIO_PRM_ADC_SFPL_LLIM_246DH        =     1133,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_WIN_TIM_246EH    =     1134,
    SEV_OBJ_EBAP_APM_PRM_POS_REACH_FLAG_TIM_246FH   =     1135,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_MOT_WARN_TP_LIM_2470H       =     1136,
    SEV_OBJ_CUR_PRO_PRM_HEV_TP_LIM_2471H            =     1137,
    SEV_OBJ_CUR_PRO_PRM_HEV_WARN_TP_LIM_2472H       =     1138,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_ADC_PRM_KT_HW_ENV_2473H             =     1139,
    SEV_OBJ_CUR_ADC_PRM_T_HW_ENV_OFST_2474H         =     1140,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_IDR_HEAT_COMP_2475H         =     1141,
    SEV_OBJ_POS_SEQ_PRM_IDR_RMP_DETA_2476H          =     1142,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_SEQ_PRM_CFG_OPT3_ALL_2477H          =     1143,
    SEV_OBJ_POS_SEQ_PRM_ZCAP_SPD_LIM_2478H          =     1144,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRM_KG_CGTC_TBL_2479H               =     1145,

    SEV_OBJ_CUR_PRM_CGTBL_OFST_247AH                =     1146,
    SEV_OBJ_CUR_PRM_CGTBL_OFST2_247BH               =     1147,
    SEV_OBJ_CUR_PRM_CGTC_SIN_OFST2_247CH            =     1148,
    SEV_OBJ_CUR_PRM_CGTC_SIN2_OFST2_247DH           =     1149,

    SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN_247EH             =     1150,
    SEV_OBJ_CUR_PRM_AMP2_CGTC_SIN2_247FH            =     1151,
    SEV_OBJ_CUR_PRM_OFST_SW_SPD_LIM_2480H           =     1152,
    SEV_OBJ_CUR_PRM_OFST_SW_TIM_2481H               =     1153,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_PREC_PRM_KG_FST_2482H                   =     1154,
    SEV_OBJ_PREC_PRM_KG_SEC_2483H                   =     1155,

    SEV_OBJ_PREC_PRM_KG_SW_TIM_2484H                =     1156,
    SEV_OBJ_PREC_PRM_KG_SW_PERR_ULIM_2485H          =     1157,
    SEV_OBJ_PREC_PRM_KG_SW_PERR_LLIM_2486H          =     1158,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_CFG_OPT2_ALL_2487H         =     1159,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_PRO_PRM_DEFS_ERR_LIM_2488H          =     1160,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_CTL_PRM_FN_THD_2489H                =     1161,
    SEV_OBJ_POS_CTL_PRM_KP_SW_DT_SPD_248AH          =     1162,

    SEV_OBJ_VEL_CTL_PRM_FN_THD_248BH                =     1163,
    SEV_OBJ_VEL_CTL_PRM_TI_THD_248CH                =     1164,
    SEV_OBJ_VEL_CTL_PRM_KVI_SW_DT_SPD_248DH         =     1165,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_POS_APIO_PRM_SS1_CMD_IOI_MASK_248EH     =     1166,
    SEV_OBJ_POS_APIO_PRM_SS2_CMD_IOI_MASK_248FH     =     1167,

    SEV_OBJ_POS_APIO_PRM_SLS1_CMD_IOI_MASK_2490H    =     1168,
    SEV_OBJ_POS_APIO_PRM_SLS2_CMD_IOI_MASK_2491H    =     1169,
    SEV_OBJ_POS_APIO_PRM_SLS3_CMD_IOI_MASK_2492H    =     1170,
    SEV_OBJ_POS_APIO_PRM_SLS4_CMD_IOI_MASK_2493H    =     1171,

    SEV_OBJ_POS_APIO_PRM_ACK_CMD_IOI_MASK_2494H     =     1172,

    SEV_OBJ_POS_APIO_PRM_SS1_ACT_IOO_MASK_2495H     =     1173,
    SEV_OBJ_POS_APIO_PRM_SS2_ACT_IOO_MASK_2496H     =     1174,

    SEV_OBJ_POS_APIO_PRM_SLS1_ACT_IOO_MASK_2497H    =     1175,
    SEV_OBJ_POS_APIO_PRM_SLS2_ACT_IOO_MASK_2498H    =     1176,
    SEV_OBJ_POS_APIO_PRM_SLS3_ACT_IOO_MASK_2499H    =     1177,
    SEV_OBJ_POS_APIO_PRM_SLS4_ACT_IOO_MASK_249AH    =     1178,

    SEV_OBJ_POS_APIO_PRM_SOS_ACT_IOO_MASK_249BH     =     1179,
    SEV_OBJ_POS_APIO_PRM_STO_ACT_IOO_MASK_249CH     =     1180,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_SAFE_PRM_CFG_OPT_ALL_249DH              =     1181,
    SEV_OBJ_SAFE_PRM_SS_TO_STO_TIM_249EH            =     1182,
    SEV_OBJ_SAFE_PRM_SS_ZSPD_LIM_249FH              =     1183,
    SEV_OBJ_SAFE_PRM_SS_ZSPD_WIN_TIM_24A0H          =     1184,

    SEV_OBJ_SAFE_PRM_SS_DELAY_TIM_24A1H             =     1185,
    SEV_OBJ_SAFE_PRM_SS_RMP_ALM_TIM_24A2H           =     1186,
    SEV_OBJ_SAFE_PRM_SS_RMP_SPD_ERR_LIM_24A3H       =     1187,

    SEV_OBJ_SAFE_PRM_SOS_SPD_CHG_LIM_24A4H          =     1188,
    SEV_OBJ_SAFE_PRM_SOS_POS_CHG_LIM_24A5H          =     1189,
    SEV_OBJ_SAFE_PRM_SOS_ALM_WIN_TIM_24A6H          =     1190,

    SEV_OBJ_SAFE_PRM_SLS_DELAY_TIM_24A7H            =     1191,
    SEV_OBJ_SAFE_PRM_SLS_FILT_TIM_24A8H             =     1192,

    SEV_OBJ_SAFE_PRM_SLS1_SPD_LIM_24A9H             =     1193,
    SEV_OBJ_SAFE_PRM_SLS2_SPD_LIM_24AAH             =     1194,
    SEV_OBJ_SAFE_PRM_SLS3_SPD_LIM_24ABH             =     1195,
    SEV_OBJ_SAFE_PRM_SLS4_SPD_LIM_24ACH             =     1196,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_EBAP_FPC_PRM_K_POS_TO_PRE_24ADH         =     1197,
    SEV_OBJ_EBAP_FPC_PRM_PRE_OBS_OFST_24AEH         =     1198,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_PMT_OBJ_DICT_MAX   
}tServPmtObjDictId;


//#########################################################################################################
// system parameter macro enum define
//#########################################################################################################
typedef enum
{
    SEV_OBJ_CUR_MOT_TS_2800H                        =      0,
    PRM_STATION_STATION_ID_2801H                    =      1,
    PRM_STATION_AUTO_MODE_ID_2802H                  =      2,
    SEV_OBJ_CUR_PRO_PRM_DRV_OL_TF_2803H             =      3,
    SEV_OBJ_CUR_PRO_PRM_DRV_I_RATE_2804H            =      4,

    SEV_OBJ_CUR_ADC_PRM_KIA_ADJ_2805H               =      5,
    SEV_OBJ_CUR_ADC_PRM_KIB_ADJ_2806H               =      6,
    SEV_OBJ_CUR_ADC_PRM_KIC_ADJ_2807H               =      7,

    SEV_OBJ_CUR_ADC_PRM_ADC_IN_SEL_2808H            =      8,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SYS_PMT_OBJ_DICT_MAX
}tSysPmtObjDictId;



//#########################################################################################################
// servo variable macro enum define
//#########################################################################################################

typedef enum
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_CHD_VAR_ACT_ON_3000H                        =     0,
    SEV_CHD_VAR_SEC_ON_3001H                        =     1,
    SEV_CHD_VAR_SOFT_ST_ON_3002H                    =     2,
    SEV_CHD_VAR_SERVO_READY_3003H                   =     3,
    SEV_CHD_VAR_CURR_ID_3004H                       =     4,
    SEV_CHD_VAR_CMD_ID_3005H                        =     5,
    SEV_CHD_VAR_CURR_STATE_3006H                    =     6,
    SEV_CHD_VAR_IDR_TMP_3007H                       =     7,
    SEV_CHD_VAR_IQR_TMP_3008H                       =     8,
    SEV_CHD_VAR_SPDR_TMP_3009H                      =     9,

    SEV_CHD_VAR_POSR_TMP_300AH                      =     10,
    SEV_CHD_VAR_UDR_TMP_300BH                       =     11,
    SEV_CHD_VAR_UQR_TMP_300CH                       =     12,
    SEV_CHD_VAR_UAR_TMP_300DH                       =     13,
    SEV_CHD_VAR_UBR_TMP_300EH                       =     14,
    SEV_CHD_VAR_UCR_TMP_300FH                       =     15,
    SEV_CHD_VAR_POS_ADJR_TMP_3010H                  =     16,
    SEV_CHD_VAR_ACT_ON_TMP_3011H                    =     17,
    SEV_CHD_VAR_CMD_ID_TMP_3012H                    =     18,
    SEV_CHD_VAR_REF_UPD_FLAG_3013H                  =     19,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_TASK_VAR_ID_REF_3014H                       =     20,
    SEV_TASK_VAR_IQ_REF_3015H                       =     21,
    SEV_TASK_VAR_SPD_REF_3016H                      =     22,
    SEV_TASK_VAR_POS_REF_3017H                      =     23,
    SEV_TASK_VAR_UD_REF_3018H                       =     24,
    SEV_TASK_VAR_UQ_REF_3019H                       =     25,
    SEV_TASK_VAR_UA_REF_301AH                       =     26,
    SEV_TASK_VAR_UB_REF_301BH                       =     27,
    SEV_TASK_VAR_UC_REF_301CH                       =     28,
    SEV_TASK_VAR_POS_ADJ_REF_301DH                  =     29,
    SEV_TASK_VAR_PWM_EN_FLAG_301EH                  =     30,
    SEV_TASK_VAR_CLR_STS_301FH                      =     31,
    SEV_TASK_VAR_IDLE_CNT_3020H                     =     32,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_ADC_IA_3021H                    =     33,
    SEV_OBJ_VAR_CUR_ADC_IB_3022H                    =     34,
    SEV_OBJ_VAR_CUR_ADC_IC_3023H                    =     35,
    SEV_OBJ_VAR_CUR_ADC_IA_IN_3024H                 =     36,
    SEV_OBJ_VAR_CUR_ADC_IB_IN_3025H                 =     37,
    SEV_OBJ_VAR_CUR_ADC_IC_IN_3026H                 =     38,
    SEV_OBJ_VAR_CUR_ADC_CURR_ADJ_FLAG_3027H         =     39,
    SEV_OBJ_VAR_CUR_ADC_VDC_3028H                   =     40,
    SEV_OBJ_VAR_CUR_ADC_VDC_IN_3029H                =     41,

    SEV_OBJ_VAR_CUR_ADC_PRE_302AH                   =     42,
    SEV_OBJ_VAR_CUR_ADC_PRE_IN_302BH                =     43,
    SEV_OBJ_VAR_CUR_ADC_T_RTF_302CH                 =     44,
    SEV_OBJ_VAR_CUR_ADC_T_IGBT_302DH                =     45,
    SEV_OBJ_VAR_CUR_ADC_T_RTF_IN_302EH              =     46,
    SEV_OBJ_VAR_CUR_ADC_T_IGBT_IN_302FH             =     47,
    SEV_OBJ_VAR_CUR_ADC_T_MOT_3030H                 =     48,
    SEV_OBJ_VAR_CUR_ADC_T_MOT_IN_3031H              =     49,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_SPD_3032H                   =     50,
    SEV_OBJ_VAR_CUR_RSV_DIF_SPD_3033H               =     51,
    SEV_OBJ_VAR_CUR_RSV_MOT_SPD_3034H               =     52,
    SEV_OBJ_VAR_CUR_RSV_DPOS_3035H                  =     53,
    SEV_OBJ_VAR_CUR_RSV_ACC_POS_3036H               =     54,
    SEV_OBJ_VAR_CUR_RSV_POS_CNT_3037H               =     55,
    SEV_OBJ_VAR_CUR_RSV_POS_CNT_LAST_3038H          =     56,
    SEV_OBJ_VAR_CUR_RSV_POS_IN_3039H                =     57,
    SEV_OBJ_VAR_CUR_RSV_POS_303AH                   =     58,
    SEV_OBJ_VAR_CUR_RSV_POS_LST_303BH               =     59,
    SEV_OBJ_VAR_CUR_RSV_POS_ELEC_303CH              =     60,
    SEV_OBJ_VAR_CUR_RSV_POS_ELEC2_303DH             =     61,
    SEV_OBJ_VAR_CUR_RSV_DPULR_303EH                 =     62,
    SEV_OBJ_VAR_CUR_RSV_PULR_CNT_303FH              =     63,
    SEV_OBJ_VAR_CUR_RSV_PULR_CNT_LAST_3040H         =     64,
    SEV_OBJ_VAR_CUR_RSV_PULR_3041H                  =     65,
    SEV_OBJ_VAR_CUR_RSV_STS_FLAG_ALL_3042H          =     66,
    SEV_OBJ_VAR_CUR_RSV_FAIL_CNT_3043H              =     67,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_ALM_FLAG_3044H              =     68,
    SEV_OBJ_VAR_CUR_PRO_ALM_CODE_ALL_3045H          =     69,
    SEV_OBJ_VAR_CUR_PRO_ENC_INFO_ALL_3046H          =     70,
    SEV_OBJ_VAR_CUR_PRO_OL_OUT_3047H                =     71,
    SEV_OBJ_VAR_CUR_PRO_OC_OUT_3048H                =     72,
    SEV_OBJ_VAR_CUR_PRO_VDC_OUT_3049H               =     73,
    SEV_OBJ_VAR_CUR_PRO_BK_FLAG_304AH               =     74,
    SEV_OBJ_VAR_CUR_PRO_T_IGBT_OUT_304BH            =     75,
    SEV_OBJ_VAR_CUR_PRO_T_RTF_OUT_304CH             =     76,
    SEV_OBJ_VAR_CUR_PRO_T_MOT_OUT_304DH             =     77,
    SEV_OBJ_VAR_CUR_PRO_SPD_OUT_304EH               =     78,
    SEV_OBJ_VAR_CUR_PRO_IQ_ERR_304FH                =     79,
    SEV_OBJ_VAR_CUR_PRO_IQ_ERR_OUT_3050H            =     80,
    SEV_OBJ_VAR_CUR_PRO_POWER_ALM_INF_ALL_3051H     =     81,
    SEV_OBJ_VAR_CUR_PRO_PHA_IN_BK_VALUE_3052H       =     82,
    SEV_OBJ_VAR_CUR_PRO_SELF_CHECK_FLAG_3053H       =     83,
    SEV_OBJ_VAR_CUR_PRO_WARN_CODE_ALL_3054H         =     84,
    SEV_OBJ_VAR_CUR_PRO_RETRA_FLAG_3055H            =     85,
    SEV_OBJ_VAR_CUR_PRO_RETRA_CURR_LIM_3056H        =     86,
    SEV_OBJ_VAR_CUR_SPD_ERR_ABS_3057H               =     87,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PWR_VBUS_3058H                  =     88,
    SEV_OBJ_VAR_CUR_PWR_VBUS2_3059H                 =     89,
    SEV_OBJ_VAR_CUR_PWR_SOFT_START_FLAG_305AH       =     90,
    SEV_OBJ_VAR_CUR_PWR_SAFE_SEQ_305BH              =     91,
    SEV_OBJ_VAR_CUR_PWR_DB_MOD_305CH                =     92,
    SEV_OBJ_VAR_CUR_PWR_DB_ON_FLAG_305DH            =     93,
    SEV_OBJ_VAR_CUR_PWR_DYN_BRAK_FLAG_305EH         =     94,
    SEV_OBJ_VAR_CUR_PWR_OUT_BRAK_FLAG_305FH         =     95,
    SEV_OBJ_VAR_CUR_PWR_IDB_3060H                   =     96,
    SEV_OBJ_VAR_CUR_PWR_IDB_REF_3061H               =     97,
    SEV_OBJ_VAR_CUR_PWR_UDB_3062H                   =     98,
    SEV_OBJ_VAR_CUR_PWR_IDB_S_3063H                 =     99,
    SEV_OBJ_VAR_CUR_PWR_IDBI_S_3064H                =     100,
    SEV_OBJ_VAR_CUR_PWR_ACT_RES_OB_FLAG_3065H       =     101,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_CTL_ID_3066H                    =     102,
    SEV_OBJ_VAR_CUR_CTL_IQ_3067H                    =     103,
    SEV_OBJ_VAR_CUR_CTL_ID_REF_3068H                =     104,
    SEV_OBJ_VAR_CUR_CTL_IQ_REF_3069H                =     105,
    SEV_OBJ_VAR_CUR_CTL_UD_306AH                    =     106,
    SEV_OBJ_VAR_CUR_CTL_UQ_306BH                    =     107,
    SEV_OBJ_VAR_CUR_CTL_ID_S_306CH                  =     108,
    SEV_OBJ_VAR_CUR_CTL_IQ_S_306DH                  =     109,
    SEV_OBJ_VAR_CUR_CTL_IDI_S_306EH                 =     110,
    SEV_OBJ_VAR_CUR_CTL_IQI_S_306FH                 =     111,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_OVM_VA_3070H                    =     112,
    SEV_OBJ_VAR_CUR_OVM_VB_3071H                    =     113,
    SEV_OBJ_VAR_CUR_OVM_VC_3072H                    =     114,
    SEV_OBJ_VAR_CUR_OVM_DA_3073H                    =     115,
    SEV_OBJ_VAR_CUR_OVM_DB_3074H                    =     116,
    SEV_OBJ_VAR_CUR_OVM_DC_3075H                    =     117,
    SEV_OBJ_VAR_CUR_OVM_TA_3076H                    =     118,
    SEV_OBJ_VAR_CUR_OVM_TB_3077H                    =     119,
    SEV_OBJ_VAR_CUR_OVM_TC_3078H                    =     120,
    SEV_OBJ_VAR_CUR_OVM_VOLT_S_3079H                =     121,
    SEV_OBJ_VAR_CUR_OVM_THETA_E_307AH               =     122,
    SEV_OBJ_VAR_CUR_OVM_SEC_NUM_307BH               =     123,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_DCOP_VPHI_307CH                 =     124,
    SEV_OBJ_VAR_CUR_DCOP_VLWD_307DH                 =     125,
    SEV_OBJ_VAR_CUR_DCOP_VLWQ_307EH                 =     126,
    SEV_OBJ_VAR_CUR_DCOP_VRD_307FH                  =     127,
    SEV_OBJ_VAR_CUR_DCOP_VRQ_3080H                  =     128,

    SEV_OBJ_VAR_CUR_DTCP_DCU_3081H                  =     129,
    SEV_OBJ_VAR_CUR_DTCP_DCV_3082H                  =     130,
    SEV_OBJ_VAR_CUR_DTCP_DCW_3083H                  =     131,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_FWK_UD_3084H                    =     132,
    SEV_OBJ_VAR_CUR_FWK_UQ_3085H                    =     133,
    SEV_OBJ_VAR_CUR_FWK_V_R_3086H                   =     134,
    SEV_OBJ_VAR_CUR_FWK_IDC_3087H                   =     135,
    SEV_OBJ_VAR_CUR_FWK_FW_S_3088H                  =     136,
    SEV_OBJ_VAR_CUR_FWK_FWI_S_3089H                 =     137,
    SEV_OBJ_VAR_CUR_FWK_IQR_MAX_308AH               =     138,
    SEV_OBJ_VAR_CUR_FWK_IQC_TMP_308BH               =     139,

    SEV_OBJ_VAR_CUR_UD_308CH                        =     140,
    SEV_OBJ_VAR_CUR_UQ_308DH                        =     141,
    SEV_OBJ_VAR_CUR_UA_308EH                        =     142,
    SEV_OBJ_VAR_CUR_UB_308FH                        =     143,
    SEV_OBJ_VAR_CUR_UC_3090H                        =     144,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_VRF_VAR0_IN_3091H               =     145,
    SEV_OBJ_VAR_VEL_VRF_VAR0_OUT_3092H              =     146,
    SEV_OBJ_VAR_VEL_VRF_VAR1_IN_3093H               =     147,
    SEV_OBJ_VAR_VEL_VRF_VAR1_OUT_3094H              =     148,
    SEV_OBJ_VAR_VEL_VRF_VAR0_X1_3095H               =     149,
    SEV_OBJ_VAR_VEL_VRF_VAR1_X1_3096H               =     150,
    SEV_OBJ_VAR_VEL_VRF_RMP_OUT_3097H               =     151,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_CTL_SPD_FB_3098H                =     152,
    SEV_OBJ_VAR_VEL_CTL_SPD_REF_3099H               =     153,
    SEV_OBJ_VAR_VEL_CTL_SPD_ERR_309AH               =     154,
    SEV_OBJ_VAR_VEL_CTL_XWKP_309BH                  =     155,
    SEV_OBJ_VAR_VEL_CTL_XWKI_309CH                  =     156,
    SEV_OBJ_VAR_VEL_CTL_TQR_309DH                   =     157,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_TRF_VAR0_IN_309EH               =     158,
    SEV_OBJ_VAR_VEL_TRF_VAR0_OUT_309FH              =     159,
    SEV_OBJ_VAR_VEL_TRF_VAR1_IN_30A0H               =     160,
    SEV_OBJ_VAR_VEL_TRF_VAR1_OUT_30A1H              =     161,
    SEV_OBJ_VAR_VEL_TRF_VAR2_IN_30A2H               =     162,
    SEV_OBJ_VAR_VEL_TRF_VAR2_OUT_30A3H              =     163,
    SEV_OBJ_VAR_VEL_TRF_VAR3_IN_30A4H               =     164,
    SEV_OBJ_VAR_VEL_TRF_VAR3_OUT_30A5H              =     165,
    SEV_OBJ_VAR_VEL_TRF_VAR4_IN_30A6H               =     166,
    SEV_OBJ_VAR_VEL_TRF_VAR4_OUT_30A7H              =     167,
    SEV_OBJ_VAR_VEL_TRF_VAR5_IN_30A8H               =     168,
    SEV_OBJ_VAR_VEL_TRF_VAR5_OUT_30A9H              =     169,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_NLC_XWKD_30AAH                  =     170,
    SEV_OBJ_VAR_VEL_NLC_XWKN_30ABH                  =     171,
    SEV_OBJ_VAR_VEL_NLC_XWKP_30ACH                  =     172,
    SEV_OBJ_VAR_VEL_NLC_XWKI_30ADH                  =     173,
    SEV_OBJ_VAR_VEL_NLC_XWKU_30AEH                  =     174,
    SEV_OBJ_VAR_VEL_NLC_KU_30AFH                    =     175,
    SEV_OBJ_VAR_VEL_NLC_KU_LST_30B0H                =     176,
    SEV_OBJ_VAR_VEL_NLC_KU_DETA_30B1H               =     177,
    SEV_OBJ_VAR_VEL_NLC_KU_CMD_30B2H                =     178,
    SEV_OBJ_VAR_VEL_NLC_TQR_30B3H                   =     179,
    SEV_OBJ_VAR_VEL_NLC_AV_POS_ERR_30B4H            =     180,
    SEV_OBJ_VAR_VEL_NLC_AV_POS_ERR_LST_30B5H        =     181,
    SEV_OBJ_VAR_VEL_NLC_BP_OUT_30B6H                =     182,
    SEV_OBJ_VAR_VEL_NLC_AV_COMP_30B7H               =     183,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_ATN_IQR_HPF_OUT_30B8H           =     184,
    SEV_OBJ_VAR_VEL_ATN_MOV_DELAY_CNT_30B9H         =     185,
    SEV_OBJ_VAR_VEL_ATN_RT_PCMD_30BAH               =     186,
    SEV_OBJ_VAR_VEL_ATN_DPCMD_30BBH                 =     187,
    SEV_OBJ_VAR_VEL_ATN_FORB_STATE_30BCH            =     188,
    SEV_OBJ_VAR_VEL_ATN_UPD_STATE_30BDH             =     189,
    SEV_OBJ_VAR_VEL_ATN_SORD_STATE_30BEH            =     190,
    SEV_OBJ_VAR_VEL_ATN_FGD_30BFH                   =     191,
    SEV_OBJ_VAR_VEL_ATN_FGN_30C0H                   =     192,
    SEV_OBJ_VAR_VEL_ATN_FGP_30C1H                   =     193,
    SEV_OBJ_VAR_VEL_ATN_FGI_30C2H                   =     194,
    SEV_OBJ_VAR_VEL_ATN_FINISH_FLAG_30C3H           =     195,
    SEV_OBJ_VAR_VEL_ATN_JUDG_FLAG_30C4H             =     196,
    SEV_OBJ_VAR_VEL_ATN_UPD_FLAG_30C5H              =     197,
    SEV_OBJ_VAR_VEL_ATN_UN_STAB_FLAG_ALL_30C6H      =     198,
    SEV_OBJ_VAR_VEL_ATN_FNV_UPD_STATE_30C7H         =     199,
    SEV_OBJ_VAR_VEL_ATN_FNV_RT_30C8H                =     200,
    SEV_OBJ_VAR_VEL_ATN_UN_STAB_CNT_30C9H           =     201,
    SEV_OBJ_VAR_VEL_ATN_SPD_CMD_30CAH               =     202,
    SEV_OBJ_VAR_VEL_ATN_JM_IDF_STATE_30CBH          =     203,
    SEV_OBJ_VAR_VEL_ATN_JM_IDF_FINISH_FLAG_30CCH    =     204,
    SEV_OBJ_VAR_VEL_ATN_DELAY_CNT_30CDH             =     205,
    SEV_OBJ_VAR_VEL_ATN_SPD_RMP_OUT_30CEH           =     206,
    SEV_OBJ_VAR_VEL_ATN_JRATE_30CFH                 =     207,
    SEV_OBJ_VAR_VEL_ATN_JALL_30D0H                  =     208,
    SEV_OBJ_VAR_VEL_ATN_IQ_SUM_30D1H                =     209,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_IDF_EXCI_INX_30D2H              =     210,
    SEV_OBJ_VAR_VEL_IDF_CURR_CMD_30D3H              =     211,
    SEV_OBJ_VAR_VEL_IDF_CURR_REF_30D4H              =     212,
    SEV_OBJ_VAR_VEL_IDF_ID_REF_30D5H                =     213,
    SEV_OBJ_VAR_VEL_IDF_IQ_REF_30D6H                =     214,
    SEV_OBJ_VAR_VEL_IDF_DELAY_CNT_30D7H             =     215,
    SEV_OBJ_VAR_VEL_IDF_DELAY_FINISH_FLAG_30D8H     =     216,
    SEV_OBJ_VAR_VEL_IDF_MOV_FINISH_FLAG_30D9H       =     217,
    SEV_OBJ_VAR_VEL_IDF_SPD_CMD_30DAH               =     218,
    SEV_OBJ_VAR_VEL_IDF_SPD_REF_30DBH               =     219,
    SEV_OBJ_VAR_VEL_IDF_MOV_PERIOD_CNT_30DCH        =     220,
    SEV_OBJ_VAR_VEL_IDF_MOV_TOTAL_CNT_30DDH         =     221,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_FIT_IDX_30DEH                   =     222,
    SEV_OBJ_VAR_POS_FIT_KSUB_30DFH                  =     223,
    SEV_OBJ_VAR_POS_FIT_SUMX_30E0H                  =     224,
    SEV_OBJ_VAR_POS_FIT_REMX_30E1H                  =     225,
    SEV_OBJ_VAR_POS_FIT_ZCNTX_30E2H                 =     226,
    SEV_OBJ_VAR_POS_FIT_VAR0_IN_30E3H               =     227,
    SEV_OBJ_VAR_POS_FIT_VAR0_OUT_30E4H              =     228,
    SEV_OBJ_VAR_POS_FIT_VAR1_IN_30E5H               =     229,
    SEV_OBJ_VAR_POS_FIT_VAR1_OUT_30E6H              =     230,
    SEV_OBJ_VAR_POS_FIT_VAR2_IN_30E7H               =     231,
    SEV_OBJ_VAR_POS_FIT_VAR2_OUT_30E8H              =     232,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_CTL_ERR_30E9H                   =     233,
    SEV_OBJ_VAR_POS_CTL_XWKP_30EAH                  =     234,
    SEV_OBJ_VAR_POS_CTL_SPDR_30EBH                  =     235,
    SEV_OBJ_VAR_POS_CTL_MOT_POS_30ECH               =     236,
    SEV_OBJ_VAR_POS_CTL_MOT_POS_LST_30EDH           =     237,
    SEV_OBJ_VAR_POS_CTL_DPOS_30EEH                  =     238,
    SEV_OBJ_VAR_POS_CTL_KP_DETA_30EFH               =     239,
    SEV_OBJ_VAR_POS_CTL_KP_CMD_30F0H                =     240,
    SEV_OBJ_VAR_VEL_NLC_POS_ERR_30F1H               =     241,
    SEV_OBJ_VAR_VEL_NLC_POS_ERR_LST_30F2H           =     242,
    SEV_OBJ_VAR_VEL_NLC_SPD_ERR_30F3H               =     243,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_FFD_SPDR_30F4H                  =     244,
    SEV_OBJ_VAR_POS_FFD_SPDR_LST_30F5H              =     245,
    SEV_OBJ_VAR_POS_FFD_TQR_30F6H                   =     246,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_STOP_FLAG_30F7H             =     247,
    SEV_OBJ_VAR_POS_SEQ_VCMD_IN_30F8H               =     248,
    SEV_OBJ_VAR_POS_SEQ_ABS_SPD_30F9H               =     249,
    SEV_OBJ_VAR_POS_SEQ_FIX_POS_FLAG_30FAH          =     250,
    SEV_OBJ_VAR_POS_SEQ_PCMD_IN_30FBH               =     251,
    SEV_OBJ_VAR_POS_SEQ_PCMD_IN_LST_30FCH           =     252,
    SEV_OBJ_VAR_POS_SEQ_PCMD_FIX_30FDH              =     253,
    SEV_OBJ_VAR_POS_SEQ_FIX_POS_ERR_30FEH           =     254,
    SEV_OBJ_VAR_POS_SEQ_DPCMD_IN_30FFH              =     255,
    SEV_OBJ_VAR_POS_SEQ_DPCMD_3100H                 =     256,
    SEV_OBJ_VAR_POS_SEQ_PCMD_OUT_3101H              =     257,
    SEV_OBJ_VAR_POS_SEQ_PCMD_OUT_LST_3102H          =     258,
    SEV_OBJ_VAR_POS_SEQ_CCMD_IN_3103H               =     259,
    SEV_OBJ_VAR_POS_SEQ_CCMD_OUT_3104H              =     260,
    SEV_OBJ_VAR_POS_SEQ_IQ_CMD_3105H                =     261,
    SEV_OBJ_VAR_POS_SEQ_CTL_WORD_ALL_3106H          =     262,
    SEV_OBJ_VAR_POS_SEQ_STS_WORD_ALL_3107H          =     263,
    SEV_OBJ_VAR_POS_SEQ_MOV_REC_STATE_3108H         =     264,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_MKR_ENDF_3109H                  =     265,
    SEV_OBJ_VAR_POS_MKR_VPX_310AH                   =     266,
    SEV_OBJ_VAR_POS_MKR_VPXREM_310BH                =     267,
    SEV_OBJ_VAR_POS_MKR_AVP_310CH                   =     268,
    SEV_OBJ_VAR_POS_MKR_N_310DH                     =     269,
    SEV_OBJ_VAR_POS_MKR_REM_310EH                   =     270,
    SEV_OBJ_VAR_POS_MKR_PCMD_OUT_310FH              =     271,
    SEV_OBJ_VAR_POS_MKR_PCMD_ERR_3110H              =     272,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_GEAR_PCMDA_3111H                =     273,
    SEV_OBJ_VAR_POS_GEAR_PCMDB_3112H                =     274,
    SEV_OBJ_VAR_POS_GEAR_PCMD_REM_3113H             =     275,
    SEV_OBJ_VAR_POS_GEAR_PLS_REM_3114H              =     276,
    SEV_OBJ_VAR_POS_GEAR_PFBK_REM_3115H             =     277,
    SEV_OBJ_VAR_POS_GEAR_PERA_3116H                 =     278,
    SEV_OBJ_VAR_POS_GEAR_PERB_3117H                 =     279,
    SEV_OBJ_VAR_POS_GEAR_PFBC_3118H                 =     280,
    SEV_OBJ_VAR_POS_GEAR_PFBD_3119H                 =     281,
    SEV_OBJ_VAR_POS_GEAR_PFB_REM_311AH              =     282,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_APIO_IO_IN_REG_311BH            =     283,
    SEV_OBJ_VAR_POS_APIO_IO_OUT_REG_311CH           =     284,
    SEV_OBJ_VAR_POS_APIO_CURR_STAGE_311DH           =     285,
    SEV_OBJ_VAR_POS_APIO_STAGE_DELAY_CNT_311EH      =     286,
    SEV_OBJ_VAR_POS_APIO_SERVO_ACT_ON_311FH         =     287,
    SEV_OBJ_VAR_POS_APIO_OFF_DELAY_CNT_3120H        =     288,
    SEV_OBJ_VAR_POS_APIO_TASK_MODE_CMD_3121H        =     289,
    SEV_OBJ_VAR_POS_APIO_TASK_MODE_OUT_3122H        =     290,
    SEV_OBJ_VAR_POS_APIO_VADC_IN_3123H              =     291,
    SEV_OBJ_VAR_POS_APIO_VADC_OUT_3124H             =     292,
    SEV_OBJ_VAR_POS_APIO_MOT_PHA_FIND_FLAG_3125H    =     293,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_PTIP_FLAG_ALL_3126H             =     294,
    SEV_OBJ_VAR_POS_PTIP_WT_INX_3127H               =     295,
    SEV_OBJ_VAR_POS_PTIP_RD_INX_3128H               =     296,
    SEV_OBJ_VAR_POS_PTIP_READ_PT_FLAG_3129H         =     297,
    SEV_OBJ_VAR_POS_PTIP_RES_COUNT_312AH            =     298,
    SEV_OBJ_VAR_POS_PTIP_INTERP_TIM_312BH           =     299,
    SEV_OBJ_VAR_POS_PTIP_INTERP_CNT_312CH           =     300,
    SEV_OBJ_VAR_POS_PTIP_POS_312DH                  =     301,
    SEV_OBJ_VAR_POS_PTIP_TIM_312EH                  =     302,
    SEV_OBJ_VAR_POS_PTIP_DDPOS_312FH                =     303,
    SEV_OBJ_VAR_POS_PTIP_AVG_DPOS_3130H             =     304,
    SEV_OBJ_VAR_POS_PTIP_AVG_DPOS_LST_3131H         =     305,
    SEV_OBJ_VAR_POS_PTIP_POS_REMD_3132H             =     306,
    SEV_OBJ_VAR_POS_PTIP_DPCMD_3133H                =     307,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MFJ_CURR_REF_3134H                  =     308,
    SEV_OBJ_VAR_MFJ_POS_ADJ_FLAG_3135H              =     309,
    SEV_OBJ_VAR_MFJ_POS_DP_3136H                    =     310,
    SEV_OBJ_VAR_MFJ_POS_DN_3137H                    =     311,
    SEV_OBJ_VAR_MFJ_POS_QP_3138H                    =     312,
    SEV_OBJ_VAR_MFJ_POS_QN_3139H                    =     313,
    SEV_OBJ_VAR_MFJ_POS_ADJ_CNT_313AH               =     314,
    SEV_OBJ_VAR_MFJ_POBK_MES_FLAG_313BH             =     315,
    SEV_OBJ_VAR_MFJ_POBK_HOLD_FLAG_313CH            =     316,
    SEV_OBJ_VAR_MFJ_POBK_MES_CNT_313DH              =     317,
    SEV_OBJ_VAR_MFJ_POBK_MES_UD_313EH               =     318,
    SEV_OBJ_VAR_MFJ_IB_PHA_OUT_313FH                =     319,
    SEV_OBJ_VAR_MFJ_IC_PHA_OUT_3140H                =     320,

    SEV_OBJ_VAR_MFJ_CURR_RMP_STEP_3141H             =     321,
    SEV_OBJ_VAR_MFJ_ROT_EPHI_STEP_3142H             =     322,
    SEV_OBJ_VAR_MFJ_EPHI_OFST_3143H                 =     323,
    SEV_OBJ_VAR_MFJ_ROT_POS_CNT_3144H               =     324,
    SEV_OBJ_VAR_MFJ_HFI_INX_CNT_3145H               =     325,
    SEV_OBJ_VAR_MFJ_ROT_EPHI_3146H                  =     326,
    SEV_OBJ_VAR_MFJ_MAX_POS_EPHI_3147H              =     327,
    SEV_OBJ_VAR_MFJ_MIN_POS_EPHI_3148H              =     328,
    SEV_OBJ_VAR_MFJ_MAX_POS_SUM_3149H               =     329,
    SEV_OBJ_VAR_MFJ_MIN_POS_SUM_314AH               =     330,
    SEV_OBJ_VAR_MFJ_ACC_POS_314BH                   =     331,
    SEV_OBJ_VAR_MFJ_ZPCAP_FLAG_314CH                =     332,
    SEV_OBJ_VAR_MFJ_VEL_CMD_OUT_314DH               =     333,
    SEV_OBJ_VAR_MFJ_ACC_POS_PERD_314EH              =     334,
    SEV_OBJ_VAR_MFJ_POS_IN_INIT_314FH               =     335,
    SEV_OBJ_VAR_MFJ_CURR_DF_POS_3150H               =     336,
    SEV_OBJ_VAR_MFJ_HFI_MEAS_CNT_3151H              =     337,
    SEV_OBJ_VAR_MFJ_EPHI_RT_3152H                   =     338,
    SEV_OBJ_VAR_MFJ_EPHI_LST_3153H                  =     339,
    SEV_OBJ_VAR_MFJ_EPHI_SEC_3154H                  =     340,
    SEV_OBJ_VAR_MFJ_EPHI_AVG_3155H                  =     341,
    SEV_OBJ_VAR_MFJ_HFI_ADJ_FLAG_3156H              =     342,

    SEV_OBJ_VAR_MFJ_HOME_STATE_3157H                =     343,
    SEV_OBJ_VAR_MFJ_HOME_FINISH_FLAG_3158H          =     344,
    SEV_OBJ_VAR_MFJ_HOME_FAIL_FLAG_3159H            =     345,
    SEV_OBJ_VAR_MFJ_HOME_SEARCH_CNT_315AH           =     346,
    SEV_OBJ_VAR_MFJ_NLSW_IO_STS_315BH               =     347,
    SEV_OBJ_VAR_MFJ_PLSW_IO_STS_315CH               =     348,
    SEV_OBJ_VAR_MFJ_HSW_IO_STS_315DH                =     349,
    SEV_OBJ_VAR_MFJ_NLSW_IO_STS_LST_315EH           =     350,
    SEV_OBJ_VAR_MFJ_PLSW_IO_STS_LST_315FH           =     351,
    SEV_OBJ_VAR_MFJ_HSW_IO_STS_LST_3160H            =     352,
    SEV_OBJ_VAR_MFJ_HOME_POS_3161H                  =     353,
    SEV_OBJ_VAR_MFJ_H_SW_VEL_CMD_IN_3162H           =     354,
    SEV_OBJ_VAR_MFJ_H_INX_VEL_CMD_IN_3163H          =     355,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MPD_EXCI_OUT_3164H                  =     356,
    SEV_OBJ_VAR_MPD_EXCI_END_FLAG_3165H             =     357,
    SEV_OBJ_VAR_MPD_IA_3166H                        =     358,
    SEV_OBJ_VAR_MPD_IA_REF_3167H                    =     359,
    SEV_OBJ_VAR_MPD_UA_3168H                        =     360,
    SEV_OBJ_VAR_MPD_IA_S_3169H                      =     361,
    SEV_OBJ_VAR_MPD_IAI_S_316AH                     =     362,
    SEV_OBJ_VAR_MPD_LRP_STATE_316BH                 =     363,
    SEV_OBJ_VAR_MPD_UA_SUM_316CH                    =     364,
    SEV_OBJ_VAR_MPD_JDP_STATE_316DH                 =     365,
    SEV_OBJ_VAR_MPD_IQ_SUM_316EH                    =     366,
    SEV_OBJ_VAR_MPD_UQ_SUM_316FH                    =     367,
    SEV_OBJ_VAR_MPD_IQ_UR_SUM_3170H                 =     368,
    SEV_OBJ_VAR_MPD_PHIM_TMP_3171H                  =     369,
    SEV_OBJ_VAR_MPD_FINISH_FLAG_3172H               =     370,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_DOB_TQR_3173H                       =     371,
    SEV_OBJ_VAR_DOB_TDR_3174H                       =     372,
    SEV_OBJ_VAR_DOB_TDR_EST_3175H                   =     373,
    SEV_OBJ_VAR_DOB_WM_3176H                        =     374,
    SEV_OBJ_VAR_DOB_WM_EST_3177H                    =     375,
    SEV_OBJ_VAR_DOB_WM_ERR_3178H                    =     376,
    SEV_OBJ_VAR_DOB_XWKP_3179H                      =     377,
    SEV_OBJ_VAR_DOB_XWKI_317AH                      =     378,
    SEV_OBJ_VAR_DOB_IQRG_CMP_317BH                  =     379,
    SEV_OBJ_VAR_DOB_IQ_TD_317CH                     =     380,
    SEV_OBJ_VAR_DOB_SPDR_LST_317DH                  =     381,
    SEV_OBJ_VAR_DOB_SPDR_317EH                      =     382,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VOB_AQR_317FH                       =     383,
    SEV_OBJ_VAR_VOB_ADR_3180H                       =     384,
    SEV_OBJ_VAR_VOB_WM_SENS_3181H                   =     385,
    SEV_OBJ_VAR_VOB_WM_SENS_EST_3182H               =     386,
    SEV_OBJ_VAR_VOB_WM_ERR_3183H                    =     387,
    SEV_OBJ_VAR_VOB_WM_EST_3184H                    =     388,
    SEV_OBJ_VAR_VOB_SPD_EST_3185H                   =     389,
    SEV_OBJ_VAR_VOB_XWKD_3186H                      =     390,
    SEV_OBJ_VAR_VOB_XWKP_3187H                      =     391,
    SEV_OBJ_VAR_VOB_XWKI_3188H                      =     392,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MFJ_IDR_OUT_3189H                   =     393,
    SEV_OBJ_VAR_MFJ_IQR_OUT_318AH                   =     394,

    SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB_318BH            =     395,
    SEV_OBJ_VAR_POS_PTIP_DPCMD_ACC_318CH            =     396,

    SEV_OBJ_VAR_POS_CTL_ACC_POS_REF_318DH           =     397,
    SEV_OBJ_VAR_POS_CTL_ACC_POS_FB_318EH            =     398,

    SEV_OBJ_VAR_POS_FFD_ACC_TQR_318FH               =     399,
    SEV_OBJ_VAR_POS_FFD_TQR_BUF0_3190H              =     400,
    SEV_OBJ_VAR_POS_FFD_TQR_BUF1_3191H              =     401,
    SEV_OBJ_VAR_POS_FFD_MAF_CNT_3192H               =     402,

    SEV_OBJ_VAR_POS_SEQ_ACC_PCMD_3193H              =     403,
	
	SEV_OBJ_VAR_CUR_CGTQC_3194H						=	  404,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	SEV_OBJ_VAR_CUR_RSV_POS2_3195H					=	  405,
	SEV_OBJ_VAR_CUR_RSV_POS2_CNT_3196H				=	  406,
	SEV_OBJ_VAR_CUR_RSV_POS2_CNT_LST_3197H			=	  407,
	
	SEV_OBJ_VAR_CUR_RSV_DPOS2_3198H					=	  408,
	SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB2_3199H			=     409,
	SEV_OBJ_VAR_CUR_RSV_ACC_ENC_CAP_319AH			=     410,	
	SEV_OBJ_VAR_CUR_RSV_AUX_ENC_STS_319BH			=     411,		
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
    SEV_OBJ_VAR_POS_SEQ_ACC_PCMD_EC_319CH           =     412,
    SEV_OBJ_VAR_POS_SEQ_ACC_PCMD_EC_LST_319DH       =     413,
    SEV_OBJ_VAR_POS_SEQ_DPCMD_TMP_319EH             =     414,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_GTRY_PRM_SLV_CTL_WORD_319FH     =     415,
    SEV_OBJ_VAR_POS_GTRY_PRM_SLV_STS_WORD_31A0H     =     416,
    SEV_OBJ_VAR_POS_GTRY_CENT_SPD_31A1H             =     417,
    SEV_OBJ_VAR_POS_GTRY_YAW_SPD_31A2H              =     418,
    SEV_OBJ_VAR_POS_GTRY_CENT_POS_ERR_31A3H         =     419,
    SEV_OBJ_VAR_POS_GTRY_YAW_POS_ERR_31A4H          =     420,

    SEV_OBJ_VAR_POS_GTRY_YAW_XWKP_31A5H             =     421,
    SEV_OBJ_VAR_POS_GTRY_YAW_SPDR_31A6H             =     422,
    SEV_OBJ_VAR_POS_GTRY_YAW_SPD_ERR_31A7H          =     423,
    SEV_OBJ_VAR_POS_GTRY_YAW_XWKV_31A8H             =     424,
    SEV_OBJ_VAR_POS_GTRY_YAW_XWKI_31A9H             =     425,
    SEV_OBJ_VAR_POS_GTRY_YAW_TQR_31AAH              =     426,

    SEV_OBJ_VAR_POS_GTRY_SLV_POS_31ABH              =     427,
    SEV_OBJ_VAR_POS_GTRY_SLV_POS_LST_31ACH          =     428,
    SEV_OBJ_VAR_POS_GTRY_DELTA_SLV_POS_31ADH        =     429,
    SEV_OBJ_VAR_POS_GTRY_TQRM_31AEH                 =     430,
    SEV_OBJ_VAR_POS_GTRY_TQRS_31AFH                 =     431,
    SEV_OBJ_VAR_POS_GTRY_ACC_POS_MST_31B0H          =     432,
    SEV_OBJ_VAR_POS_GTRY_ACC_POS_SLV_31B1H          =     433,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_PCMD_SET_REAL_31B2H         =     434,
    SEV_OBJ_VAR_POS_SEQ_PCMD_SET_REAL_LST_31B3H     =     435,
    SEV_OBJ_VAR_POS_SEQ_CNT_31B4H                   =     436,
    SEV_OBJ_VAR_POS_SEQ_PCMD_SET_REACHED_FLAG_31B5H =     437,
    SEV_OBJ_VAR_POS_APIO_PP_IO_INX_31B6H            =     438,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	SEV_OBJ_VAR_CUR_RSV_MAF_PFB_CNT_31B7H			=	  439,
	SEV_OBJ_VAR_CUR_RSV_HALL_IN_31B8H				=	  440,
	SEV_OBJ_VAR_CUR_RSV_HALL_OUT_31B9H				=	  441,	
	
	SEV_OBJ_VAR_POS_APIO_OPERA_EN_FLAG_31BAH		=	  442,				
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_ACC_MPFB_EC_31BBH           =     443,
    SEV_OBJ_VAR_POS_SEQ_ACC_MPFB_EC_LST_31BCH       =     444,

    SEV_OBJ_VAR_POS_SEQ_ACC_SPFB_EC_31BDH           =     445,
    SEV_OBJ_VAR_POS_SEQ_ACC_SPFB_EC_LST_31BEH       =     446,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_PRM_DRV_OL_ULIM_31BFH       =     447,
    SEV_OBJ_VAR_CUR_PRO_DRV_OL_OUT_31C0H            =     448,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_CURR_IO_TASK_31C1H          =     449,
    SEV_OBJ_VAR_POS_SEQ_IO_TASK_EN_FLAG_31C2H       =     450,

    SEV_OBJ_VAR_POS_APIO_IO_TASK_IO_FLAG_31C3H      =     451,
    SEV_OBJ_VAR_POS_APIO_IO_TASK_IO_FLAG_LST_31C4H  =     452,
    SEV_OBJ_VAR_POS_APIO_IO_TASK_EN_FLAG_31C5H      =     453,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_PRM_KLN_ENC_TO_MKR_31C6H    =     454,
    SEV_OBJ_VAR_POS_SEQ_SOFT_POS_LIM_FLAG_31C7H     =     455,
    SEV_OBJ_VAR_POS_SEQ_PC_PCMD_SET_IN_31C8H        =     456,
    SEV_OBJ_VAR_POS_SEQ_PC_PCMD_SET_31C9H           =     457,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_UFFD_PRM_KUFF_31CAH             =     458,
    SEV_OBJ_VAR_CUR_UFFD_IQR_LST_31CBH              =     459,
    SEV_OBJ_VAR_CUR_UFFD_UFFC_31CCH                 =     460,
    SEV_OBJ_VAR_CUR_UFFD_MAF_CNT_31CDH              =     461,
    SEV_OBJ_VAR_CUR_UFFD_ACC_DIQR_31CEH             =     462,

    SEV_OBJ_VAR_CUR_RSV_DPOS_IN_31CFH               =     463,
    SEV_OBJ_VAR_DOB_CLBF_RMP_OUT_31D0H              =     464,
    SEV_OBJ_VAR_DOB_CLBF_LPF_OUT_31D1H              =     465,
    SEV_OBJ_VAR_DOB_VISF_OUT_31D2H                  =     466,
    SEV_OBJ_VAR_DOB_NOLF_OUT_31D3H                  =     467,
    SEV_OBJ_VAR_CUR_IQR_EXP_31D4H                   =     468,

    SEV_OBJ_VAR_CUR_PRM_KG_TCS_31D5H                =     469,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_PAUSE_PCMD_IN_31D6H         =     470,
    SEV_OBJ_VAR_POS_SEQ_PAUSE_FINISH_FLAG_31D7H     =     471,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_MULTI_POS_IN_31D8H          =     472,
    SEV_OBJ_VAR_CUR_IQR_TQC_EST_31D9H               =     473,
    SEV_OBJ_VAR_CUR_TQC_LPF_ACC_31DAH               =     474,

    SEV_OBJ_VAR_POS_ENCO_ENC_CNT_OUT_31DBH          =     475,
    SEV_OBJ_VAR_POS_ENCO_ENC_CNT_IN_31DCH           =     476,
    SEV_OBJ_VAR_POS_ENCO_DELTA_ENC_IN_31DDH         =     477,
    SEV_OBJ_VAR_POS_ENCO_DELTA_ENC_OUT_31DEH        =     478,
    SEV_OBJ_VAR_POS_ENCO_ENC_OUT_DATA_31DFH         =     479,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_SIN_CGTQC_31E0H                 =     480,
    SEV_OBJ_VAR_CUR_SIN_CGTQC2_31E1H                =     481,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_IDF_REAL_SIN_HZ_31E2H           =     482,
    SEV_OBJ_VAR_VEL_IDF_ACC_SIN_PHA_31E3H           =     483,
    SEV_OBJ_VAR_VEL_IDF_ACC_SIN_TBL_31E4H           =     484,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_SENC_CFG_31E5H              =     485,
    SEV_OBJ_VAR_POS_APIO_HOME_N35_EN_FLAG_31E6H     =     486,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_ILC_IQRC_31E7H              =     487,
    SEV_OBJ_VAR_ILC_LEARN_FLAG_31E8H                =     488,
    SEV_OBJ_VAR_ILC_LEARN_FINISH_FLAG_31E9H         =     489,
    SEV_OBJ_VAR_ILC_LEARN_STATE_31EAH               =     490,
    SEV_OBJ_VAR_ILC_SPD_ERR_RT_31EBH                =     491,
    SEV_OBJ_VAR_ILC_ITER_CNT_31ECH                  =     492,
    SEV_OBJ_VAR_ILC_DATA_INX_31EDH                  =     493,
    SEV_OBJ_VAR_ILC_DATA_LTH_31EEH                  =     494,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MFJ_HOME_POS_SLAVE_31EFH            =     495,
    SEV_OBJ_VAR_CUR_RSV_POS3_CNT_31F0H              =     496,
    SEV_OBJ_VAR_CUR_RSV_POS3_CNT_LST_31F1H          =     497,
    SEV_OBJ_VAR_CUR_RSV_DPOS3_31F2H                 =     498,
    SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB3_31F3H           =     499,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_ERR_CMP_MASK_FLAG_31F4H     =     500,
    SEV_OBJ_VAR_POS_SEQ_GTY_DB_HOME_STATE_31F5H     =     501,
    SEV_OBJ_VAR_POS_SEQ_DB_HOME_CNT_31F6H           =     502,
    SEV_OBJ_VAR_POS_SEQ_MST_HOME_ERR_31F7H          =     503,
    SEV_OBJ_VAR_POS_SEQ_SLV_HOME_ERR_31F8H          =     504,
    SEV_OBJ_VAR_POS_SEQ_MST_SLV_DELT_ERR_31F9H      =     505,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_IQR_LIM_CNT_31FAH           =     506,
    SEV_OBJ_VAR_POS_SEQ_IQR_ABS_LIM_FLAG_31FBH      =     507,
    SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR0_31FCH         =     508,
    SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR1_31FDH         =     509,
    SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR2_31FEH         =     510,
    SEV_OBJ_VAR_POS_SEQ_USR_TEST_VAR3_31FFH         =     511,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_ALM_CODE_SEC_ALL_3200H      =     512,
    SEV_OBJ_VAR_POS_FFD_TQR_LST_3201H               =     513,
    SEV_OBJ_VAR_POS_FFD_TQ_JERK_3202H               =     514,
    SEV_OBJ_VAR_POS_APIO_CLEAR_SLV_FLAG_3203H       =     515,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_PCMD_IP_CNT_3204H           =     516,
    SEV_OBJ_VAR_POS_SEQ_PCMD_IP_REMD_3205H          =     517,
    SEV_OBJ_VAR_POS_SEQ_DPCMD_IP_IN_3206H           =     518,
    SEV_OBJ_VAR_POS_SEQ_DPCMD_IP_OUT_3207H          =     519,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_CTL_KP_SW_FLAG_3208H            =     520,
    SEV_OBJ_VAR_POS_APIO_CTL_PRM_SW_FLAG_3209H      =     521,
    SEV_OBJ_VAR_VEL_CTL_KVI_SW_FLAG_320AH           =     522,
    SEV_OBJ_VAR_VEL_NLC_KU_SW_FLAG_320BH            =     523,
    SEV_OBJ_VAR_POS_SEQ_DPCMD_OUT_320CH             =     524,
    SEV_OBJ_VAR_POS_APIO_POS_LIM_IO_FLAG_320DH      =     525,
    SEV_OBJ_VAR_POS_APIO_NEG_LIM_IO_FLAG_320EH      =     526,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_PREC_PRE_REF_320FH                  =     527,
    SEV_OBJ_VAR_PREC_PRE_FB_3210H                   =     528,
    SEV_OBJ_VAR_PREC_PRE_ERR_3211H                  =     529,
    SEV_OBJ_VAR_PREC_PO_X_3212H                     =     530,
    SEV_OBJ_VAR_PREC_PI_X_3213H                     =     531,
    SEV_OBJ_VAR_PREC_PRE_CTL_OUT_3214H              =     532,
    SEV_OBJ_VAR_PREC_PRE_CMD_3215H                  =     533,
    SEV_OBJ_VAR_PREC_PRE_CMD_RMP_3216H              =     534,
    SEV_OBJ_VAR_PREC_PRE_CMD_LPF_3217H              =     535,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_PRFT_AUTO_MODE_3218H                =     536,
    SEV_OBJ_VAR_PRFT_PFIT_SEV_MODE_3219H            =     537,
    SEV_OBJ_VAR_PRFT_PFIT_SEV_MODE_TMP_321AH        =     538,
    SEV_OBJ_VAR_PRFT_PFIT_PVP_MODE_321BH            =     539,
    SEV_OBJ_VAR_PRFT_PFIT_STS_321CH                 =     540,
    SEV_OBJ_VAR_PRFT_ACC_POS_COOD_321DH             =     541,
    SEV_OBJ_VAR_PRFT_ACC_POS_COOD_LST_321EH         =     542,
    SEV_OBJ_VAR_PRFT_PRE_FB_LST_321FH               =     543,
    SEV_OBJ_VAR_PRFT_PRE_CMD_IN_3220H               =     544,

    SEV_OBJ_VAR_PRFT_QUA_INSP_DATA0_3221H           =     545,
    SEV_OBJ_VAR_PRFT_QUA_INSP_DATA1_3222H           =     546,
    SEV_OBJ_VAR_PRFT_QUA_INSP_DATA2_3223H           =     547,
    SEV_OBJ_VAR_PRFT_QUA_INSP_DATA3_3224H           =     548,
    SEV_OBJ_VAR_PRFT_QUA_INSP_DATA4_3225H           =     549,

    SEV_OBJ_VAR_PRFT_PROB_POS_3226H                 =     550,
    SEV_OBJ_VAR_PRFT_IFC_POS_3227H                  =     551,
    SEV_OBJ_VAR_PRFT_TERM_POS_3228H                 =     552,
    SEV_OBJ_VAR_PRFT_TERM_PRE_3229H                 =     553,
    SEV_OBJ_VAR_PRFT_PFIT_POS_322AH                 =     554,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_PRFT_PFIT_STS_SEC_322BH             =     555,
    SEV_OBJ_VAR_PRFT_AUTO_RUN_EN_FLAG_322CH         =     556,
    SEV_OBJ_VAR_PRFT_QUA_NG_FLAG_322DH              =     557,
    SEV_OBJ_VAR_PRFT_QUA_OK_FLAG_322EH              =     558,
    SEV_OBJ_VAR_PRFT_IO_OUT_STS_322FH               =     559,
    SEV_OBJ_VAR_CUR_ADC_PRE_FB_3230H                =     560,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_ABS_POS_OFST_3231H          =     561,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_MST_ENC_RT_3232H            =     562,
    SEV_OBJ_VAR_CUR_RSV_SLV_ENC_RT_3233H            =     563,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_FPC_WORK_MODE_3234H            =     564,
    SEV_OBJ_VAR_EBAP_FPC_STOP_FLAG_3235H            =     565,
    SEV_OBJ_VAR_EBAP_FPC_ACC_COOD_POS_RT_3236H      =     566,

    SEV_OBJ_VAR_EBAP_CTL_WORD_ALL_3237H             =     567,
    SEV_OBJ_VAR_EBAP_CTL_WORD_LST_ALL_3238H         =     568,
    SEV_OBJ_VAR_EBAP_STS_WORD_ALL_3239H             =     569,
    SEV_OBJ_VAR_EBAP_APP_STATE_323AH                =     570,
    SEV_OBJ_VAR_EBAP_PCMD_REACH_FLAG_323BH          =     571,

    SEV_OBJ_VAR_EBAP_TASK_MODE_OUT_323CH            =     572,
    SEV_OBJ_VAR_EBAP_ACT_ON_OUT_323DH               =     573,
    SEV_OBJ_VAR_EBAP_POS_TARGET_323EH               =     574,
    SEV_OBJ_VAR_EBAP_VEL_TARGET_323FH               =     575,
    SEV_OBJ_VAR_EBAP_TQR_TARGET_3240H               =     576,

    SEV_OBJ_VAR_EBAP_FPC_EN_OPERA_FLAG_3241H        =     577,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_APM_WORK_STATE_3242H           =     578,
    SEV_OBJ_VAR_EBAP_APM_EN_MOTION_FLAG_3243H       =     579,
    SEV_OBJ_VAR_EBAP_APM_PCMD_SET_TMP_3244H         =     580,
    SEV_OBJ_VAR_EBAP_APM_PCMD_SET_RT_3245H          =     581,
    SEV_OBJ_VAR_EBAP_APM_INIT_COOD_POS_CMD_3246H    =     582,
    SEV_OBJ_VAR_EBAP_APM_PCMD_SET_OUT_3247H         =     583,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MFJ_HALL_ROT_STATE_RT_3248H         =     584,
    SEV_OBJ_VAR_POS_SEQ_ACC_DPCMD_OUT_3249H         =     585,
    SEV_OBJ_VAR_POS_SEQ_ACC_DPCMD_324AH             =     586,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_UQR_ACC_324BH                       =     587,

    SEV_OBJ_VAR_POS_SEQ_IQC_CMP_SPL_324CH           =     588,

    SEV_OBJ_POS_APIO_POS_LIM_REAL_IOI_MASK_324DH    =     589,
    SEV_OBJ_POS_APIO_NEG_LIM_REAL_IOI_MASK_324EH    =     590,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_MST_MUTI_ENC_RT_324FH       =     591,
    SEV_OBJ_VAR_CUR_RSV_SLV_MUTI_ENC_RT_3250H       =     592,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MFJ_STALL_FLAG_3251H                =     593,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_WARN_CODE_SEC_ALL_3252H     =     594,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_PRE_CMD_OUT_3253H           =     595,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_FPC_PML_FLAG_3254H             =     596,
    SEV_OBJ_VAR_EBAP_PRE_TRAGET_3255H               =     597,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_FPC_COMP_TQR_3256H             =     598,
    SEV_OBJ_VAR_EBAP_FPC_TQR_CMD_3257H              =     599,
    SEV_OBJ_VAR_EBAP_FPC_IQR_COMP_LEFT_3258H        =     600,
    SEV_OBJ_VAR_EBAP_FPC_IQR_COMP_RIGHT_3259H       =     601,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_IDF_PRBS_FLAG_ALL_325AH         =     602,
    SEV_OBJ_VAR_VEL_IDF_EXCI_STATE_325BH            =     603,
    SEV_OBJ_VAR_VEL_IDF_EXCI_SIG_OUT_325CH          =     604,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_FPC_USR_RETRA_FLAG_325DH       =     605,
    SEV_OBJ_VAR_EBAP_FPC_PRE_REACH_FLAG_325EH       =     606,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_FOB_IALP_EST_325FH                  =     607,
    SEV_OBJ_VAR_FOB_IBETA_EST_3260H                 =     608,
    SEV_OBJ_VAR_FOB_IALP_FB_3261H                   =     609,
    SEV_OBJ_VAR_FOB_IBETA_FB_3262H                  =     610,
    SEV_OBJ_VAR_FOB_IALP_ERR_3263H                  =     611,
    SEV_OBJ_VAR_FOB_IBETA_ERR_3264H                 =     612,

    SEV_OBJ_VAR_FOB_IALP_S_3265H                    =     613,
    SEV_OBJ_VAR_FOB_IBETA_S_3266H                   =     614,
    SEV_OBJ_VAR_FOB_UALP_EMF_3267H                  =     615,
    SEV_OBJ_VAR_FOB_UBETA_EMF_3268H                 =     616,
    SEV_OBJ_VAR_FOB_UALP_3269H                      =     617,
    SEV_OBJ_VAR_FOB_UBETA_326AH                     =     618,

    SEV_OBJ_VAR_FOB_THETA_326BH                     =     619,
    SEV_OBJ_VAR_FOB_POS_ELEC_EST_326CH              =     620,
    SEV_OBJ_VAR_FOB_ACC_POS_IN_326DH                =     621,
    SEV_OBJ_VAR_FOB_DIFF_SPD_EST_326EH              =     622,
    SEV_OBJ_VAR_FOB_SPD_EST_326FH                   =     623,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_SELES_RUN_STATE_3270H       =     624,
    SEV_OBJ_VAR_POS_SEQ_POS_ELEC_TMP_3271H          =     625,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_APIO_POMPF_FINISH_FLAG_3272H    =     626,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_STALL_CNT_3273H             =     627,

    SEV_OBJ_VAR_CUR_PRO_PRM_BK_PERIOD_NUM_3274H     =     628,
    SEV_OBJ_VAR_CUR_PRO_PRM_BK_RES_PRO_NUM_3275H    =     629,
    SEV_OBJ_VAR_CUR_PRO_BK_CNT_3276H                =     630,
    SEV_OBJ_VAR_CUR_PRO_BK_CNT_START_FALG_3277H     =     631,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_FWK_IQR_MAX_OUT_3278H           =     632,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_IMCPS_IACT_3279H                    =     633,
    SEV_OBJ_VAR_IMCPS_IERRF_327AH                   =     634,
    SEV_OBJ_VAR_IMCPS_IERRV_327BH                   =     635,
    SEV_OBJ_VAR_IMCPS_FO_S_327CH                    =     636,
    SEV_OBJ_VAR_IMCPS_FI_S_327DH                    =     637,
    SEV_OBJ_VAR_IMCPS_VO_S_327EH                    =     638,
    SEV_OBJ_VAR_IMCPS_VI_S_327FH                    =     639,

    SEV_OBJ_VAR_IMCPS_VEL_CP_3280H                  =     640,
    SEV_OBJ_VAR_IMCPS_DVRMP_CP_3281H                =     641,
    SEV_OBJ_VAR_IMCPS_VOLT_CP_3282H                 =     642,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_FRE_OUT_3283H                   =     643,
    SEV_OBJ_VAR_CUR_IACT_VF_3284H                   =     644,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_IMC_MODE_TMP_3285H          =     645,
    SEV_OBJ_VAR_POS_SEQ_IMC_MODE_3286H              =     646,

    SEV_OBJ_VAR_POS_SEQ_USR_CTL_WORD_ALL_3287H      =     647,
    SEV_OBJ_VAR_POS_SEQ_USR_CTL_WORD_LST_ALL_3288H  =     648,
    SEV_OBJ_VAR_POS_SEQ_USR_STS_WORD_ALL_3289H      =     649,
    SEV_OBJ_VAR_POS_SEQ_VCMD_OUT_328AH              =     650,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_FPC_HOLD_PRE_POS_328BH         =     651,
    SEV_OBJ_VAR_EBAP_FPC_FORCE_HOLD_CNT2_328CH      =     652,
    SEV_OBJ_VAR_EBAP_FPC_DPML_FLAG_328DH            =     653,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MPD_PRM_IMMI_L0_328EH               =     654,
    SEV_OBJ_VAR_MPD_PRM_IMMI_LM_328FH               =     655,
    SEV_OBJ_VAR_MPD_PRM_IMMI_RS_3290H               =     656,
    SEV_OBJ_VAR_MPD_PRM_IMMI_RR_3291H               =     657,

    SEV_OBJ_VAR_MPD_IMMI_L0_DEC_STATE_3292H         =     658,
    SEV_OBJ_VAR_MPD_IMMI_RS_DEC_STATE_3293H         =     659,
    SEV_OBJ_VAR_MPD_IMMI_LM_RR_DEC_STATE_3294H      =     660,

    SEV_OBJ_VAR_MPD_IMMI_IA_MAX_VALUE_3295H         =     661,
    SEV_OBJ_VAR_MPD_IMMI_IA_MIN_VALUE_3296H         =     662,

    SEV_OBJ_VAR_MPD_IMMI_COS_THETA_RT_3297H         =     663,
    SEV_OBJ_VAR_MPD_IMMI_SIN_THETA_RT_3298H         =     664,
    SEV_OBJ_VAR_MPD_IMMI_Z_RE_LM_RR_3299H           =     665,
    SEV_OBJ_VAR_MPD_IMMI_Z_IM_LM_RR_329AH           =     666,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_IMFOB_UALP_329BH                    =     667,
    SEV_OBJ_VAR_IMFOB_UBETA_329CH                   =     668,
    SEV_OBJ_VAR_IMFOB_IALP_329DH                    =     669,
    SEV_OBJ_VAR_IMFOB_IBETA_329EH                   =     670,
    SEV_OBJ_VAR_IMFOB_ISM_329FH                     =     671,

    SEV_OBJ_VAR_IMFOB_POS_ELEC_EST_32A0H            =     672,
    SEV_OBJ_VAR_IMFOB_DIFF_WE_32A1H                 =     673,
    SEV_OBJ_VAR_IMFOB_WS_EST_32A2H                  =     674,
    SEV_OBJ_VAR_IMFOB_SPD_EST_32A3H                 =     675,

    SEV_OBJ_VAR_IMFOB_ALP_TMP_32A4H                 =     676,
    SEV_OBJ_VAR_IMFOB_BETA_TMP_32A5H                =     677,
    SEV_OBJ_VAR_IMFOB_PHIR_ALP_I_32A6H              =     678,
    SEV_OBJ_VAR_IMFOB_PHIR_BETA_I_32A7H             =     679,
    SEV_OBJ_VAR_IMFOB_PHIR_ALP_U_32A8H              =     680,
    SEV_OBJ_VAR_IMFOB_PHIR_BETA_U_32A9H             =     681,

    SEV_OBJ_VAR_IMFOB_MO_S_ALP_32AAH                =     682,
    SEV_OBJ_VAR_IMFOB_MO_S_BETA_32ABH               =     683,
    SEV_OBJ_VAR_IMFOB_UCMP_ALP_32ACH                =     684,
    SEV_OBJ_VAR_IMFOB_UCMP_BETA_32ADH               =     685,
    SEV_OBJ_VAR_IMFOB_DU_ALP_32AEH                  =     686,
    SEV_OBJ_VAR_IMFOB_DU_BETA_32AFH                 =     687,

    SEV_OBJ_VAR_IMFOB_ACC_PHIR_ALP_32B0H            =     688,
    SEV_OBJ_VAR_IMFOB_ACC_PHIR_BETA_32B1H           =     689,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_EAP_PROF_BYPAS_FLAG_32B2H   =     690,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_DOB_ZERO_SPD_CNT_32B3H              =     691,
    SEV_OBJ_VAR_MFJ_HOME_FAIL_CNT_32B4H             =     692,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_SPO_HOLD_CNT_32B5H          =     693,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_APIO_HOMED_DELAY_CNT_32B6H      =     694,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_PRE_MAX_RECOD_32B7H         =     695,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_MFJ_DFPE_32B8H                      =     696,
    SEV_OBJ_VAR_MFJ_FPERR_32B9H                     =     697,

    SEV_OBJ_VAR_MFJ_DFPE_O_32BAH                    =     698,
    SEV_OBJ_VAR_MFJ_PFPE_O_32BBH                    =     699,
    SEV_OBJ_VAR_MFJ_IFPE_O_32BCH                    =     700,

    SEV_OBJ_VAR_POS_SEQ_SOFT_NEG_LIM_FLAG_32BDH     =     701,
    SEV_OBJ_VAR_POS_SEQ_CTLP_SW_FLAG_32BEH          =     702,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_PRE_MIN_RECOD_32BFH         =     703,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_PREC_PD_X_32C0H                     =     704,
    SEV_OBJ_VAR_PREC_PRE_ERR_LST_32C1H              =     705,
    SEV_OBJ_VAR_PREC_DPRE_ERR_32C2H                 =     706,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_CTL_DPERR_32C3H                 =     707,
    SEV_OBJ_VAR_POS_CTL_DPE_SPDR_32C4H              =     708,
    SEV_OBJ_VAR_POS_CTL_ITG_SPDR_32C5H              =     709,
    SEV_OBJ_VAR_POS_CTL_XWKDP_32C6H                 =     710,
    SEV_OBJ_VAR_POS_CTL_XWKIP_32C7H                 =     711,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_CTL_IQR_ABS_32C8H               =     712,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_PRO_IRT_MFC_32C9H               =     713,
    SEV_OBJ_VAR_CUR_PRO_MCFB_STATE_32CAH            =     714,
    SEV_OBJ_VAR_CUR_PRO_CUR_FOLDBK_FLAG_32CBH       =     715,
    SEV_OBJ_VAR_CUR_PRO_IRT_FOLDBK_LIM_32CCH        =     716,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_APIO_VDAC_IN_32CDH              =     717,
    SEV_OBJ_VAR_POS_APIO_VDAC_OUT_32CEH             =     718,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET_INIT_32CFH      =     719,
    SEV_OBJ_CUR_RSV_PRM_ERR_COMP_OFST_INIT_32D0H    =     720,

    SEV_OBJ_VAR_VEL_IDF_SQUARE_WAVE_STATE_32D1H     =     721,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB4_32D2H           =     722,

    SEV_TASK_VAR_IQR_DOB_32D3H                      =     723,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_FPC_PRE_HOLD_FLAG_32D4H        =     724,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_APIO_VADC_IN2_32D5H             =     725,
    SEV_OBJ_VAR_POS_APIO_VADC_OUT2_32D6H            =     726,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_ADC_T_HW_ENV_IN_32D7H           =     727,
    SEV_OBJ_VAR_CUR_ADC_T_HW_ENV_32D8H              =     728,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_IDR_COMP_RT_32D9H           =     729,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_SEQ_PCTL_CMP_STATE_32DAH        =     730,
    SEV_OBJ_VAR_POS_SEQ_PCTL_OUT_32DBH              =     731,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_CUR_TBL_OFST_RT_32DCH                   =     732,
    SEV_OBJ_CUR_SIN_OFST_RT_32DDH                   =     733,
    SEV_OBJ_CUR_SIN2_OFST_RT_32DEH                  =     734,

    SEV_OBJ_CUR_OFST_SW_CNT_32DFH                   =     735,
    SEV_OBJ_CUR_POS_NEG_FLAG_32E0H                  =     736,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_SLV_MOT_SPD_32E1H           =     737,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_GTRY_MST_SPD_32E2H              =     738,
    SEV_OBJ_VAR_POS_GTRY_SLV_SPD_32E3H              =     739,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_PREC_PRE_ERR_RT_32E4H               =     740,
    SEV_OBJ_VAR_PREC_KG_CMD_32E5H                   =     741,
    SEV_OBJ_VAR_PREC_KG_RT_32E6H                    =     742,
    SEV_OBJ_VAR_PREC_KG_DETA_32E7H                  =     743,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_CUR_RSV_FST_SEC_ENC_ERR_32E8H       =     744,
    SEV_OBJ_VAR_CUR_RSV_ACC_ENC_FB5_32E9H           =     745,
    SEV_OBJ_VAR_MFJ_FAJ_QUATY_32EAH                 =     746,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_VEL_CTL_KV_CMD_32EBH                =     747,
    SEV_OBJ_VAR_VEL_CTL_KI_CMD_32ECH                =     748,
    SEV_OBJ_VAR_VEL_CTL_KV_32EDH                    =     749,
    SEV_OBJ_VAR_VEL_CTL_KI_32EEH                    =     750,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_POS_CTL_KP_32EFH                    =     751,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_SAFE_ALM_CODE_ALL_32F0H             =     752,
    SEV_OBJ_VAR_SAFE_FUNC_STATE_32F1H               =     753,

    SEV_OBJ_VAR_SAFE_STO_STATE_32F2H                =     754,
    SEV_OBJ_VAR_SAFE_SS1_STATE_32F3H                =     755,
    SEV_OBJ_VAR_SAFE_SS2_STATE_32F4H                =     756,
    SEV_OBJ_VAR_SAFE_SOS_STATE_32F5H                =     757,
    SEV_OBJ_VAR_SAFE_SLS_STATE_32F6H                =     758,
//---------------------------------------------------------------------------------------------------------
    SEV_OBJ_VAR_SAFE_STO_CMD_32F7H                  =     759,
    SEV_OBJ_VAR_SAFE_SS1_CMD_32F8H                  =     760,
    SEV_OBJ_VAR_SAFE_SS2_CMD_32F9H                  =     761,
    SEV_OBJ_VAR_SAFE_SLS_CMD_32FAH                  =     762,

    SEV_OBJ_VAR_SAFE_STO_STS_32FBH                  =     763,
    SEV_OBJ_VAR_SAFE_SS1_STS_32FCH                  =     764,
    SEV_OBJ_VAR_SAFE_SS2_STS_32FDH                  =     765,
    SEV_OBJ_VAR_SAFE_SOS_STS_32FEH                  =     766,
    SEV_OBJ_VAR_SAFE_SLS_STS_32FFH                  =     767,

    SEV_OBJ_VAR_SAFE_CNT_3300H                      =     768,
    SEV_OBJ_VAR_SAFE_DELAY_CNT_3301H                =     769,
    SEV_OBJ_VAR_SAFE_HOLD_CNT_3302H                 =     770,
    SEV_OBJ_VAR_SAFE_SLS3_CNT_3303H                 =     771,
    SEV_OBJ_VAR_SAFE_SLS4_CNT_3304H                 =     772,
//--------------------------------------------------------------------------------------------------------
    SEV_OBJ_VAR_SAFE_TASK_CMD_IN_3305H              =     773,
    SEV_OBJ_VAR_SAFE_TASK_CMD_OUT_3306H             =     774,
    SEV_OBJ_VAR_SAFE_ACT_ON_IN_3307H                =     775,
    SEV_OBJ_VAR_SAFE_ACT_ON_OUT_3308H               =     776,

    SEV_OBJ_VAR_SAFE_SOS_POS_ERR_3309H              =     777,
    SEV_OBJ_VAR_SAFE_SOS_POS_FB_330AH               =     778,
    SEV_OBJ_VAR_SAFE_CMD_IN_330BH                   =     779,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_OBJ_VAR_EBAP_FPC_PRE_OBS_330CH              =     780,
    SEV_OBJ_VAR_EBAP_FPC_PRE_OBS_CMP_330DH          =     781,
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SEV_VAR_OBJ_DICT_MAX
}tServVarObjDictId;



//#########################################################################################################
// function realization & table declare
//#########################################################################################################

extern  Uint16  gSevPmtRamAdrMapTbl[SEV_PMT_OBJ_DICT_MAX];
extern  Uint16  gSevPmtFlashAdrMapTbl[SEV_PMT_OBJ_DICT_MAX];

extern  Uint16  gSysPmtRamAdrMapTbl[SYS_PMT_OBJ_DICT_MAX];
extern  Uint16  gSysPmtFlashAdrMapTbl[SYS_PMT_OBJ_DICT_MAX];


extern  Uint16  gSevVarRamAdrMapTbl[SEV_VAR_OBJ_DICT_MAX];


void    TpiInitSevPmtRamAdrMapTbl(Uint16 * m_tbl);
void    TpiInitSevPmtFlashAdrMapTbl(Uint16 * m_tbl);

void    TpiInitSysPmtRamAdrMapTbl(Uint16 * m_tbl);
void    TpiInitSysPmtFlashAdrMapTbl(Uint16 * m_tbl);

void    TpiInitSevVarRamAdrMapTbl(Uint16 * m_tbl);

void	TpiInitObjMapTbl(void);


//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

#endif






///////////////////////////////////////////////////// no more ///////////////////////////////////////////////////
