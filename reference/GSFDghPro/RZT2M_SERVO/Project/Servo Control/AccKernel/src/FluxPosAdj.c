//=========================================================================================================
// project		:	servo system motor flux position adjust
// File			:	PmsmFluxPosAdj.c
// discription	:	use in servo system motor flux position adjust
//	
//#########################################################################################################
// programmer	:	liu.g		
// date			:	2014/08/28
// copyright(C)	:	googoltech	(2015-2020)	
//=========================================================================================================
#include	"DspCpu.h"
//-------------------------------------------------------------------------------------
#include	"MotorParams.h"	
#include	"HalMeasDrive.h"
#include	"AlmProtMonit.h"
#include	"CurrCtlKernel.h"
//-------------------------------------------------------------------------------------

#include	"VirFloatMath.h"
#include	"Kernel.h"
#include	"HalResource.h"
#include	"FunLutTbl.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"

#include	"FluxPosAdj.h"


//*********************************************************************************************************
//*                         MOTOR FLUX POSITION ADJUST MODULE INITIALIZATION
//*
//* Description: This function is used to initialize the parameter of motor flux position adjust module
//*              
//*
//* Arguments  : m_fpj		is a pointer to motor flux position adjust module
//*
//* Returns    : -1/call Failure, other wise/success
//*********************************************************************************************************
int16	KpiInitFluxPosAdjModule(FLUX_ADJ * m_fpj, void * v_obj, int16 n_axis)
{
    int16   i;
    Uint16	utmp, utmp2;
    int32   ltmp;
    int64   lltmp;
    Uint32  lutmp;

    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(v_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS, &utmp);
		m_fpj->prm.pos_adj_tims				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_POBK_MES_TIMES, &utmp);
		m_fpj->prm.pobk_mes_times			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_POBK_MES_LIM, &utmp);
		m_fpj->prm.pobk_mes_lim				=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_POBK_UD_ULIM, &utmp);
		m_fpj->prm.pobk_ud_ulim				=	IQSatLimit(utmp, 16384, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_POBK_DELAY_TIM, &utmp);
		m_fpj->prm.pobk_delay_tim			=	IQSatLimit(utmp, 32767, 1);

		SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_POBK_LIM_DIVS, &utmp);
		m_fpj->prm.pobk_lim_divs			=	IQSatLimit(utmp, 32767, 1);
		
		SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_POS_ADJ_MOD, &utmp);
        m_fpj->prm.pos_adj_mod				=	(int16)(utmp);
// high frequency inject signal parameter define
        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_MASK_FLAG_ALL, &utmp);
        m_fpj->prm.mask_flag.all            =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_CURR_CMD, &utmp);
        m_fpj->prm.curr_cmd                 =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_ROT_TIM, &utmp);
        m_fpj->prm.rot_tim                  =   IQSatLimit(utmp, 32767, 1);

  // zero position capture parameter define
        SclFramInit_Read32(n_axis, SEV_OBJ_MFJ_PRM_CAP_VEL_CMD, &lutmp);
        m_fpj->prm.cap_vel_cmd              =	IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HFI_MEAS_TIM_ULIM, &utmp);
        m_fpj->prm.hfi_meas_tim_ulim        =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_EPHI_ERROR_LIM, &utmp);
        m_fpj->prm.ephi_error_lim           =   IQSatLimit(utmp, 32767, 1);
 // home search parameter initialization
        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HOME_TYPE, &utmp);
        m_fpj->prm.home_type                =   IQSatLimit(utmp, 10000, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HOME_SW_SCH_VEL_CMD, &utmp);
        m_fpj->prm.home_sw_sch_vel_cmd      =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HOME_INDEX_SCH_VEL_CMD, &utmp);
        m_fpj->prm.home_index_sch_vel_cmd   =   IQSatLimit(utmp, 32767, 1);

        if (m_fpj->prm.mask_flag.bit.HMDRSEL == FALSE)
        {
            SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HOME_START_DIR, &utmp);
        }
        else
        {
            SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_POSR_DIR, &utmp);
            utmp                            =   utmp & 0x0001;

            SclFramInit_Read16(n_axis, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL, &utmp2);

            utmp2                           =   (utmp2 & 0x0100) >> 8;

            utmp                            =   utmp ^ utmp2;
        }

        m_fpj->prm.home_start_dir           =   IQSatLimit(utmp, 100, 0);


        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HOME_DELAY_TIM, &utmp);
        m_fpj->prm.home_delay_tim           =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_MFJ_PRM_HOME_POS_OFFSET, &lutmp);
        m_fpj->prm.home_pos_offset_init     =   lutmp;
//-------------------------------------------------------------------------------------------------------------
        if (m_fpj->prm.mask_flag.bit.HMOFSTDIR != TRUE)
        {
            m_fpj->prm.home_pos_offset      =   m_fpj->prm.home_pos_offset_init;
        }
        else
        {
            if (m_fpj->prm.home_start_dir == 0)
            {
                m_fpj->prm.home_pos_offset          =   m_fpj->prm.home_pos_offset_init;
            }
            else
            {
                m_fpj->prm.home_pos_offset          =   -m_fpj->prm.home_pos_offset_init;
            }
        }
//-------------------------------------------------------------------------------------------------------------
// hall config parameter			
        SclFramInit_Read32(n_axis, SEV_OBJ_MFJ_PRM_HALL_TBL_CFG, &lutmp);
        m_fpj->prm.hall_tbl_cfg.all				=	lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_MFJ_PRM_HALL_SCH_TIM, &lutmp);
        m_fpj->prm.hall_sch_tim					=	IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_DPHIE_ACC_LIM, &utmp);
        m_fpj->prm.dphie_acc_lim                =   IQSatLimit(utmp, 32767, 1);

         SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_DPHIE_VEL_LIM, &utmp);
        m_fpj->prm.dphie_vel_lim                =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HALL_EPHI_OFST, &utmp);
        m_fpj->prm.hall_ephi_ofst               =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_HALL_ROT_STATE_INIT, &utmp);
        if (utmp == 2)
        {
            m_fpj->prm.hall_rot_state_init          =   ROT_010_PROB_HOES;
        }
        else if (utmp == 4)
        {
            m_fpj->prm.hall_rot_state_init          =   ROT_001_PROB_HOES;
        }
        else
        {
            m_fpj->prm.hall_rot_state_init          =   ROT_100_PROB_HOES;
        }
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_VEL_CTL_PRM_ABS_RAT_5, &utmp);
        m_fpj->prm.tqr_abs_rat_init                 =   IQSatLimit(utmp, 4096, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_TQR_ABS_RAT, &utmp);
        m_fpj->prm.tqr_abs_rat                      =   IQSatLimit(utmp, 4096, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_STALL_JDG_TIM, &utmp);
        m_fpj->prm.stall_jdg_tim                    =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_MFJ_PRM_FORCE_STALL_VEL_ULIM, &lutmp);
        m_fpj->prm.force_stall_vel_ulim             =   IQSatLimit(lutmp, 0x1000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_MFJ_PRM_HOME_FAIL_OUT_TIM, &lutmp);
        m_fpj->prm.home_fail_out_tim                =   IQSatLimit(lutmp, 0x10000000, 1);

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        if (m_fpj->prm.mask_flag.bit.PAJTIMEX == FALSE)
        {
            m_fpj->prm.pos_adj_tims_ex      =   m_fpj->prm.pos_adj_tims;
        }
        else
        {
            SclFramInit_Read32(n_axis, SEV_OBJ_MFJ_PRM_POS_ADJ_TIMS_EX, &lutmp);
            m_fpj->prm.pos_adj_tims_ex      =   IQSatLimit(lutmp, 0x70000000, 1);
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_KPF, &utmp);
        m_fpj->prm.kpf                              =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_KDF, &utmp);
        m_fpj->prm.kdf                              =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_KIF, &utmp);
        m_fpj->prm.kif                              =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_DO_FP_LIM, &utmp);
        m_fpj->prm.do_fp_lim                        =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_PO_FP_LIM, &utmp);
        m_fpj->prm.po_fp_lim                        =   IQSatLimit(utmp, 32767, 1);

        m_fpj->prm.io_fp_lim                        =   ((int32)(m_fpj->prm.po_fp_lim)) << 15;

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_DFPE_LIM, &utmp);
        m_fpj->prm.dfpe_lim                         =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_FP_ERR_LIM, &utmp);
        m_fpj->prm.fp_err_lim                       =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_KLPF_DFPE, &utmp);
        m_fpj->prm.klpf_dfpe                        =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_FPSTOP_SPD_LIM, &utmp);
        m_fpj->prm.fpstop_spd_lim                   =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_MFJ_PRM_FPEST_DELAY_TIM, &utmp);
        m_fpj->prm.fpest_delay_tim                  =   IQSatLimit(utmp, 32767, 1);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	}
	else
	{
		m_fpj->prm.pos_adj_tims					=	8000;

		m_fpj->prm.pobk_mes_times				=	8;
		m_fpj->prm.pobk_mes_lim					=	300;
		m_fpj->prm.pobk_ud_ulim					=	3000;
		m_fpj->prm.pobk_delay_tim				=	4000;
		m_fpj->prm.pobk_lim_divs				=	10;
		m_fpj->prm.pos_adj_mod					=	0;		
// high frequency inject signal parameter initialization
        m_fpj->prm.mask_flag.all                =   1;
        m_fpj->prm.curr_cmd                     =   3000;
        m_fpj->prm.rot_tim                      =   64;
// zero position capture parameter define
        m_fpj->prm.cap_vel_cmd                  =   131072;

        m_fpj->prm.hfi_meas_tim_ulim            =   10;
        m_fpj->prm.ephi_error_lim               =   6553;
// home search parameter initialization
        m_fpj->prm.home_type                    =   0;
        m_fpj->prm.home_sw_sch_vel_cmd          =   1638;
        m_fpj->prm.home_index_sch_vel_cmd       =   163;
        m_fpj->prm.home_start_dir               =   0;

        m_fpj->prm.home_delay_tim               =   1600;
        m_fpj->prm.home_pos_offset_init         =   0;
        m_fpj->prm.home_pos_offset              =   0;
// hall config parameter
		m_fpj->prm.hall_tbl_cfg.all				=	169652;
		m_fpj->prm.hall_sch_tim					=	96000;

        m_fpj->prm.dphie_acc_lim                =   13;
        m_fpj->prm.dphie_vel_lim                =   4096;
        m_fpj->prm.hall_ephi_ofst               =   49152;

        m_fpj->prm.hall_rot_state_init          =   ROT_100_PROB_HOES;

        m_fpj->prm.tqr_abs_rat_init             =   4096;

        m_fpj->prm.tqr_abs_rat                  =   4096;

        m_fpj->prm.stall_jdg_tim                =   320;
        m_fpj->prm.force_stall_vel_ulim         =   0x1000;

        m_fpj->prm.home_fail_out_tim            =   160000;
        m_fpj->prm.pos_adj_tims_ex              =   32000;       
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        m_fpj->prm.kpf                              =   32;
        m_fpj->prm.kdf                              =   32;
        m_fpj->prm.kif                              =   20;

        m_fpj->prm.do_fp_lim                        =   32767;
        m_fpj->prm.po_fp_lim                        =   32767;
        m_fpj->prm.io_fp_lim                        =   ((int32)(m_fpj->prm.po_fp_lim)) << 15;

        m_fpj->prm.dfpe_lim                         =   20;
        m_fpj->prm.klpf_dfpe                        =   IQ15(0.1);

        m_fpj->prm.fpstop_spd_lim                   =   32;
        m_fpj->prm.fpest_delay_tim                  =   320;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	}
//---------------------------------------------------------------------------------------------------------
//									line_num
//		kephi_to_pos		=	-----------------	* 2^15
//								   65536 * PPN
//---------------------------------------------------------------------------------------------------------
    lltmp                               =   (int64)(m_obj->cur.rsv.prm.line_num_3) << 15;
    ltmp                                =   ((int32)(65536) * (int32)(m_obj->cur.mot.PPN_1));							//

    m_fpj->prm.kephi_to_pos             =	lltmp / (int64)(ltmp);                                                      //  k = ((65536 * 2^15) * PPN)/line_num  [Q15]
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_fpj->curr_ref						=	0;
	m_fpj->pos_adj_flag					=	FALSE;

	m_fpj->pos_adj_cnt					=	0;
	m_fpj->pos_dn						=	0;
	m_fpj->pos_dp						=	0;
	m_fpj->pos_qn						=	0;
	m_fpj->pos_qp						=	0;

	m_fpj->ib_pha_out					=	0;
	m_fpj->ic_pha_out					=	0;
	m_fpj->pobk_mes_flag				=	FALSE;
	m_fpj->pobk_hold_flag				=	FALSE;

	m_fpj->pobk_mes_cnt					=	0;
	m_fpj->pobk_mes_ud					=	100;
// high frequency signal inject varialbe initialization
    m_fpj->curr_rmp_step                =   m_fpj->prm.curr_cmd / HFI_CUR_RMP_NUM;
    m_fpj->rot_ephi_step                =   (int32)(65536)/(int32)(m_fpj->prm.rot_tim);
    m_fpj->ephi_ofst                    =   0;

    for (i = 0; i < HFI_CUR_RMP_NUM; i++)
    {
        m_fpj->hfi_curr_ref[i]          =   (i * m_fpj->curr_rmp_step) + m_fpj->curr_rmp_step;
    }

    for (i = HFI_CUR_RMP_NUM; i < HFI_CURR_BUF_NUM; i++)
    {
        m_fpj->hfi_curr_ref[i]          =   0;
    }

    m_fpj->rot_pos_cnt                  =   0;
    m_fpj->hfi_inx_cnt                  =   0;
    m_fpj->rot_ephi                     =   0;

    m_fpj->max_pos_ephi                 =   0;
    m_fpj->min_pos_ephi                 =   0;
    m_fpj->max_pos_sum                  =   0;
    m_fpj->min_pos_sum                  =   0x1000000;
    m_fpj->acc_pos                      =   0;
// zero position capture variable initialization
    m_fpj->zpcap_finish_flag            =   FALSE;
    m_fpj->vel_cmd_out                  =   0;

// extern variable define for high frequency injection flux adjust
    m_fpj->acc_pos_perd                 =   0;
    m_fpj->pos_in_init                  =   m_obj->cur.rsv.pos_in;
    m_fpj->curr_drift_pos               =   0;
    m_fpj->hfi_meas_cnt                 =   0;

    m_fpj->ephi_rt                      =   0;
    m_fpj->ephi_lst                     =   0;
    m_fpj->ephi_sec                     =   0;
    m_fpj->ephi_avg                     =   0;
    m_fpj->hfi_adj_flag                 =   FALSE;
// home search variable initialization
    m_fpj->home_finish_flag             =   FALSE;
    m_fpj->home_fail_flag               =   FALSE;
    m_fpj->home_search_cnt              =   0;

    m_fpj->home_state                   =   READY_TO_SEARCH_HOME;
    m_fpj->pos_lim_sw_io_sts            =   0;
    m_fpj->pos_lim_sw_io_sts_lst        =   0;

    m_fpj->neg_lim_sw_io_sts            =   0;
    m_fpj->neg_lim_sw_io_sts_lst        =   0;
    m_fpj->home_sw_io_sts               =   0;
    m_fpj->home_sw_io_sts_lst           =   0;

    m_fpj->home_pos                     =   0;
//---------------------------------------------------------------------------------------------------------
    if (m_fpj->prm.home_start_dir == 0)
    {
        m_fpj->home_sw_vel_cmd_in       =    (int32)(m_fpj->prm.home_sw_sch_vel_cmd) << 10;
        m_fpj->home_inx_vel_cmd_in      =    (int32)(m_fpj->prm.home_index_sch_vel_cmd) << 10;
    }
    else
    {
        m_fpj->home_sw_vel_cmd_in       =    -((int32)(m_fpj->prm.home_sw_sch_vel_cmd) << 10);
        m_fpj->home_inx_vel_cmd_in      =    -((int32)(m_fpj->prm.home_index_sch_vel_cmd) << 10);
    }
//--------------------------------------------------------------------------------------------------------
// test variable initialization
    m_fpj->idr_out                      =   0;
    m_fpj->iqr_out                      =   0;
// hall search variable initialization
    m_fpj->dphie_vel                    =   0;
    m_fpj->acc_phie                     =   0;
    m_fpj->home_pos_slave               =   0;

    m_fpj->hall_rot_state_rt            =   m_fpj->prm.hall_rot_state_init;

    m_fpj->stall_flag                   =   FALSE;
    m_fpj->home_fail_cnt                =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_fpj->dfpe                         =   0;
    m_fpj->fperr                        =   0;

    m_fpj->dfpe_o                       =   0;
    m_fpj->pfpe_o                       =   0;
    m_fpj->ifpe_o                       =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_fpj->faj_quaty                    =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_fpj->pfInitFluxPosAdjModule		=	KpiInitFluxPosAdjModule;
	m_fpj->pfInitFluxPosAdjVar			=	KpiInitFluxPosAdjVar;
	m_fpj->pfMotorFluxPosAdj			=	KpiMotorFluxPosAdj;
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
	return		TRUE;
}

//*********************************************************************************************************
//*                      MOTOR FLUX POSITION ADJUST MODULE VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize the variable of motor flux position adjust module
//*              
//*
//* Arguments  : m_fpj		is a pointer to motor flux position adjust module
//*
//* Returns    : -1/call Failure, other wise/success
//*********************************************************************************************************
int16	KpiInitFluxPosAdjVar(FLUX_ADJ * m_fpj, void * v_obj)
{
    int16   i;
    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(v_obj);
//---------------------------------------------------------------------------------------------------------
	m_fpj->curr_ref						=	0;
	m_fpj->pos_adj_flag					=	FALSE;

	m_fpj->pos_adj_cnt					=	0;
	m_fpj->pos_dn						=	0;
	m_fpj->pos_dp						=	0;
	m_fpj->pos_qn						=	0;
	m_fpj->pos_qp						=	0;

	m_fpj->ib_pha_out					=	0;
	m_fpj->ic_pha_out					=	0;
	m_fpj->pobk_mes_flag				=	FALSE;
	m_fpj->pobk_hold_flag				=	FALSE;

	m_fpj->pobk_mes_cnt					=	0;
	m_fpj->pobk_mes_ud					=	100;
// high frequency signal inject varialbe initialization
    m_fpj->curr_rmp_step                =   m_fpj->prm.curr_cmd / HFI_CUR_RMP_NUM;
    m_fpj->rot_ephi_step                =   (int32)(65536)/(int32)(m_fpj->prm.rot_tim);
    m_fpj->ephi_ofst                    =   0;

    for (i = 0; i < HFI_CUR_RMP_NUM; i++)
    {
        m_fpj->hfi_curr_ref[i]          =   (i * m_fpj->curr_rmp_step) + m_fpj->curr_rmp_step;
    }

    for (i = HFI_CUR_RMP_NUM; i < HFI_CURR_BUF_NUM; i++)
    {
        m_fpj->hfi_curr_ref[i]          =   0;
    }

    m_fpj->rot_pos_cnt                  =   0;
    m_fpj->hfi_inx_cnt                  =   0;
    m_fpj->rot_ephi                     =   0;

    m_fpj->max_pos_ephi                 =   0;
    m_fpj->min_pos_ephi                 =   0;
    m_fpj->max_pos_sum                  =   0;
    m_fpj->min_pos_sum                  =   0x1000000;
    m_fpj->acc_pos                      =   0;

// extern variable define for high frequency injection flux adjust
    m_fpj->acc_pos_perd                 =   0;
    m_fpj->pos_in_init                  =   m_obj->cur.rsv.pos_in;
    m_fpj->curr_drift_pos               =   0;
    m_fpj->hfi_meas_cnt                 =   0;

    m_fpj->ephi_rt                      =   0;
    m_fpj->ephi_lst                     =   0;
    m_fpj->ephi_sec                     =   0;
    m_fpj->ephi_avg                     =   0;
    m_fpj->hfi_adj_flag                 =   FALSE;
// test variable initialization
    m_fpj->idr_out                      =   0;
    m_fpj->iqr_out                      =   0;
    m_fpj->home_pos_slave               =   0;
    m_fpj->hall_rot_state_rt            =   m_fpj->prm.hall_rot_state_init;
// variable initialization for closed loop flux position estimate
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_fpj->dfpe                         =   0;
    m_fpj->fperr                        =   0;

    m_fpj->dfpe_o                       =   0;
    m_fpj->pfpe_o                       =   0;
    m_fpj->ifpe_o                       =   0;
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
    m_fpj->faj_quaty                   =   0;
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
	return	TRUE;
}


//*********************************************************************************************************
//*                      MECHNIC POSITION CAPTURE VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize the variable of mech position capture module
//*
//*
//* Arguments  : m_fpj		is a pointer to motor flux position adjust module
//*
//* Returns    : -1/call Failure, other wise/success
//*********************************************************************************************************
int16	KpiInitMechZeroPosCapVar(FLUX_ADJ * m_fpj)
{
// zero position capture variable initialization
    m_fpj->zpcap_finish_flag            =   FALSE;
    m_fpj->vel_cmd_out                  =   0;
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
    return  TRUE;
}

//*********************************************************************************************************
//*										MOTOR FLUX POSITION ADJUST
//*
//* Description: This function is used to do motor flux position adjust 
//*              
//*
//* Arguments  : m_fpj		is a pointer to motor flux position adjust module
//*				 m_ref		is a pointer to flux position adjust current reference value
//*				 m_obj		is a pointer to servo obj  
//*
//* Returns    : -1/call Failure, other wise/success
//*********************************************************************************************************
int16	KpiMotorFluxPosAdj(FLUX_ADJ * m_fpj, int16 * m_ref, void * v_obj)
{
	int16	ia, ib, ic;
    int16	idr_tmp, iqr_tmp, id_ref, iq_ref, idr_cmp;
	int16	id, iq;
	int16	ud, uq, udc, uqc;
	int16	ua, ub, uc;
	int32	ltmp, ltmp2;
	int32	ltmpa, ltmpb, ltmpc;
    int64   lltmp;

    Uint16	mot_epos;
    Uint16  utmp;
	SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(v_obj);

	udc		=	0;
	uqc		=	0;
    idr_cmp =   0;
    idr_tmp =   0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////
	m_fpj->curr_ref			=	*m_ref;
//--------------------------------------------------------------------------------------------------------
	if (m_fpj->pos_adj_flag	==	FALSE)
	{
		m_obj->cur.adc.pfGetCurrFb(&m_obj->cur.adc, &ia, &ib, &ic);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if ((m_fpj->pobk_mes_flag == FALSE) && (m_fpj->prm.mask_flag.bit.POBA == FALSE))
		{
			m_fpj->pobk_mes_cnt++;

			m_obj->cur.ovm.va		=	m_fpj->pobk_mes_ud;
			m_obj->cur.ovm.vb		=	-(m_obj->cur.ovm.va >> 1);
			m_obj->cur.ovm.vc		=	m_obj->cur.ovm.vb;

			m_fpj->ib_pha_out		=	IQmpy(m_fpj->ib_pha_out, 29491, 15) + IQmpy(ib, 3277, 15);
			m_fpj->ic_pha_out		=	IQmpy(m_fpj->ic_pha_out, 29491, 15) + IQmpy(ic, 3277, 15);

			ltmpa					=	m_fpj->ib_pha_out + m_fpj->ic_pha_out;

			ltmpa					=	IQAbsCal(ltmpa);
			ltmpb					=	IQAbsCal(m_fpj->ib_pha_out);
			ltmpc					=	IQAbsCal(m_fpj->ic_pha_out);
			ltmp					=	IQMaxOfThree(ltmpa, ltmpb, ltmpc);

			if ((ltmp > (m_fpj->prm.pobk_mes_lim * m_fpj->prm.pobk_lim_divs)) || (m_fpj->pobk_mes_ud > m_fpj->prm.pobk_ud_ulim))
			{
				m_fpj->pobk_hold_flag		=	TRUE;
			}

			if (m_fpj->pobk_hold_flag == FALSE)
			{
				if (m_fpj->pobk_mes_cnt >= m_fpj->prm.pobk_mes_times)
				{
					m_fpj->pobk_mes_ud++;
					m_fpj->pobk_mes_cnt	=	0;
				}
			}
			else
			{
				if (m_fpj->pobk_mes_cnt > m_fpj->prm.pobk_delay_tim)
				{
					if ((ltmpb < m_fpj->prm.pobk_mes_lim) || (ltmpc < m_fpj->prm.pobk_mes_lim) || (ltmpa < m_fpj->prm.pobk_mes_lim))
					{
						m_obj->cur.pro.alm_code.bit.OBPH	=	TRUE;
					}

					m_fpj->pobk_mes_ud			=	100;
					m_fpj->pobk_mes_flag		=	TRUE;
					m_fpj->pobk_hold_flag		=	FALSE;
				}
			}

		}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		else if (m_fpj->prm.pos_adj_mod == 1)
		{
			m_fpj->pos_adj_cnt++;

            if ((m_fpj->pos_adj_cnt >= 0) && (m_fpj->pos_adj_cnt < m_fpj->prm.pos_adj_tims_ex))
			{
				iqr_tmp							=	0;
				idr_tmp							=	m_fpj->curr_ref;
			}
			else
			{
				iqr_tmp							=	0;
				idr_tmp							=	0;

				m_obj->cur.rsv.prm.pos_ofst_3		=	m_obj->cur.rsv.pos_in;
				m_fpj->pos_adj_flag				=	TRUE;
				m_fpj->pos_adj_cnt				=	0;
			}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            ltmpa                               =   m_fpj->idr_out                      +   1;
            ltmpb                               =   m_fpj->idr_out                      -   1;
            m_fpj->idr_out                      =   IQSatLimit(idr_tmp, ltmpa, ltmpb);

            ltmpa                               =   m_fpj->iqr_out   +   1;
            ltmpb                               =   m_fpj->iqr_out   -   1;
            m_fpj->iqr_out                      =   IQSatLimit(iqr_tmp, ltmpa, ltmpb);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            m_obj->cur.lpf.pfIdqRefLpf(&m_obj->cur.lpf, &m_fpj->idr_out, &m_fpj->iqr_out, &id_ref, &iq_ref);

			mot_epos		=	0;

			m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &mot_epos, &ia, &ib, &ic, &id, &iq);

			m_obj->cur.ctl.pfCurrCloseLoopCtrl(&m_obj->cur.ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);		

			m_obj->cur.dqtr.pfMotorDqToAbc(&m_obj->cur.dqtr, &ua, &ub, &uc, &ud, &uq);

			if (m_obj->cur.prm.mask_flag.bit.OVM == 0)  
			{
				m_obj->cur.ovm.pfVoltOverModulComp(&m_obj->cur.ovm, &ua, &ub, &uc);
			}
			else   
			{
				m_obj->cur.ovm.va		=	IQSatLimit(ua, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
				m_obj->cur.ovm.vb		=	IQSatLimit(ub, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
				m_obj->cur.ovm.vc		=	IQSatLimit(uc, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
			}		
		}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        else if (m_fpj->prm.pos_adj_mod == 3)
        {
            iqr_tmp							=	0;
            idr_tmp							=	m_fpj->curr_ref;

            switch	(m_fpj->hfi_inx_cnt)
            {
                case    0:
                {
                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;
                    m_fpj->ephi_sec                     =   m_obj->cur.rsv.pos_elec;

                    m_fpj->ephi_rt                      =   0;
                    m_fpj->ephi_ofst                    =   0x8000;

                    m_fpj->idr_out                      =   0;
                    m_fpj->iqr_out                      =   0;
                    m_fpj->hfi_inx_cnt                  =   1;
                    m_fpj->pos_adj_cnt                  =   0;
                    break;
                }
                case	1:
                {
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    ltmpa                               =   m_fpj->idr_out                      +   1;
                    ltmpb                               =   m_fpj->idr_out                      -   1;
                    m_fpj->idr_out                      =   IQSatLimit(idr_tmp, ltmpa, ltmpb);

                    m_fpj->iqr_out                      =   0;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    m_fpj->pos_adj_cnt++;
                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;

                    m_fpj->rot_pos_cnt                  =   (int16)(m_fpj->ephi_lst)     -   (int16)(m_fpj->ephi_sec);

                    if (((m_fpj->rot_pos_cnt > 45) || (m_fpj->rot_pos_cnt < -45)) && (m_fpj->ephi_ofst > 16))
                    {
					  	m_fpj->ephi_ofst                =   m_fpj->ephi_ofst >> 1;
                      	m_fpj->pos_adj_cnt              =   0;
					  	m_fpj->hfi_inx_cnt              =   2;
                        m_fpj->hfi_meas_cnt++;
                    }
                    else if (m_fpj->pos_adj_cnt >= m_fpj->prm.pos_adj_tims_ex)
                    {
                        if (m_fpj->ephi_ofst == 0x8000)
                        {
                            m_fpj->ephi_ofst                =   m_fpj->ephi_ofst >> 1;
                            m_fpj->pos_adj_cnt              =   0;
                            m_fpj->hfi_inx_cnt              =   2;
                            m_fpj->rot_pos_cnt              =   -45;
                        }
                        else
                        {
                            lltmp                               =	(int64)(m_fpj->ephi_rt) * (int64)(m_fpj->prm.kephi_to_pos) >> 15;
                            ltmp                                =   m_obj->cur.rsv.pos_in;

                            if (m_obj->cur.rsv.prm.seq_dir != 1)
                            {
                                lltmp                               =   ltmp - lltmp;

                            }
                            else
                            {
                                lltmp                               =   ltmp + lltmp;
                            }

                            m_obj->cur.rsv.prm.pos_ofst_3       =   (lltmp >= m_obj->cur.rsv.prm.line_num_3)?(lltmp - m_obj->cur.rsv.prm.line_num_3):\
                                                                                    ((lltmp < 0)?(lltmp + m_obj->cur.rsv.prm.line_num_3):lltmp);
                            m_fpj->hfi_adj_flag                 =	TRUE;
                            m_fpj->pos_adj_cnt                  =   0;
                            m_fpj->hfi_inx_cnt                  =   3;
                        }
                    }

                    break;
                }
                case    2:
                {
                    m_fpj->idr_out                      =   0;
                    m_fpj->iqr_out                      =   0;

                    m_fpj->pos_adj_cnt++;

                    if (m_fpj->pos_adj_cnt >= 3200)
                    {
                        if (m_fpj->rot_pos_cnt <= 0)
                        {
                            m_fpj->ephi_rt              =  m_fpj->ephi_rt +  m_fpj->ephi_ofst;
                        }
                        else
                        {
                            m_fpj->ephi_rt              =  m_fpj->ephi_rt - m_fpj->ephi_ofst;
                        }

                        m_fpj->ephi_lst                 =   m_obj->cur.rsv.pos_elec;
                        m_fpj->ephi_sec                 =   m_obj->cur.rsv.pos_elec;

                        m_fpj->pos_adj_cnt              =   0;
                        m_fpj->hfi_inx_cnt              =   1;
                    }
                    break;
                }
                case    3:
                {
                    m_fpj->idr_out                      =   0;
                    m_fpj->iqr_out                      =   0;
                    m_fpj->pos_adj_cnt                  =   0;

                    if ((m_obj->cur.pro.prm.alm_mask_flag.bit.MPHA == FALSE) && (m_fpj->hfi_meas_cnt == 0))
                    {
                        m_obj->cur.pro.alm_code.bit.MPHA        =   TRUE;
                        m_fpj->pos_adj_flag                     =   FALSE;
                    }
                    else
                    {
                        m_fpj->pos_adj_flag                     =	TRUE;
                    }

                    break;
                }
                default:
                {
                    m_fpj->hfi_inx_cnt      =   0;
                    break;
                }
            }
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            m_obj->cur.lpf.pfIdqRefLpf(&m_obj->cur.lpf, &m_fpj->idr_out, &m_fpj->iqr_out, &id_ref, &iq_ref);

            m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &m_fpj->ephi_rt, &ia, &ib, &ic, &id, &iq);

            m_obj->cur.ctl.pfCurrCloseLoopCtrl(&m_obj->cur.ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);

            m_obj->cur.dqtr.pfMotorDqToAbc(&m_obj->cur.dqtr, &ua, &ub, &uc, &ud, &uq);

            if (m_obj->cur.prm.mask_flag.bit.OVM == 0)
            {
                m_obj->cur.ovm.pfVoltOverModulComp(&m_obj->cur.ovm, &ua, &ub, &uc);
            }
            else
            {
                m_obj->cur.ovm.va		=	IQSatLimit(ua, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
                m_obj->cur.ovm.vb		=	IQSatLimit(ub, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
                m_obj->cur.ovm.vc		=	IQSatLimit(uc, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
            }
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        else if (m_fpj->prm.pos_adj_mod == 6)
        {
            ltmp                            =   (int32)(m_fpj->prm.klpf_dfpe) << 9;
            m_fpj->acc_pos                  =   KENLpfilter1(m_obj->cur.rsv.mot_spd, ltmp, m_fpj->acc_pos);

            switch	(m_fpj->hfi_inx_cnt)
            {
                case    0:
                {
                    idr_tmp                             =   0;

                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;
                    m_fpj->ephi_sec                     =   m_obj->cur.rsv.pos_elec;

                    m_fpj->ephi_ofst                    =   0;
                    m_fpj->ephi_rt                      =   0;

                    m_fpj->hfi_inx_cnt                  =   1;
                    m_fpj->pos_adj_cnt                  =   0;                    
                    break;
                }
                case    1:
                {
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    idr_tmp                             =	m_fpj->curr_ref;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    m_fpj->pos_adj_cnt++;

                    m_fpj->ephi_rt                      =   m_fpj->ephi_ofst;

                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;
                    m_fpj->rot_pos_cnt                  =   (int16)(m_fpj->ephi_lst)     -   (int16)(m_fpj->ephi_sec);

                   if ((m_fpj->rot_pos_cnt > m_fpj->prm.dfpe_lim) || (m_fpj->rot_pos_cnt < (-m_fpj->prm.dfpe_lim)))
                   {
                       m_fpj->hfi_inx_cnt               =   2;
                       m_fpj->pos_adj_cnt               =   0;

                       if ((m_fpj->prm.mask_flag.bit.CLOFPEMOD != FALSE) && (m_fpj->ephi_ofst == 0))
                       {
                            if (m_fpj->rot_pos_cnt > 0)
                            {
                                m_fpj->ephi_ofst                =   49152;
                            }
                            else
                            {
                                m_fpj->ephi_ofst                =   16384;
                            }
                       }
                   }
                   else if ((m_fpj->pos_adj_cnt > m_fpj->prm.pos_adj_tims_ex) && (m_fpj->pos_adj_cnt <= ((int32)(2)*m_fpj->prm.pos_adj_tims_ex)))
                   {
                       m_fpj->ephi_ofst                 =   16384;
                   }
                   else if ((m_fpj->pos_adj_cnt > ((int32)(2)*m_fpj->prm.pos_adj_tims_ex)) && (m_fpj->pos_adj_cnt <= ((int32)(3)*m_fpj->prm.pos_adj_tims_ex)))
                   {
                        m_fpj->ephi_ofst                =   49152;
                   }
                   else if (m_fpj->pos_adj_cnt > ((int32)(3)*m_fpj->prm.pos_adj_tims_ex))
                   {
                        m_obj->cur.pro.alm_code.bit.MPHA    =   TRUE;
                   }
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                   break;
                }
                case    2:
                {
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    idr_tmp                             =	m_fpj->curr_ref;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    m_fpj->pos_adj_cnt++;

                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;
                    m_fpj->rot_pos_cnt                  =   (int16)(m_fpj->ephi_sec) - (int16)(m_fpj->ephi_lst);

                    if ((m_fpj->rot_pos_cnt < 16384) && (m_fpj->rot_pos_cnt > -16384))
                    {
                        m_fpj->fperr                    =   m_fpj->rot_pos_cnt;
                        m_fpj->dfpe                     =   -(m_fpj->acc_pos >> 10);
//--------------------------------------------------------------------------------------------------------------
                        ltmp                            =	IQmpy(m_fpj->prm.kdf, m_fpj->dfpe, 5);
                        m_fpj->dfpe_o                   =	IQSatLimit(ltmp, m_fpj->prm.do_fp_lim, -m_fpj->prm.do_fp_lim);

                        ltmp                            =	m_fpj->ifpe_o + (int32)(m_fpj->prm.kif) * (int32)(m_fpj->fperr);
                        m_fpj->ifpe_o                   =	IQSatLimit(ltmp, m_fpj->prm.io_fp_lim, -m_fpj->prm.io_fp_lim);

                        ltmp                            =   m_fpj->dfpe_o + (m_fpj->ifpe_o >> 15) + (int32)(m_fpj->prm.kpf) * (int32)(m_fpj->fperr);
                        m_fpj->pfpe_o                   =   IQSatLimit(ltmp, m_fpj->prm.po_fp_lim, -m_fpj->prm.po_fp_lim);

                        m_fpj->rot_ephi_step            =   m_fpj->pfpe_o;
//----------------------------------------------------------------------------------------------------------------
                        m_fpj->ephi_rt                  =   m_fpj->ephi_ofst + m_fpj->rot_ephi_step;
                    }
                    else
                    {
                        m_fpj->hfi_adj_flag             =   FALSE;
                        m_fpj->pos_adj_cnt              =   0;
                        m_fpj->hfi_inx_cnt              =   3;
                    }
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    if (m_fpj->pos_adj_cnt >= m_fpj->prm.pos_adj_tims_ex)
                    {
                        ltmp                            =   IQAbsCal(m_fpj->dfpe);
                        ltmp2                           =   IQAbsCal(m_fpj->fperr);
                        if ((ltmp <= m_fpj->prm.fpstop_spd_lim) && (ltmp2 <= m_fpj->prm.fp_err_lim))
                        {
                            m_fpj->hfi_meas_cnt++;
                        }
                        else
                        {
                            m_fpj->hfi_meas_cnt     =   0;
                        }

                        if (m_fpj->hfi_meas_cnt >= m_fpj->prm.fpest_delay_tim)
                        {
                            lltmp                               =	(int64)(m_fpj->ephi_rt) * (int64)(m_fpj->prm.kephi_to_pos) >> 15;
                            ltmp                                =   m_obj->cur.rsv.pos_in;

                            if (m_obj->cur.rsv.prm.seq_dir != 1)
                            {
                                lltmp                               =   ltmp - lltmp;

                            }
                            else
                            {
                                lltmp                               =   ltmp + lltmp;
                            }

                            m_obj->cur.rsv.prm.pos_ofst_3       =   (lltmp >= m_obj->cur.rsv.prm.line_num_3)?(lltmp - m_obj->cur.rsv.prm.line_num_3):\
                                                                                    ((lltmp < 0)?(lltmp + m_obj->cur.rsv.prm.line_num_3):lltmp);
                            m_fpj->hfi_adj_flag                 =	TRUE;
                            m_fpj->pos_adj_cnt                  =   0;
                            m_fpj->hfi_meas_cnt                 =   0;
                            m_fpj->hfi_inx_cnt                  =   3;
                        }

                        if (m_fpj->pos_adj_cnt >= (m_fpj->prm.pos_adj_tims_ex << 4))
                        {
                            m_fpj->hfi_adj_flag             =   FALSE;
                            m_fpj->pos_adj_cnt              =   0;
                            m_fpj->hfi_inx_cnt              =   3;
                        }
                    }
                    break;
                }
                case    3:
                {
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    idr_tmp                            =   0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    m_fpj->pos_adj_cnt++;

                    if (m_fpj->pos_adj_cnt >= m_fpj->prm.fpest_delay_tim)
                    {
                        m_fpj->pos_adj_cnt              =   0;
                        m_fpj->hfi_inx_cnt              =   4;
                    }
                    break;
                }
                case    4:
                {
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    idr_tmp                                     =   0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    if (m_fpj->hfi_adj_flag == TRUE)
                    {
                        m_fpj->pos_adj_flag                     =	TRUE;
                    }
                    else
                    {
                        m_obj->cur.pro.alm_code.bit.MPHA        =   TRUE;
                    }

                    m_fpj->pos_adj_cnt                  =   0;

                    break;
                }
                default:
                {
                    idr_tmp                                     =   0;
                    m_fpj->hfi_inx_cnt                          =   0;
                    break;
                }
            }
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            ltmpa                               =   m_fpj->idr_out   +   1;
            ltmpb                               =   m_fpj->idr_out   -   1;
            m_fpj->idr_out                      =   IQSatLimit(idr_tmp, ltmpa, ltmpb);

            m_fpj->iqr_out                      =   0;
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            m_obj->cur.lpf.pfIdqRefLpf(&m_obj->cur.lpf, &m_fpj->idr_out, &m_fpj->iqr_out, &id_ref, &iq_ref);

            m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &m_fpj->ephi_rt, &ia, &ib, &ic, &id, &iq);

            m_obj->cur.ctl.pfCurrCloseLoopCtrl(&m_obj->cur.ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);

            m_obj->cur.dqtr.pfMotorDqToAbc(&m_obj->cur.dqtr, &ua, &ub, &uc, &ud, &uq);

            if (m_obj->cur.prm.mask_flag.bit.OVM == 0)
            {
                m_obj->cur.ovm.pfVoltOverModulComp(&m_obj->cur.ovm, &ua, &ub, &uc);
            }
            else
            {
                m_obj->cur.ovm.va		=	IQSatLimit(ua, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
                m_obj->cur.ovm.vb		=	IQSatLimit(ub, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
                m_obj->cur.ovm.vc		=	IQSatLimit(uc, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
            }
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        else if (m_fpj->prm.pos_adj_mod == 4)
        {
            iqr_tmp							=	0;
            idr_tmp							=	m_fpj->curr_ref;

            m_fpj->acc_pos                  =   KENLpfilter1(m_obj->cur.rsv.mot_spd, m_obj->cur.rsv.prm.klpf_spd_fb, m_fpj->acc_pos);

            switch	(m_fpj->hfi_inx_cnt)
            {
                case    0:
                {
                    m_fpj->idr_out                      =   0;
                    m_fpj->iqr_out                      =   0;
                    idr_cmp                             =   0;

                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;
                    m_fpj->ephi_sec                     =   m_obj->cur.rsv.pos_elec;

                    m_fpj->ephi_rt                      =   0;
                    m_fpj->hfi_inx_cnt                  =   1;
                    m_fpj->pos_adj_cnt                  =   0;

                    break;
                }
                case    1:
                {
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    ltmpa                               =   m_fpj->idr_out   +   1;
                    ltmpb                               =   m_fpj->idr_out   -   1;

                    m_fpj->idr_out                      =   IQSatLimit(idr_tmp, ltmpa, ltmpb);
                    m_fpj->iqr_out                      =   0;
                    idr_cmp                             =   m_fpj->idr_out;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    m_fpj->pos_adj_cnt++;

                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;
                    m_fpj->rot_pos_cnt                  =   (int16)(m_fpj->ephi_lst)     -   (int16)(m_fpj->ephi_sec);

                   if ((m_fpj->rot_pos_cnt > 45) || (m_fpj->rot_pos_cnt < -45))
                   {
                       m_fpj->ephi_rt                   =   0;
                       m_fpj->ephi_ofst                 =   0;
                       m_fpj->hfi_inx_cnt               =   2;
                       m_fpj->pos_adj_cnt               =   0;
                   }
                   else if (m_fpj->pos_adj_cnt > m_fpj->prm.pos_adj_tims_ex)
                   {
                       m_fpj->ephi_rt                   =   16384;
                       m_fpj->ephi_ofst                 =   16384;
                       m_fpj->hfi_inx_cnt               =   2;
                       m_fpj->pos_adj_cnt               =   0;
                   }
                   break;
                }
                case    2:
                {
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    ltmpa                               =   m_fpj->idr_out   +   1;
                    ltmpb                               =   m_fpj->idr_out   -   1;

                    m_fpj->idr_out                      =   IQSatLimit(idr_tmp, ltmpa, ltmpb);
                    m_fpj->iqr_out                      =   0;

                    ltmp                                =   (m_fpj->acc_pos >= 0) ? m_fpj->acc_pos : -m_fpj->acc_pos;

                    ltmp                                =   m_fpj->idr_out - (ltmp >> 8);
                    idr_cmp                             =   IQSatLimit(ltmp, m_fpj->idr_out, -m_fpj->idr_out);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                    m_fpj->pos_adj_cnt++;

                    m_fpj->ephi_lst                     =   m_obj->cur.rsv.pos_elec;
                    m_fpj->rot_pos_cnt                  =   (int16)(m_fpj->ephi_sec) - (int16)(m_fpj->ephi_lst);

                    if ((m_fpj->rot_pos_cnt < 16384) && (m_fpj->rot_pos_cnt > -16384))
                    {
                        utmp                            =   ((Uint16)(m_fpj->rot_pos_cnt)) << 4;
                        m_fpj->ephi_rt                  =   m_fpj->ephi_ofst + utmp;
                    }
                    else
                    {
                        m_fpj->hfi_adj_flag             =   FALSE;
                        m_fpj->hfi_inx_cnt              =   3;
                    }

                    if (m_fpj->pos_adj_cnt >= m_fpj->prm.pos_adj_tims_ex)
                    {
                        if ((m_fpj->acc_pos < (int32)(32767)) && (m_fpj->acc_pos > (int32)(-32767)))
                        {
                            m_fpj->hfi_meas_cnt++;
                        }
                        else
                        {
                            m_fpj->hfi_meas_cnt     =   0;
                        }

                        if (m_fpj->hfi_meas_cnt >= 320)
                        {
                            lltmp                               =	(int64)(m_fpj->ephi_rt) * (int64)(m_fpj->prm.kephi_to_pos) >> 15;
                            ltmp                                =   m_obj->cur.rsv.pos_in;

                            if (m_obj->cur.rsv.prm.seq_dir != 1)
                            {
                                lltmp                               =   ltmp - lltmp;

                            }
                            else
                            {
                                lltmp                               =   ltmp + lltmp;
                            }

                            m_obj->cur.rsv.prm.pos_ofst_3       =   (lltmp >= m_obj->cur.rsv.prm.line_num_3)?(lltmp - m_obj->cur.rsv.prm.line_num_3):\
                                                                                    ((lltmp < 0)?(lltmp + m_obj->cur.rsv.prm.line_num_3):lltmp);
                            m_fpj->hfi_adj_flag                 =	TRUE;
                            m_fpj->pos_adj_cnt                  =   0;
                            m_fpj->hfi_meas_cnt                 =   0;
                            m_fpj->hfi_inx_cnt                  =   3;
                        }

                        if (m_fpj->pos_adj_cnt >= (int32)(320000))
                        {
                            m_fpj->hfi_adj_flag             =   FALSE;
                            m_fpj->pos_adj_cnt              =   0;
                            m_fpj->hfi_inx_cnt              =   3;
                        }
                    }
                    break;
                }
                case    3:
                {
                    m_fpj->idr_out                              =   0;
                    m_fpj->iqr_out                              =   0;
                    idr_cmp                                     =   0;

                    if (m_fpj->hfi_adj_flag == TRUE)
                    {
                        m_fpj->pos_adj_flag                     =	TRUE;
                    }
                    else
                    {
                        m_obj->cur.pro.alm_code.bit.MPHA        =   TRUE;
                    }

                    m_fpj->pos_adj_cnt                  =   0;
                    break;
                }
                default:
                {
                    m_fpj->hfi_inx_cnt                          =   0;
                    m_fpj->idr_out                              =   0;
                    m_fpj->iqr_out                              =   0;
                    idr_cmp                                     =   0;
                    break;
                }
            }
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            m_obj->cur.lpf.pfIdqRefLpf(&m_obj->cur.lpf, &idr_cmp, &m_fpj->iqr_out, &id_ref, &iq_ref);

            m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &m_fpj->ephi_rt, &ia, &ib, &ic, &id, &iq);

            m_obj->cur.ctl.pfCurrCloseLoopCtrl(&m_obj->cur.ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);

            m_obj->cur.dqtr.pfMotorDqToAbc(&m_obj->cur.dqtr, &ua, &ub, &uc, &ud, &uq);

            if (m_obj->cur.prm.mask_flag.bit.OVM == 0)
            {
                m_obj->cur.ovm.pfVoltOverModulComp(&m_obj->cur.ovm, &ua, &ub, &uc);
            }
            else
            {
                m_obj->cur.ovm.va		=	IQSatLimit(ua, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
                m_obj->cur.ovm.vb		=	IQSatLimit(ub, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
                m_obj->cur.ovm.vc		=	IQSatLimit(uc, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
            }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		else if (m_fpj->prm.pos_adj_mod == 5)
		{
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////		
            if ((m_fpj->hall_rot_state_rt != m_fpj->prm.hall_rot_state_init))
            {
                m_fpj->dphie_vel                        =   m_fpj->dphie_vel + m_fpj->prm.dphie_acc_lim;
                m_fpj->dphie_vel                        =   (m_fpj->dphie_vel >= m_fpj->prm.dphie_vel_lim) ? m_fpj->prm.dphie_vel_lim : m_fpj->dphie_vel;

                if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                {
                    m_fpj->acc_phie                         =   m_fpj->acc_phie + m_fpj->dphie_vel;
                }
                else
                {
                    m_fpj->acc_phie                         =   m_fpj->acc_phie - m_fpj->dphie_vel;
                }

                m_fpj->ephi_lst                         =   m_obj->cur.rsv.hall_in.all;
            }
            else
            {
                m_fpj->dphie_vel                        =   0;

                if (m_fpj->prm.hall_rot_state_init == ROT_010_PROB_HOES)
                {
                    m_fpj->acc_phie                     =   (int32)(89478485);
                }
                else if (m_fpj->prm.hall_rot_state_init == ROT_001_PROB_HOES)
                {
                    m_fpj->acc_phie                     =   (int32)(178956970);
                }
                else
                {
                    m_fpj->acc_phie                     =   0;
                }

                m_fpj->ephi_lst                         =   m_obj->cur.rsv.hall_in.all;
                m_fpj->ephi_sec                         =   m_fpj->ephi_lst;
            }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            switch	(m_fpj->hall_rot_state_rt)
			{
                case    ROT_100_PROB_HOES:
		  		{
                    if (m_fpj->prm.hall_rot_state_init == ROT_100_PROB_HOES)
                    {
                        m_fpj->pos_adj_cnt++;

                        if (m_fpj->pos_adj_cnt >= m_fpj->prm.hall_sch_tim)
                        {
                            m_fpj->prm.hall_tbl_cfg.bit.ABC_100		=	m_fpj->ephi_lst;
                            m_fpj->pos_adj_cnt                  	=   0;

                            if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_110_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_101_PROB_HOES;
                            }

                        }
                    }
                    else
                    {
                        if (m_fpj->ephi_lst != m_fpj->ephi_sec)
                        {
                            m_fpj->prm.hall_tbl_cfg.bit.ABC_100		=	m_fpj->ephi_lst;
                            m_fpj->ephi_sec                         =   m_fpj->ephi_lst;

                            if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_110_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_101_PROB_HOES;
                            }
                        }
                    }

					break;
		  		}		
                case	ROT_110_PROB_HOES:
		  		{			
                    if (m_fpj->ephi_lst != m_fpj->ephi_sec)
                    {
                        m_fpj->prm.hall_tbl_cfg.bit.ABC_110		=	m_fpj->ephi_lst;
                        m_fpj->ephi_sec                         =   m_fpj->ephi_lst;


                        if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                        {
                            if (m_fpj->prm.hall_rot_state_init == ROT_010_PROB_HOES)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_JUDG_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_010_PROB_HOES;
                            }
                        }
                        else
                        {
                            if (m_fpj->prm.hall_rot_state_init == ROT_100_PROB_HOES)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_JUDG_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_100_PROB_HOES;
                            }
                        }
                    }

					break;
		  		}
                case	ROT_010_PROB_HOES:
                {
                    if (m_fpj->prm.hall_rot_state_init == ROT_010_PROB_HOES)
                    {
                        m_fpj->pos_adj_cnt++;

                        if (m_fpj->pos_adj_cnt >= m_fpj->prm.hall_sch_tim)
                        {
                            m_fpj->prm.hall_tbl_cfg.bit.ABC_010		=	m_fpj->ephi_lst;
                            m_fpj->pos_adj_cnt                  	=   0;

                            if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_011_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_110_PROB_HOES;
                            }

                        }
                    }
                    else
                    {
                        if (m_fpj->ephi_lst != m_fpj->ephi_sec)
                        {
                            m_fpj->prm.hall_tbl_cfg.bit.ABC_010		=	m_fpj->ephi_lst;
                            m_fpj->ephi_sec                         =   m_fpj->ephi_lst;

                            if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_011_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_110_PROB_HOES;
                            }

                        }
                    }
			  		break;
		  		}
                case	ROT_011_PROB_HOES:
				{				
                    if (m_fpj->ephi_lst != m_fpj->ephi_sec)
					{
                        m_fpj->prm.hall_tbl_cfg.bit.ABC_011		=	m_fpj->ephi_lst;
                        m_fpj->ephi_sec                         =   m_fpj->ephi_lst;
					
                        if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                        {
                            if (m_fpj->prm.hall_rot_state_init == ROT_001_PROB_HOES)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_JUDG_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_001_PROB_HOES;
                            }
                        }
                        else
                        {
                            if (m_fpj->prm.hall_rot_state_init == ROT_010_PROB_HOES)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_JUDG_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_010_PROB_HOES;
                            }
                        }

					}				  
			  		break;
				}
                case	ROT_001_PROB_HOES:
				{
                    if (m_fpj->prm.hall_rot_state_init == ROT_001_PROB_HOES)
                    {
                        m_fpj->pos_adj_cnt++;

                        if (m_fpj->pos_adj_cnt >= m_fpj->prm.hall_sch_tim)
                        {
                            m_fpj->prm.hall_tbl_cfg.bit.ABC_001		=	m_fpj->ephi_lst;
                            m_fpj->pos_adj_cnt                  	=   0;

                            if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_101_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_011_PROB_HOES;
                            }
                        }
                    }
                    else
                    {
                        if (m_fpj->ephi_lst != m_fpj->ephi_sec)
                        {
                            m_fpj->prm.hall_tbl_cfg.bit.ABC_001		=	m_fpj->ephi_lst;
                            m_fpj->ephi_sec                         =   m_fpj->ephi_lst;

                            if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_101_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_011_PROB_HOES;
                            }
                        }
                    }

			  		break;
				}
                case	ROT_101_PROB_HOES:
				{
                    if (m_fpj->ephi_lst != m_fpj->ephi_sec)
					{
                        m_fpj->prm.hall_tbl_cfg.bit.ABC_101		=	m_fpj->ephi_lst;
                        m_fpj->ephi_sec                         =   m_fpj->ephi_lst;


                        if (m_fpj->prm.mask_flag.bit.CREFDIR == 0)
                        {
                            m_fpj->prm.hall_ephi_ofst                   =   m_fpj->ephi_rt;

                            if (m_fpj->prm.hall_rot_state_init == ROT_100_PROB_HOES)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_JUDG_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_100_PROB_HOES;
                            }
                        }
                        else
                        {
                            m_fpj->prm.hall_ephi_ofst                   =   m_fpj->ephi_rt - 10922;
                            if (m_fpj->prm.hall_rot_state_init == ROT_001_PROB_HOES)
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_JUDG_PROB_HOES;
                            }
                            else
                            {
                                m_fpj->hall_rot_state_rt                =   ROT_001_PROB_HOES;
                            }
                        }
                    }

			  		break;
				}
                case	ROT_JUDG_PROB_HOES:
                {
                    ltmp	=	m_fpj->prm.hall_tbl_cfg.bit.ABC_100	+ m_fpj->prm.hall_tbl_cfg.bit.ABC_110 +\
                                m_fpj->prm.hall_tbl_cfg.bit.ABC_010 + m_fpj->prm.hall_tbl_cfg.bit.ABC_011 +\
                                m_fpj->prm.hall_tbl_cfg.bit.ABC_001 + m_fpj->prm.hall_tbl_cfg.bit.ABC_101;

                    if (ltmp != 21)
                    {
                        if (m_fpj->hfi_meas_cnt >= m_fpj->prm.rot_tim)
                        {
                            m_obj->cur.pro.alm_code.bit.HALL        =   TRUE;
                            m_fpj->hall_rot_state_rt                =   ROT_END_PROB_HOES;
                        }
                        else
                        {
                            m_fpj->hfi_meas_cnt++;
                            m_fpj->hall_rot_state_rt                =   m_fpj->prm.hall_rot_state_init;
                            m_fpj->idr_out                          =	0;
                        }
                    }
                    else
                    {
                        m_fpj->hall_rot_state_rt                =   ROT_END_PROB_HOES;
                    }

                    break;
				}			
                case    ROT_END_PROB_HOES:
                {
                    m_fpj->pos_adj_flag						=	TRUE;
                    m_fpj->hall_rot_state_rt                =   m_fpj->prm.hall_rot_state_init;
                    break;
                }
				default:
		  		{	
                    m_fpj->hall_rot_state_rt				=	m_fpj->prm.hall_rot_state_init;
					break;
		  		}
			}
//--------------------------------------------------------------------------------------------------------------
            m_fpj->ephi_rt                      =   (m_fpj->acc_phie >> 12) & 0xffff;
            idr_tmp                             =	m_fpj->curr_ref;
            iqr_tmp                             =	0;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            ltmpa                               =   m_fpj->idr_out                      +   1;
            ltmpb                               =   m_fpj->idr_out                      -   1;
            m_fpj->idr_out                      =   IQSatLimit(idr_tmp, ltmpa, ltmpb);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            m_obj->cur.lpf.pfIdqRefLpf(&m_obj->cur.lpf, &m_fpj->idr_out, &iqr_tmp, &id_ref, &iq_ref);

            m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &m_fpj->ephi_rt, &ia, &ib, &ic, &id, &iq);

			m_obj->cur.ctl.pfCurrCloseLoopCtrl(&m_obj->cur.ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);		

			m_obj->cur.dqtr.pfMotorDqToAbc(&m_obj->cur.dqtr, &ua, &ub, &uc, &ud, &uq);

			if (m_obj->cur.prm.mask_flag.bit.OVM == 0)  
			{
				m_obj->cur.ovm.pfVoltOverModulComp(&m_obj->cur.ovm, &ua, &ub, &uc);
			}
			else   
			{
				m_obj->cur.ovm.va		=	IQSatLimit(ua, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
				m_obj->cur.ovm.vb		=	IQSatLimit(ub, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
				m_obj->cur.ovm.vc		=	IQSatLimit(uc, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
			}	
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////		
		}
        else
		{		
			m_fpj->pos_adj_cnt++;

            if ((m_fpj->pos_adj_cnt >= 0) && (m_fpj->pos_adj_cnt < m_fpj->prm.pos_adj_tims_ex))
			{
				iqr_tmp				=	m_fpj->curr_ref;
				idr_tmp				=	0;

				m_fpj->pos_qp		=	m_obj->cur.rsv.pos_in;
			}
            else if ((m_fpj->pos_adj_cnt >= m_fpj->prm.pos_adj_tims_ex) && (m_fpj->pos_adj_cnt < ((int32)(m_fpj->prm.pos_adj_tims_ex)*(int32)(2))))
			{
				idr_tmp				=	m_fpj->curr_ref;
				iqr_tmp				=	0;

				m_fpj->pos_dp		=	m_obj->cur.rsv.pos_in;
			}
            else if ((m_fpj->pos_adj_cnt >= ((int32)(m_fpj->prm.pos_adj_tims_ex)*(int32)(2))) && (m_fpj->pos_adj_cnt < ((int32)(m_fpj->prm.pos_adj_tims_ex)*(int32)(3))))
			{
				iqr_tmp				=	-m_fpj->curr_ref;
				idr_tmp				=	0;

				m_fpj->pos_qn		=	m_obj->cur.rsv.pos_in;			
			}
            else if ((m_fpj->pos_adj_cnt >= ((int32)(m_fpj->prm.pos_adj_tims_ex)*(int32)(3))) && (m_fpj->pos_adj_cnt < ((int32)(m_fpj->prm.pos_adj_tims_ex)*(int32)(4))))
			{
				idr_tmp				=	m_fpj->curr_ref;
				iqr_tmp				=	0;

				m_fpj->pos_dn		=	m_obj->cur.rsv.pos_in;
			}
			else
			{
				idr_tmp				=	0;
				iqr_tmp				=	0;
//-------------------------------------------------------------------------------------------------------------
				ltmp2				=	m_obj->cur.rsv.prm.line_num_3 >> 1;						// use in next two step
//-------------------------------------------------------------------------------------------------------------		
				ltmp				=	m_fpj->pos_dp - m_fpj->pos_dn;

				if ((ltmp >= (-ltmp2)) && (ltmp <= ltmp2))
				{
					ltmpa			=	m_fpj->pos_dp + m_fpj->pos_dn;
					ltmpc			=	(ltmpa + 1) >> 1;
				}
				else
				{
					if (ltmp < 0)
					{
						ltmpa		=	m_obj->cur.rsv.prm.line_num_3 - m_fpj->pos_dn;
						ltmpb		=	(ltmpa + m_fpj->pos_dp) >> 1;
						if (ltmpa > m_fpj->pos_dp)
						{
							ltmpc	=	m_fpj->pos_dn + ltmpb;
						}
						else
						{
							ltmpc	=	m_fpj->pos_dp - ltmpb;
						}
					}
					else
					{
						ltmpa		=	m_obj->cur.rsv.prm.line_num_3 - m_fpj->pos_dp;
						ltmpb		=	(ltmpa + m_fpj->pos_dn) >> 1;

						if (ltmpa > m_fpj->pos_dn)
						{
							ltmpc	=	m_fpj->pos_dp + ltmpb;
						}
						else
						{
							ltmpc	=	m_fpj->pos_dn - ltmpb;
						}
					}
				}

				m_obj->cur.rsv.prm.pos_ofst_3		=	IQSatLimit(ltmpc, (m_obj->cur.rsv.prm.line_num_3 - 1), 0);
//-------------------------------------------------------------------------------------------------------------
				m_fpj->pos_adj_flag				=	TRUE;
				m_fpj->pos_adj_cnt				=	0;

				ltmp	=	(int32)(m_fpj->pos_qp) - (int32)(m_fpj->pos_dp);
				if (((ltmp > 0) && (ltmp < (int32)(ltmp2))) || (ltmp < (int32)(-ltmp2)) )
				{
					m_obj->cur.rsv.prm.seq_dir		=	0;
				}
				else
				{
					m_obj->cur.rsv.prm.seq_dir		=	1;
				}

                if (m_obj->cur.pro.prm.alm_mask_flag.bit.PPNE == FALSE)
                {
                    lltmp   =	(ltmp > ltmp2)?(ltmp - m_obj->cur.rsv.prm.line_num_3):((ltmp < (-ltmp2))?(ltmp + m_obj->cur.rsv.prm.line_num_3):ltmp);

                    ltmpa   =   IQAbsCal(lltmp);
                    ltmpb   =   (m_obj->cur.rsv.prm.line_num_3 /m_obj->cur.mot.PPN_1) >> 2;

                    ltmpc   =   ltmpb >> 1;
                    ltmp    =   IQAbsCal(ltmpa - ltmpb);
                    if (ltmp > ltmpc)
                    {
                        m_obj->cur.pro.alm_code.bit.PPNE    =   TRUE;
                    }

                    m_obj->mfj.faj_quaty                    =   ((int64)(ltmp) * (int64)(900)) / (int64)(ltmpb);
//---------------------------------------------------------------------------------------------------------------
                    ltmp                                    =   (m_obj->cur.rsv.prm.line_num_3 + (ltmpa << 1)) >> 2;

                    if (ltmpa < 1)
                    {
                        ltmpa                               =   1;
                    }
                    m_obj->mpd.prm.pm.PPN                   =   ltmp / ltmpa;
                }
//---------------------------------------------------------------------------------------------------------------
			}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            ltmpa                               =   m_fpj->idr_out                      +   1;
            ltmpb                               =   m_fpj->idr_out                      -   1;
            m_fpj->idr_out                      =   IQSatLimit(idr_tmp, ltmpa, ltmpb);

            ltmpa                               =   m_fpj->iqr_out                      +   1;
            ltmpb                               =   m_fpj->iqr_out                      -   1;
            m_fpj->iqr_out                      =   IQSatLimit(iqr_tmp, ltmpa, ltmpb);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            m_obj->cur.lpf.pfIdqRefLpf(&m_obj->cur.lpf, &m_fpj->idr_out, &m_fpj->iqr_out, &id_ref, &iq_ref);

			mot_epos		=	0;

			m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &mot_epos, &ia, &ib, &ic, &id, &iq);

			m_obj->cur.ctl.pfCurrCloseLoopCtrl(&m_obj->cur.ctl, &id, &iq, &id_ref, &iq_ref, &udc, &uqc, &ud, &uq);		

			m_obj->cur.dqtr.pfMotorDqToAbc(&m_obj->cur.dqtr, &ua, &ub, &uc, &ud, &uq);

			if (m_obj->cur.prm.mask_flag.bit.OVM == 0)  
			{
				m_obj->cur.ovm.pfVoltOverModulComp(&m_obj->cur.ovm, &ua, &ub, &uc);
			}
			else   
			{
				m_obj->cur.ovm.va		=	IQSatLimit(ua, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
				m_obj->cur.ovm.vb		=	IQSatLimit(ub, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
				m_obj->cur.ovm.vc		=	IQSatLimit(uc, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
			}		
		}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
		m_obj->cur.ovm.pfSinPwm(&m_obj->cur.ovm);

		m_obj->cur.drv.pfSetIgbtPwmDuty(&m_obj->cur.drv, &m_obj->cur.ovm.da, &m_obj->cur.ovm.db, &m_obj->cur.ovm.dc, m_obj->cur.prm.axis_sn);	
	}
	else
	{
		m_obj->cur.drv.pfSetHalfIgbtPwmDuty(&m_obj->cur.drv, m_obj->cur.prm.axis_sn);
	}
//--------------------------------------------------------------------------------------------------------	
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
	return		TRUE;
}




//*********************************************************************************************************
//*								SEQ CONTROL FOR ZERO POSITION CAPTURE
//*
//* Description: This function is used to do sequence control for zero position capture
//*
//*
//* Arguments  : m_fpj		is a pointer to servo system flux position search
//*              m_sev      is a pointer to servo object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiMechZeroPosCap(FLUX_ADJ * m_fpj, void * m_sev)
{
    int32	ltmp;
    Uint32  enc_tmp;

    SERVO_OBJ	* p_sev;
    p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_fpj->zpcap_finish_flag == FALSE)
    {
        m_fpj->vel_cmd_out              =	m_fpj->prm.cap_vel_cmd;

        if (HalGetEncCaptureFlag(p_sev->cur.prm.axis_sn))
        {
            HalGetEncCaptureValue(&enc_tmp, p_sev->cur.prm.axis_sn);

            ltmp                    =	enc_tmp - p_sev->cur.rsv.prm.pos_ofst_3;
            if (ltmp < 0) { ltmp	=	ltmp + p_sev->cur.rsv.prm.line_num_3; }

            p_sev->pos.seq.prm.zcap_pos     =   (p_sev->cur.rsv.prm.seq_dir	==	0) ? (ltmp) : (p_sev->cur.rsv.prm.line_num_3 - ltmp - 1);

            m_fpj->zpcap_finish_flag  =   TRUE;
        }
    }
    else
    {
        m_fpj->vel_cmd_out              =   0;
    }
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
    return  TRUE;
}

int16   KpiInitMechHomeTqrLimit(FLUX_ADJ * m_fpj, void * m_sev)
{
    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(m_sev);
    int32       kx, ky;
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
    if ((((m_fpj->prm.home_type >= 36) && (m_fpj->prm.home_type <= 39)) || (m_obj->pos.apio.prm.mask_flag.bit.AITQL == TRUE)) && (m_obj->vel.ctl.prm.abs_rat_5 != m_fpj->prm.tqr_abs_rat_init))
    {
        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat_init;

        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
    }
//-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*-=*
    return  TRUE;
}

//*********************************************************************************************************
//*                      MECHANIC HOME SEARCH VARIABLE INITIALIZATION
//*
//* Description: This function is used to do mechanic home search variable initialization
//*
//*
//* Arguments  : m_fpj		is a pointer to motor flux position adjust module
//*
//* Returns    : -1/call Failure, other wise/success
//*********************************************************************************************************
int16   KpiInitMechHomeSeachVar(FLUX_ADJ * m_fpj)
{
// home search variable initialization
    m_fpj->home_finish_flag             =   FALSE;
    m_fpj->home_fail_flag               =   FALSE;
    m_fpj->home_search_cnt              =   0;

    m_fpj->home_state                   =   READY_TO_SEARCH_HOME;

    m_fpj->pos_lim_sw_io_sts            =   FALSE;
    m_fpj->pos_lim_sw_io_sts_lst        =   m_fpj->pos_lim_sw_io_sts;

    m_fpj->neg_lim_sw_io_sts            =   FALSE;
    m_fpj->neg_lim_sw_io_sts_lst        =   m_fpj->neg_lim_sw_io_sts;

    m_fpj->home_sw_io_sts               =   FALSE;
    m_fpj->home_sw_io_sts_lst           =   m_fpj->home_sw_io_sts;

    m_fpj->home_pos                     =   0;
    m_fpj->vel_cmd_out                  =   0;
//-----------------------------------------------------------------------------------------------
    if (m_fpj->prm.home_start_dir == 0)
    {
        m_fpj->home_sw_vel_cmd_in       =    (int32)(m_fpj->prm.home_sw_sch_vel_cmd) << 10;
        m_fpj->home_inx_vel_cmd_in      =    (int32)(m_fpj->prm.home_index_sch_vel_cmd) << 10;
    }
    else
    {
        m_fpj->home_sw_vel_cmd_in       =    -((int32)(m_fpj->prm.home_sw_sch_vel_cmd) << 10);
        m_fpj->home_inx_vel_cmd_in      =    -((int32)(m_fpj->prm.home_index_sch_vel_cmd) << 10);
    }

    m_fpj->stall_flag                   =   FALSE;
    m_fpj->home_fail_cnt                =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}
//*********************************************************************************************************
//*								SEARCH MECHANIC HOME IN SERVO SYSTEM
//*
//* Description: This function is used to search mechanic home in servo system
//*
//*
//* Arguments  : m_fpj		is a pointer to servo system flux position search
//*              m_sev      is a pointer to servo object
//*              m_vcmd     is a pointer to servo object velocity command
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiSearchMechHome(FLUX_ADJ * m_fpj, void * m_sev, int32 * m_vcmd)
{
    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(m_sev);
    Uint32      enc_tmp;
    int32       ltmp, kx, ky;
	Uint16		io_sts;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	HalGetIoInputValue(&io_sts, m_obj->cur.prm.axis_sn);
	
    if (io_sts & m_obj->pos.apio.prm.pos_lim_sw_ioi_mask)
	{
	  	m_fpj->pos_lim_sw_io_sts		=	TRUE;
	}
	else
	{
	  	m_fpj->pos_lim_sw_io_sts		=	FALSE;
	}

    if (io_sts & m_obj->pos.apio.prm.neg_lim_sw_ioi_mask)
	{
	  	m_fpj->neg_lim_sw_io_sts		=	TRUE;
	}
	else
	{
	  	m_fpj->neg_lim_sw_io_sts		=	FALSE;	  	
	}
		
    if (io_sts & m_obj->pos.apio.prm.home_sw_ioi_mask)
	{
	  	m_fpj->home_sw_io_sts			=	TRUE;
	}
    else
	{
	  	m_fpj->home_sw_io_sts			=	FALSE;
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch (m_fpj->prm.home_type)
    {
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 1
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    1:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->neg_lim_sw_io_sts_lst                    =   m_fpj->neg_lim_sw_io_sts;

                        if (m_fpj->neg_lim_sw_io_sts == FALSE)
                        {
                            m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        }
                        else
                        {
                            m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                        }
                        m_fpj->home_search_cnt      =   0;
                        m_fpj->home_state           =   SEARCH_SW_HOME;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if ((m_fpj->neg_lim_sw_io_sts == TRUE) && (m_fpj->neg_lim_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                    }
                    else if ((m_fpj->neg_lim_sw_io_sts == FALSE) && (m_fpj->neg_lim_sw_io_sts_lst == TRUE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }

                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;
					
					m_fpj->home_search_cnt++;
					if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
					{
                    	m_fpj->home_finish_flag     =   TRUE;	
						m_fpj->home_search_cnt		=	0;
					}

                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 2
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    2:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->pos_lim_sw_io_sts_lst                    =   m_fpj->pos_lim_sw_io_sts;

                        if (m_fpj->pos_lim_sw_io_sts == FALSE)
                        {
                            m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                        }
                        else
                        {
                            m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        }
                        m_fpj->home_search_cnt      =   0;
                        m_fpj->home_state           =   SEARCH_SW_HOME;
                    }
                break;
                }
                case    SEARCH_SW_HOME:
                {
                    if ((m_fpj->pos_lim_sw_io_sts == TRUE) && (m_fpj->pos_lim_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                    }
                    else if ((m_fpj->pos_lim_sw_io_sts == FALSE) && (m_fpj->pos_lim_sw_io_sts_lst == TRUE))
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    m_fpj->vel_cmd_out              =   -m_fpj->home_inx_vel_cmd_in;
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;
					
					m_fpj->home_search_cnt++;
					if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
					{
                    	m_fpj->home_finish_flag     =   TRUE;	
						m_fpj->home_search_cnt		=	0;
					}
                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 7 and case 3
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    3:
        case    7:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        if (m_fpj->home_sw_io_sts == FALSE)
                        {
                            m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                            m_fpj->home_state           =   SEARCH_SW_HOME;

                        }
                        else
                        {
                            m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                        }
                        m_fpj->home_search_cnt      =   0;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if (((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE)) || \
                        (m_fpj->pos_lim_sw_io_sts == TRUE) )
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_NEG_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);

                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->home_finish_flag     =   TRUE;
                        m_fpj->home_search_cnt		=	0;
                    }
                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 8 and case 4
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    4:
        case    8:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        if (m_fpj->home_sw_io_sts == FALSE)
                        {
                            m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                            m_fpj->home_state           =   SEARCH_SW_HOME;
                        }
                        else
                        {
                            m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                        }

                        m_fpj->home_search_cnt      =   0;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    else if(m_fpj->pos_lim_sw_io_sts == TRUE)
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_NEG_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_POS_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->home_finish_flag     =   TRUE;
                        m_fpj->home_search_cnt		=	0;
                    }
                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 9
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    9:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        if (m_fpj->home_sw_io_sts == FALSE)
                        {
                            m_fpj->home_state           =   SEARCH_SW_HOME;
                        }
                        else
                        {
                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                        }

                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_search_cnt      =   0;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                    }
                    else if(m_fpj->pos_lim_sw_io_sts == TRUE)
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_NEG_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_POS_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->home_finish_flag     =   TRUE;
                        m_fpj->home_search_cnt		=	0;
                    }
                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 10
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    10:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        if (m_fpj->home_sw_io_sts == FALSE)
                        {
                            m_fpj->home_state           =   SEARCH_SW_HOME;
                        }
                        else
                        {
                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                        }

                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_search_cnt      =   0;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                    }
                    else if(m_fpj->pos_lim_sw_io_sts == TRUE)
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_POS_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_NEG_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->home_finish_flag     =   TRUE;
                        m_fpj->home_search_cnt		=	0;
                    }
                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 11 and case 5
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    5:
        case    11:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_SW_HOME;

                                }
                                else
                                {
                                    m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                }
                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if (((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE)) || \
                                (m_fpj->neg_lim_sw_io_sts == TRUE) )
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                HalEnableDspEncCapture(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_INDEX_HOME;
                            }
                            break;
                        }
                        case    SEARCH_INDEX_HOME:
                        {
                            if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                            {
                                m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);

                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 12 and case 6
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    6:
        case    12:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_SW_HOME;
                                }
                                else
                                {
                                    m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                }

                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                HalEnableDspEncCapture(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_INDEX_HOME;
                            }
                            else if((m_fpj->neg_lim_sw_io_sts == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_POS_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                HalEnableDspEncCapture(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_INDEX_HOME;
                            }
                            break;
                        }
                        case    SEARCH_INDEX_HOME:
                        {
                            if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                            {
                                m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 13
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    13:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->home_state           =   SEARCH_SW_HOME;
                                }
                                else
                                {
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                }

                                m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            else if((m_fpj->neg_lim_sw_io_sts == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_POS_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                HalEnableDspEncCapture(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_INDEX_HOME;
                            }
                            break;
                        }
                        case    SEARCH_INDEX_HOME:
                        {
                            if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                            {
                                m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 14
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    14:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->home_state           =   SEARCH_SW_HOME;
                                }
                                else
                                {
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                }

                                m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            else if((m_fpj->neg_lim_sw_io_sts == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_POS_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                HalEnableDspEncCapture(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_INDEX_HOME;
                            }
                            break;
                        }
                        case    SEARCH_INDEX_HOME:
                        {
                            if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                            {
                                m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 17
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    17:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->neg_lim_sw_io_sts == FALSE)
                                {
                                    m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_SW_HOME;
                                }
                                else
                                {
                                    m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_INDEX_HOME;
                                }
                                m_fpj->home_search_cnt      =   0;

                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if ((m_fpj->neg_lim_sw_io_sts == TRUE) && (m_fpj->neg_lim_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_INDEX_HOME;
                            }

                            break;
                        }
                        case    SEARCH_INDEX_HOME:
                        {
                            if ((m_fpj->neg_lim_sw_io_sts == FALSE) && (m_fpj->neg_lim_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }

                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }

                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 18
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    18:
            {
                switch (m_fpj->home_state)
                {
                    case	READY_TO_SEARCH_HOME:
                    {
                        m_fpj->vel_cmd_out              =   0;
                        m_fpj->home_search_cnt++;

                        if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                        {
                            if (m_fpj->pos_lim_sw_io_sts == FALSE)
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_SW_HOME;
                            }
                            else
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_INDEX_HOME;
                            }
                            m_fpj->home_search_cnt      =   0;

                        }
                        break;
                    }
                    case    SEARCH_SW_HOME:
                    {
                        if ((m_fpj->pos_lim_sw_io_sts == TRUE) && (m_fpj->pos_lim_sw_io_sts_lst == FALSE))
                        {
                            m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                            m_fpj->home_state           =   SEARCH_INDEX_HOME;
                        }

                        break;
                    }
                    case    SEARCH_INDEX_HOME:
                    {
                        if ((m_fpj->pos_lim_sw_io_sts == FALSE) && (m_fpj->pos_lim_sw_io_sts_lst == TRUE))
                        {
                            m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                            m_fpj->home_state           =   SEARCH_FINISH_HOME;
                        }

                        break;
                    }
                    case    SEARCH_FINISH_HOME:
                    {
                        m_fpj->vel_cmd_out          =   0;

                        m_fpj->home_search_cnt++;
                        if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                        {
                            m_fpj->home_finish_flag     =   TRUE;
                            m_fpj->home_search_cnt		=	0;
                        }

                        break;
                    }
                    default:
                    {
                        m_fpj->vel_cmd_out          =   0;
                        m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                        break;
                    }
                }
                break;
            }

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 23 and case 19
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    19:
        case    23:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_SW_HOME;

                                }
                                else
                                {
                                    m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                }
                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if (((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE)) || \
                                (m_fpj->pos_lim_sw_io_sts == TRUE) )
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 24 and case 20
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    20:
        case    24:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_SW_HOME;
                                }
                                else
                                {
                                    m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                }

                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            else if((m_fpj->pos_lim_sw_io_sts == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_POS_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 25
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    25:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->home_state           =   SEARCH_SW_HOME;
                                }
                                else
                                {
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                }

                                m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            else if((m_fpj->pos_lim_sw_io_sts == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_POS_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->vel_cmd_out          =   0;
                                m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 26
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    26:
                {
                    switch (m_fpj->home_state)
                    {
                        case	READY_TO_SEARCH_HOME:
                        {
                            m_fpj->vel_cmd_out              =   0;
                            m_fpj->home_search_cnt++;

                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                if (m_fpj->home_sw_io_sts == FALSE)
                                {
                                    m_fpj->home_state           =   SEARCH_SW_HOME;
                                    m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                }
                                else
                                {
                                    m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                    m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                }

                                m_fpj->home_search_cnt      =   0;
                            }
                            break;
                        }
                        case    SEARCH_SW_HOME:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                            }
                            else if((m_fpj->pos_lim_sw_io_sts == TRUE))
                            {
                                m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_POS_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                            {
                                m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            }
                            break;
                        }
                        case    SEARCH_HOME_NEG_EDGE:
                        {
                            if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                            {
                                m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                m_fpj->home_state           =   SEARCH_FINISH_HOME;
                            }
                            break;
                        }
                        case    SEARCH_FINISH_HOME:
                        {
                            m_fpj->vel_cmd_out          =   0;

                            m_fpj->home_search_cnt++;
                            if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                            {
                                m_fpj->home_finish_flag     =   TRUE;
                                m_fpj->home_search_cnt		=	0;
                            }
                            break;
                        }
                        default:
                        {
                            m_fpj->vel_cmd_out          =   0;
                            m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                            break;
                        }
                    }
                    break;
                }

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 27
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    21:
        case    27:
                        {
                            switch (m_fpj->home_state)
                            {
                                case	READY_TO_SEARCH_HOME:
                                {
                                    m_fpj->vel_cmd_out              =   0;
                                    m_fpj->home_search_cnt++;

                                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                                    {
                                        if (m_fpj->home_sw_io_sts == FALSE)
                                        {
                                            m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                            m_fpj->home_state           =   SEARCH_SW_HOME;

                                        }
                                        else
                                        {
                                            m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                        }
                                        m_fpj->home_search_cnt      =   0;
                                    }
                                    break;
                                }
                                case    SEARCH_SW_HOME:
                                {
                                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                                    {
                                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                    }
                                    else if (m_fpj->neg_lim_sw_io_sts == TRUE)
                                    {
                                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                                    }
                                    break;
                                }
                                case    SEARCH_HOME_POS_EDGE:
                                {
                                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                                    {
                                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                    }
                                    break;
                                }
                                case    SEARCH_HOME_NEG_EDGE:
                                {
                                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                                    {
                                        m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                                    }
                                    break;
                                }
                                case    SEARCH_FINISH_HOME:
                                {
                                    m_fpj->vel_cmd_out          =   0;

                                    m_fpj->home_search_cnt++;
                                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                                    {
                                        m_fpj->home_finish_flag     =   TRUE;
                                        m_fpj->home_search_cnt		=	0;
                                    }
                                    break;
                                }
                                default:
                                {
                                    m_fpj->vel_cmd_out          =   0;
                                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                                    break;
                                }
                            }
                            break;
                        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 28
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    22:
        case    28:
                        {
                            switch (m_fpj->home_state)
                            {
                                case	READY_TO_SEARCH_HOME:
                                {
                                    m_fpj->vel_cmd_out              =   0;
                                    m_fpj->home_search_cnt++;

                                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                                    {
                                        if (m_fpj->home_sw_io_sts == FALSE)
                                        {
                                            m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                            m_fpj->home_state           =   SEARCH_SW_HOME;
                                        }
                                        else
                                        {
                                            m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                        }

                                        m_fpj->home_search_cnt      =   0;
                                    }
                                    break;
                                }
                                case    SEARCH_SW_HOME:
                                {
                                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                                    {
                                        m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                                    }
                                    else if((m_fpj->neg_lim_sw_io_sts == TRUE))
                                    {
                                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                    }
                                    break;
                                }
                                case    SEARCH_HOME_NEG_EDGE:
                                {
                                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                                    {
                                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                                    }
                                    break;
                                }
                                case    SEARCH_HOME_POS_EDGE:
                                {
                                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                                    {
                                        m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                                    }
                                    break;
                                }
                                case    SEARCH_FINISH_HOME:
                                {
                                    m_fpj->vel_cmd_out          =   0;

                                    m_fpj->home_search_cnt++;
                                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                                    {
                                        m_fpj->home_finish_flag     =   TRUE;
                                        m_fpj->home_search_cnt		=	0;
                                    }
                                    break;
                                }
                                default:
                                {
                                    m_fpj->vel_cmd_out          =   0;
                                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                                    break;
                                }
                            }
                            break;
                        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 29
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    29:
                        {
                            switch (m_fpj->home_state)
                            {
                                case	READY_TO_SEARCH_HOME:
                                {
                                    m_fpj->vel_cmd_out              =   0;
                                    m_fpj->home_search_cnt++;

                                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                                    {
                                        if (m_fpj->home_sw_io_sts == FALSE)
                                        {
                                            m_fpj->home_state           =   SEARCH_SW_HOME;
                                        }
                                        else
                                        {
                                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                        }

                                        m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                                        m_fpj->home_search_cnt      =   0;
                                    }
                                    break;
                                }
                                case    SEARCH_SW_HOME:
                                {
                                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                                    {
                                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                                    }
                                    else if((m_fpj->neg_lim_sw_io_sts == TRUE))
                                    {
                                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                                    }
                                    break;
                                }
                                case    SEARCH_HOME_NEG_EDGE:
                                {
                                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                                    {
                                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                                    }
                                    break;
                                }
                                case    SEARCH_HOME_POS_EDGE:
                                {
                                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                                    {
                                        m_fpj->vel_cmd_out          =   0;
                                        m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                                    }
                                    break;
                                }
                                case    SEARCH_FINISH_HOME:
                                {
                                    m_fpj->vel_cmd_out          =   0;

                                    m_fpj->home_search_cnt++;
                                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                                    {
                                        m_fpj->home_finish_flag     =   TRUE;
                                        m_fpj->home_search_cnt		=	0;
                                    }
                                    break;
                                }
                                default:
                                {
                                    m_fpj->vel_cmd_out          =   0;
                                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                                    break;
                                }
                            }
                            break;
                        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 30
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    30:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        if (m_fpj->home_sw_io_sts == FALSE)
                        {
                            m_fpj->home_state           =   SEARCH_SW_HOME;
                            m_fpj->vel_cmd_out          =   -m_fpj->home_sw_vel_cmd_in;
                        }
                        else
                        {
                            m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                            m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                        }

                        m_fpj->home_search_cnt      =   0;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                    }
                    else if((m_fpj->neg_lim_sw_io_sts == TRUE))
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_POS_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_POS_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == TRUE) && (m_fpj->home_sw_io_sts_lst == FALSE))
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                        m_fpj->home_state           =   SEARCH_HOME_NEG_EDGE;
                    }
                    break;
                }
                case    SEARCH_HOME_NEG_EDGE:
                {
                    if ((m_fpj->home_sw_io_sts == FALSE) && (m_fpj->home_sw_io_sts_lst == TRUE))
                    {
                        m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->home_finish_flag     =   TRUE;
                        m_fpj->home_search_cnt		=	0;
                    }
                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 33
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    33:
        {
            switch (m_fpj->home_state)
            {
            case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;

                        m_fpj->home_search_cnt      =   0;

                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                break;
                }
            case    SEARCH_INDEX_HOME:
                {
                    m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;

                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
            case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;
					
					m_fpj->home_search_cnt++;
					if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
					{
                    	m_fpj->home_finish_flag     =   TRUE;	
						m_fpj->home_search_cnt		=	0;
					}
                    break;
                }
            default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 34
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    34:
        {
            switch (m_fpj->home_state)
            {
            case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;

                        m_fpj->home_search_cnt      =   0;

                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
            case    SEARCH_INDEX_HOME:
                {
                    m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;

                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
            case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;
					
					m_fpj->home_search_cnt++;
					if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
					{
                    	m_fpj->home_finish_flag     =   TRUE;	
						m_fpj->home_search_cnt		=	0;
					}
                    break;
                }
            default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
// END OF CASE 34
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 36
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    36:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->vel_cmd_out                      =   -m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_search_cnt                  =   0;
                        m_fpj->stall_flag                       =   FALSE;
                        m_fpj->home_state                       =   SEARCH_SW_HOME;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if (m_fpj->stall_flag != TRUE)
                    {
                        ltmp                =   IQAbsCal(m_obj->cur.rsv.mot_spd);
                        if (ltmp <= m_fpj->prm.force_stall_vel_ulim)
                        {
                            m_fpj->home_search_cnt++;
                        }

                        if (m_fpj->home_search_cnt >= m_fpj->prm.stall_jdg_tim)
                        {
                            m_fpj->home_search_cnt          =   0;
                            m_fpj->stall_flag               =   TRUE;
                        }
                    }
                    else
                    {
                        m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    m_fpj->vel_cmd_out          =   m_fpj->home_inx_vel_cmd_in;
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }

                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat_init;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->home_finish_flag                 =   TRUE;
                        m_fpj->home_search_cnt                  =	0;
                    }

                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 37
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    37:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->vel_cmd_out                      =   m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_search_cnt                  =   0;
                        m_fpj->stall_flag                       =   FALSE;
                        m_fpj->home_state                       =   SEARCH_SW_HOME;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if (m_fpj->stall_flag != TRUE)
                    {
                        ltmp                =   IQAbsCal(m_obj->cur.rsv.mot_spd);
                        if (ltmp <= m_fpj->prm.force_stall_vel_ulim)
                        {
                            m_fpj->home_search_cnt++;
                        }

                        if (m_fpj->home_search_cnt >= m_fpj->prm.stall_jdg_tim)
                        {
                            m_fpj->home_search_cnt          =   0;
                            m_fpj->stall_flag               =   TRUE;
                        }
                    }
                    else
                    {
                        m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                        HalEnableDspEncCapture(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_INDEX_HOME;
                    }
                    break;
                }
                case    SEARCH_INDEX_HOME:
                {
                    m_fpj->vel_cmd_out          =   -m_fpj->home_inx_vel_cmd_in;
                    if (HalGetDspEncCaptureFlag(&m_obj->cur.rsv))
                    {
                        m_fpj->home_pos             =   HalGetDspEncCaptureValue(&m_obj->cur.rsv);
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }

                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat_init;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->home_finish_flag                 =   TRUE;
                        m_fpj->home_search_cnt                  =	0;
                    }

                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 38
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    38:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->vel_cmd_out                      =   -m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_search_cnt                  =   0;
                        m_fpj->stall_flag                       =   FALSE;
                        m_fpj->home_state                       =   SEARCH_SW_HOME;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if (m_fpj->stall_flag != TRUE)
                    {
                        ltmp                =   IQAbsCal(m_obj->cur.rsv.mot_spd);
                        if (ltmp <= m_fpj->prm.force_stall_vel_ulim)
                        {
                            m_fpj->home_search_cnt++;
                        }

                        if (m_fpj->home_search_cnt >= m_fpj->prm.stall_jdg_tim)
                        {
                            m_fpj->home_search_cnt          =   0;
                            m_fpj->stall_flag               =   TRUE;
                        }
                    }
                    else
                    {
                        m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;;
                        m_fpj->vel_cmd_out          =   0;
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat_init;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->home_finish_flag                 =   TRUE;
                        m_fpj->home_search_cnt                  =	0;
                    }

                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE 39
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case    39:
        {
            switch (m_fpj->home_state)
            {
                case	READY_TO_SEARCH_HOME:
                {
                    m_fpj->vel_cmd_out              =   0;
                    m_fpj->home_search_cnt++;

                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->vel_cmd_out                      =   m_fpj->home_sw_vel_cmd_in;
                        m_fpj->home_search_cnt                  =   0;
                        m_fpj->stall_flag                       =   FALSE;
                        m_fpj->home_state                       =   SEARCH_SW_HOME;
                    }
                    break;
                }
                case    SEARCH_SW_HOME:
                {
                    if (m_fpj->stall_flag != TRUE)
                    {
                        ltmp                =   IQAbsCal(m_obj->cur.rsv.mot_spd);
                        if (ltmp <= m_fpj->prm.force_stall_vel_ulim)
                        {
                            m_fpj->home_search_cnt++;
                        }

                        if (m_fpj->home_search_cnt >= m_fpj->prm.stall_jdg_tim)
                        {
                            m_fpj->home_search_cnt          =   0;
                            m_fpj->stall_flag               =   TRUE;
                        }
                    }
                    else
                    {
                        m_fpj->home_pos             =   m_obj->cur.rsv.acc_enc_fb2;;
                        m_fpj->vel_cmd_out          =   0;
                        m_fpj->home_state           =   SEARCH_FINISH_HOME;
                    }
                    break;
                }
                case    SEARCH_FINISH_HOME:
                {
                    m_fpj->vel_cmd_out          =   0;

                    m_fpj->home_search_cnt++;
                    if (m_fpj->home_search_cnt >= m_fpj->prm.home_delay_tim)
                    {
//---------------------------------------------------------------------------------------------------------
                        m_obj->vel.ctl.prm.abs_rat_5            =   m_fpj->prm.tqr_abs_rat_init;

                        kx                                      =	(int32)(m_obj->vel.ctl.prm.abs_rat_5) *  (int32)(m_obj->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(m_obj->vel.ctl.prm.abs_rat_5) * (int32)(m_obj->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        m_obj->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        m_obj->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        m_obj->vel.ctl.prm.vi_ulim              =	m_obj->vel.ctl.prm.vo_ulim << 1;
                        m_obj->vel.ctl.prm.vi_llim              =	m_obj->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_fpj->home_finish_flag                 =   TRUE;
                        m_fpj->home_search_cnt                  =	0;
                    }

                    break;
                }
                default:
                {
                    m_fpj->vel_cmd_out          =   0;
                    m_fpj->home_state           =   READY_TO_SEARCH_HOME;
                    break;
                }
            }
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// CASE default
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        default:
        {
            m_fpj->vel_cmd_out                      =   0;
            m_fpj->home_fail_flag                   =   TRUE;
            break;
        }
    }

    m_fpj->pos_lim_sw_io_sts_lst                    =   m_fpj->pos_lim_sw_io_sts;
    m_fpj->neg_lim_sw_io_sts_lst                    =   m_fpj->neg_lim_sw_io_sts;
    m_fpj->home_sw_io_sts_lst                       =   m_fpj->home_sw_io_sts;
//---------------------------------------------------------------------------------------------------------
    if ((m_fpj->prm.mask_flag.bit.HMTMOUT == TRUE) && (m_fpj->home_fail_flag == FALSE))
    {
        m_fpj->home_fail_cnt++;

        if (m_fpj->home_fail_cnt >= m_fpj->prm.home_fail_out_tim)
        {
            m_fpj->home_fail_flag                       =   TRUE;
            m_fpj->home_fail_cnt                        =   0;
        }
    }
//---------------------------------------------------------------------------------------------------------
    if (m_fpj->home_fail_flag == TRUE)
    {
        m_obj->cur.pro.alm_code.bit.HOME            =   TRUE;
    }

    *m_vcmd                         =   m_fpj->vel_cmd_out;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



///////////////////////////////////////////////////////////// no more /////////////////////////////////////////////////////////
