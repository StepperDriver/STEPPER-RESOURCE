//=========================================================================================================
// project		:	servo system sequence control
// File			:	SeqCtlKernel.c
// discription	:	use in servo system sequence control
//	
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g		
// date			:	2016/03/17
// copyright(C)	:	googoltech	(2016-2020)	
//=========================================================================================================

#include	"DspCpu.h"
#include	"VirFloatMath.h"
#include	"Kernel.h"
#include	"HalResource.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"

#include	"SeqCtlKernel.h"
#include	"SweepTest.h"


// grobal variable define
//*********************************************************************************************************
//*                                SEQUENCE CONTROL MODULE INITIALIZATION
//*
//* Description: This function is used to initialize sequence control module in servo system
//*              
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence control object
//*				 m_curr		is a pointer to current control object
//*				 n_axis		current servo axis 
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitSeqCtlModule(SEQ_CTL * m_ctl, void * m_curr, void * m_sev, int16 n_axis)
{
	int16	i;
	Uint16	utmp;
	Uint32	lutmp;
    Uint64  llutmp;
	int32	sx, sy;
	int32	ltmp;
    int64   lltmp;
//--------------------------------------------------------------------------------------------------------
    SERVO_OBJ       * p_sev;
	CURR_CTL_OBJ	* p_curr;
	p_curr			=	(CURR_CTL_OBJ *)(m_curr);
    p_sev           =	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_USR_MODE, &utmp);
		m_ctl->prm.usr_mode				=	(tSeqWorkMode)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_SEV_MODE_TMP, &utmp);
		m_ctl->prm.sev_mode_tmp			=	(tSeqServoMode)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_SEV_MODE, &utmp);
		m_ctl->prm.sev_mode				=	(tSeqServoMode)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_POV_MODE, &utmp);
		m_ctl->prm.pov_mode				=	(tSeqPoscldMode)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_PSRC_SEL, &utmp);
		m_ctl->prm.psrc_sel				=	(tSeqPcmdSel)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_POSR_DIR, &utmp);
		m_ctl->prm.posr_dir				=	(tSeqPcmdDir)(utmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_FIX_POS, &lutmp);
		m_ctl->prm.fix_pos				=	(int32)(lutmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_ZCAP_POS, &lutmp);
		m_ctl->prm.zcap_pos				=	(int32)(lutmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_FIX_ERR_LIM, &lutmp);
		m_ctl->prm.fix_err_lim			=	(int32)(lutmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_FIX_POS_TIMES, &utmp);
		m_ctl->prm.fix_pos_times		=	(int16)(utmp);
//-------------------------------------------------------------------------------------------------------
		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_VSRC_SEL, &utmp);
		m_ctl->prm.vsrc_sel				=	(tSeqVcmdSel)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_VELR_DIR, &utmp);
		m_ctl->prm.velr_dir				=	(tSeqVcmdDir)(utmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_VPACC, &lutmp);
		m_ctl->prm.vpacc				=	(int32)(lutmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_VPDEC, &lutmp);
		m_ctl->prm.vpdec				=	(int32)(lutmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_VCMD_SET_INX, &utmp);
		m_ctl->prm.vcmd_set_inx			=	(int16)(utmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_STOP_VEL_LIM, &lutmp);
		m_ctl->prm.stop_vel_lim			=	(int32)(lutmp);

		for (i = 0; i < VEL_CMD_SET_NUM; i++)
		{
			SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_VCMD_SET_0 + (i<<1)), &lutmp);
			m_ctl->prm.vcmd_set[i]			=	(int32)(lutmp);
		}

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CMD_SRC_SEL, &utmp);
		m_ctl->prm.cmd_src_sel			=	(int16)(utmp);
//--------------------------------------------------------------------------------------------------------
		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CSRC_SEL, &utmp);			
		m_ctl->prm.csrc_sel				=	(tSeqCcmdSel)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CCMD_DIR, &utmp);	
		m_ctl->prm.ccmd_dir				=	(tSeqCcmdDir)(utmp);
//--------------------------------------------------------------------------------------------------------
//					  Imax		1000                Imax
//		ccmd = iqr * ------- * ------- = iqr * -------------
//					  15000  	Irate           15 * Irate
//--------------------------------------------------------------------------------------------------------
//						 Imax							  15 * Irate		
//		kiq_to_ccmd = ------------          kccmd_to_iq = ------------
//					   15 * Irate							Imax
//--------------------------------------------------------------------------------------------------------
		sx								=	0;
		m_ctl->prm.kccmd_to_iqr			=	IQPcalKxgain(p_curr->mot.Irat_1, 15, p_curr->mot.Imax_1, &sx, 24);	

		ltmp							=	(int32)(15) * (int32)(p_curr->mot.Irat_1);
		sx								=	0;
		m_ctl->prm.kiqr_to_ccmd			=	IQPcalKxgain(p_curr->mot.Imax_1, 1, ltmp, &sx, 24);	
//--------------------------------------------------------------------------------------------------------
// user mode config parameter initialization
		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_USR_MODE_FIXED, &utmp);
		m_ctl->prm.usr_mode_fixed		=	(tSeqWorkMode)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_USR_MODE_CFG, &utmp);
		m_ctl->prm.usr_mode_cfg			=	(int16)(utmp);
// motion parameter initialization for user debug

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_MOVE_MODE, &utmp);
		m_ctl->prm.move_mode			=	(int16)(utmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_REC_MOV_EN, &utmp);
		m_ctl->prm.rec_mov_en			=	(int16)(utmp);

		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_MOVE_DELAY_TIMES, &lutmp);
		m_ctl->prm.move_delay_times		=	(int32)(lutmp);

		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_MASK_FLAG_ALL, &utmp);
		m_ctl->prm.mask_flag.all		=	utmp;	
// position error correction parameter define
		SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_ERR_POS_INTV, &lutmp);		  
        m_ctl->prm.err_pos_intv         =   IQSatLimit(lutmp, 0x70000000, 1);
		
		SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_ERR_TBL_NUM, &utmp);		
        m_ctl->prm.err_tbl_num          =   IQSatLimit(utmp, ERR_CORECT_TBL_NUM_MAX, 1);
// position command setting parameter define
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_PCMD_SET_INX, &utmp);
        m_ctl->prm.pcmd_set_inx         =   IQSatLimit(utmp, 63, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_PCMD_SET_MV_MODE, &utmp);
        m_ctl->prm.pcmd_set_mv_mode     =   IQSatLimit(utmp, 10000, 0);

        for (i = 0; i < 64; i++)
        {
            SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE0 + 2*i), &lutmp);
            m_ctl->prm.pcmd_set[i]			=	lutmp;
        }

        for (i = 0; i < 192; i++)
        {
            SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_PCMD_SET_VALUE64 + 2*i), &lutmp);
            m_ctl->prm.pcmd_set[64+i]       =	lutmp;
        }
// interval of position error for encoder
		m_ctl->prm.enc_err_pos_intv		=	((((int64)(m_ctl->prm.err_pos_intv) * (int64)(p_curr->rsv.prm.line_num_pctl)) + 8388608) >> 24); 
//---------------------------------------------------------------------------------------------		
        for (i = 0; i < IO_POINT_POS_TASK_NUM; i++)
        {
            SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_IO_TASK0_PSET + 8*i), &lutmp);
            m_ctl->prm.io_task_cfg[i].pos_set       =   lutmp;

            SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_IO_TASK0_MSPD + 8*i), &lutmp);
            m_ctl->prm.io_task_cfg[i].max_spd       =   lutmp;

            SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_IO_TASK0_ACC + 8*i), &lutmp);
            m_ctl->prm.io_task_cfg[i].acc           =   lutmp;

            SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_IO_TASK0_DEC + 8*i), &lutmp);
            m_ctl->prm.io_task_cfg[i].dec           =   lutmp;
        }

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_FIX_MV_MODE, &utmp);
        m_ctl->prm.fix_mv_mode                      =   IQSatLimit(utmp, 3, 0);
//--------------------------------------------------------------------------------------------------------
        lltmp                                       =   ((int64)(p_sev->pos.mkr.prm.rot_res) << 16) / (int64)(p_sev->cur.rsv.prm.line_num_pctl);
        m_ctl->prm.kln_enc_to_mkr                   =   IQSatLimit(lltmp, 0x7fffffff, 0);

        SclFramInit_Read64(n_axis, SEV_OBJ_POS_SEQ_PRM_PC_PCMD_SET_OFST, &llutmp);
        m_ctl->prm.pc_pcmd_set_ofst                 =   llutmp;

        SclFramInit_Read64(n_axis, SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_POS, &llutmp);
        m_ctl->prm.soft_pos_lim_pos                 =   llutmp;

        SclFramInit_Read64(n_axis, SEV_OBJ_POS_SEQ_PRM_SOFT_POS_LIM_NEG, &llutmp);
        m_ctl->prm.soft_pos_lim_neg                 =   llutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_FIX_MAX_SPD), &lutmp);
        m_ctl->prm.fix_max_spd                      =   lutmp;

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_FIX_ACC), &lutmp);
        m_ctl->prm.fix_acc                          =   lutmp;

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_FIX_DEC), &lutmp);
        m_ctl->prm.fix_dec                          =   lutmp;

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_MKR_PRM_MAXSPD), &lutmp);
        m_ctl->prm.nom_max_spd                      =   lutmp;

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_MKR_PRM_ACCRATE), &lutmp);
        m_ctl->prm.nom_acc                          =   lutmp;

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_MKR_PRM_DECRATE), &lutmp);
        m_ctl->prm.nom_dec                          =   lutmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CFG_OPT, &utmp);
        m_ctl->prm.cfg_opt.all                      =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_FST, &utmp);
        m_ctl->prm.tqr_abs_lim_fst                  =   IQSatLimit(utmp, 8192, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_TQR_ABS_LIM_SEC, &utmp);
        m_ctl->prm.tqr_abs_lim_sec                  =   IQSatLimit(utmp, 8192, 0);

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_ULIM), &lutmp);
        m_ctl->prm.tqr_lim_sw_spd_ulim              =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_TQR_LIM_SW_SPD_LLIM), &lutmp);
        m_ctl->prm.tqr_lim_sw_spd_llim              =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_MST_SLV_SW_TIM, &utmp);
        m_ctl->prm.mst_slv_sw_tim                   =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, (SEV_OBJ_POS_SEQ_PRM_MST_SLV_HOME_ERR_LIM), &lutmp);
        m_ctl->prm.mst_slv_home_err_lim             =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_IQR_ABS_LIM, &utmp);
        m_ctl->prm.iqr_abs_lim                      =   IQSatLimit(utmp, 15000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_IQR_LIM_DELAY_TIM, &utmp);
        m_ctl->prm.iqr_lim_delay_tim                =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_USR_CFG, &utmp);
        m_ctl->prm.usr_cfg.all                      =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_PCMD_IP_TIM, &utmp);
        m_ctl->prm.pcmd_ip_tim                      =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CTL_PRM_SW_JUDG, &utmp);
        m_ctl->prm.ctl_prm_sw_judg                  =   (tSeqPrmSwJudgSel)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CFG_OPT2_ALL, &utmp);
        m_ctl->prm.cfg_opt2.all                     =   utmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_MST_ABS_ENC_ORG, &lutmp);
        m_ctl->prm.mst_abs_enc_org                  =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_SLV_ABS_ENC_ORG, &lutmp);
        m_ctl->prm.slv_abs_enc_org                  =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_N, &lutmp);
        m_ctl->prm.prof_pcmd_gear_n                 =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_PROF_PCMD_GEAR_D, &lutmp);
        m_ctl->prm.prof_pcmd_gear_d                 =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_K_PROF_VTRG_TO_VMD, &lutmp);
        m_ctl->prm.k_prof_vtrg_to_vmd               =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_ULIM, &lutmp);
        m_ctl->prm.ccld_spd_ulim                    =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_CCLD_SPD_LLIM, &lutmp);
        m_ctl->prm.ccld_spd_llim                    =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_MST_ENC_MUTI_ORG, &lutmp);
        m_ctl->prm.mst_enc_muti_org                 =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_SLV_ENC_MUTI_ORG, &lutmp);
        m_ctl->prm.slv_enc_muti_org                 =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_POS_SEQ_PRM_PRE_CMD_SET, &lutmp);
        m_ctl->prm.pre_cmd_set                      =   lutmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_FSRC_SEL, &utmp);
        m_ctl->prm.fsrc_sel                         =   (tSeqFcmdSel)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_USR_CMD_SRC, &utmp);
        m_ctl->prm.usr_cmd_src                      =   (tUsrSeqCmdSrc)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_FLUX_ID_CMD, &utmp);
        m_ctl->prm.flux_id_cmd                      =   IQSatLimit(utmp, 32767, 0);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_ULIM, &utmp);
        m_ctl->prm.ctlp_sw_curr_ulim                =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CTLP_SW_CURR_LLIM, &utmp);
        m_ctl->prm.ctlp_sw_curr_llim                =   IQSatLimit(utmp, 32767, 0);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_IDR_HEAT_COMP, &utmp);
        m_ctl->prm.idr_heat_comp                    =   IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_IDR_RMP_DETA, &utmp);
        m_ctl->prm.idr_rmp_deta                     =   IQSatLimit(utmp, 32767, 1);
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_CFG_OPT3_ALL, &utmp);
        m_ctl->prm.cfg_opt3.all                     =   utmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_ZCAP_SPD_LIM, &utmp);
        m_ctl->prm.zcap_spd_lim                     =   IQSatLimit(utmp, 16384, 0);
//--------------------------------------------------------------------------------------------------------
	}
	else
	{
		m_ctl->prm.usr_mode			=	IDLE_SEQ_WORK;
//--------------------------------------------------------------------------------------------------------
		m_ctl->prm.sev_mode_tmp		=	STOP_VCTL_SERVO;
		m_ctl->prm.sev_mode			=	STOP_VCTL_SERVO;
		m_ctl->prm.pov_mode			=	VEL_CTL_POSCLD;
//--------------------------------------------------------------------------------------------------------
		m_ctl->prm.psrc_sel			=	DSP_MAKER_PCMD;
		m_ctl->prm.posr_dir			=	POSITIVE_DIR_PCMD;
		m_ctl->prm.fix_pos			=	100000;														// fixed position value parameter initialization
		m_ctl->prm.zcap_pos			=	0;															// Z capture position value parameter initialization

		m_ctl->prm.fix_err_lim		=	32;		
		m_ctl->prm.fix_pos_times	=	800;
//--------------------------------------------------------------------------------------------------------
		m_ctl->prm.vsrc_sel			=	PC_USER_VCMD;
		m_ctl->prm.velr_dir			=	POSITIVE_DIR_VCMD;
//--------------------------------------------------------------------------------------------------------
		m_ctl->prm.vpacc			=	1000;
		m_ctl->prm.vpdec			=	1000;
//--------------------------------------------------------------------------------------------------------
		m_ctl->prm.vcmd_set_inx		=	0;

		m_ctl->prm.stop_vel_lim		=	16384;

		for (i = 0; i < VEL_CMD_SET_NUM; i++)
		{
			m_ctl->prm.vcmd_set[i]		=	4096 << 10;
		}

		m_ctl->prm.cmd_src_sel		=	0;														// driver instruction source select
//--------------------------------------------------------------------------------------------------------
		m_ctl->prm.csrc_sel			=	LINK_NET_CCMD;
		m_ctl->prm.ccmd_dir			=	POSITIVE_DIR_CCMD;
//--------------------------------------------------------------------------------------------------------
//					  Imax		1000                Imax
//		ccmd = iqr * ------- * ------- = iqr * -------------
//					  15000  	Irate           15 * Irate
//--------------------------------------------------------------------------------------------------------
//						 Imax							  15 * Irate		
//		kiq_to_ccmd = ------------          kccmd_to_iq = ------------
//					   15 * Irate							Imax
//--------------------------------------------------------------------------------------------------------
		sx								=	0;
		m_ctl->prm.kccmd_to_iqr			=	IQPcalKxgain(p_curr->mot.Irat_1, 15, p_curr->mot.Imax_1, &sx, 24);	

		ltmp							=	(int32)(15) * (int32)(p_curr->mot.Irat_1);
		sx								=	0;
		m_ctl->prm.kiqr_to_ccmd			=	IQPcalKxgain(p_curr->mot.Imax_1, 1, ltmp, &sx, 24);	
//--------------------------------------------------------------------------------------------------------
// user mode config parameter initialization
		m_ctl->prm.usr_mode_cfg			=	0;
		m_ctl->prm.usr_mode_fixed		=	IDLE_SEQ_WORK;
// motion parameter initialization for user debug
		m_ctl->prm.move_mode			=	0;
		m_ctl->prm.move_delay_times		=	0;
		m_ctl->prm.rec_mov_en			=	ENABLE;

		m_ctl->prm.mask_flag.all		=	0;	

 // position error correction parameter define
        m_ctl->prm.err_pos_intv         =   IQ24(0.1);
        m_ctl->prm.err_tbl_num          =   32;
 // position command setting parameter define
        m_ctl->prm.pcmd_set_inx         =   0;
        m_ctl->prm.pcmd_set_mv_mode     =   0;
        for (i = 0; i < POS_CMD_SET_NUM; i++)
        {
            m_ctl->prm.pcmd_set[i]			=	0;
        }
// 		
        m_ctl->prm.enc_err_pos_intv		=	((((int64)(m_ctl->prm.err_pos_intv) * (int64)(p_curr->rsv.prm.line_num_pctl)) + 8388608) >> 24);
//---------------------------------------------------------------------------------------------
        for (i = 0; i < IO_POINT_POS_TASK_NUM; i++)
        {
            m_ctl->prm.io_task_cfg[i].pos_set       =   0;
            m_ctl->prm.io_task_cfg[i].max_spd       =   0;
            m_ctl->prm.io_task_cfg[i].acc           =   0;
            m_ctl->prm.io_task_cfg[i].dec           =   0;
        }

        m_ctl->prm.fix_mv_mode                      =   0;
//---------------------------------------------------------------------------------------------------------
        lltmp                                       =   ((int64)(p_sev->pos.mkr.prm.rot_res) << 16) / (int64)(p_sev->cur.rsv.prm.line_num_pctl);
        m_ctl->prm.kln_enc_to_mkr                   =   IQSatLimit(lltmp, 0x7fffffff, 0);

        m_ctl->prm.pc_pcmd_set_ofst                 =   0;
        m_ctl->prm.soft_pos_lim_pos                 =   0x1000000;
        m_ctl->prm.soft_pos_lim_neg                 =   -0x1000000;
//---------------------------------------------------------------------------------------------------------
        m_ctl->prm.fix_max_spd                      =   0x100000;
        m_ctl->prm.fix_acc                          =   4800;
        m_ctl->prm.fix_dec                          =   4800;

        m_ctl->prm.nom_max_spd                      =   0x100000;
        m_ctl->prm.nom_acc                          =   4800;
        m_ctl->prm.nom_dec                          =   4800;

        m_ctl->prm.cfg_opt.all                      =   0;

        m_ctl->prm.tqr_abs_lim_fst                  =   4096;
        m_ctl->prm.tqr_abs_lim_sec                  =   4096;
        m_ctl->prm.tqr_lim_sw_spd_ulim              =   0x20000;
        m_ctl->prm.tqr_lim_sw_spd_llim              =   0x10000;

        m_ctl->prm.mst_slv_sw_tim                   =   10;
        m_ctl->prm.mst_slv_home_err_lim             =   1000;
//---------------------------------------------------------------------------------------------------------
        m_ctl->prm.iqr_abs_lim                      =   1500;
        m_ctl->prm.iqr_lim_delay_tim                =   800;
        m_ctl->prm.usr_cfg.all                      =   0;
//---------------------------------------------------------------------------------------------------------
        m_ctl->prm.pcmd_ip_tim                      =   8;

        m_ctl->prm.ctl_prm_sw_judg                  =   SW_JUDG_BY_IO_SEQ;
//---------------------------------------------------------------------------------------------------------
        m_ctl->prm.cfg_opt2.all                     =   0;
        m_ctl->prm.mst_abs_enc_org                  =   0;
        m_ctl->prm.slv_abs_enc_org                  =   0;
//--------------------------------------------------------------------------------------------------------
        m_ctl->prm.prof_pcmd_gear_n                 =   1;
        m_ctl->prm.prof_pcmd_gear_d                 =   1;
        m_ctl->prm.k_prof_vtrg_to_vmd               =   IQ12(1.0);

        m_ctl->prm.ccld_spd_ulim                    =   0x1000000;
        m_ctl->prm.ccld_spd_llim                    =   0x1000000;

        m_ctl->prm.mst_enc_muti_org                 =   0;
        m_ctl->prm.slv_enc_muti_org                 =   0;
//--------------------------------------------------------------------------------------------------------
        m_ctl->prm.pre_cmd_set                      =   0;
        m_ctl->prm.fsrc_sel                         =   PC_USER_FCMD;
//--------------------------------------------------------------------------------------------------------
        m_ctl->prm.usr_cmd_src                      =   PC_CMD_USCS;
        m_ctl->prm.flux_id_cmd                      =   3000;
//--------------------------------------------------------------------------------------------------------
        m_ctl->prm.ctlp_sw_curr_ulim                =   15000;
        m_ctl->prm.ctlp_sw_curr_llim                =   13000;
//--------------------------------------------------------------------------------------------------------   
        m_ctl->prm.idr_heat_comp                    =   0;
        m_ctl->prm.idr_rmp_deta                     =   10;
//--------------------------------------------------------------------------------------------------------
        m_ctl->prm.cfg_opt3.all                     =   0;
        m_ctl->prm.zcap_spd_lim                     =   200;
//--------------------------------------------------------------------------------------------------------
	}

    m_ctl->prm.cfg_opt.bit.GTSHM                =   m_ctl->prm.cfg_opt.bit.DFSHM;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//                    Nos * PPN * 2*16 * TSV       Nos * PPN * 2*16 * TSV               1         1
// kspd_to_dphie   = ------------------------- = -------------------------- * 2^32 * ------- * --------
//                    2^24 * 60 * 1000000            2^24 * 60 * 1000000               2^24      2^8
//------------------------------------- -------------------------------------------------------------------
//                        Nos * PPN * Tsv * 2^16     |     1          1
// kspd_to_dphie    =   ---------------------------  | ---------- * -------
//                              234375               |    2^24        2^8
//------------------------------------- -------------------------------------------------------------------
    ltmp                        =   (int32)(p_sev->cur.mot.Nos_1) * (int32)(p_sev->cur.mot.PPN_1);
    ltmp                        =   ltmp * (int32)(p_sev->vel.ctl.prm.ts);
    lltmp                       =   ((int64)(ltmp) << 16)/(int64)(234375);

    m_ctl->prm.kspd_to_dphie    =   lltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//                    Nos * PPN * 100       Nos * PPN * 100               1
// kspd_to_dphie   = ------------------ =  ------------------ * 2^24 * --------
//                      2^24 * 60               2^24 * 60                2^24
//------------------------------------- -------------------------------------------------------------------
    ltmp                        =   (int32)(p_sev->cur.mot.Nos_1) * (int32)(p_sev->cur.mot.PPN_1);
    m_ctl->prm.kspd_to_elec_hz  =   (ltmp * (int32)(5)) / (int32)(3);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_ctl->vcmd_in				=	0;
	m_ctl->stop_flag			=	FALSE;
	m_ctl->abs_spd				=	0;

	m_ctl->pcmd_fix				=	0;
	m_ctl->pcmd_in				=	0;
	m_ctl->pcmd_in_lst			=	0;
	m_ctl->fix_pos_err			=	0;

	m_ctl->fix_pos_flag			=	FALSE;
	m_ctl->fix_pos_cnt			=	0;

	m_ctl->dpcmd_in				=	0;
	m_ctl->dpcmd				=	0;
	m_ctl->pcmd_out				=	0;
	m_ctl->pcmd_out_lst			=	0;

	m_ctl->ccmd_in				=	0;
	m_ctl->ccmd_out				=	0;
	m_ctl->iq_cmd				=	0;

	m_ctl->ctl_word.all			=	0;
	m_ctl->sts_word.all			=	0;

	m_ctl->mov_rec_state		=	FORWARD_DIR_PREC;
	m_ctl->mov_delay_cnt		=	0;

    m_ctl->acc_pcmd             =   0;

    m_ctl->acc_pcmd_ec          =   0;
    m_ctl->acc_pcmd_ec_lst      =   0;
    m_ctl->dpcmd_tmp            =   0;

    m_ctl->cnt                  =   0;
    m_ctl->pcmd_set_reached_flag=   FALSE;

    m_ctl->pcmd_set_real        =   0;
    m_ctl->pcmd_set_real_lst    =   0;
	
	m_ctl->opera_en_flag_lst	=	FALSE;		

    m_ctl->acc_mpfb_ec          =   0;
    m_ctl->acc_mpfb_ec_lst      =   0;
    m_ctl->acc_spfb_ec          =   0;
    m_ctl->acc_spfb_ec_lst      =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->io_task_en_flag      =   FALSE;
    m_ctl->curr_io_task         =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->pc_pcmd_set          =   0;
    m_ctl->pc_pcmd_set_in       =   0;
    m_ctl->soft_pos_lim_flag    =   FALSE;
    m_ctl->soft_neg_lim_flag    =   FALSE;

	m_ctl->pulse_ref_cnt		=	0;
	m_ctl->pulse_ref_cnt_lst	=	0;	
//--------------------------------------------------------------------------------------------------------
    m_ctl->ctl_word_lst.all     =   0;

    m_ctl->tqr_abs_lim_rt       =   m_ctl->prm.tqr_abs_lim_fst;

    m_ctl->rec_mov_cnt          =   0;
    m_ctl->rec_mov_inx          =   0;
    m_ctl->rec_mov_lth          =   0;

    m_ctl->ilc_iqrc             =   0;
    m_ctl->enc_err_cmp_msk_flag =   FALSE;

    m_ctl->gty_db_home_state    =   NORMAL_WORK_GTY_SEQ;
    m_ctl->db_home_cnt          =   0;

    m_ctl->mst_home_err         =   0;
    m_ctl->slv_home_err         =   0;
    m_ctl->mst_slv_delt_err     =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->iqr_abs_lim_flag     =   FALSE;
    m_ctl->iqr_lim_cnt          =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->usr_test_var[0]      =   0;
    m_ctl->usr_test_var[1]      =   0;
    m_ctl->usr_test_var[2]      =   0;
    m_ctl->usr_test_var[3]      =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->pcmd_ip_cnt          =   0;
    m_ctl->pcmd_ip_remd         =   0;
    m_ctl->dpcmd_ip_in          =   0;
    m_ctl->dpcmd_ip_out         =   0;
    m_ctl->dpcmd_out            =   0;

    m_ctl->abs_pos_ofst         =   0;

    m_ctl->acc_dpcmd_out        =   0;
    m_ctl->acc_dpcmd            =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->iqc_cmp_spl          =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->pre_cmd_out          =   0;

    m_ctl->seles_run_state      =   INIT_FIXED_SENLS;
    m_ctl->pos_elec_tmp         =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->imc_mode_tmp         =   STOP_VCTL_ASYNM;
    m_ctl->imc_mode             =   STOP_VCTL_ASYNM;

    m_ctl->usr_ctl_word.all     =   0;
    m_ctl->usr_ctl_word_lst.all =   0;
    m_ctl->usr_sts_word.all     =   0;

    m_ctl->vcmd_out             =   0;
    m_ctl->eap_prof_bypas_flag  =   FALSE;

    m_ctl->ctlp_sw_flag         =   FALSE;

    m_ctl->idr_comp_rt          =   0;

    m_ctl->pctl_out             =   0;
    m_ctl->pctl_cmp_state       =   READY_SPCOCS;
//--------------------------------------------------------------------------------------------------------
	m_ctl->pfInitSeqCtlModule		=	KpiInitSeqCtlModule;
	m_ctl->pfInitSeqCtlVar			=	KpiInitSeqCtlVar;
	m_ctl->pfSeqBackGroundRout		=	KpiSeqBackGroundRout;
	m_ctl->pfSeqServoCtlIsr			=	KpiSeqServoCtlIsr;
	m_ctl->pfCycDrvCmdUpdate		=	KpiCycDrvCmdUpdate;
//--------------------------------------------------------------------------------------------------------
	return	TRUE;
}


//*********************************************************************************************************
//*                                SEQUENCE CONTROL VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize sequence control variable in servo system
//*              
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence control object

//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitSeqCtlVar(SEQ_CTL * m_ctl, void * m_sev, int16 n_axis)
{
    int64   lltmp, pcmd_tmp, acc_enc_fb2_tmp;
    int32   ltmp, ltmp2;
    SERVO_OBJ       * p_sev;

    p_sev                       =	(SERVO_OBJ *)(m_sev);
//--------------------------------------------------------------------------------------------------------
	m_ctl->vcmd_in				=	0;
	m_ctl->stop_flag			=	FALSE;
	m_ctl->abs_spd				=	0;

	m_ctl->pcmd_fix				=	0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->prm.sev_mode         =    STOP_VCTL_SERVO;
//--------------------------------------------------------------------------------------------------------
	m_ctl->fix_pos_err			=	0;

	m_ctl->fix_pos_flag			=	FALSE;
	m_ctl->fix_pos_cnt			=	0;

	m_ctl->dpcmd_in				=	0;
	m_ctl->dpcmd				=	0;
	m_ctl->pcmd_out				=	0;
	m_ctl->pcmd_out_lst			=	0;

	m_ctl->ccmd_in				=	0;
	m_ctl->ccmd_out				=	0;
	m_ctl->iq_cmd				=	0;

//	m_ctl->ctl_word.all			=	0;										// no need to initializtion
	m_ctl->sts_word.all			=	0;

	m_ctl->mov_rec_state		=	FORWARD_DIR_PREC;
	m_ctl->mov_delay_cnt		=	0;

    m_ctl->cnt                  =   0;
//------------------------------------------------------------------------------------------------------
    if ((m_ctl->prm.mask_flag.bit.GTRY == TRUE) && (m_ctl->prm.cfg_opt2.bit.MSEREC == TRUE) && (m_ctl->prm.cfg_opt2.bit.AOINCREC == 0))
    {
        if (m_ctl->prm.cfg_opt2.bit.SIOMUABS == FALSE)
        {
            ltmp                =   p_sev->cur.rsv.mst_enc_rt - m_ctl->prm.mst_abs_enc_org;
            lltmp               =   ltmp;
        }
        else
        {
            ltmp                =   p_sev->cur.rsv.mst_enc_rt - p_sev->pos.seq.prm.mst_abs_enc_org;
            ltmp2               =   p_sev->cur.rsv.mst_muti_enc_rt - p_sev->pos.seq.prm.mst_enc_muti_org;

            lltmp               =   (int64)(ltmp2) * (int64)(p_sev->cur.rsv.prm.line_num_pctl) + ltmp;
        }
//------------------------------------------------------------------------------------------------------
        if (m_ctl->prm.cfg_opt2.bit.LERAORROT == 0)
        {
            if (p_sev->cur.rsv.prm.mask_flag.bit.SENC == TRUE)
            {
                if (p_sev->cur.rsv.prm.mask_flag.bit.SDIR == 0)
                {
                    acc_enc_fb2_tmp     =   lltmp;
                }
                else
                {
                    acc_enc_fb2_tmp     =   -lltmp;
                }
            }
            else
            {
                if (p_sev->cur.rsv.prm.seq_dir == 0)
                {
                    acc_enc_fb2_tmp     =   lltmp;
                }
                else
                {
                    acc_enc_fb2_tmp     =   -lltmp;
                }
            }
        }
        else
        {
            if (lltmp < 0)
            {
                acc_enc_fb2_tmp             =   lltmp + p_sev->cur.rsv.prm.line_num_pctl;
            }
            else
            {
                acc_enc_fb2_tmp             =   lltmp;
            }
        }

        p_sev->cur.rsv.acc_enc_fb           =   acc_enc_fb2_tmp;
        p_sev->cur.rsv.acc_enc_fb2          =   acc_enc_fb2_tmp;

    }
//------------------------------------------------------------------------------------------------------
    lltmp                       =   (p_sev->cur.rsv.acc_enc_fb2 << 24) / (int64)(p_sev->cur.rsv.prm.line_num_pctl);
    pcmd_tmp                    =   (m_ctl->prm.posr_dir == POSITIVE_DIR_PCMD) ? lltmp : (-lltmp);

    if (m_ctl->prm.mask_flag.bit.ERRC == TRUE)
    {
        m_ctl->acc_pcmd         =   pcmd_tmp;

        do
        {
            KpiErrCompAccPcmdEcCal(m_ctl);

            m_ctl->cnt++;
            lltmp                           =   IQAbsCal(pcmd_tmp - m_ctl->acc_pcmd_ec);
            if (lltmp >= 16)
            {
                m_ctl->acc_pcmd                 =      m_ctl->acc_pcmd + ((pcmd_tmp - m_ctl->acc_pcmd_ec) >> 1);
            }
        }
        while ((m_ctl->cnt <= 16) && (lltmp >= 16));
    }
    else
    {
        m_ctl->acc_pcmd                 =   pcmd_tmp;
        m_ctl->acc_pcmd_ec              =   m_ctl->acc_pcmd;
    }

    m_ctl->acc_pcmd_ec_lst          =   m_ctl->acc_pcmd_ec;
    m_ctl->dpcmd_tmp                =   0;
//--------------------------------------------------------------------------------------------------------
    if (p_sev->pos.apio.prm.io_point_pos_bits > 0)
    {
        m_ctl->prm.pcmd_set_inx             =   p_sev->pos.apio.pp_io_inx;
    }

    m_ctl->pcmd_set_real                =   0;
    m_ctl->pcmd_set_real_lst            =   0;
    m_ctl->pcmd_set_reached_flag        =   FALSE;
	
	m_ctl->opera_en_flag_lst			=	FALSE;	
    // position command source initialization
    switch (m_ctl->prm.psrc_sel)
    {
        case	EMBED_APP_PCMD:
        {
            m_ctl->pcmd_in				=	0;
            m_ctl->pcmd_in_lst			=	0;
            break;
        }
        case	DSP_MAKER_PCMD:
        {
            m_ctl->pcmd_in				=	0;
            m_ctl->pcmd_in_lst			=	0;
            break;
        }
        case	LINK_NET_PCMD:
        {
            SclGetCycCmdPosRef(&m_ctl->pcmd_in, n_axis);
            m_ctl->pcmd_in_lst			=	m_ctl->pcmd_in;

            break;
        }
        case	PULSE_DIR_PCMD:
        {
            HalGetPulsePositionCommand(&ltmp, n_axis);
            m_ctl->pcmd_in				=	ltmp;
            m_ctl->pcmd_in_lst			=	ltmp;
			m_ctl->pcmd_out				=	ltmp;
			m_ctl->pcmd_out_lst			=	ltmp;
			
            break;
        }
        case    IO_POINT_SET_PCMD:
        {
            m_ctl->pcmd_in				=	0;
            m_ctl->pcmd_in_lst			=	0;		  
            break;
        }
        default:
        {                
            m_ctl->pcmd_in				=	0;
            m_ctl->pcmd_in_lst			=	0;
            break;
        }
    }
//--------------------------------------------------------------------------------------------------------
    if (m_ctl->prm.cfg_opt2.bit.ENCERRC == TRUE)
    {
        m_ctl->acc_mpfb_ec_lst      =   m_ctl->acc_mpfb_ec;
    }
    else
    {
        m_ctl->acc_mpfb_ec          =   p_sev->cur.rsv.acc_enc_fb2;
        m_ctl->acc_mpfb_ec_lst      =   p_sev->cur.rsv.acc_enc_fb2;
    }

    m_ctl->acc_spfb_ec          =   p_sev->cur.rsv.acc_enc_fb3;
    m_ctl->acc_spfb_ec_lst      =   p_sev->cur.rsv.acc_enc_fb3;
//--------------------------------------------------------------------------------------------------------
    m_ctl->io_task_en_flag      =   FALSE;
    m_ctl->curr_io_task         =   0;
//--------------------------------------------------------------------------------------------------------
    m_ctl->pc_pcmd_set_in       =   m_ctl->prm.pc_pcmd_set_ofst;	
	
    m_ctl->pc_pcmd_set          =   0;
    m_ctl->soft_pos_lim_flag    =   FALSE;
    m_ctl->soft_neg_lim_flag    =   FALSE;
	
	m_ctl->pulse_ref_cnt		=	0;
	m_ctl->pulse_ref_cnt_lst	=	0;	

    m_ctl->tqr_abs_lim_rt       =   m_ctl->prm.tqr_abs_lim_fst;

    m_ctl->rec_mov_cnt          =   0;
    m_ctl->rec_mov_inx          =   0;
    m_ctl->rec_mov_lth          =   0;
    m_ctl->ilc_iqrc             =   0;

    m_ctl->enc_err_cmp_msk_flag =   FALSE;
    m_ctl->mst_home_err         =   0;
    m_ctl->slv_home_err         =   0;
    m_ctl->mst_slv_delt_err     =   0;

    m_ctl->iqr_abs_lim_flag     =   FALSE;
    m_ctl->iqr_lim_cnt          =   0;

    m_ctl->pcmd_ip_cnt          =   0;
    m_ctl->pcmd_ip_remd         =   0;
    m_ctl->dpcmd_ip_in          =   0;
    m_ctl->dpcmd_ip_out         =   0;
    m_ctl->dpcmd_out            =   0;

    ltmp                        =   m_ctl->prm.fix_pos - p_sev->cur.rsv.pos;
    m_ctl->abs_pos_ofst         =   (p_sev->pos.seq.prm.posr_dir == 0) ? ltmp : -ltmp;
//--------------------------------------------------------------------------------------------------------
    m_ctl->acc_dpcmd_out        =   0;
    m_ctl->acc_dpcmd            =   0;

    m_ctl->iqc_cmp_spl          =   0;

    m_ctl->pre_cmd_out          =   0;
    m_ctl->seles_run_state      =   INIT_FIXED_SENLS;
    m_ctl->pos_elec_tmp         =   0;    
//--------------------------------------------------------------------------------------------------------
    m_ctl->imc_mode_tmp         =   STOP_VCTL_ASYNM;
    m_ctl->imc_mode             =   STOP_VCTL_ASYNM;

//  m_ctl->usr_ctl_word.all     =   0;
//  m_ctl->usr_ctl_word_lst.all =   0;
    m_ctl->usr_sts_word.all     =   0;
    m_ctl->vcmd_out             =   0;
    m_ctl->eap_prof_bypas_flag  =   FALSE;

    m_ctl->ctlp_sw_flag         =   FALSE;
    m_ctl->idr_comp_rt          =   0;

    m_ctl->pctl_out             =   0;
    m_ctl->pctl_cmp_state       =   READY_SPCOCS;
//--------------------------------------------------------------------------------------------------------
	return	TRUE;
}

//*********************************************************************************************************
//*										SEQUENCE CONTROL BACKGROUND ROUTINE
//*
//* Description: This function is used to do sequence control in servo system
//*              
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence control object
//*				 m_sev		is a pointer to servo system object
//*				 m_schd		is a pointer to servo system schedule object	
//*				
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiSeqBackGroundRout(SEQ_CTL * m_ctl, void * m_sev, void * m_schd)
{
	SERVO_OBJ	*p_sev;
	SERVO_SCHD	*p_schd;

	tDrvInsStsW		sts_tmp;
    int32           ltmp, ltmpa, ltmpb;
    int16           idr_comp_in;
//--------------------------------------------------------------------------------------------------------
	p_sev		=	(SERVO_OBJ *)(m_sev);
	p_schd		=	(SERVO_SCHD *)(m_schd);
	sts_tmp.all	=	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_ctl->prm.cfg_opt.bit.TQRLIM == TRUE) && (p_schd->curr_id == POSCLD) && \
            (p_schd->curr_state == ON) && ((p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO) || (p_sev->pos.seq.prm.sev_mode == CLOSED_VCTL_SERVO)))
    {
        KpiSeqTqrLimInDiffSpd(m_ctl, m_sev);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_ctl->prm.cfg_opt3.bit.PRESPRFESTEN != FALSE)
    {
        ApiPreSpringForceEst(&p_sev->ebap, m_sev);
    }
    else
    {
        p_sev->ebap.fpc.pre_obs                 =   p_sev->cur.adc.pre_fb;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_ctl->prm.cmd_src_sel >= DRV_CMD_GLINK2_SRC) && (m_ctl->prm.cmd_src_sel <= DRV_CMD_IM_DRV_SRC))
    {
//--------------------------------------------------------------------------------------------------------
        if ((m_ctl->prm.cfg_opt2.bit.POMPF == TRUE) && (p_sev->pos.apio.pompf_finish_flag == FALSE) && (p_sev->pos.apio.prm.usr_option == 1))
        {
            KpiApioPowerOnMotPhaseFind(&p_sev->pos.apio, m_sev, m_schd);
        }
        else
        {
            KpiApioBackGroundRout(&p_sev->pos.apio, m_sev, m_schd, p_sev->cur.prm.axis_sn);
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        if (m_ctl->prm.cfg_opt3.bit.SAFEFUNCEN != FALSE)
        {
            p_sev->safe.task_cmd_in             =   p_sev->pos.apio.task_mode_out;
            p_sev->safe.act_on_in               =   p_sev->pos.apio.servo_act_on;

            KpiDoSafeFuncCtl(&p_sev->safe, m_sev);

            p_sev->pos.apio.task_mode_out       =   p_sev->safe.task_cmd_out;
            p_sev->pos.apio.servo_act_on        =   p_sev->safe.act_on_out;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//--------------------------------------------------------------------------------------------------------
        if (m_ctl->prm.mask_flag.bit.GTRY == TRUE)
        {	
            m_ctl->prm.cfg_opt.bit.GTSHM                    =   m_ctl->prm.cfg_opt.bit.DFSHM;
//--------------------------------------------------------------------------------------------------------
            if (p_sev->pos.apio.clear_slv_flag == TRUE)
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.FR     =   TRUE;
                p_sev->pos.apio.clear_slv_flag              =   FALSE;
            }
            else
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.FR     =   FALSE;
            }
//--------------------------------------------------------------------------------------------------------
            if (p_sev->pos.apio.servo_act_on == TRUE)
            {
                switch(m_ctl->gty_db_home_state)
                {
                    case    NORMAL_WORK_GTY_SEQ:
                    {
//--------------------------------------------------------------------------------------------------------
                        if ((p_sev->pos.apio.task_mode_out == TRA_PCTL_SEQ_WORK) || ((p_sev->pos.apio.task_mode_out == HOME_SEQ_WORK) && (m_ctl->prm.cfg_opt.bit.GTSHM != TRUE)))
                        {
                            p_sev->pos.gtry.prm.slv_ctl_word.bit.OMS    =   SYN_TQR_INS_MODE;
                            p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   (!p_sev->cur.pro.alm_flag);

                            if (p_sev->pos.gtry.prm.slv_sts_word.bit.SOS == TRUE)
                            {
                                p_schd->act_on_tmp      =   TRUE;
                            }
                            else
                            {
                                p_schd->act_on_tmp      =   FALSE;
                            }
                        }
                        else if ((p_sev->pos.apio.task_mode_out == HOME_SEQ_WORK) && (m_ctl->prm.cfg_opt.bit.GTSHM == TRUE))
                        {
                            m_ctl->gty_db_home_state                    =   SLAVE_HOMING_GTY_SEQ;
                            p_sev->pos.gtry.prm.slv_ctl_word.bit.SO		=	FALSE;
                            p_schd->act_on_tmp                          =   FALSE;
                            m_ctl->db_home_cnt                          =   0;
                        }
                        else
                        {
                            p_sev->pos.gtry.prm.slv_ctl_word.bit.SO		=	FALSE;
                            p_schd->act_on_tmp      					=   TRUE;
                        }
                        m_ctl->prm.usr_mode                         =   p_sev->pos.apio.task_mode_out;
//--------------------------------------------------------------------------------------------------------
                        break;
                    }
                    case    SLAVE_HOMING_GTY_SEQ:
                    {
                        p_schd->act_on_tmp                          =   FALSE;
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.OMS    =   HOME_INS_MODE;

                        if (p_schd->curr_state == OFF)
                        {
                            p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   TRUE;
                        }
                        else
                        {
                            p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   FALSE;
                        }

                        m_ctl->prm.usr_mode                         =   HOME_SEQ_WORK;

                        if (p_sev->pos.gtry.prm.slv_sts_word.bit.TRS == TRUE)
                        {
                            m_ctl->db_home_cnt++;
                            if (m_ctl->db_home_cnt >= m_ctl->prm.mst_slv_sw_tim)
                            {
                                p_sev->mfj.home_pos_slave               =   p_sev->cur.rsv.acc_enc_fb3;
                                m_ctl->gty_db_home_state                =   SLAVE_HOMED_GTY_SEQ;
                                m_ctl->db_home_cnt                      =   0;
                            }
                        }

                        if ((p_sev->pos.apio.task_mode_out == STOP_VCTL_SEQ_WORK) || (p_sev->pos.apio.task_mode_out == PAUSE_SEQ_WORK))
                        {
                            m_ctl->gty_db_home_state                =   NORMAL_WORK_GTY_SEQ;
                        }
                        break;
                    }
                    case    SLAVE_HOMED_GTY_SEQ:
                    {
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.OMS    =   SYN_TQR_INS_MODE;
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   (!p_sev->cur.pro.alm_flag);

                        p_schd->act_on_tmp                          =   FALSE;
                        m_ctl->prm.usr_mode                         =   HOME_SEQ_WORK;

                        if (p_sev->pos.gtry.prm.slv_sts_word.bit.SOS == TRUE)
                        {
                            m_ctl->db_home_cnt++;
                            if (m_ctl->db_home_cnt >= m_ctl->prm.mst_slv_sw_tim)
                            {
                                p_schd->act_on_tmp                      =   TRUE;
                                m_ctl->db_home_cnt                      =   0;
                                m_ctl->gty_db_home_state                =   MASTER_HOMING_GTY_SEQ;
                            }
                        }

                        if ((p_sev->pos.apio.task_mode_out == STOP_VCTL_SEQ_WORK) || (p_sev->pos.apio.task_mode_out == PAUSE_SEQ_WORK))
                        {
                            m_ctl->gty_db_home_state                =   NORMAL_WORK_GTY_SEQ;
                        }

                        break;
                    }
                    case    MASTER_HOMING_GTY_SEQ:
                    {
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   (!p_sev->cur.pro.alm_flag);
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.OMS    =   SYN_TQR_INS_MODE;
                        m_ctl->prm.usr_mode                         =   HOME_SEQ_WORK;

                        if (p_sev->pos.gtry.prm.slv_sts_word.bit.SOS == TRUE)
                        {
                            p_schd->act_on_tmp                      =   TRUE;

                            m_ctl->db_home_cnt++;
                            if (m_ctl->db_home_cnt >= m_ctl->prm.mst_slv_sw_tim)
                            {
                                m_ctl->gty_db_home_state                =   MASTER_HOMED_GTY_SEQ;
                                m_ctl->db_home_cnt                      =   0;
                            }
                        }
                        else
                        {
                            p_schd->act_on_tmp                      =   FALSE;
                        }

                        if ((p_sev->pos.apio.task_mode_out == STOP_VCTL_SEQ_WORK) || (p_sev->pos.apio.task_mode_out == PAUSE_SEQ_WORK))
                        {
                            m_ctl->gty_db_home_state                =   NORMAL_WORK_GTY_SEQ;
                        }
                        break;
                    }
                    case    MASTER_HOMED_GTY_SEQ:
                    {
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   (!p_sev->cur.pro.alm_flag);;
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.OMS    =   SYN_TQR_INS_MODE;
                        m_ctl->prm.usr_mode                         =   HOME_SEQ_WORK;

                        if (p_sev->pos.gtry.prm.slv_sts_word.bit.SOS == TRUE)
                        {
                            p_schd->act_on_tmp                      =   TRUE;

                            if ((p_sev->pos.apio.task_mode_out == TRA_PCTL_SEQ_WORK) && (m_ctl->fix_pos_flag == TRUE))
                            {
                                m_ctl->gty_db_home_state                =   NORMAL_WORK_GTY_SEQ;
                            }
                        }
                        else
                        {
                            p_schd->act_on_tmp                      =   FALSE;
                        }

                        if ((p_sev->pos.apio.task_mode_out == STOP_VCTL_SEQ_WORK) || (p_sev->pos.apio.task_mode_out == PAUSE_SEQ_WORK))
                        {
                            m_ctl->gty_db_home_state                =   NORMAL_WORK_GTY_SEQ;
                        }

                        break;
                    }
                    default:
                    {
                        p_sev->pos.gtry.prm.slv_ctl_word.bit.SO		=	FALSE;
                        p_schd->act_on_tmp                          =   FALSE;
                        m_ctl->gty_db_home_state                    =   NORMAL_WORK_GTY_SEQ;
                        m_ctl->db_home_cnt                          =   0;
                        break;
                    }
                }
            }
            else
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.SO		=	FALSE;
                p_schd->act_on_tmp                          =   FALSE;
                m_ctl->prm.usr_mode                         =   p_sev->pos.apio.task_mode_out;
                m_ctl->gty_db_home_state                    =   NORMAL_WORK_GTY_SEQ;
                m_ctl->db_home_cnt                          =   0;
            }
//--------------------------------------------------------------------------------------------------------
            KpiGantrySlaveCmdStsUpd(&p_sev->pos.gtry);		
//--------------------------------------------------------------------------------------------------------
        }
        else if (p_sev->cur.prm.cfg_opt.bit.DACSLO == TRUE)
        {
//--------------------------------------------------------------------------------------------------------
            if (p_sev->pos.apio.clear_slv_flag == TRUE)
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.FR     =   TRUE;
                p_sev->pos.apio.clear_slv_flag              =   FALSE;
            }
            else
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.FR     =   FALSE;
            }
//--------------------------------------------------------------------------------------------------------
            if (p_sev->pos.apio.servo_act_on == TRUE)
            {
                if (p_sev->pos.apio.task_mode_out == OPEN_VCTL_SEQ_WORK)
                {
                    p_sev->pos.gtry.prm.slv_ctl_word.bit.OMS    =   SYN_TQR_INS_MODE;
                    p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   (!p_sev->cur.pro.alm_flag);

                    if (p_sev->pos.gtry.prm.slv_sts_word.bit.SOS == TRUE)
                    {
                        p_schd->act_on_tmp      =   TRUE;
                    }
                    else
                    {
                        p_schd->act_on_tmp      =   FALSE;
                    }
                }
                else
                {
                    p_schd->act_on_tmp      =   TRUE;
                }
            }
            else
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.SO		=	FALSE;
                p_schd->act_on_tmp                          =   FALSE;
            }

            m_ctl->prm.usr_mode     =   p_sev->pos.apio.task_mode_out;
            KpiGantrySlaveCmdStsUpd(&p_sev->pos.gtry);
//--------------------------------------------------------------------------------------------------------
        }
        else
        {
            m_ctl->prm.usr_mode     =   p_sev->pos.apio.task_mode_out;
            p_schd->act_on_tmp      =   p_sev->pos.apio.servo_act_on;
        }
 //--------------------------------------------------------------------------------------------------------
    }
    else
    {
        if (m_ctl->prm.mask_flag.bit.GTRY == TRUE)
        {
            if (m_ctl->prm.cfg_opt.bit.DFSHM == TRUE)
            {
                m_ctl->prm.cfg_opt.bit.GTSHM                =   m_ctl->prm.cfg_opt.bit.PCSHM ;
            }

            if (m_ctl->prm.usr_mode == TRA_PCTL_SEQ_WORK || (((m_ctl->prm.usr_mode == HOME_SEQ_WORK) || (m_ctl->prm.usr_mode == FIX_PCTL_SEQ_WORK)) && (m_ctl->prm.cfg_opt.bit.GTSHM == TRUE)))
			{
            	p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   p_schd->act_on_tmp;			  	
			}
            else if ((p_sev->cur.prm.cfg_opt.bit.DACSLO == TRUE) && (m_ctl->prm.usr_mode == HOME_SEQ_WORK))
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   p_schd->act_on_tmp;
            }
            else
			{
			  	p_sev->pos.gtry.prm.slv_ctl_word.bit.SO		=	FALSE;
			}

            KpiGantrySlaveCmdStsUpd(&p_sev->pos.gtry);
        }
        else if (p_sev->cur.prm.cfg_opt.bit.DACSLO == TRUE)
        {
            if (m_ctl->prm.usr_mode == OPEN_VCTL_SEQ_WORK)
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.SO     =   p_schd->act_on_tmp;
            }
            else
            {
                p_sev->pos.gtry.prm.slv_ctl_word.bit.SO		=	FALSE;
            }
            KpiGantrySlaveCmdStsUpd(&p_sev->pos.gtry);
        }
        else
        {;}
//--------------------------------------------------------------------------------------------------------
        HalGetIoInputValue(&p_sev->pos.apio.io_in_reg, p_sev->cur.prm.axis_sn);

        if (p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.pos_lim_real_ioi_mask)
        {
            p_sev->pos.apio.pos_lim_io_flag                 =   TRUE;
        }
        else
        {
            p_sev->pos.apio.pos_lim_io_flag                 =   FALSE;
        }

        if (p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.neg_lim_real_ioi_mask)
        {
            p_sev->pos.apio.neg_lim_io_flag                 =   TRUE;
        }
        else
        {
            p_sev->pos.apio.neg_lim_io_flag                 =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
    	if ((p_sev->cur.pwr.out_brak_flag == FALSE) && (p_sev->cur.pwr.act_res_ob_flag == FALSE))
    	{
        	p_sev->pos.apio.io_out_reg          =       p_sev->pos.apio.io_out_reg & (~p_sev->pos.apio.prm.res1_out_ioo_mask);	  
    	}
    	else
    	{
        	p_sev->pos.apio.io_out_reg      	=       p_sev->pos.apio.io_out_reg | p_sev->pos.apio.prm.res1_out_ioo_mask;
    	}
//--------------------------------------------------------------------------------------------------------
    	HalSetIoOutputValue(&p_sev->pos.apio.io_out_reg, p_sev->cur.prm.axis_sn);	  
	}

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// sweep frequency test sequence: override usr_mode/csrc_sel/act_on_tmp when active,
// UV alarm interlock & soft limit below still keep the final adjudication right
    KpiSeqSweepTestRout(&p_sev->swp, m_sev, m_schd);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (p_sev->cur.pro.warn_code.bit.UV == TRUE)
    {
        p_schd->act_on_tmp      =   FALSE;
    }

    if ((m_ctl->prm.mask_flag.bit.SFPL == TRUE) && (m_ctl->prm.cfg_opt2.bit.PCSFPL == TRUE))
    {
        if (p_sev->cur.rsv.acc_enc_fb2 >= m_ctl->prm.soft_pos_lim_pos)
        {
            m_ctl->soft_pos_lim_flag        =   TRUE;
        }
        else
        {
            m_ctl->soft_pos_lim_flag        =   FALSE;
        }

        if (p_sev->cur.rsv.acc_enc_fb2 <= m_ctl->prm.soft_pos_lim_neg)
        {
            m_ctl->soft_neg_lim_flag        =   TRUE;
        }
        else
        {
            m_ctl->soft_neg_lim_flag        =   FALSE;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_ctl->prm.mask_flag.bit.SFPL == TRUE) && (m_ctl->prm.cfg_opt2.bit.ADCSFPL == TRUE))
    {
        HalGetVoltageLimitSensorValue(&p_sev->pos.apio.vadc_in2, p_sev->cur.prm.axis_sn);
        p_sev->pos.apio.vadc_out2           =   p_sev->pos.apio.vadc_in2 - p_sev->pos.apio.prm.vadc_ofst2;


        if (p_sev->pos.apio.vadc_out2 >= p_sev->pos.apio.prm.adc_sfpl_ulim)
        {
            if (m_ctl->prm.cfg_opt2.bit.ADCSFPLDIR == 0)
            {
                m_ctl->soft_pos_lim_flag            =   TRUE;
            }
            else
            {
                m_ctl->soft_neg_lim_flag            =   TRUE;
            }
        }
        else if (p_sev->pos.apio.vadc_out2 <= p_sev->pos.apio.prm.adc_sfpl_llim)
        {
            if (m_ctl->prm.cfg_opt2.bit.ADCSFPLDIR == 0)
            {
                m_ctl->soft_pos_lim_flag            =   FALSE;
            }
            else
            {
                m_ctl->soft_neg_lim_flag            =   FALSE;
            }
        }
        else{;}
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_ctl->prm.cfg_opt2.bit.PRMSWBYCUR == TRUE)
    {
        ltmp        =   IQAbsCal(p_sev->cur.ctl.iq_ref);

        if (ltmp >= m_ctl->prm.ctlp_sw_curr_ulim)
        {
            p_sev->pos.seq.ctlp_sw_flag     =   TRUE;
        }
        else if (ltmp <= m_ctl->prm.ctlp_sw_curr_llim)
        {
            p_sev->pos.seq.ctlp_sw_flag     =   FALSE;
        }
        else
        {}
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch (m_ctl->prm.ctl_prm_sw_judg)
    {
        case    SW_JUDG_BY_IO_SEQ:
        {
            if (p_sev->pos.apio.ctl_prm_sw_flag == TRUE)
            {
                p_sev->pos.ctl.kp_sw_flag       =   TRUE;
                p_sev->vel.ctl.kvi_sw_flag      =   TRUE;
                p_sev->vel.nlc.ku_sw_flag       =   TRUE;
            }
            else
            {
                p_sev->pos.ctl.kp_sw_flag       =   FALSE;
                p_sev->vel.ctl.kvi_sw_flag      =   FALSE;
                p_sev->vel.nlc.ku_sw_flag       =   FALSE;
            }
            break;
        }
        case    SW_JUDG_BY_CUR_LEVL:
        {
            if (p_sev->pos.seq.ctlp_sw_flag == TRUE)
            {
                p_sev->pos.ctl.kp_sw_flag       =   TRUE;
                p_sev->vel.ctl.kvi_sw_flag      =   TRUE;
                p_sev->vel.nlc.ku_sw_flag       =   TRUE;
            }
            else
            {
                p_sev->pos.ctl.kp_sw_flag       =   FALSE;
                p_sev->vel.ctl.kvi_sw_flag      =   FALSE;
                p_sev->vel.nlc.ku_sw_flag       =   FALSE;
            }
            break;
        }
        default:
        {
            break;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_ctl->prm.cfg_opt2.bit.MOTHEATING != FALSE)
    {
        if (m_ctl->prm.cfg_opt2.bit.IDPLUSEN != FALSE)
        {
            ltmp				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

            if ((p_schd->curr_id == POSCLD) && \
                (p_schd->curr_state == ON) && \
                (((m_ctl->dpcmd == 0) && (ltmp <= m_ctl->prm.stop_vel_lim)) || (m_ctl->prm.cfg_opt3.bit.IDCRUNEN != FALSE)) )
            {
                idr_comp_in     =   m_ctl->prm.idr_heat_comp;
            }
            else
            {
                idr_comp_in     =   0;
            }
        }
        else
        {
            idr_comp_in     =   0;
        }
//---------------------------------------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        ltmpa                               =   m_ctl->idr_comp_rt                       +   m_ctl->prm.idr_rmp_deta;
        ltmpb                               =   m_ctl->idr_comp_rt                       -   m_ctl->prm.idr_rmp_deta;
        m_ctl->idr_comp_rt                  =   IQSatLimit(idr_comp_in, ltmpa, ltmpb);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    }
    else
    {
        m_ctl->idr_comp_rt              =   0;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	switch (m_ctl->prm.usr_mode)
	{
	case	IDLE_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	IDLE;
			break;
		}
	case	AOA_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	AOA;
			break;
		}
	case	MIPA_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	MIPA;
			break;
		}
	case	MPSA_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	MPSA;
			break;
		}
	case	COLD_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	COLD;
			break;
		}
	case	CCLD_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	CCLD;
			break;
		}
	case	VCLD_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	VCLD;
			break;
		}
	case	OPEN_VCTL_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	POSCLD;
			m_ctl->prm.sev_mode_tmp		=	OPEN_VCTL_SERVO;
			break;
		}
	case	CLOSED_VCTL_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	POSCLD;
			m_ctl->prm.sev_mode_tmp		=	CLOSED_VCTL_SERVO;
			break;
		}
	case	FIX_PCTL_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	POSCLD;
			m_ctl->prm.sev_mode_tmp		=	FIX_PCTL_SERVO;
			break;
		}
	case	TRA_PCTL_SEQ_WORK:
		{
            p_schd->cmd_id_tmp			=	POSCLD;
            m_ctl->prm.sev_mode_tmp		=	TRA_PCTL_SERVO;

			break;
		}
	case	STOP_VCTL_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	POSCLD;
			m_ctl->prm.sev_mode_tmp		=	STOP_VCTL_SERVO;
			break;
		}
	case	TQR_DISCHARGE_SEQ_WORK:
		{
			p_schd->cmd_id_tmp			=	POSCLD;
			m_ctl->prm.sev_mode_tmp		=	TQR_DISCHG_SERVO;
			break;
		}
    case    HOME_SEQ_WORK:
        {
            p_schd->cmd_id_tmp			=	POSCLD;
            m_ctl->prm.sev_mode_tmp		=	HOME_VCTL_SERVO;
            break;
        }
    case    AUTO_TUNNING_SEQ_WORK:
        {
            p_schd->cmd_id_tmp			=	ATUNG;
            break;
        }
    case    ZPCAP_SEQ_WORK:
        {
            p_schd->cmd_id_tmp			=	ZPCAP;
            break;
        }
    case    FRSID_SEQ_WORK:
        {
            p_schd->cmd_id_tmp          =   FRSID;
            break;
        }
    case    PAUSE_SEQ_WORK:
        {
            p_schd->cmd_id_tmp          =   POSCLD;
            m_ctl->prm.sev_mode_tmp		=	PAUSE_PCTL_SERVO;
            break;
        }
    case    STOP_VCTL_PFP_WORK:
        {
            p_schd->cmd_id_tmp                      =   PFITCLD;
            p_sev->prft.pfit_sev_mode_tmp           =   STOP_VCTL_PFSM;
            break;
        }
    case    JOG_VCTL_PFP_WORK:
        {
            p_schd->cmd_id_tmp                      =   PFITCLD;
            p_sev->prft.pfit_sev_mode_tmp           =   JOG_VCTL_PFSM;
            break;
        }
    case    PRECLD_TRA_PFP_WORK:
        {
            p_schd->cmd_id_tmp                      =   PFITCLD;
            p_sev->prft.pfit_sev_mode_tmp           =   PRE_CTL_PFSM;
            break;
        }
    case    MIX_AUTO_PFP_WORK:
        {
            p_schd->cmd_id_tmp                      =   PFITCLD;
            p_sev->prft.pfit_sev_mode_tmp           =   AUTO_MIX_CTL_PFSM;
            break;
        }
    case    HOME_PFP_WORK:
        {
            p_schd->cmd_id_tmp                      =   PFITCLD;
            p_sev->prft.pfit_sev_mode_tmp           =   HOME_VCTL_PFSM;
            break;
        }
    case    PRES_FCTL_SEQ_WORK:
        {
            p_schd->cmd_id_tmp                      =	POSCLD;
            m_ctl->prm.sev_mode_tmp                 =	PRES_FCTL_SERVO;
            break;
        }
    case    SENS_LESS_SEQ_WORK:
        {
            p_schd->cmd_id_tmp                      =	SLSCLD;
            break;
        }
    case    STOP_SENS_LESS_SEQ_WORK:
        {
            p_schd->cmd_id_tmp                      =	SLSCLD;
            break;
        }
    case    PROF_VCTL_IM_SEQ_WORK:
        {
            p_schd->cmd_id_tmp                      =   IMDRV;
            m_ctl->imc_mode_tmp                     =   PROF_VCTL_ASYNM;
            break;
        }
    case    STOP_VCTL_IM_SEQ_WORK:
        {
            p_schd->cmd_id_tmp                      =   IMDRV;
            m_ctl->imc_mode_tmp                     =   STOP_VCTL_ASYNM;
            break;
        }
	default:
        {
            p_schd->cmd_id_tmp                      =	COLD;
			break;
		}
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}


//*********************************************************************************************************
//*								SEQUENCE SERVO CONTROL INTERRUPT SERVICE ROUTINE
//*
//* Description: This function is used to do sequence servo control in interrupt service routine
//*              
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence control object
//*				 m_sev		is a pointer to servo system object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiSeqServoCtlIsr(SEQ_CTL * m_ctl, void * m_sev, void * m_task)
{
    int32	ltmp, ltmp2, ltmp3, ltmp4, pcmd_set_tmp;
    int64	lltmp, lltmp2;
    int16   i, tmp;

	SERVO_OBJ	* p_sev;
	SERVO_TASK	* p_task;
	p_task			=	(SERVO_TASK *)(m_task);
	p_sev			=	(SERVO_OBJ *)(m_sev);
    pcmd_set_tmp    =   0;
//--------------------------------------------------------------------------------------------------------
	switch (m_ctl->prm.sev_mode)
	{
	case	STOP_VCTL_SERVO:
		{
			m_ctl->prm.pov_mode			=	VEL_CTL_POSCLD;
			m_ctl->vcmd_in				=	0;
			m_ctl->iq_cmd				=	0;

			p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;

			m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);
			if (m_ctl->abs_spd <= m_ctl->prm.stop_vel_lim)
			{
				m_ctl->stop_flag		=	TRUE;
			}
			else
			{
				m_ctl->stop_flag		=	FALSE;
			}

			if ((m_ctl->prm.sev_mode != m_ctl->prm.sev_mode_tmp) && (m_ctl->stop_flag == TRUE))
			{
				switch (m_ctl->prm.sev_mode_tmp)
				{
				case	OPEN_VCTL_SERVO:
					{
						p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
						m_ctl->prm.sev_mode							=	OPEN_VCTL_SERVO;
						break;
					}
				case	CLOSED_VCTL_SERVO:
					{
						p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	1;
						m_ctl->prm.sev_mode							=	CLOSED_VCTL_SERVO;
						break;
					}
				case	TRA_PCTL_SERVO:
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	1;

						switch (m_ctl->prm.psrc_sel)
    					{
                            case    EMBED_APP_PCMD:
                            {
                                break;
                            }
        					case	LINK_NET_PCMD:
							case	NET_SYNC_INTERP_PCMD:    
        					{
            					SclGetCycCmdPosRef(&m_ctl->pcmd_in, p_sev->cur.prm.axis_sn);
            					m_ctl->pcmd_in_lst			=	m_ctl->pcmd_in;

            					break;
        					}
        					case	PULSE_DIR_PCMD:
        					{
            					HalGetPulsePositionCommand(&ltmp, p_sev->cur.prm.axis_sn);
            					m_ctl->pcmd_in				=	ltmp;
            					m_ctl->pcmd_in_lst			=	ltmp;
								m_ctl->pcmd_out				=	ltmp;
								m_ctl->pcmd_out_lst			=	ltmp;
			
            					break;
        					}
        					case    IO_POINT_SET_PCMD:
        					{
            					m_ctl->pcmd_in				=	0;
            					m_ctl->pcmd_in_lst			=	0;		 
								m_ctl->pc_pcmd_set			=	0;								
            					break;
        					}
							case	IO_TASK_SET_PCMD:
							{
            					m_ctl->pcmd_in				=	0;
            					m_ctl->pcmd_in_lst			=	0;		
								m_ctl->pc_pcmd_set			=	0;
            					break;							  	
							}
        					default:
        					{                
            					m_ctl->pcmd_in				=	0;
            					m_ctl->pcmd_in_lst			=	0;
            					break;
        					}
    					}
						
                        if ((m_ctl->prm.mask_flag.bit.GTRY == TRUE) && (m_ctl->prm.cfg_opt2.bit.MSEREC == TRUE))
                        {
                            p_sev->cur.rsv.sts_flag.bit.MST_SLV_ENC_SYNC        =   TRUE;
                        }
                        else
                        {
                            if (m_ctl->prm.cfg_opt2.bit.ENCERRC == TRUE)
                            {
                                m_ctl->acc_mpfb_ec_lst                      =   m_ctl->acc_mpfb_ec;
                            }
                            else
                            {
                                m_ctl->acc_mpfb_ec                          =   p_sev->cur.rsv.acc_enc_fb2;
                                m_ctl->acc_mpfb_ec_lst                      =   p_sev->cur.rsv.acc_enc_fb2;
                            }

                            m_ctl->acc_spfb_ec                          =   p_sev->cur.rsv.acc_enc_fb3;
                            m_ctl->acc_spfb_ec_lst                      =   p_sev->cur.rsv.acc_enc_fb3;
                        }

	
						m_ctl->pcmd_set_real						=	0;
						m_ctl->pcmd_set_real_lst					=	0;
						
                        ltmp                                        =   m_ctl->prm.fix_pos - p_sev->cur.rsv.pos;
                        m_ctl->abs_pos_ofst                         =   (p_sev->pos.seq.prm.posr_dir == 0) ? ltmp : -ltmp;

                        m_ctl->acc_dpcmd_out                        =   0;
                        m_ctl->acc_dpcmd                            =   0;
//-----------------------------------------------------------------------------------------------------------------------------
                        if (m_ctl->prm.cfg_opt.bit.FIXA == TRUE)
                        {
                            KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_ctl->prm.nom_max_spd, m_ctl->prm.nom_acc, m_ctl->prm.nom_dec);
                        }

                        m_ctl->prm.sev_mode							=	TRA_PCTL_SERVO;
						break;
					}
				case	FIX_PCTL_SERVO:
					{
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	1;

                        if (m_ctl->prm.cfg_opt2.bit.ENCERRC == TRUE)
                        {
                            m_ctl->acc_mpfb_ec_lst                  =   m_ctl->acc_mpfb_ec;
                        }
                        else
                        {
                            m_ctl->acc_mpfb_ec                      =   p_sev->cur.rsv.acc_enc_fb2;
                            m_ctl->acc_mpfb_ec_lst                  =   p_sev->cur.rsv.acc_enc_fb2;
                        }

                        m_ctl->acc_spfb_ec                          =   p_sev->cur.rsv.acc_enc_fb3;
                        m_ctl->acc_spfb_ec_lst                      =   p_sev->cur.rsv.acc_enc_fb3;

                        lltmp                                       =	m_ctl->prm.fix_pos + m_ctl->prm.zcap_pos - p_sev->cur.rsv.pos;

                        lltmp                                       =   (lltmp >= p_sev->cur.rsv.prm.line_num_3) ?  (lltmp - p_sev->cur.rsv.prm.line_num_3) : ((lltmp <= (-p_sev->cur.rsv.prm.line_num_3)) ? (lltmp + p_sev->cur.rsv.prm.line_num_3) : lltmp);

                        if (m_ctl->prm.fix_mv_mode == 1)
                        {
							ltmp							=	(lltmp < 0) ? (lltmp + p_sev->cur.rsv.prm.line_num_3) : lltmp;
                        }
                        else if (m_ctl->prm.fix_mv_mode == 2)
                        {
						  	ltmp							=	(lltmp > 0) ? (lltmp - p_sev->cur.rsv.prm.line_num_3) : lltmp;
                        }
                        else
                        {
                            ltmp					=	p_sev->cur.rsv.prm.line_num_3 >> 1;
                            ltmp                    =	(lltmp > ltmp)?(lltmp - p_sev->cur.rsv.prm.line_num_3):((lltmp < -ltmp)?(lltmp + p_sev->cur.rsv.prm.line_num_3):lltmp);
                        }

                        m_ctl->pcmd_fix         =   ((int64)(ltmp) << (24 - p_sev->pos.mkr.prm.pshlx_real)) / (int64)(p_sev->cur.rsv.prm.line_num_3);

						m_ctl->fix_pos_flag		=	FALSE;
//--------------------------------------------------------------------------------------------------------
                        if (m_ctl->prm.cfg_opt.bit.FIXA == TRUE)
                        {
                            KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_ctl->prm.fix_max_spd, m_ctl->prm.fix_acc, m_ctl->prm.fix_dec);
                        }

						m_ctl->prm.sev_mode		=	FIX_PCTL_SERVO;

						break;
					}
				case	TQR_DISCHG_SERVO:
					{
						m_ctl->prm.sev_mode		=	TQR_DISCHG_SERVO;

						break;
					}
                case    HOME_VCTL_SERVO:
                    {
                        KpiInitMechHomeSeachVar(&p_sev->mfj);
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
                        m_ctl->prm.sev_mode     =   HOME_VCTL_SERVO;
                        break;
                    }
                case    PRES_FCTL_SERVO:
                    {
                        KpiInitPreLoopVar(&p_sev->prec, &p_sev->cur);
                        m_ctl->prm.sev_mode     =   PRES_FCTL_SERVO;
                        break;
                    }
				default:
					{
						break;
					}
                }
            }

            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	case	OPEN_VCTL_SERVO:
		{
			m_ctl->prm.pov_mode			=	VEL_CTL_POSCLD;

			switch (m_ctl->prm.vsrc_sel)
			{
			case	PC_USER_VCMD:
				{
					m_ctl->vcmd_in		=	p_task->spd_ref;
					break;
				}
			case	DSP_SET_VCMD:
				{
					if ((m_ctl->prm.vcmd_set_inx >= 0) && (m_ctl->prm.vcmd_set_inx < VEL_CMD_SET_NUM))
					{
						m_ctl->vcmd_in		=	m_ctl->prm.vcmd_set[m_ctl->prm.vcmd_set_inx];
					}
					else
					{
						m_ctl->vcmd_in		=	0;
					}
					break;
				}
			case	LINK_NET_VCMD:
				{
					SclGetCycCmdVelRef(&m_ctl->vcmd_in, p_sev->cur.prm.axis_sn);	
                    if ((p_sev->cur.prm.mask_flag.bit.TQCP	==	0) && (m_ctl->prm.cfg_opt.bit.PVTQR == FALSE))
					{
						SclGetCycCmdTqrRef(&m_ctl->ccmd_in, p_sev->cur.prm.axis_sn);

						m_ctl->ccmd_out					=	IQMpyGain30(m_ctl->ccmd_in, m_ctl->prm.kccmd_to_iqr);
						ltmp							=	(m_ctl->prm.ccmd_dir == POSITIVE_DIR_CCMD) ? m_ctl->ccmd_out : -m_ctl->ccmd_out;

						m_ctl->iq_cmd					=	IQSatLimit(ltmp, 32767, -32767);	
					}					
					break;
				}
			case	ANALOG_VCMD:
				{
                    HalGetVoltageCmdSensorValue(&p_sev->pos.apio.vadc_in, p_sev->cur.prm.axis_sn);
//------------------------------------------------------------------------------------------------------------------------------
                    ltmp    =   p_sev->pos.apio.vadc_in - p_sev->pos.apio.prm.k_vadc_ofst;

                    if ((p_sev->pos.apio.prm.mask_flag.bit.AIDZ == TRUE) && (ltmp < p_sev->cur.adc.prm.t_rtf_ofst) && (ltmp > (-p_sev->cur.adc.prm.t_rtf_ofst)))
                    {
                        ltmp                                    =   0;
                    }

                    ltmp                        =	IQmpy(ltmp, p_sev->pos.apio.prm.k_vadc_to_cmd, 12);

                    p_sev->pos.apio.vadc_out	=	IQSatLimit(ltmp, 32767, -32767);

                    m_ctl->vcmd_in              =	((int32)(p_sev->pos.apio.vadc_out) << 9);
					break;
				}
            case    EMBED_APP_VCMD:
                {
                    m_ctl->vcmd_in              =   p_sev->ebap.vel_target;
                    break;
                }
            case    PROF_VEL_NET_SET_VCMD:
                {
                    SclGetCycCmdVelRef(&m_ctl->dpcmd_tmp, p_sev->cur.prm.axis_sn);

                    lltmp                           =   ((int64)(m_ctl->dpcmd_tmp) * (int64)(m_ctl->prm.k_prof_vtrg_to_vmd)) >> 12;

                    m_ctl->vcmd_in                  =   IQSatLimit(lltmp, 0x1000000, -0x1000000);
                    m_ctl->iq_cmd                   =   0;

                    break;
                }
            case    EXCI_SIG_VCMD:
                {
                    m_ctl->vcmd_in                  =	p_task->spd_ref;

                    KpiExciSigProdIsr(&p_sev->vel.idf, &tmp);

                    m_ctl->ccmd_out                 =	IQSatLimit(tmp, 15000, -15000);
                    m_ctl->iq_cmd					=	m_ctl->ccmd_out;
                    break;
                }
			default:
				{
					m_ctl->vcmd_in		=	0;
					break;
				}
			}

			m_ctl->vcmd_in		=	(m_ctl->prm.velr_dir == POSITIVE_DIR_VCMD) ? m_ctl->vcmd_in : (-m_ctl->vcmd_in);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            if ((m_ctl->prm.cfg_opt.bit.IOLIM != FALSE) || (m_ctl->prm.mask_flag.bit.SFPL != FALSE))
            {
                if ((p_sev->pos.apio.pos_lim_io_flag == TRUE) || (m_ctl->soft_pos_lim_flag == TRUE))
                {
                    if (m_ctl->vcmd_in > 0)
                    {
                        m_ctl->vcmd_in                        =   0;
                    }
                    else
                    {
                        m_ctl->vcmd_in                        =   m_ctl->vcmd_in;
                    }
                }
                else if ((p_sev->pos.apio.neg_lim_io_flag == TRUE) || (m_ctl->soft_neg_lim_flag == TRUE))
                {
                    if (m_ctl->vcmd_in < 0)
                    {
                        m_ctl->vcmd_in                        =   0;
                    }
                    else
                    {
                        m_ctl->vcmd_in                        =   m_ctl->vcmd_in;
                    }
                }
            }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if (m_ctl->prm.sev_mode	!= m_ctl->prm.sev_mode_tmp)
			{
				m_ctl->stop_flag		=	FALSE;
				m_ctl->prm.sev_mode		=	STOP_VCTL_SERVO;
			}
			break;
		}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	case	CLOSED_VCTL_SERVO:
		{
			m_ctl->prm.pov_mode			=	VEL_CTL_POSCLD;

			switch (m_ctl->prm.vsrc_sel)								// no DSP_SET_VCMD mode
			{
			case	PC_USER_VCMD:
				{
					m_ctl->vcmd_in		=	p_task->spd_ref;
					break;
				}
			case	LINK_NET_VCMD:
				{
					SclGetCycCmdVelRef(&m_ctl->vcmd_in, p_sev->cur.prm.axis_sn);	
					
                    if ((p_sev->cur.prm.mask_flag.bit.TQCP	==	0) && (m_ctl->prm.cfg_opt.bit.PVTQR == FALSE))
					{
						SclGetCycCmdTqrRef(&m_ctl->ccmd_in, p_sev->cur.prm.axis_sn);

						m_ctl->ccmd_out					=	IQMpyGain30(m_ctl->ccmd_in, m_ctl->prm.kccmd_to_iqr);
						ltmp							=	(m_ctl->prm.ccmd_dir == POSITIVE_DIR_CCMD) ? m_ctl->ccmd_out : -m_ctl->ccmd_out;

						m_ctl->iq_cmd					=	IQSatLimit(ltmp, 32767, -32767);	
					}
					break;
				}
			case	ANALOG_VCMD:
				{
                    HalGetVoltageCmdSensorValue(&p_sev->pos.apio.vadc_in, p_sev->cur.prm.axis_sn);
                    ltmp    =   p_sev->pos.apio.vadc_in - p_sev->pos.apio.prm.k_vadc_ofst;

                    if ((p_sev->pos.apio.prm.mask_flag.bit.AIDZ == TRUE) && (ltmp < p_sev->cur.adc.prm.t_rtf_ofst) && (ltmp > (-p_sev->cur.adc.prm.t_rtf_ofst)))
                    {
                            ltmp                                    =   0;
                    }

                    ltmp                        =	IQmpy(ltmp, p_sev->pos.apio.prm.k_vadc_to_cmd, 12);

                    p_sev->pos.apio.vadc_out	=	IQSatLimit(ltmp, 32767, -32767);

                    m_ctl->vcmd_in              =	((int32)(p_sev->pos.apio.vadc_out) << 9);
					break;
				}
            case    EXCI_SIG_VCMD:
                {
                    KpiExciSigProdIsr(&p_sev->vel.idf, &tmp);

                    if (m_ctl->prm.cfg_opt.bit.PVTQR == FALSE)
                    {
                        m_ctl->vcmd_in                  =	0;
                        m_ctl->ccmd_out                 =	IQSatLimit(tmp, 15000, -15000);
                        m_ctl->iq_cmd					=	m_ctl->ccmd_out;
                    }
                    else
                    {
                        m_ctl->vcmd_in                  =   (int32)(tmp) << 10;
                        m_ctl->iq_cmd                   =   0;
                    }

                    break;
                }
			default:
				{
					m_ctl->vcmd_in		=	0;
					break;
				}
			}

			m_ctl->vcmd_in		=	(m_ctl->prm.velr_dir == POSITIVE_DIR_VCMD) ? m_ctl->vcmd_in : (-m_ctl->vcmd_in);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            if ((m_ctl->prm.cfg_opt.bit.IOLIM != FALSE) || (m_ctl->prm.mask_flag.bit.SFPL != FALSE))
            {
                if ((p_sev->pos.apio.pos_lim_io_flag == TRUE) || (m_ctl->soft_pos_lim_flag == TRUE))
                {
                    if (m_ctl->vcmd_in > 0)
                    {
                        m_ctl->vcmd_in                        =   IQRmpFilter(0, m_ctl->vcmd_in, p_sev->vel.vrf.prm.delt_rmp);
                    }
                    else
                    {
                        m_ctl->vcmd_in                        =   m_ctl->vcmd_in;
                    }
                }
                else if ((p_sev->pos.apio.neg_lim_io_flag == TRUE )|| (m_ctl->soft_neg_lim_flag == TRUE))
                {
                    if (m_ctl->vcmd_in < 0)
                    {
                        m_ctl->vcmd_in                        =   IQRmpFilter(0, m_ctl->vcmd_in, p_sev->vel.vrf.prm.delt_rmp);
                    }
                    else
                    {
                        m_ctl->vcmd_in                        =   m_ctl->vcmd_in;
                    }
                }
            }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			if (m_ctl->prm.sev_mode	!= m_ctl->prm.sev_mode_tmp)
			{
				m_ctl->stop_flag		=	FALSE;
				m_ctl->prm.sev_mode		=	STOP_VCTL_SERVO;
			}
			break;
		}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	case	FIX_PCTL_SERVO:
		{
            if ((m_ctl->prm.mask_flag.bit.GTRY == FALSE) || (m_ctl->prm.cfg_opt.bit.GTSHM == FALSE))
            {
                if (m_ctl->prm.mask_flag.bit.LINC   ==  FALSE)
                {
                    m_ctl->prm.pov_mode			=	POS_CTL_POSCLD;
                }
                else
                {
                    m_ctl->prm.pov_mode         =   NOL_CTL_POSCLD;
                }
            }
            else
            {
                m_ctl->prm.pov_mode         =   GTY_CTL_POSCLD;
            }

            m_ctl->enc_err_cmp_msk_flag                 =   TRUE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if (p_sev->mfj.prm.home_type != HOME_TYPE_NUM_35_DS402)
            {
                m_ctl->pcmd_in				=	m_ctl->pcmd_fix;
                p_sev->pos.mkr.pfPcmdMaker(&p_sev->pos.mkr,m_ctl->pcmd_in, &m_ctl->dpcmd_in);
                m_ctl->dpcmd				=	m_ctl->dpcmd_in;
//--------------------------------------------------------------------------------------------------------
                if (p_sev->mfj.prm.home_type == 0)
                {
                    lltmp						=	m_ctl->prm.fix_pos + m_ctl->prm.zcap_pos - p_sev->cur.rsv.pos;
                    ltmp						=	p_sev->cur.rsv.prm.line_num_3 >> 1;
                    m_ctl->fix_pos_err			=	(lltmp > ltmp)?(lltmp - p_sev->cur.rsv.prm.line_num_3):((lltmp < -ltmp)?(lltmp + p_sev->cur.rsv.prm.line_num_3):lltmp);
                }
                else
                {
                    if ((m_ctl->prm.mask_flag.bit.GTRY == FALSE) || (m_ctl->prm.cfg_opt.bit.GTSHM == FALSE))
                    {
                        lltmp                      =	p_sev->mfj.home_pos + p_sev->mfj.prm.home_pos_offset - p_sev->cur.rsv.acc_enc_fb2;
                        m_ctl->fix_pos_err         =   lltmp;
                    }
                    else
                    {
                        m_ctl->mst_home_err                         =   (p_sev->mfj.home_pos  - p_sev->cur.rsv.acc_enc_fb2 + p_sev->mfj.prm.home_pos_offset);
                        m_ctl->slv_home_err                         =   (p_sev->mfj.home_pos_slave - p_sev->cur.rsv.acc_enc_fb3);

                        lltmp                                       =   (m_ctl->mst_home_err + m_ctl->slv_home_err + 1) >> 1;
                        m_ctl->fix_pos_err                          =   lltmp;
                    }
                }
            }
            else
            {
                m_ctl->dpcmd_in             =   0;
                m_ctl->dpcmd				=	m_ctl->dpcmd_in;
                m_ctl->fix_pos_err          =   0;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
			lltmp						=	IQAbsCal(m_ctl->fix_pos_err);

			m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

            if ((m_ctl->fix_pos_flag !=	TRUE) && (lltmp < m_ctl->prm.fix_err_lim) && (m_ctl->abs_spd <= m_ctl->prm.stop_vel_lim))
			{
                m_ctl->fix_pos_cnt++;

                if (m_ctl->fix_pos_cnt >= m_ctl->prm.fix_pos_times)
                {
                    m_ctl->fix_pos_flag                         =	TRUE;
                    m_ctl->fix_pos_cnt                          =	0;
                    p_sev->cur.rsv.sts_flag.bit.CLR_ENC_ACC     =   TRUE;
                }
			}
//-------------------------------------------------------------------------------------------------------
            if ((m_ctl->fix_pos_flag == TRUE) && (m_ctl->prm.sev_mode != m_ctl->prm.sev_mode_tmp))
			{
				switch (m_ctl->prm.sev_mode_tmp)
				{
				case	OPEN_VCTL_SERVO:
					{
						m_ctl->prm.sev_mode							=	OPEN_VCTL_SERVO;
						p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
						break;
					}
				case	CLOSED_VCTL_SERVO:
					{
						m_ctl->prm.sev_mode							=	CLOSED_VCTL_SERVO;
						p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	1;
						break;
					}
				case	TRA_PCTL_SERVO:
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	1;
//////////////////////////////////////////////////////////////////////////////////////////////						
    					switch (m_ctl->prm.psrc_sel)
    					{
                            case	EMBED_APP_PCMD:
        					{
                                m_ctl->pcmd_in                     =   0;
                                m_ctl->pcmd_in_lst                 =   0;
            					break;
        					}
        					case	DSP_MAKER_PCMD:
        					{
            					m_ctl->pcmd_in				=	0;
            					m_ctl->pcmd_in_lst			=	0;
            					break;
        					}
        					case	LINK_NET_PCMD:
        					{
            					SclGetCycCmdPosRef(&m_ctl->pcmd_in, p_sev->cur.prm.axis_sn);
            					m_ctl->pcmd_in_lst			=	m_ctl->pcmd_in;

            					break;
        					}
        					case	PULSE_DIR_PCMD:
        					{
            					HalGetPulsePositionCommand(&ltmp, p_sev->cur.prm.axis_sn);
            					m_ctl->pcmd_in				=	ltmp;
            					m_ctl->pcmd_in_lst			=	ltmp;
								m_ctl->pcmd_out				=	ltmp;
								m_ctl->pcmd_out_lst			=	ltmp;
			
            					break;
        					}
        					case    IO_POINT_SET_PCMD:
        					{
            					m_ctl->pcmd_in				=	0;
            					m_ctl->pcmd_in_lst			=	0;		 
								m_ctl->pc_pcmd_set			=	0;								
            					break;
        					}
							case	IO_TASK_SET_PCMD:
							{
            					m_ctl->pcmd_in				=	0;
            					m_ctl->pcmd_in_lst			=	0;		
								m_ctl->pc_pcmd_set			=	0;
            					break;							  	
							}
        					default:
        					{                
            					m_ctl->pcmd_in				=	0;
            					m_ctl->pcmd_in_lst			=	0;
            					break;
        					}
    					}
//////////////////////////////////////////////////////////////////////////////////////					
                        if ((p_sev->cur.rsv.prm.mask_flag.bit.EOFS == TRUE) && (m_ctl->prm.mask_flag.bit.ERRC == TRUE))
                        {
                            lltmp                               =   ((int64)(p_sev->cur.rsv.prm.err_comp_ofst) << 24) / (int64)(p_sev->cur.rsv.prm.line_num_pctl);
                            m_ctl->acc_pcmd                     =   (m_ctl->prm.posr_dir == POSITIVE_DIR_PCMD) ? lltmp : (-lltmp);
                            KpiErrCompAccPcmdEcCal(m_ctl);
							m_ctl->acc_pcmd_ec_lst				=	m_ctl->acc_pcmd_ec;
                        }
                        else
                        {
                            m_ctl->acc_pcmd                	 			=   0;
                            m_ctl->acc_pcmd_ec              			=   0;
   							m_ctl->acc_pcmd_ec_lst          			=   0;							
                        }

						m_ctl->pcmd_set_real						=	0;
						m_ctl->pcmd_set_real_lst					=	0;
						
                        ltmp                                        =   m_ctl->prm.fix_pos - p_sev->cur.rsv.pos;
                        m_ctl->abs_pos_ofst                         =   (p_sev->pos.seq.prm.posr_dir == 0) ? ltmp : -ltmp;

                        m_ctl->acc_dpcmd_out                        =   0;
                        m_ctl->acc_dpcmd                            =   0;
//------------------------------------------------------------------------------------------------------------------------------
                        if (m_ctl->prm.cfg_opt2.bit.ENCERRC == TRUE)
                        {
                            m_ctl->acc_mpfb_ec_lst                      =   m_ctl->acc_mpfb_ec;
                        }
//------------------------------------------------------------------------------------------------------------------------------
                        if (m_ctl->prm.cfg_opt.bit.FIXA == TRUE)
                        {
                            KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_ctl->prm.nom_max_spd, m_ctl->prm.nom_acc, m_ctl->prm.nom_dec);
                        }

                        m_ctl->prm.sev_mode							=	TRA_PCTL_SERVO;
						break;
					}
				case	FIX_PCTL_SERVO:
					{
						break;
					}
				case	HOME_VCTL_SERVO:
					{
					  	if ((m_ctl->opera_en_flag_lst == FALSE) && (p_sev->pos.apio.opera_en_flag == TRUE))
						{
						 	KpiInitMechHomeSeachVar(&p_sev->mfj);
                        	p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
						
                        	m_ctl->prm.sev_mode     =   HOME_VCTL_SERVO;
						}

						break;
					}	
				case	PAUSE_PCTL_SERVO:
					{
						break;
					}
				default:
					{
						m_ctl->stop_flag		=	FALSE;
						m_ctl->prm.sev_mode		=	STOP_VCTL_SERVO;
						break;
					}
				}
			}
			else
			{
            	if ((m_ctl->prm.sev_mode_tmp == STOP_VCTL_SERVO) || (m_ctl->prm.sev_mode_tmp == PAUSE_PCTL_SERVO))
            	{
				  	m_ctl->stop_flag        =	FALSE;
                	m_ctl->prm.sev_mode     =   STOP_VCTL_SERVO;
            	}			  
			}
//---------------------------------------------------------------------------------------------------------				
			m_ctl->opera_en_flag_lst			=	p_sev->pos.apio.opera_en_flag;
//--------------------------------------------------------------------------------------------------------
	
			break;
		}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	case	TRA_PCTL_SERVO:
		{
//---------------------------------------------------------------------------------------------------------
            if (m_ctl->prm.mask_flag.bit.GTRY == FALSE)
            {
                if (m_ctl->prm.mask_flag.bit.LINC   ==  FALSE)
                {
                    m_ctl->prm.pov_mode			=	POS_CTL_POSCLD;
                }
                else
                {
                    m_ctl->prm.pov_mode         =   NOL_CTL_POSCLD;
                }
            }
            else
            {
                m_ctl->prm.pov_mode         =   GTY_CTL_POSCLD;
            }

            m_ctl->enc_err_cmp_msk_flag                 =   FALSE;
//---------------------------------------------------------------------------------------------------------
			switch (m_ctl->prm.psrc_sel)
			{
            case	EMBED_APP_PCMD:
				{
                    if (m_ctl->eap_prof_bypas_flag != TRUE)
                    {
                        if ((p_sev->ebap.prm.app_sel == FORCE_POS_APP_EIPM) && (p_sev->ebap.fpc.prm.ext_mode == CSP_FP_MODE_FPEM) && (p_sev->ebap.fpc.work_mode == CSP_EXM_STAGE_FPCM))
                        {
                            SclGetCycCmdPosRef(&m_ctl->pcmd_in, p_sev->cur.prm.axis_sn);

                            lltmp					=	m_ctl->pcmd_in - m_ctl->pcmd_in_lst;
                            lltmp					=	(lltmp > (int64)(0x800000))?(lltmp - (int64)(0x1000000)):((lltmp < -(int64)(0x800000))?(lltmp + (int64)(0x1000000)):lltmp);

                            if (m_ctl->prm.cfg_opt.bit.GLKDIR == TRUE)
                            {
                                lltmp				=	-lltmp;
                            }
					
                            if (m_ctl->prm.mask_flag.bit.LGEAR == TRUE)
                            {
                                ltmp					=	IQSatLimit(lltmp, 0x7fffff, -0x7fffff);
                                p_sev->pos.gear.pfPfbElecGear(&p_sev->pos.gear, &ltmp, &m_ctl->dpcmd_in);						
                            }
                            else
                            {
                                m_ctl->dpcmd_in			=	IQSatLimit(lltmp, 0x7fffff, -0x7fffff);					  	
                            }
									
					
                            m_ctl->pcmd_in_lst		=	m_ctl->pcmd_in;              
                        }
                        else
                        {
                            m_ctl->pcmd_in                      =	p_sev->ebap.pos_target;
                            KpiPcmdMaker(&p_sev->pos.mkr, m_ctl->pcmd_in, &m_ctl->dpcmd_in);
                        }
                    }
                    else
                    {
                        m_ctl->dpcmd_in                 =   0;
                    }

					break;
				}
			case	DSP_MAKER_PCMD:
				{
					if (m_ctl->prm.rec_mov_en == FALSE)
					{
                        m_ctl->pcmd_in              =	0;
                        m_ctl->mov_rec_state        =   FORWARD_DIR_PREC;
                        m_ctl->mov_delay_cnt        =   0;
					}
					else if (m_ctl->prm.move_mode == 0)
					{
						m_ctl->pcmd_in			=	p_task->pos_ref;
					}
					else
					{
						switch (m_ctl->mov_rec_state)
						{
						case	FORWARD_DIR_PREC:
							{
								m_ctl->pcmd_in			=	p_task->pos_ref;
								
								if (p_sev->pos.mkr.var.endf == TRUE)
								{
									m_ctl->mov_rec_state	=	F2B_WAIT_PREC;
									m_ctl->mov_delay_cnt	=	0;
								}
								break;
							}
						case	F2B_WAIT_PREC:
							{
                                if (p_sev->pos.mkr.var.endf == TRUE)
                                {
                                    m_ctl->mov_delay_cnt++;
                                }

                                if ((m_ctl->mov_delay_cnt > m_ctl->prm.move_delay_times))
								{
									m_ctl->mov_delay_cnt		=	0;
									m_ctl->mov_rec_state		=	BACKWARD_DIR_PREC;
								}

                                m_ctl->pcmd_in				=	p_task->pos_ref;

								break;
							}
						case	BACKWARD_DIR_PREC:
							{
                                if (m_ctl->prm.move_mode == 2)
                                {
                                    m_ctl->pcmd_in          =   -p_task->pos_ref;
                                }
                                else
                                {
                                    m_ctl->pcmd_in			=	0;                                    
                                }

								if (p_sev->pos.mkr.var.endf == TRUE)
								{
									m_ctl->mov_rec_state	=	B2F_WAIT_PREC;
									m_ctl->mov_delay_cnt	=	0;
								}
								break;
							}
						case	B2F_WAIT_PREC:
							{
                                if (p_sev->pos.mkr.var.endf == TRUE)
                                {
                                    m_ctl->mov_delay_cnt++;
                                }

                                if ((m_ctl->mov_delay_cnt > m_ctl->prm.move_delay_times))
								{
									m_ctl->mov_delay_cnt		=	0;
									m_ctl->mov_rec_state		=	FORWARD_DIR_PREC;
								}

                                if (m_ctl->prm.move_mode == 2)
                                {
                                    m_ctl->pcmd_in          =   -p_task->pos_ref;
                                }
                                else
                                {
                                    m_ctl->pcmd_in			=	0;                                    
                                }
                                
								break;
							}
						default:
							{
								m_ctl->pcmd_in					=	0;
								m_ctl->mov_delay_cnt			=	0;
								m_ctl->mov_rec_state			=	FORWARD_DIR_PREC;

								break;
							}
						}
					}

					p_sev->pos.mkr.pfPcmdMaker(&p_sev->pos.mkr,m_ctl->pcmd_in, &m_ctl->dpcmd_in);

					break;
				}
			case	LINK_NET_PCMD:
				{
					SclGetCycCmdPosRef(&m_ctl->pcmd_in, p_sev->cur.prm.axis_sn);

					lltmp					=	m_ctl->pcmd_in - m_ctl->pcmd_in_lst;
                    lltmp					=	(lltmp > (int64)(0x800000))?(lltmp - (int64)(0x1000000)):((lltmp < -(int64)(0x800000))?(lltmp + (int64)(0x1000000)):lltmp);

					if (m_ctl->prm.cfg_opt.bit.GLKDIR == TRUE)
					{
					  	lltmp				=	-lltmp;
					}
					
					if (m_ctl->prm.mask_flag.bit.LGEAR == TRUE)
					{
					  	ltmp					=	IQSatLimit(lltmp, 0x7fffff, -0x7fffff);
						p_sev->pos.gear.pfPfbElecGear(&p_sev->pos.gear, &ltmp, &m_ctl->dpcmd_in);						
					}
					else
					{
                    	m_ctl->dpcmd_in			=	IQSatLimit(lltmp, 0x7fffff, -0x7fffff);					  	
					}
									
					
					m_ctl->pcmd_in_lst		=	m_ctl->pcmd_in;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                    if ((p_sev->cur.prm.mask_flag.bit.TQCP	==	0) && (m_ctl->prm.cfg_opt.bit.PVTQR == FALSE))
					{
						SclGetCycCmdTqrRef(&m_ctl->ccmd_in, p_sev->cur.prm.axis_sn);

						m_ctl->ccmd_out					=	IQMpyGain30(m_ctl->ccmd_in, m_ctl->prm.kccmd_to_iqr);
						ltmp							=	(m_ctl->prm.ccmd_dir == POSITIVE_DIR_CCMD) ? m_ctl->ccmd_out : -m_ctl->ccmd_out;

						m_ctl->iq_cmd					=	IQSatLimit(ltmp, 32767, -32767);	
					}
//----------------------------------------------------------------------------------------------------------------------------------------------------
                    if (m_ctl->dpcmd_in !=  0)
                    {
                        m_ctl->pcmd_set_reached_flag    =   FALSE;
                        m_ctl->fix_pos_cnt              =   0;
                    }
                    else if (m_ctl->pcmd_set_reached_flag == FALSE)
                    {
                        lltmp						=	IQAbsCal(p_sev->pos.ctl.err);
                        m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

                        if ((lltmp <= m_ctl->prm.fix_err_lim) && (m_ctl->abs_spd < m_ctl->prm.stop_vel_lim))
                        {
                            m_ctl->fix_pos_cnt++;
                            if (m_ctl->fix_pos_cnt >= m_ctl->prm.fix_pos_times)
                            {
                                m_ctl->pcmd_set_reached_flag                =	TRUE;
                                m_ctl->fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {;}
//----------------------------------------------------------------------------------------------------------------------------------------------------
					break;
				}
			case	PULSE_DIR_PCMD:
				{
                    HalGetPulsePositionCommand(&m_ctl->pcmd_out, p_sev->cur.prm.axis_sn);
					
					ltmp						=	m_ctl->pcmd_out - m_ctl->pcmd_out_lst;				
                    p_sev->pos.gear.pfPfbElecGear(&p_sev->pos.gear, &ltmp, &m_ctl->dpcmd_in);
					
					m_ctl->pcmd_out_lst			=	m_ctl->pcmd_out;
//----------------------------------------------------------------------------------------------------------------------------------------------------
                    if (m_ctl->dpcmd_in !=  0)
                    {
                        m_ctl->pcmd_set_reached_flag    =   FALSE;
                        m_ctl->fix_pos_cnt              =   0;
                    }
                    else if (m_ctl->pcmd_set_reached_flag == FALSE)
                    {
                        lltmp						=	IQAbsCal(p_sev->pos.ctl.err);
                        m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

                        if ((lltmp <= m_ctl->prm.fix_err_lim) && (m_ctl->abs_spd < m_ctl->prm.stop_vel_lim))
                        {
                            m_ctl->fix_pos_cnt++;
                            if (m_ctl->fix_pos_cnt >= m_ctl->prm.fix_pos_times)
                            {
                                m_ctl->pcmd_set_reached_flag                =	TRUE;
                                m_ctl->fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {;}
//----------------------------------------------------------------------------------------------------------------------------------------------------

					break;
				}
            case    PT_INTERP_PCMD:
                {
                    if (m_ctl->prm.cfg_opt.bit.PTSYN == FALSE)
                    {
                        p_sev->pos.ptip.flag.bit.SYNC	=	HalGetPtSyncModal();
                    }
                    else
                    {
                        p_sev->pos.ptip.flag.bit.SYNC   =   TRUE;
                    }
//----------------------------------------------------------------------------------------------------------------------------------------------------
                    if ((p_sev->pos.ptip.flag.bit.EN == TRUE) && (p_sev->pos.ptip.flag.bit.SYNC == TRUE) && (p_sev->pos.ptip.flag.bit.EMPTY == FALSE))
                    {
                        KpiPtInterpolated(&p_sev->pos.ptip, &ltmp, p_sev->cur.prm.axis_sn);
																
						if (p_sev->pos.ptip.flag.bit.EMPTY == FALSE)
						{
							m_ctl->dpcmd_in			=		ltmp;				  	
						}	
						else
						{
                        	m_ctl->dpcmd_in         =   	IQRmpFilter(0, m_ctl->dpcmd_in, m_ctl->prm.vpdec);						  	
						}							
                    }
                    else
                    {
                        m_ctl->dpcmd_in               		=   IQRmpFilter(0, m_ctl->dpcmd_in, m_ctl->prm.vpdec);
                        p_sev->pos.ptip.dpcmd               =   m_ctl->dpcmd_in << 8;
                        p_sev->pos.ptip.dpcmd_acc           =	p_sev->pos.ptip.dpcmd << 8;
                        p_sev->pos.ptip.avg_dpos_lst        =   p_sev->pos.ptip.dpcmd;
                    }

                    break;
                }
            case    IO_POINT_SET_PCMD:
                {
                    if (m_ctl->pcmd_set_reached_flag == FALSE)
                    {
                        lltmp						=	IQAbsCal(p_sev->pos.ctl.err);
                        m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

                        if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= m_ctl->prm.fix_err_lim) && (m_ctl->abs_spd < m_ctl->prm.stop_vel_lim))
                        {
                            m_ctl->fix_pos_cnt++;
                            if (m_ctl->fix_pos_cnt >= m_ctl->prm.fix_pos_times)
                            {
                                m_ctl->pcmd_set_reached_flag                =	TRUE;
                                m_ctl->fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {
//-----------------------------------------------------------------------------------------------------------
                        if ((m_ctl->opera_en_flag_lst == FALSE) && (p_sev->pos.apio.opera_en_flag == TRUE))
                        {
                            m_ctl->prm.pcmd_set_inx             =   IQSatLimit(p_sev->pos.apio.pp_io_inx, 255, 0);
                            
                            pcmd_set_tmp                        =   m_ctl->prm.pcmd_set[p_sev->pos.apio.pp_io_inx];

                            if (p_sev->pos.apio.prm.mask_flag.bit.POD == 0)
                            {
                                ltmp2                       		=   (int32)(1) << (24 - p_sev->pos.mkr.prm.pshlx_real);
                            }
                            else
                            {
                                ltmp2                               =   36000;
                            }
//-----------------------------------------------------------------------------------------------------------
							if (m_ctl->prm.mask_flag.bit.IOABS == 0)
							{
                                if (m_ctl->prm.cfg_opt.bit.IOPPABS == FALSE)
                                {
                                    m_ctl->pcmd_set_real                =   IQAbsCal(pcmd_set_tmp);
                                }
                                else
                                {
                                    ltmp4                               =   IQAbsCal(pcmd_set_tmp);

                                    ltmp3                               =   ((int64)(m_ctl->abs_pos_ofst) * (int64)(ltmp2)) / (int64)(p_sev->cur.rsv.prm.line_num_3);

                                    ltmp4                               =   ltmp4 + ltmp3;

                                    m_ctl->pcmd_set_real                =   (ltmp4 < 0)?(ltmp4 + ltmp2):((ltmp4 >= ltmp2)?(ltmp4 - ltmp2):ltmp4);
                                }
//-----------------------------------------------------------------------------------------------------------
                                switch (m_ctl->prm.pcmd_set_mv_mode)
                                {
                                    case   0:
                                    {
                                        ltmp                        =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        if (ltmp < 0)
                                        {
                                            ltmp                        =   ltmp + ltmp2;
                                        }
                                        break;
                                    }
                                    case   1:
                                    {
                                        ltmp                       =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        if (ltmp > 0)
                                        {
                                            ltmp                        =   ltmp - ltmp2;
                                        }
                                        break;
                                    }
                                    case   3:
                                    {
                                        ltmp                        =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        if (pcmd_set_tmp >= 0)
                                        {
                                            if (ltmp < 0)
                                            {
                                                ltmp                        =   ltmp + ltmp2;
                                            }
                                        }
                                        else
                                        {
                                            if (ltmp > 0)
                                            {
                                                ltmp                        =   ltmp - ltmp2;
                                            }
                                        }
                                        break;
                                    }
                                    default:
                                    {
                                        lltmp2                      =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        ltmp                        =	ltmp2 >> 1;

                                        lltmp                       =	(lltmp2 > ltmp)?(lltmp2 - ltmp2):((lltmp2 < -ltmp)?(lltmp2 + ltmp2):lltmp2);
                                        ltmp                        =   lltmp;
                                        break;
                                    }
                                }

                                m_ctl->pcmd_set_real_lst        =   m_ctl->pcmd_set_real;
							}
//-----------------------------------------------------------------------------------------------------------
							else
							{
                                m_ctl->pcmd_set_real            =   m_ctl->prm.pcmd_set[p_sev->pos.apio.pp_io_inx];

                            	if (m_ctl->prm.pcmd_set_mv_mode == 0)
                            	{		
								  	ltmp						=	m_ctl->pcmd_set_real;
								}
								else
								{
								  	ltmp						=	-m_ctl->pcmd_set_real;		
								}
							}
//-----------------------------------------------------------------------------------------------------------
                            m_ctl->pc_pcmd_set                  =   m_ctl->pc_pcmd_set + ltmp;
							
                            if (p_sev->pos.apio.prm.mask_flag.bit.POD == 0)
                            {
                                m_ctl->pcmd_in                      =   m_ctl->pc_pcmd_set;
                            }
                            else
                            {
                                m_ctl->pcmd_in                      =   (m_ctl->pc_pcmd_set * (int64)(p_sev->pos.mkr.prm.rot_res)) / 36000;
                            }

                            m_ctl->pcmd_set_reached_flag    =   FALSE;
												
                        }
                    }
                    p_sev->pos.mkr.pfPcmdMaker(&p_sev->pos.mkr,m_ctl->pcmd_in, &m_ctl->dpcmd_in);
					m_ctl->opera_en_flag_lst				=	p_sev->pos.apio.opera_en_flag;
                    break;
                }
            case    IO_TASK_SET_PCMD:
                {
//---------------------------------------------------------------------------------------------------------------------------------------------------
                    if (m_ctl->pcmd_set_reached_flag == FALSE)
                    {
                        lltmp						=	IQAbsCal(p_sev->pos.ctl.err);
                        m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

                        if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= m_ctl->prm.fix_err_lim) && (m_ctl->abs_spd < m_ctl->prm.stop_vel_lim))
                        {
                            m_ctl->fix_pos_cnt++;
                            if (m_ctl->fix_pos_cnt >= m_ctl->prm.fix_pos_times)
                            {
                                m_ctl->pcmd_set_reached_flag                =	TRUE;
                                m_ctl->fix_pos_cnt                          =	0;
                            }
                        }
                    }
//---------------------------------------------------------------------------------------------------------------------------------------------------
                    if (((m_ctl->pcmd_set_reached_flag == TRUE) && (p_sev->pos.apio.prm.mask_flag.bit.TNEST == TRUE)) || (p_sev->pos.apio.prm.mask_flag.bit.TNEST == FALSE))
                    {
                        if (p_sev->pos.apio.io_task_en_flag.all != 0)
                        {
                            m_ctl->io_task_en_flag      =   TRUE;
                            if (p_sev->pos.apio.io_task_en_flag.bit.TASK0 == TRUE)
                            {
                                m_ctl->curr_io_task         =   0;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK0       =   FALSE;
                            }
                            else if (p_sev->pos.apio.io_task_en_flag.bit.TASK1 == TRUE)
                            {
                                m_ctl->curr_io_task         =   1;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK1       =   FALSE;
                            }
                            else if (p_sev->pos.apio.io_task_en_flag.bit.TASK2 == TRUE)
                            {
                                m_ctl->curr_io_task         =   2;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK2       =   FALSE;
                            }
                            else if (p_sev->pos.apio.io_task_en_flag.bit.TASK3 == TRUE)
                            {
                                m_ctl->curr_io_task         =   3;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK3       =   FALSE;
                            }
                            else
                            {
                                m_ctl->curr_io_task                             =   0;
                                m_ctl->io_task_en_flag                          =   FALSE;
                                p_sev->pos.apio.io_task_en_flag.all             =   0;
                            }
                        }
                        else
                        {
                            m_ctl->curr_io_task                             =   0;
                            m_ctl->io_task_en_flag                          =   FALSE;
                        }
//--------------------------------------------------------------------------------------------------------------------------------------------------
                        if (m_ctl->io_task_en_flag == TRUE)
                        {
                            KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_ctl->prm.io_task_cfg[m_ctl->curr_io_task].max_spd, \
                                    m_ctl->prm.io_task_cfg[m_ctl->curr_io_task].acc, m_ctl->prm.io_task_cfg[m_ctl->curr_io_task].dec);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                            pcmd_set_tmp                        =    m_ctl->prm.io_task_cfg[m_ctl->curr_io_task].pos_set;

                            if (p_sev->pos.apio.prm.mask_flag.bit.POD == 0)
                            {
                                ltmp2                       		=   (int32)(1) << (24 - p_sev->pos.mkr.prm.pshlx_real);
                            }
                            else
                            {
                                ltmp2                               =   36000;
                            }

                            if (m_ctl->prm.mask_flag.bit.IOABS == 0)
                            {
                                if (m_ctl->prm.cfg_opt.bit.IOPPABS == FALSE)
                                {
                                    m_ctl->pcmd_set_real                =   IQAbsCal(pcmd_set_tmp);
                                }
                                else
                                {
                                    ltmp4                               =   IQAbsCal(pcmd_set_tmp);

                                    ltmp3                               =   ((int64)(m_ctl->abs_pos_ofst) * (int64)(ltmp2)) / (int64)(p_sev->cur.rsv.prm.line_num_3);

                                    ltmp4                               =   ltmp4 + ltmp3;

                                    m_ctl->pcmd_set_real                =   (ltmp4 < 0)?(ltmp4 + ltmp2):((ltmp4 >= ltmp2)?(ltmp4 - ltmp2):ltmp4);
                                }
//-----------------------------------------------------------------------------------------------------------
                                switch (m_ctl->prm.pcmd_set_mv_mode)
                                {
                                    case   0:
                                    {
                                        ltmp                        =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        if (ltmp < 0)
                                        {
                                            ltmp                        =   ltmp + ltmp2;
                                        }
                                        break;
                                    }
                                    case   1:
                                    {
                                        ltmp                       =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        if (ltmp > 0)
                                        {
                                            ltmp                        =   ltmp - ltmp2;
                                        }
                                        break;
                                    }
                                    case   3:
                                    {
                                        ltmp                        =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        if (pcmd_set_tmp >= 0)
                                        {
                                            if (ltmp < 0)
                                            {
                                                ltmp                        =   ltmp + ltmp2;
                                            }
                                        }
                                        else
                                        {
                                            if (ltmp > 0)
                                            {
                                                ltmp                        =   ltmp - ltmp2;
                                            }
                                        }
                                        break;
                                    }
                                    default:
                                    {
                                        lltmp2                      =   m_ctl->pcmd_set_real - m_ctl->pcmd_set_real_lst;
                                        ltmp                        =	ltmp2 >> 1;

                                        lltmp                       =	(lltmp2 > ltmp)?(lltmp2 - ltmp2):((lltmp2 < -ltmp)?(lltmp2 + ltmp2):lltmp2);
                                        ltmp                        =   lltmp;
                                        break;
                                    }
                                }

                                m_ctl->pcmd_set_real_lst        =   m_ctl->pcmd_set_real;
                            }
                            else
                            {
                                m_ctl->pcmd_set_real                =    m_ctl->prm.io_task_cfg[m_ctl->curr_io_task].pos_set;
                                if (m_ctl->prm.pcmd_set_mv_mode == 0)
                                {
                                    ltmp						=	m_ctl->pcmd_set_real;
                                }
                                else
                                {
                                    ltmp						=	-m_ctl->pcmd_set_real;
                                }
                            }

                            m_ctl->pc_pcmd_set                  =   m_ctl->pc_pcmd_set + ltmp;

                            if (p_sev->pos.apio.prm.mask_flag.bit.POD == 0)
                            {
                                m_ctl->pcmd_in                      =   m_ctl->pc_pcmd_set;
                            }
                            else
                            {
                                m_ctl->pcmd_in                      =   (m_ctl->pc_pcmd_set * (int64)(p_sev->pos.mkr.prm.rot_res)) / 36000;
                            }

                            m_ctl->pcmd_set_reached_flag        =   FALSE;

                            m_ctl->pcmd_set_real_lst            =   m_ctl->pcmd_set_real;
                            m_ctl->io_task_en_flag              =   FALSE;
//---------------------------------------------------------------------------------------------------------------------------------------------------
                        }
                    }
//---------------------------------------------------------------------------------------------------------------------------------------------------
                    p_sev->pos.mkr.pfPcmdMaker(&p_sev->pos.mkr, m_ctl->pcmd_in, &m_ctl->dpcmd_in);
                    break;
                }
            case    PC_POINT_SET_PCMD:
            {
//---------------------------------------------------------------------------------------------------------------------------------------------------
                if (m_ctl->pcmd_set_reached_flag == FALSE)
                {
                    lltmp						=	IQAbsCal(p_sev->pos.ctl.err);
                    m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

                    if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= m_ctl->prm.fix_err_lim) && (m_ctl->abs_spd < m_ctl->prm.stop_vel_lim))
                    {
                        m_ctl->fix_pos_cnt++;
                        if (m_ctl->fix_pos_cnt >= m_ctl->prm.fix_pos_times)
                        {
                            m_ctl->pcmd_set_reached_flag                =	TRUE;
                            m_ctl->fix_pos_cnt                          =	0;
                        }
                    }
                }
//---------------------------------------------------------------------------------------------------------------------------------------------------
                if (((m_ctl->pcmd_set_reached_flag == TRUE) && (p_sev->pos.apio.prm.mask_flag.bit.TNEST == TRUE)) || (p_sev->pos.apio.prm.mask_flag.bit.TNEST == FALSE))
                {
                    if ((m_ctl->prm.rec_mov_en == TRUE) )
                    {
                        m_ctl->pc_pcmd_set                       =   m_ctl->pc_pcmd_set_in   -   m_ctl->prm.pc_pcmd_set_ofst;
                        lltmp                                    =   (m_ctl->pc_pcmd_set * (int64)(m_ctl->prm.kln_enc_to_mkr)) >> 16;

                        if (m_ctl->pcmd_in != lltmp)
                        {
                            m_ctl->pcmd_set_reached_flag             =   FALSE;
                            m_ctl->pcmd_in                           =   lltmp;
                        }
                    }
                }
//---------------------------------------------------------------------------------------------------------------------------------------------------
                p_sev->pos.mkr.pfPcmdMaker(&p_sev->pos.mkr, m_ctl->pcmd_in, &m_ctl->dpcmd_in);

                break;
            }
            case    NET_SYNC_INTERP_PCMD:
            {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                break;
            }
            case    PROF_POS_NET_SET_PCMD:
            {
//---------------------------------------------------------------------------------------------------------------------------------------------------
                if (m_ctl->pcmd_set_reached_flag == FALSE)
                {
                    lltmp						=	IQAbsCal(p_sev->pos.ctl.err);
                    m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);

                    if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= m_ctl->prm.fix_err_lim) && (m_ctl->abs_spd < m_ctl->prm.stop_vel_lim))
                    {
                        m_ctl->fix_pos_cnt++;
                        if (m_ctl->fix_pos_cnt >= m_ctl->prm.fix_pos_times)
                        {
                            m_ctl->pcmd_set_reached_flag                =	TRUE;
                            m_ctl->fix_pos_cnt                          =	0;
                        }
                    }
                }
//---------------------------------------------------------------------------------------------------------------------------------------------------
                if (((m_ctl->pcmd_set_reached_flag == TRUE) && (p_sev->pos.apio.prm.mask_flag.bit.TNEST == TRUE)) || (p_sev->pos.apio.prm.mask_flag.bit.TNEST == FALSE))
                {
                    if ((m_ctl->opera_en_flag_lst == FALSE) && (p_sev->pos.apio.opera_en_flag == TRUE))
                    {
                        SclGetCycCmdPosRef(&m_ctl->pcmd_in_lst, p_sev->cur.prm.axis_sn);

                        if (m_ctl->prm.prof_pcmd_gear_d != 0)
                        {
                            lltmp                                   =   ((int64)(m_ctl->pcmd_in_lst) * (int64)(m_ctl->prm.prof_pcmd_gear_n)) / (int64)(m_ctl->prm.prof_pcmd_gear_d);
                        }
                        else
                        {
                            lltmp                                   =   (m_ctl->pc_pcmd_set * (int64)(m_ctl->prm.kln_enc_to_mkr)) >> 16;
                        }

                        if (m_ctl->pcmd_in != lltmp)
                        {
                            m_ctl->pcmd_set_reached_flag            =   FALSE;
                            m_ctl->pcmd_in                          =   lltmp;
                        }
                    }
                }
//---------------------------------------------------------------------------------------------------------------------------------------------------
                p_sev->pos.mkr.pfPcmdMaker(&p_sev->pos.mkr, m_ctl->pcmd_in, &m_ctl->dpcmd_in);

                m_ctl->opera_en_flag_lst				=	p_sev->pos.apio.opera_en_flag;
                break;
            }
            case    EXCI_SIG_PCMD:
            {
                KpiExciSigProdIsr(&p_sev->vel.idf, &tmp);

                if (m_ctl->prm.cfg_opt.bit.PVTQR == FALSE)
                {
                    m_ctl->dpcmd_in                 =   0;
                    m_ctl->ccmd_out                 =	IQSatLimit(tmp, 15000, -15000);
                    m_ctl->iq_cmd					=	m_ctl->ccmd_out;
                }
                else
                {
                    m_ctl->pulse_ref_cnt            =   tmp;
                    tmp                             =	m_ctl->pulse_ref_cnt - m_ctl->pulse_ref_cnt_lst;

                    ltmp                            =	tmp;
                    p_sev->pos.gear.pfPfbElecGear(&p_sev->pos.gear, &ltmp, &m_ctl->dpcmd_in);

                    m_ctl->pulse_ref_cnt_lst        =	m_ctl->pulse_ref_cnt;

                    m_ctl->iq_cmd                   =   0;
                }

                break;
            }
			default:
				{
                    m_ctl->dpcmd_in			=	0;
					m_ctl->prm.psrc_sel		=	DSP_MAKER_PCMD;
					break;
				}
			}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            m_ctl->acc_pcmd                 =   m_ctl->acc_pcmd + m_ctl->dpcmd_in;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            if (m_ctl->prm.mask_flag.bit.ERRC == FALSE)
            {
                m_ctl->dpcmd_out                =   (m_ctl->prm.posr_dir == POSITIVE_DIR_PCMD) ? m_ctl->dpcmd_in : (-m_ctl->dpcmd_in);
            }
            else
            {		  	
                KpiErrCompAccPcmdEcCal(m_ctl);

                m_ctl->dpcmd_tmp                =   m_ctl->acc_pcmd_ec - m_ctl->acc_pcmd_ec_lst;
                m_ctl->acc_pcmd_ec_lst          =   m_ctl->acc_pcmd_ec;

                m_ctl->dpcmd_out                =   (m_ctl->prm.posr_dir == POSITIVE_DIR_PCMD) ? m_ctl->dpcmd_tmp : (-m_ctl->dpcmd_tmp);
            }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            if ((m_ctl->prm.cfg_opt.bit.IOLIM != TRUE) && (m_ctl->prm.mask_flag.bit.SFPL != TRUE))
            {
                m_ctl->dpcmd                        =   m_ctl->dpcmd_out;
            }
//--------------------------------------------------------------------------------------------------------
            else if (m_ctl->prm.cfg_opt2.bit.IOLIMMOD != TRUE)
            {
                m_ctl->acc_dpcmd_out                        =   m_ctl->acc_dpcmd_out + m_ctl->dpcmd_out;

                if ((p_sev->pos.apio.pos_lim_io_flag == TRUE) || (m_ctl->soft_pos_lim_flag == TRUE))
                {
                    if (m_ctl->dpcmd_out > 0)
                    {
                        m_ctl->dpcmd                        =   IQRmpFilter(0, m_ctl->dpcmd, m_ctl->prm.vpdec);
                    }
                    else
                    {
                        if (m_ctl->acc_dpcmd_out < m_ctl->acc_dpcmd)
                        {
                            m_ctl->dpcmd                        =   m_ctl->acc_dpcmd_out - m_ctl->acc_dpcmd;
                        }
                        else
                        {
                            m_ctl->dpcmd                        =   0;
                        }
                    }
                }
                else if ((p_sev->pos.apio.neg_lim_io_flag == TRUE) || (m_ctl->soft_neg_lim_flag == TRUE))
                {
                    if (m_ctl->dpcmd_out < 0)
                    {
                        m_ctl->dpcmd                        =   IQRmpFilter(0, m_ctl->dpcmd, m_ctl->prm.vpdec);
                    }
                    else
                    {
                        if (m_ctl->acc_dpcmd_out > m_ctl->acc_dpcmd)
                        {
                            m_ctl->dpcmd                        =   m_ctl->acc_dpcmd_out - m_ctl->acc_dpcmd;
                        }
                        else
                        {
                            m_ctl->dpcmd                        =   0;
                        }
                    }
                }         
                else
                {                   
                    m_ctl->dpcmd                        =   m_ctl->acc_dpcmd_out - m_ctl->acc_dpcmd;
                }

                m_ctl->acc_dpcmd                        =   m_ctl->acc_dpcmd + m_ctl->dpcmd;
            }
//--------------------------------------------------------------------------------------------------------
            else
            {
                if ((p_sev->pos.apio.pos_lim_io_flag == TRUE) || (m_ctl->soft_pos_lim_flag == TRUE))
                {
                    if (m_ctl->dpcmd_out > 0)
                    {
                        m_ctl->dpcmd                        =   IQRmpFilter(0, m_ctl->dpcmd, m_ctl->prm.vpdec);
                    }
                    else
                    {
                        m_ctl->dpcmd                        =   m_ctl->dpcmd_out;
                    }
                }
                else if (p_sev->pos.apio.neg_lim_io_flag == TRUE || (m_ctl->soft_neg_lim_flag == TRUE))
                {
                    if (m_ctl->dpcmd_out < 0)
                    {
                        m_ctl->dpcmd                        =   IQRmpFilter(0, m_ctl->dpcmd, m_ctl->prm.vpdec);
                    }
                    else
                    {
                        m_ctl->dpcmd                        =   m_ctl->dpcmd_out;
                    }
                }
                else
                {
                    m_ctl->dpcmd                        =   m_ctl->dpcmd_out;
                }
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
			if (m_ctl->prm.sev_mode	!= m_ctl->prm.sev_mode_tmp)
			{
//--------------------------------------------------------------------------------------------------------
                if ((m_ctl->prm.sev_mode_tmp == PAUSE_PCTL_SERVO) && ((m_ctl->prm.psrc_sel == DSP_MAKER_PCMD) || \
                    (m_ctl->prm.psrc_sel == IO_POINT_SET_PCMD) || (m_ctl->prm.psrc_sel == IO_TASK_SET_PCMD) || (m_ctl->prm.psrc_sel == PC_POINT_SET_PCMD)))
                {
                    ltmp                        =   IQAbsCal(p_sev->pos.mkr.var.vpx);
                    ltmp2                       =   ltmp / p_sev->pos.mkr.prm.vpdec;

                    lltmp                       =   ((int64)((ltmp2 + 1) >> 1) * (int64)(ltmp)) + ltmp;

                    if (p_sev->pos.mkr.var.vpx >= 0)
                    {
                        lltmp2                  =   p_sev->pos.mkr.var.pcmd_out     +   lltmp;
                    }
                    else
                    {
                        lltmp2                  =   p_sev->pos.mkr.var.pcmd_out     -   lltmp;
                    }

                    m_ctl->pause_pcmd_in        =   lltmp2 >> p_sev->pos.mkr.prm.pshlx;

                    m_ctl->pause_finish_flag    =   FALSE;
                    m_ctl->prm.sev_mode         =	PAUSE_PCTL_SERVO;
                }
                else
                {
                    for (i = 0; i < VELR_FIT_LEVELS; i++)
                    {
                        p_sev->vel.vrf.var[i].in		=	p_sev->cur.rsv.mot_spd;
                        p_sev->vel.vrf.var[i].out		=	p_sev->cur.rsv.mot_spd;
                    }

                    p_sev->vel.vrf.rmp_out          =   p_sev->cur.rsv.mot_spd;

                    if (m_ctl->prm.pov_mode ==  NOL_CTL_POSCLD)
                    {
                        ltmp                            =	p_sev->vel.nlc.tqr << 1;
                        p_sev->vel.ctl.iu[1]            =	IQSatLimit(ltmp,0x2000000,-0x2000000);
                    }

                    m_ctl->stop_flag            =	FALSE;
                    m_ctl->prm.sev_mode         =	STOP_VCTL_SERVO;
                }
			}
			else
			{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            	if ((p_sev->mfj.prm.home_type == HOME_TYPE_NUM_35_DS402) && (p_sev->pos.apio.home_n35_en_flag == TRUE) && (m_ctl->dpcmd == 0))
            	{
                	m_ctl->pcmd_fix                         =   0;
                	m_ctl->fix_pos_flag                     =	FALSE;
                	p_sev->pos.apio.home_n35_en_flag        =   FALSE;

                        KpiInitPosLoopVar(&p_sev->pos.ctl, &p_sev->cur);

                	m_ctl->prm.sev_mode                     =	FIX_PCTL_SERVO;
            	}			  	
			}
//--------------------------------------------------------------------------------------------------------
			break;
		}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	case	TQR_DISCHG_SERVO:
		{
			m_ctl->prm.pov_mode			=	CURR_CTL_POSCLD;

			switch (m_ctl->prm.csrc_sel)
			{
			case	PC_USER_CCMD:
				{
                    m_ctl->ccmd_in              =	0;
                    m_ctl->ccmd_out             =   m_ctl->ccmd_in;
					break;
				}
			case	DSP_SET_CCMD:
				{
                    m_ctl->ccmd_in              =	0;
                    m_ctl->ccmd_out             =   m_ctl->ccmd_in;
					break;
				}
			case	LINK_NET_CCMD:
				{
                    if (p_sev->pos.seq.prm.mask_flag.bit.HCCTL == FALSE)
                    {
                        SclGetCycCmdTqrRef(&m_ctl->ccmd_in, p_sev->cur.prm.axis_sn);
                        m_ctl->ccmd_out				=	IQMpyGain30(m_ctl->ccmd_in, m_ctl->prm.kccmd_to_iqr);
                    }

					break;
				}
			case	ANALOG_CCMD:
				{
				  	if (p_sev->pos.seq.prm.mask_flag.bit.HCCTL == FALSE)
					{
                    	HalGetVoltageCmdSensorValue(&p_sev->pos.apio.vadc_in, p_sev->cur.prm.axis_sn);
                    	ltmp                        =	IQmpy((p_sev->pos.apio.vadc_in - p_sev->pos.apio.prm.k_vadc_ofst), \
                                                        	p_sev->pos.apio.prm.k_vadc_to_cmd, 12);

                    	p_sev->pos.apio.vadc_out	=	IQSatLimit(ltmp, 32767, -32767);
                    	m_ctl->ccmd_in              =	p_sev->pos.apio.vadc_out;
                    	m_ctl->ccmd_out             =   m_ctl->ccmd_in;
					}
					break;
				}
			case	GANTY_NET_CCMD:
				{
                    if (p_sev->pos.seq.prm.mask_flag.bit.HCCTL == FALSE)
                    {
                        SclGetCycCmdTqrRef(&m_ctl->ccmd_in, p_sev->cur.prm.axis_sn);
                        lltmp						=	(int64)(((int64)(m_ctl->ccmd_in)*(int64)(15000)) >> 24);
                        m_ctl->ccmd_out				=	IQSatLimit(lltmp, 15000, -15000);
                    }
					break;
				}
            case    EXCI_SIG_CCMD:
                {
                    KpiExciSigProdIsr(&p_sev->vel.idf, &tmp);
                    m_ctl->ccmd_out				=	IQSatLimit(tmp, 15000, -15000);
                    break;
                }
			default:
				{
                    m_ctl->ccmd_in              =	0;
                    m_ctl->ccmd_out             =   m_ctl->ccmd_in;
                    m_ctl->prm.csrc_sel         =	DSP_SET_CCMD;
					break;
				}
			}

			ltmp							=	(m_ctl->prm.ccmd_dir == POSITIVE_DIR_CCMD) ? m_ctl->ccmd_out : -m_ctl->ccmd_out;
			
			m_ctl->iq_cmd					=	IQSatLimit(ltmp, 32767, -32767);		
//--------------------------------------------------------------------------------------------------------
			if (m_ctl->prm.sev_mode	!= m_ctl->prm.sev_mode_tmp)
			{
				m_ctl->stop_flag		=	FALSE;
				m_ctl->prm.sev_mode		=	STOP_VCTL_SERVO;

				p_sev->vel.pfRstVelCtlObj(&p_sev->vel);
//---------------------------------------------------------------------------------------------------------
// velocity loop integral variable relocation
				lltmp					=	(int64)(m_ctl->iq_cmd) << 25;
				lltmp					=	lltmp / (int64)(15000);

				p_sev->vel.ctl.iu[1]	=	IQSatLimit(lltmp,0x2000000,-0x2000000);
//---------------------------------------------------------------------------------------------------------
			}
			break;
		}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    case    HOME_VCTL_SERVO:
        {
            m_ctl->prm.pov_mode			=	VEL_CTL_POSCLD;

            if (p_sev->mfj.home_finish_flag == FALSE)
            {
                KpiSearchMechHome(&p_sev->mfj, p_sev, &m_ctl->vcmd_in);
            }
            else
            {
                m_ctl->vcmd_in          =   0;
                KpiRstPosCtlObj(&p_sev->pos, p_sev);
                p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	1;

                if ((m_ctl->prm.mask_flag.bit.GTRY == FALSE) || (m_ctl->prm.cfg_opt.bit.GTSHM == FALSE))
                {
                    lltmp					=	p_sev->mfj.home_pos  - p_sev->cur.rsv.acc_enc_fb2 + p_sev->mfj.prm.home_pos_offset;

                    m_ctl->pcmd_fix         =   ((int64)(lltmp) << (24 - p_sev->pos.mkr.prm.pshlx_real)) / (int64)(p_sev->cur.rsv.prm.line_num_pctl);

                    if (m_ctl->prm.cfg_opt2.bit.ENCERRC == TRUE)
                    {
                        m_ctl->acc_mpfb_ec_lst                      =   m_ctl->acc_mpfb_ec;
                    }
                    else
                    {
                        m_ctl->acc_mpfb_ec                          =   p_sev->cur.rsv.acc_enc_fb2;
                        m_ctl->acc_mpfb_ec_lst                      =   p_sev->cur.rsv.acc_enc_fb2;
                    }

                    m_ctl->acc_spfb_ec                          =   p_sev->cur.rsv.acc_enc_fb3;
                    m_ctl->acc_spfb_ec_lst                      =   p_sev->cur.rsv.acc_enc_fb3;
                }
                else
                {
                    m_ctl->mst_home_err                         =   (p_sev->mfj.home_pos  - p_sev->cur.rsv.acc_enc_fb2  + p_sev->mfj.prm.home_pos_offset);
                    m_ctl->slv_home_err                         =   (p_sev->mfj.home_pos_slave - p_sev->cur.rsv.acc_enc_fb3);

                    lltmp2                                       =   (m_ctl->mst_home_err + m_ctl->slv_home_err + 1) >> 1;

                    m_ctl->pcmd_fix                             =   ((int64)(lltmp2) << (24 - p_sev->pos.mkr.prm.pshlx_real)) / (int64)(p_sev->cur.rsv.prm.line_num_pctl);

                    ltmp                                        =   (m_ctl->mst_home_err - m_ctl->slv_home_err + 1) >> 1;
                    m_ctl->mst_slv_delt_err                     =   IQSatLimit(ltmp, m_ctl->prm.mst_slv_home_err_lim, -m_ctl->prm.mst_slv_home_err_lim);

                    m_ctl->acc_mpfb_ec                          =   p_sev->cur.rsv.acc_enc_fb2;
                    m_ctl->acc_mpfb_ec_lst                      =   p_sev->cur.rsv.acc_enc_fb2 + m_ctl->mst_slv_delt_err;

                    m_ctl->acc_spfb_ec                          =   p_sev->cur.rsv.acc_enc_fb3;
                    m_ctl->acc_spfb_ec_lst                      =   p_sev->cur.rsv.acc_enc_fb3 - m_ctl->mst_slv_delt_err;
                }
//--------------------------------------------------------------------------------------------------------
                if (m_ctl->prm.cfg_opt.bit.FIXA == TRUE)
                {
                    KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_ctl->prm.fix_max_spd, m_ctl->prm.fix_acc, m_ctl->prm.fix_dec);
                }

                m_ctl->prm.sev_mode                         =	FIX_PCTL_SERVO;
                m_ctl->enc_err_cmp_msk_flag                 =   TRUE;
            }
//--------------------------------------------------------------------------------------------------------
            m_ctl->fix_pos_flag		=	FALSE;
//--------------------------------------------------------------------------------------------------------
            if ((m_ctl->prm.sev_mode_tmp == STOP_VCTL_SERVO) || (m_ctl->prm.sev_mode_tmp == PAUSE_PCTL_SERVO))
            {
			  	m_ctl->stop_flag        =	FALSE;
                m_ctl->prm.sev_mode     =   STOP_VCTL_SERVO;
            }
//---------------------------------------------------------------------------------------------------------
            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    case    PAUSE_PCTL_SERVO:
        {
//--------------------------------------------------------------------------------------------------------
            if (p_sev->pos.mkr.var.endf == TRUE)
            {
                m_ctl->pause_finish_flag        =   TRUE;
            }

            p_sev->pos.mkr.pfPcmdMaker(&p_sev->pos.mkr, m_ctl->pause_pcmd_in, &m_ctl->dpcmd_in);
            m_ctl->acc_pcmd                 =   m_ctl->acc_pcmd + m_ctl->dpcmd_in;
//--------------------------------------------------------------------------------------------------------
            if (m_ctl->prm.mask_flag.bit.ERRC == FALSE)
            {
                m_ctl->dpcmd                    =   (m_ctl->prm.posr_dir == POSITIVE_DIR_PCMD) ? m_ctl->dpcmd_in : (-m_ctl->dpcmd_in);
            }
            else
            {
                KpiErrCompAccPcmdEcCal(m_ctl);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                m_ctl->dpcmd_tmp                =   m_ctl->acc_pcmd_ec - m_ctl->acc_pcmd_ec_lst;
                m_ctl->acc_pcmd_ec_lst          =   m_ctl->acc_pcmd_ec;

                m_ctl->dpcmd                    =   (m_ctl->prm.posr_dir == POSITIVE_DIR_PCMD) ? m_ctl->dpcmd_tmp : (-m_ctl->dpcmd_tmp);
            }
//--------------------------------------------------------------------------------------------------------
            if (m_ctl->prm.sev_mode	!= m_ctl->prm.sev_mode_tmp)
            {
			  	m_ctl->pcmd_in					=	m_ctl->pause_pcmd_in;
                m_ctl->prm.sev_mode             =   TRA_PCTL_SERVO;
            }
//--------------------------------------------------------------------------------------------------------
            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    case    PRES_FCTL_SERVO:
        {
            m_ctl->prm.pov_mode			=	PRE_CTL_POSCLD;

            switch (m_ctl->prm.fsrc_sel)
            {
            case	PC_USER_FCMD:
                {
                    m_ctl->pre_cmd_out		=	m_ctl->prm.pre_cmd_set;
                    break;
                }
            case    EMBED_APP_FCMD:
                {
                    m_ctl->pre_cmd_out      =   p_sev->ebap.pre_target;
                    break;
                }
            default:
                {
                    m_ctl->pre_cmd_out		=	0;
                    break;
                }
            }

            if (m_ctl->prm.sev_mode	!= m_ctl->prm.sev_mode_tmp)
            {
                m_ctl->stop_flag		=	FALSE;
//-------------------------------------------------------------------------------------------------------
                for (i = 0; i < VELR_FIT_LEVELS; i++)
                {
                    p_sev->vel.vrf.var[i].in		=	p_sev->cur.rsv.mot_spd;
                    p_sev->vel.vrf.var[i].out		=	p_sev->cur.rsv.mot_spd;
                }
                p_sev->vel.vrf.rmp_out              =   p_sev->cur.rsv.mot_spd;
//-------------------------------------------------------------------------------------------------------
                m_ctl->prm.sev_mode                 =	STOP_VCTL_SERVO;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	default:
		{
			m_ctl->stop_flag		=	FALSE;
			m_ctl->prm.sev_mode		=	STOP_VCTL_SERVO;
			break;
		}
	}
/*--------------------------------------------------------------------------------------------------------*/
	return	TRUE;
}


//*********************************************************************************************************
//*								GET CYCLE COMMAND INFORMATION FROM CONTROLLER
//*
//* Description: This function is used to get cycle command information from controller
//*              
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiCycDrvCmdUpdate(SEQ_CTL * m_ctl, void * m_sev, int16 n_axis)
{
	SERVO_OBJ	* p_sev;
	int32		ccmd_tmp;
    int32		ltmp;
	int64		lltmp;
	
	p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if((m_ctl->prm.cmd_src_sel == DRV_CMD_GLINK2_SRC) || (m_ctl->prm.cmd_src_sel == DRV_CMD_EMBEDED_APP_SRC) || \
            (((m_ctl->prm.cmd_src_sel == DRV_CMD_SENLES_PMSM_SRC) || (m_ctl->prm.cmd_src_sel == DRV_CMD_IM_DRV_SRC))&& (p_sev->pos.seq.prm.usr_cmd_src == FIELD_BUS_CMD_USCS)))
    {
        SclGetCycCmdCtlWord(&m_ctl->ctl_word.all, n_axis);
        SclSetCycCmdStsWord(&m_ctl->sts_word.all, n_axis);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
	if (m_ctl->prm.mask_flag.bit.POSF == 0)
	{	
        if (((m_ctl->prm.sev_mode ==  TRA_PCTL_SERVO) || (m_ctl->prm.sev_mode == PAUSE_PCTL_SERVO)) && (m_ctl->prm.mask_flag.bit.ERRC == TRUE))
        {
            lltmp                           =   m_ctl->acc_pcmd   - m_ctl->acc_pcmd_ec;
            ltmp                            =   (lltmp * (int64)(p_sev->cur.rsv.prm.line_num_pctl)) >> 24;

            p_sev->cur.rsv.maf_pfb_cnt      =   (m_ctl->prm.cfg_opt.bit.ECDIR == 0) ? ltmp : -ltmp;
        }
        else if (m_ctl->prm.cfg_opt2.bit.ENCERRC == TRUE)
        {
            lltmp                           =   p_sev->pos.seq.acc_mpfb_ec  - p_sev->cur.rsv.acc_enc_fb2;
            
            p_sev->cur.rsv.maf_pfb_cnt      =   (m_ctl->prm.cfg_opt.bit.ECDIR == 0) ? lltmp : -lltmp;
        }
        else
        {
            p_sev->cur.rsv.maf_pfb_cnt      =   0;
        }
//---------------------------------------------------------------------------------------------------------
//        SclSetCycCmdPosFb(&p_sev->cur.rsv.maf_pfb_cnt, n_axis);
		SclSetPerrCompToEnc(&p_sev->cur.rsv.maf_pfb_cnt, n_axis);
		
		if (m_ctl->prm.cfg_opt.bit.PERRF == TRUE)
		{
		  	SclSetPosCtlErrFb(&p_sev->pos.ctl.err, n_axis);
		}
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
	if (m_ctl->prm.mask_flag.bit.VELF == 0)
	{
		SclSetCycCmdVelFb(&p_sev->cur.rsv.mot_spd, n_axis);
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
	if (m_ctl->prm.mask_flag.bit.CURF == 0)
	{
        if (m_ctl->prm.cfg_opt3.bit.IFBSEL != FALSE)
        {
            ltmp            =   p_sev->cur.ctl.iq;
        }
        else
        {
            ltmp            =   p_sev->cur.ctl.iq_ref;
        }

        ccmd_tmp		=	IQMpyGain30(ltmp, m_ctl->prm.kiqr_to_ccmd);
		SclSetCycCmdTqrFb(&ccmd_tmp, n_axis);
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=	
	return TRUE;
}

//*********************************************************************************************************
//*								GET MASTER DELTA POSITION FEEDBACK
//*
//* Description: This function is used to get delta position feedback of mater axis
//*
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiGetMasterDeltaPosFeedback(SEQ_CTL * m_ctl, void * m_sev, int32 * dpfm)
{
    int32   ltmp, ltmp2;
    int64	lltmp, lltmp2, abs_acc_enc, acc_mpfb_tmp;
    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(m_sev);
    int32 * pErrTbl;

    pErrTbl         =   (int32 *)(&gMENCErrCpBuf);
//--------------------------------------------------------------------------------------------------------
    if ((m_obj->pos.seq.prm.mask_flag.bit.ERRC == FALSE) && (m_obj->pos.seq.prm.mask_flag.bit.MERRC == TRUE) && (m_ctl->enc_err_cmp_msk_flag != TRUE))
    {
//--------------------------------------------------------------------------------------------------------
        if ( ((m_obj->pos.gtry.prm.mask_flag.bit.MECDIR == 0) && (m_obj->cur.rsv.acc_enc_fb2 > 0)) ||\
             ((m_obj->pos.gtry.prm.mask_flag.bit.MECDIR == 1) && (m_obj->cur.rsv.acc_enc_fb2 < 0)) )
        {
            abs_acc_enc                     =   IQAbsCal(m_obj->cur.rsv.acc_enc_fb2);
            ltmp                            =   abs_acc_enc / (int64)(m_ctl->prm.enc_err_pos_intv);
            if (ltmp > 0)
            {
                if (ltmp < m_ctl->prm.err_tbl_num)
                {
                    lltmp                       =   (int64)(m_ctl->prm.enc_err_pos_intv) * (int64)(ltmp);

                    ltmp2                       =   m_ctl->prm.enc_err_pos_intv + pErrTbl[ltmp] - pErrTbl[ltmp - 1];
                    lltmp2                      =   ((abs_acc_enc - lltmp) * (int64)(ltmp2))/(int64)(m_ctl->prm.enc_err_pos_intv);

                    acc_mpfb_tmp                =   lltmp +  pErrTbl[ltmp - 1] + lltmp2;
                }
                else
                {
                    acc_mpfb_tmp                =   abs_acc_enc + pErrTbl[m_ctl->prm.err_tbl_num - 1];
                }
            }
            else
            {
                ltmp2                       	=   m_ctl->prm.enc_err_pos_intv + pErrTbl[0];;
                acc_mpfb_tmp                    =   (abs_acc_enc * (int64)(ltmp2))/(int64)(m_ctl->prm.enc_err_pos_intv);
            }
//--------------------------------------------------------------------------------------------------------
            if (m_obj->cur.rsv.acc_enc_fb2 > 0)
            {
                m_ctl->acc_mpfb_ec              =   acc_mpfb_tmp;
            }
            else
            {
                 m_ctl->acc_mpfb_ec              =   -acc_mpfb_tmp;
            }
        }
        else
        {
             m_ctl->acc_mpfb_ec                 =   m_obj->cur.rsv.acc_enc_fb2;
        }
    }
    else
    {
        m_ctl->acc_mpfb_ec                  =   m_obj->cur.rsv.acc_enc_fb2;
    }

//--------------------------------------------------------------------------------------------------------
    lltmp                   =   m_ctl->acc_mpfb_ec - m_ctl->acc_mpfb_ec_lst;

    *dpfm                   =   lltmp;
    m_ctl->acc_mpfb_ec_lst  =   m_ctl->acc_mpfb_ec;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
    return  TRUE;
}



int16   KpiGetSlaveDeltaPosFeedback(SEQ_CTL * m_ctl, void * m_sev, int32 * dpfs)
{
    int32   ltmp, ltmp2;
    int64	lltmp, lltmp2, abs_acc_enc, acc_Spfb_tmp;
    int32   * pSlvErrTbl;
    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(m_sev);

    pSlvErrTbl              =   (int32 *)(&gSENCErrCpBuf);
//--------------------------------------------------------------------------------------------------------
    if ((m_obj->pos.seq.prm.mask_flag.bit.SERRC == TRUE) && (m_ctl->enc_err_cmp_msk_flag != TRUE))
    {
//--------------------------------------------------------------------------------------------------------
        if ( ((m_obj->pos.gtry.prm.mask_flag.bit.SECDIR == 0) && (m_obj->cur.rsv.acc_enc_fb3 > 0)) ||\
             ((m_obj->pos.gtry.prm.mask_flag.bit.SECDIR == 1) && (m_obj->cur.rsv.acc_enc_fb3 < 0)) )
        {
            abs_acc_enc                     =   IQAbsCal(m_obj->cur.rsv.acc_enc_fb3);
            ltmp                            =   abs_acc_enc / (int64)(m_ctl->prm.enc_err_pos_intv);
            if (ltmp > 0)
            {
                if (ltmp < m_ctl->prm.err_tbl_num)
                {
                    lltmp                       =   (int64)(m_ctl->prm.enc_err_pos_intv) * (int64)(ltmp);

                    ltmp2                       =   m_ctl->prm.enc_err_pos_intv + pSlvErrTbl[ltmp] - pSlvErrTbl[ltmp - 1];
                    lltmp2                      =   ((abs_acc_enc - lltmp) * (int64)(ltmp2))/(int64)(m_ctl->prm.enc_err_pos_intv);

                    acc_Spfb_tmp                =   lltmp +  pSlvErrTbl[ltmp - 1] + lltmp2;
                }
                else
                {
                    acc_Spfb_tmp                =   abs_acc_enc + pSlvErrTbl[m_ctl->prm.err_tbl_num - 1];
                }
            }
            else
            {
                ltmp2                       	=   m_ctl->prm.enc_err_pos_intv + pSlvErrTbl[0];
                acc_Spfb_tmp                    =   (abs_acc_enc * (int64)(ltmp2))/(int64)(m_ctl->prm.enc_err_pos_intv);
            }
//--------------------------------------------------------------------------------------------------------
            if (m_obj->cur.rsv.acc_enc_fb3 > 0)
            {
                m_ctl->acc_spfb_ec              =   acc_Spfb_tmp;
            }
            else
            {
                m_ctl->acc_spfb_ec              =   -acc_Spfb_tmp;
            }
        }
        else
        {
            m_ctl->acc_spfb_ec                 =   m_obj->cur.rsv.acc_enc_fb3;
        }
    }
    else
    {
        m_ctl->acc_spfb_ec                  =   m_obj->cur.rsv.acc_enc_fb3;
    }
 //--------------------------------------------------------------------------------------------------------
    lltmp                   =   m_ctl->acc_spfb_ec - m_ctl->acc_spfb_ec_lst;
    *dpfs                   =   lltmp;

    m_ctl->acc_spfb_ec_lst  =   m_ctl->acc_spfb_ec;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
    return  TRUE;
}


//*********************************************************************************************************
//*                               ERR COMPENSATION
//*
//* Description: This function is used to do error compensation acc pcmd ec calculate
//*
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence module
//*
//* Returns    : -1/initialize Failure, else/success
int16   KpiErrCompAccPcmdEcCal(SEQ_CTL * m_ctl)
{
    int32	ltmp, ltmp2, low_cle;
    int64	lltmp, lltmp2, lltmp3, hih_cles;
    int32   * pErrTbl;

    pErrTbl         =   (int32 *)(&gMENCErrCpBuf);
//--------------------------------------------------------------------------------------------------------
    if (m_ctl->prm.mask_flag.bit.DDER == FALSE)
    {
        ltmp                            =   m_ctl->acc_pcmd / (int64)(m_ctl->prm.err_pos_intv);
        if (ltmp > 0)
        {
            if (ltmp < m_ctl->prm.err_tbl_num)
            {
                lltmp                       =   (int64)(m_ctl->prm.err_pos_intv) * (int64)(ltmp);

                ltmp2                       =   m_ctl->prm.err_pos_intv + pErrTbl[ltmp] - pErrTbl[ltmp - 1];
                lltmp2                      =   ((m_ctl->acc_pcmd - lltmp) * (int64)(ltmp2))/(int64)(m_ctl->prm.err_pos_intv);

                m_ctl->acc_pcmd_ec          =   lltmp +  pErrTbl[ltmp - 1] + lltmp2;
            }
            else
            {
                m_ctl->acc_pcmd_ec          =   m_ctl->acc_pcmd + pErrTbl[m_ctl->prm.err_tbl_num - 1];
            }
        }
        else if ((ltmp == 0) && (m_ctl->acc_pcmd > 0))
        {
            ltmp2                       	=   m_ctl->prm.err_pos_intv + pErrTbl[0];;
            m_ctl->acc_pcmd_ec              =   (m_ctl->acc_pcmd * (int64)(ltmp2))/(int64)(m_ctl->prm.err_pos_intv);
        }
        else
        {
            m_ctl->acc_pcmd_ec          =    m_ctl->acc_pcmd;
        }
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    else
    {
        hih_cles                            =       m_ctl->acc_pcmd >> 24;
        low_cle                         	=       m_ctl->acc_pcmd - (hih_cles << 24);

        ltmp                                =       low_cle / (int64)(m_ctl->prm.err_pos_intv);
        if (ltmp > 0)
        {
            if (ltmp < m_ctl->prm.err_tbl_num)
            {
                lltmp                       =   (int64)(m_ctl->prm.err_pos_intv) * (int64)(ltmp);

                ltmp2                       =   m_ctl->prm.err_pos_intv + pErrTbl[ltmp] - pErrTbl[ltmp - 1];
                lltmp2                      =   ((low_cle - lltmp) * (int64)(ltmp2))/(int64)(m_ctl->prm.err_pos_intv);

                lltmp3                      =   lltmp +  pErrTbl[ltmp - 1] + lltmp2;
            }
            else
            {
                lltmp3                      =   low_cle + pErrTbl[m_ctl->prm.err_tbl_num - 1];
            }
        }
        else if (ltmp == 0)
        {
            ltmp2                       	=   m_ctl->prm.err_pos_intv + pErrTbl[0];
            lltmp3                          =   (low_cle * (int64)(ltmp2))/(int64)(m_ctl->prm.err_pos_intv);
        }
        else
        {
            lltmp3                          =   low_cle;
        }

        m_ctl->acc_pcmd_ec                  =   lltmp3 + (hih_cles << 24);
    }
//--------------------------------------------------------------------------------------------------------
    return  TRUE;
}



//*********************************************************************************************************
//*								ENCODER ERROR COMPENSATION
//*
//* Description: This function is used to do encoder error compensation
//*
//*
//* Arguments  : m_ctl		is a pointer to servo system sequence control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiEncErrCompensation(SEQ_CTL * m_ctl, void * m_sev)
{
    int32   ltmp, ltmp2;
    int64	lltmp, lltmp2, abs_acc_enc, acc_mpfb_tmp;
    SERVO_OBJ	* m_obj		=	(SERVO_OBJ *)(m_sev);
    int32 * pErrTbl;

    pErrTbl         =   (int32 *)(&gMENCErrCpBuf);
//--------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------
    if ( ((m_obj->pos.gtry.prm.mask_flag.bit.MECDIR == 0) && (m_obj->cur.rsv.acc_enc_fb2 > 0)) ||\
         ((m_obj->pos.gtry.prm.mask_flag.bit.MECDIR == 1) && (m_obj->cur.rsv.acc_enc_fb2 < 0)) )
    {
        abs_acc_enc                     =   IQAbsCal(m_obj->cur.rsv.acc_enc_fb2);
        ltmp                            =   abs_acc_enc / (int64)(m_ctl->prm.enc_err_pos_intv);

        if (ltmp < (m_ctl->prm.err_tbl_num - 1))
        {
            lltmp                       =   (int64)(m_ctl->prm.enc_err_pos_intv) * (int64)(ltmp);

            ltmp2                       =   m_ctl->prm.enc_err_pos_intv + pErrTbl[ltmp+1] - pErrTbl[ltmp];
            lltmp2                      =   ((abs_acc_enc - lltmp) * (int64)(ltmp2))/(int64)(m_ctl->prm.enc_err_pos_intv);

            acc_mpfb_tmp                =   lltmp +  pErrTbl[ltmp] + lltmp2;
        }
        else
        {
            acc_mpfb_tmp                =   abs_acc_enc + pErrTbl[m_ctl->prm.err_tbl_num - 1];
        }
//--------------------------------------------------------------------------------------------------------
        if (m_obj->cur.rsv.acc_enc_fb2 > 0)
        {
            m_ctl->acc_mpfb_ec              =   acc_mpfb_tmp;
        }
        else
        {
            m_ctl->acc_mpfb_ec              =   -acc_mpfb_tmp;
        }
    }
    else
    {
        m_ctl->acc_mpfb_ec                 =   m_obj->cur.rsv.acc_enc_fb2;
    }
//--------------------------------------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////////////
    return  TRUE;
}





int16   KpiSeqTqrLimInDiffSpd(SEQ_CTL * m_ctl, void * m_sev)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SERVO_OBJ	* p_sev;

    int16       ulim;
    int16       llim;
    int32		kx, ky, ltmp;
    p_sev               =	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ltmp                =   IQAbsCal(p_sev->pos.ffd.spdr);

    if (ltmp <= m_ctl->prm.tqr_lim_sw_spd_llim)
    {
       m_ctl->tqr_abs_lim_rt            =   m_ctl->prm.tqr_abs_lim_fst;
    }
    else if (ltmp >= m_ctl->prm.tqr_lim_sw_spd_ulim)
    {
       m_ctl->tqr_abs_lim_rt            =   m_ctl->prm.tqr_abs_lim_sec;
    }
    else
    { ; }

//--------------------------------------------------------------------------------------------------------
    if (p_sev->vel.ctl.prm.abs_rat_5 != m_ctl->tqr_abs_lim_rt)
    {
        ulim                            =   p_sev->vel.ctl.prm.abs_rat_5 + 100;
        llim                            =   p_sev->vel.ctl.prm.abs_rat_5 - 100;
        p_sev->vel.ctl.prm.abs_rat_5    =   IQSatLimit(m_ctl->tqr_abs_lim_rt, ulim, llim);
//---------------------------------------------------------------------------------------------------------
        kx                              =	(int32)(p_sev->vel.ctl.prm.abs_rat_5) * \
                                            (int32)(p_sev->vel.ctl.prm.pos_rat_5);				// Q24 = Q12 * Q12
        ky                              =	-((int32)(p_sev->vel.ctl.prm.abs_rat_5) * \
                                            (int32)(p_sev->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

        p_sev->vel.ctl.prm.vo_ulim		=	IQSatLimit(kx,0x04000000,0);
        p_sev->vel.ctl.prm.vo_llim		=	IQSatLimit(ky,0,-0x04000000);

        p_sev->vel.ctl.prm.vi_ulim		=	p_sev->vel.ctl.prm.vo_ulim << 1;
        p_sev->vel.ctl.prm.vi_llim		=	p_sev->vel.ctl.prm.vo_llim << 1;
    }

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


int16	KpiSeqSensLessServoCtlIsr(SEQ_CTL * m_ctl, void * m_sev, void * m_task)
{
    int32   ltmp, ltmpa, ltmpb;

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    SERVO_OBJ	* p_sev;
    SERVO_TASK	* p_task;
    p_task			=	(SERVO_TASK *)(m_task);
    p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_ctl->seles_run_state == INIT_FIXED_SENLS) || (m_ctl->prm.usr_mode == STOP_SENS_LESS_SEQ_WORK))
    {
        m_ctl->vcmd_in		=	0;
    }
    else
    {
        switch (m_ctl->prm.vsrc_sel)
        {
        case	PC_USER_VCMD:
            {
                m_ctl->vcmd_in		=	p_task->spd_ref;
                break;
            }
        case	DSP_SET_VCMD:
            {
                if ((m_ctl->prm.vcmd_set_inx >= 0) && (m_ctl->prm.vcmd_set_inx < VEL_CMD_SET_NUM))
                {
                    m_ctl->vcmd_in		=	m_ctl->prm.vcmd_set[m_ctl->prm.vcmd_set_inx];
                }
                else
                {
                    m_ctl->vcmd_in		=	0;
                }
                break;
            }
        case	LINK_NET_VCMD:
            {
                SclGetCycCmdVelRef(&m_ctl->vcmd_in, p_sev->cur.prm.axis_sn);

                break;
            }
        case	ANALOG_VCMD:
            {
                HalGetVoltageCmdSensorValue(&p_sev->pos.apio.vadc_in, p_sev->cur.prm.axis_sn);
    //------------------------------------------------------------------------------------------------------------------------------
                ltmp    =   p_sev->pos.apio.vadc_in - p_sev->pos.apio.prm.k_vadc_ofst;

                if ((p_sev->pos.apio.prm.mask_flag.bit.AIDZ == TRUE) && (ltmp < p_sev->cur.adc.prm.t_rtf_ofst) && (ltmp > (-p_sev->cur.adc.prm.t_rtf_ofst)))
                {
                    ltmp                                    =   0;
                }

                ltmp                        =	IQmpy(ltmp, p_sev->pos.apio.prm.k_vadc_to_cmd, 12);

                p_sev->pos.apio.vadc_out	=	IQSatLimit(ltmp, 32767, -32767);

                m_ctl->vcmd_in              =	((int32)(p_sev->pos.apio.vadc_out) << 9);
                break;
            }
        default:
            {
                m_ctl->vcmd_in		=	0;
                break;
            }
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    p_sev->vel.vrf.prm.mask_flag.bit.RMP = 0;
    m_ctl->vcmd_in		=	(m_ctl->prm.velr_dir == POSITIVE_DIR_VCMD) ? m_ctl->vcmd_in : (-m_ctl->vcmd_in);

    KpiVelRefFilt(&p_sev->vel.vrf, &m_ctl->vcmd_in, &m_ctl->dpcmd_tmp);
    m_ctl->abs_spd          =   IQAbsCal(m_ctl->dpcmd_tmp);

    ltmp                    =   ((int64)(m_ctl->dpcmd_tmp) * (int64)(m_ctl->prm.kspd_to_dphie)) >> 24;
    m_ctl->acc_dpcmd        =   m_ctl->acc_dpcmd + ltmp;

    switch (m_ctl->seles_run_state)
    {
        case    INIT_FIXED_SENLS:
        {
            m_ctl->pos_elec_tmp     =   0;
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            ltmpa                               =   p_task->id_ref                       +   1;
            ltmpb                               =   p_task->id_ref                       -   1;
            p_task->id_ref                      =   IQSatLimit(p_sev->pos.apio.prm.mipa_curr_cmd, ltmpa, ltmpb);
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            p_task->iq_ref          =   0;

            m_ctl->mov_delay_cnt++;
            if (m_ctl->mov_delay_cnt >= m_ctl->prm.move_delay_times)
            {
                m_ctl->mov_delay_cnt        =   0;
                m_ctl->acc_dpcmd            =   0;
                m_ctl->seles_run_state      =   OPEN_START_SENLS;
            }
            break;
        }
        case    OPEN_START_SENLS:
        {
            m_ctl->pos_elec_tmp     =   ((Uint64)(m_ctl->acc_dpcmd) >> 8) & 0x000ffff;
            p_task->id_ref          =   p_sev->pos.apio.prm.mipa_curr_cmd;
            p_task->iq_ref          =   0;

            if (m_ctl->abs_spd >= m_ctl->prm.tqr_lim_sw_spd_ulim)
            {
                p_sev->vel.ctl.iu[0]        =   0;
                p_sev->vel.ctl.iu[1]        =   0;

                m_ctl->cnt                  =   0;
                m_ctl->dpcmd_out            =   m_ctl->dpcmd_tmp;

                m_ctl->seles_run_state      =   VCLD_RUN_SENLS;
            }

            break;
        }
        case    VCLD_RUN_SENLS:
        {
            p_task->id_ref          =   0;
            m_ctl->pos_elec_tmp     =   ((Uint64)(m_ctl->acc_dpcmd) >> 8) & 0x000ffff;

            if (m_ctl->cnt < p_sev->fob.prm.spd_est_sw_tim)
            {
                m_ctl->cnt++;
            }

            if (m_ctl->abs_spd <= m_ctl->prm.tqr_lim_sw_spd_llim)
            {
                m_ctl->pos_elec_tmp         =   p_sev->fob.pos_elec_est;
                m_ctl->acc_dpcmd            =   (Uint32)(m_ctl->pos_elec_tmp) << 8;
                m_ctl->seles_run_state      =   OPEN_START_SENLS;
            }

            break;
        }
        default:
        {
            m_ctl->seles_run_state  =   INIT_FIXED_SENLS;
            break;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



int16	KpiSeqAsynMotCtlIsr(SEQ_CTL * m_ctl, void * m_sev, void * m_task)
{
    int32 ltmp;

    SERVO_OBJ	* p_sev;
    SERVO_TASK	* p_task;
    p_task			=	(SERVO_TASK *)(m_task);
    p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch (m_ctl->imc_mode)
    {
        case	STOP_VCTL_ASYNM:
        {
//---------------------------------------------------------------------------------------------------------
            m_ctl->prm.pov_mode			=	VEL_CTL_POSCLD;
            m_ctl->vcmd_in				=	0;
            m_ctl->iq_cmd				=	0;

            p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;

            if (p_sev->cur.prm.im_ctl_mode == VF_IM_ASYDCM)
            {
                m_ctl->abs_spd              =   m_ctl->dpcmd_tmp;
            }
            else
            {
                m_ctl->abs_spd				=	IQAbsCal(p_sev->cur.rsv.mot_spd);
            }
//---------------------------------------------------------------------------------------------------------
            if (m_ctl->abs_spd <= m_ctl->prm.stop_vel_lim)
            {
                m_ctl->stop_flag		=	TRUE;
            }
            else
            {
                m_ctl->stop_flag		=	FALSE;
            }
//---------------------------------------------------------------------------------------------------------
            if ((m_ctl->imc_mode != m_ctl->imc_mode_tmp) && (m_ctl->stop_flag == TRUE))
            {
                switch (m_ctl->imc_mode_tmp)
                {
                    case	PROF_VCTL_ASYNM:
                    {
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
                        m_ctl->imc_mode                             =	PROF_VCTL_ASYNM;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
            }
//---------------------------------------------------------------------------------------------------------
            break;
        }
        case    PROF_VCTL_ASYNM:
        {
            m_ctl->prm.pov_mode			=	VEL_CTL_POSCLD;

            switch (m_ctl->prm.vsrc_sel)
            {
            case	PC_USER_VCMD:
                {
                    m_ctl->vcmd_in		=	p_task->spd_ref;
                    break;
                }

            case	LINK_NET_VCMD:
                {
                    SclGetCycCmdVelRef(&m_ctl->vcmd_in, p_sev->cur.prm.axis_sn);
                    break;
                }
            case	ANALOG_VCMD:
                {
                    HalGetVoltageCmdSensorValue(&p_sev->pos.apio.vadc_in, p_sev->cur.prm.axis_sn);
//------------------------------------------------------------------------------------------------------------------------------
                    ltmp    =   p_sev->pos.apio.vadc_in - p_sev->pos.apio.prm.k_vadc_ofst;
                    if ((p_sev->pos.apio.prm.mask_flag.bit.AIDZ == TRUE) && (ltmp < p_sev->cur.adc.prm.t_rtf_ofst) && (ltmp > (-p_sev->cur.adc.prm.t_rtf_ofst)))
                    {
                        ltmp                                    =   0;
                    }
                    ltmp                        =	IQmpy(ltmp, p_sev->pos.apio.prm.k_vadc_to_cmd, 12);
                    p_sev->pos.apio.vadc_out	=	IQSatLimit(ltmp, 32767, -32767);
                    m_ctl->vcmd_in              =	((int32)(p_sev->pos.apio.vadc_out) << 9);
                    break;
                }
                default:
                {
                    m_ctl->vcmd_in		=	0;
                    break;
                }
            }
            m_ctl->vcmd_in		=	(m_ctl->prm.velr_dir == POSITIVE_DIR_VCMD) ? m_ctl->vcmd_in : (-m_ctl->vcmd_in);

            if (m_ctl->imc_mode != m_ctl->imc_mode_tmp)
            {
                m_ctl->stop_flag		=	FALSE;
                m_ctl->imc_mode        =	STOP_VCTL_ASYNM;
            }
            break;
        }
        default:
        {
            m_ctl->imc_mode            =   STOP_VCTL_ASYNM;
            break;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



//#########################################################################################################
// APIO MODULE REALIZATION
//#########################################################################################################

//*********************************************************************************************************
//*                               ADC&PULSE&IO CONTROL MODULE INITIALIZATION
//*
//* Description: This function is used to initialize adc&pulse&IO control module in servo system
//*
//*
//* Arguments  : m_apio		is a pointer to servo system adc&pulse*IO control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitApioCtlModule(APIO_CONF * m_apio, int16 n_axis)
{
    Uint16	utmp, utmp2;
    Uint32	lutmp;
    int16 i;
// parameter initialization
    if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
    {
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_MASK_FLAG_ALL, &utmp);
        m_apio->prm.mask_flag.all           =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_START_IOI_MASK, &utmp);
        m_apio->prm.start_ioi_mask          =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_STOP_IOI_MASK, &utmp);
        m_apio->prm.stop_ioi_mask           =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_CLEAR_IOI_MASK, &utmp);
        m_apio->prm.clear_ioi_mask          =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_MODE_SW_IOI_MASK, &utmp);
        m_apio->prm.mode_sw_ioi_mask        =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_FIX_IOI_MASK, &utmp);
        m_apio->prm.fix_ioi_mask            =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_HOME_IOI_MASK, &utmp);
        m_apio->prm.home_ioi_mask           =       utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_ALARM_IOO_MASK, &utmp);
        m_apio->prm.alarm_ioo_mask          =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_RUNNING_IOO_MASK, &utmp);
        m_apio->prm.running_ioo_mask        =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_PLACE_IN_IOO_MASK, &utmp);
        m_apio->prm.place_in_ioo_mask       =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SPD_REACH_IOO_MASK, &utmp);
        m_apio->prm.spd_reach_ioo_mask      =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_ZCAP_STS_IOO_MASK, &utmp);
        m_apio->prm.zcap_sts_ioo_mask       =       utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_GRAD_SW_DELAY_TIM, &utmp);
        m_apio->prm.grad_sw_delay_tim       =       IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SERVO_OFF_DELAY_TIM, &utmp);
        m_apio->prm.servo_off_delay_tim     =        IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_USR_OPTION, &utmp);
        m_apio->prm.usr_option              =       (tUsrStageOption)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_GRAD_THREE_TASK, &utmp);
        m_apio->prm.grad_three_task         =       (tSeqWorkMode)(utmp);
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.init_stage              =       INIT_STAGE_APIO;
        m_apio->prm.grad_two_task           =       IDLE_SEQ_WORK;


        switch (m_apio->prm.usr_option)
        {
        case    DEFAULT_OPTION_APIO:
            {
                m_apio->prm.grad_one_task           =       IDLE_SEQ_WORK;                      // initialization from flash

                break;
            }
         case   MIPA_PLUS_OPTION_APIO:
            {
                m_apio->prm.grad_one_task           =       MIPA_SEQ_WORK;                      //

                break;
            }
        case    MIPA_PLUS_TQRC_MODE_APIO:
            {
                m_apio->prm.grad_one_task           =       MIPA_SEQ_WORK;                      //
                m_apio->prm.grad_three_task         =       TQR_DISCHARGE_SEQ_WORK;

                break;
            }
        default:
            {
                m_apio->prm.grad_one_task           =       IDLE_SEQ_WORK;                      //
                m_apio->prm.grad_three_task         =       STOP_VCTL_SEQ_WORK;
                break;
            }
        }
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_MIPA_CURR_CMD, &utmp);
        m_apio->prm.mipa_curr_cmd               =       IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_K_VADC_TO_CMD, &utmp);
        m_apio->prm.k_vadc_to_cmd               =       IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_K_VADC_OFST, &utmp);
        m_apio->prm.k_vadc_ofst                 =       (int16)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SPD_ERR_ULIM, &utmp);
        m_apio->prm.spd_err_ulim                =       IQSatLimit(utmp, 32767, 0);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SPD_ERR_LLIM, &utmp);
        m_apio->prm.spd_err_llim                =       IQSatLimit(utmp, 32767, 0);
 //---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_POS_LIM_SW_IOI_MASK, &utmp);
        m_apio->prm.pos_lim_sw_ioi_mask         =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_NEG_LIM_SW_IOI_MASK, &utmp);
        m_apio->prm.neg_lim_sw_ioi_mask         =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_HOME_SW_IOI_MASK, &utmp);
        m_apio->prm.home_sw_ioi_mask            =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SERVO_READY_IOO_MASK, &utmp);
        m_apio->prm.servo_ready_ioo_mask        =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_HOME_FINISH_IOO_MASK, &utmp);
        m_apio->prm.home_finish_ioo_mask        =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_PHASE_FINDED_IOO_MASK, &utmp);
        m_apio->prm.phase_finded_ioo_mask       =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_CURR_RETRA_IOO_MASK, &utmp);
        m_apio->prm.curr_retra_ioo_mask         =       utmp;
				  
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_RES1_OUT_IOO_MASK, &utmp);
        m_apio->prm.res1_out_ioo_mask         	=       utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_IO_POINT_POS_BITS, &utmp);
        m_apio->prm.io_point_pos_bits           =       IQSatLimit(utmp, 8, 0);

        for (i = 0; i < 6; i++)
        {
            SclFramInit_Read16(n_axis, (SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOI_MASK + i), &utmp);
            m_apio->prm.pp_bit_ioi_mask[i]         =   utmp;
        }
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_PP_BIT6_IOI_MASK, &utmp);
        m_apio->prm.pp_bit_ioi_mask[6]          =       utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_PP_BIT7_IOI_MASK, &utmp);
        m_apio->prm.pp_bit_ioi_mask[7]          =       utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_PP_FINISHED_IOO_MASK, &utmp);
        m_apio->prm.pp_finished_ioo_mask        =       utmp;
		
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_EN_OPERA_IOI_MASK, &utmp);
        m_apio->prm.en_opera_ioi_mask        	=       utmp;		
		
        for (i = 0; i < 6; i++)
        {
            SclFramInit_Read16(n_axis, (SEV_OBJ_POS_APIO_PRM_PP_BIT0_IOO_MASK + i), &utmp);
            m_apio->prm.pp_bit_ioo_mask[i]         =   utmp;
        }		
//---------------------------------------------------------------------------------------------------------
        for (i = 0; i < IO_POINT_POS_TASK_NUM; i++)
        {
            SclFramInit_Read16(n_axis, (SEV_OBJ_POS_APIO_PRM_IO_TASK0_IOI_MASK + i), &utmp);
            m_apio->prm.io_task_ioi_mask[i]         =   utmp;
        }
		
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_IOO_VISIT_BITS_MASK, &utmp);		
		m_apio->prm.ioo_visit_bits_mask				=	utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_PAUSE_IOI_MASK, &utmp);
        m_apio->prm.pause_ioi_mask                  =   utmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_POS_APIO_PRM_HWP_CFG_OPT_ALL, &lutmp);
        m_apio->prm.hwp_opt.all                     =   lutmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_CURR_REACH_IOO_MASK, &utmp);
        m_apio->prm.curr_reach_ioo_mask             =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_ULIM, &utmp);
        m_apio->prm.curr_level_ulim                 =   (int16)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_CURR_LEVEL_LLIM, &utmp);
        m_apio->prm.curr_level_llim                 =   (int16)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_CTL_PRM_SW_IOI_MASK, &utmp);
        m_apio->prm.ctl_prm_sw_ioi_mask             =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_LIM_SW_WARN_IOO_MASK, &utmp);
        m_apio->prm.lim_sw_warn_ioo_mask            =   utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_TQR_ABS_RAT_LIM_SEC, &utmp);
        m_apio->prm.tqr_abs_rat_lim_sec             =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_ABS_TQR_LIM_IOI_MASK, &utmp);
        m_apio->prm.abs_tqr_lim_ioi_mask            =   utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_SEQ_PRM_POSR_DIR, &utmp);
        utmp                            =   utmp & 0x0001;

        SclFramInit_Read16(n_axis, PRM_ENC_CFG_EXT_AUX_ENC_CFG_ALL, &utmp2);

        utmp2                           =   (utmp2 & 0x0100) >> 8;
        utmp                            =   utmp ^ utmp2;

        if (utmp != 1)
        {
            m_apio->prm.pos_lim_real_ioi_mask       =   m_apio->prm.pos_lim_sw_ioi_mask;                                      // position limit switch IO mask value
            m_apio->prm.neg_lim_real_ioi_mask       =   m_apio->prm.neg_lim_sw_ioi_mask;                                      // negative limit switch IO mask value
        }
        else
        {
            m_apio->prm.pos_lim_real_ioi_mask       =   m_apio->prm.neg_lim_sw_ioi_mask;                                      // position limit switch IO mask value
            m_apio->prm.neg_lim_real_ioi_mask       =   m_apio->prm.pos_lim_sw_ioi_mask;                                      // negative limit switch IO mask value
        }     
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_POS_CMP_FST_IOO_MASK, &utmp);
        m_apio->prm.pos_cmp_fst_ioo_mask             =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_POS_CMP_SEC_IOO_MASK, &utmp);
        m_apio->prm.pos_cmp_sec_ioo_mask             =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_STOP_SEC_IOI_MASK, &utmp);
        m_apio->prm.stop_sec_ioi_mask                =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_IOO_MASK, &utmp);
        m_apio->prm.homed_pulse_ioo_mask             =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_HOMED_PULSE_WD_TIM, &utmp);
        m_apio->prm.homed_pulse_wd_tim               =   IQSatLimit(utmp, 32767, 1);
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_EXT_FALT_IOI_MASK, &utmp);
        m_apio->prm.ext_falt_ioi_mask                =   utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_CFG_OPT_ALL, &utmp);
        m_apio->prm.cfg_opt.all                      =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_KCMD_TO_DAC, &utmp);
        m_apio->prm.k_cmd_to_dac                     =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_VDAC_OFST, &utmp);
        m_apio->prm.vdac_ofst                        =   utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_VADC_OFST2, &utmp);
        m_apio->prm.vadc_ofst2                       =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_ADC_SFPL_ULIM, &utmp);
        m_apio->prm.adc_sfpl_ulim                    =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_ADC_SFPL_LLIM, &utmp);
        m_apio->prm.adc_sfpl_llim                    =   utmp;
//---------------------------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SS1_CMD_IOI_MASK, &utmp);
        m_apio->prm.ss1_cmd_ioi_mask                 =   utmp;                                           // ss1 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SS2_CMD_IOI_MASK, &utmp);
        m_apio->prm.ss2_cmd_ioi_mask                 =   utmp;                                           // ss2 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS1_CMD_IOI_MASK, &utmp);
        m_apio->prm.sls1_cmd_ioi_mask                =   utmp;                                           // sls1 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS2_CMD_IOI_MASK, &utmp);
        m_apio->prm.sls2_cmd_ioi_mask                =   utmp;                                           // sls2 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS3_CMD_IOI_MASK, &utmp);
        m_apio->prm.sls3_cmd_ioi_mask                =   utmp;                                          // sls3 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS4_CMD_IOI_MASK, &utmp);
        m_apio->prm.sls4_cmd_ioi_mask                =   utmp;                                          // sls4 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_ACK_CMD_IOI_MASK, &utmp);
        m_apio->prm.ack_cmd_ioi_mask                 =   utmp;                                          // ack command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SS1_ACT_IOO_MASK, &utmp);
        m_apio->prm.ss1_act_ioo_mask                 =   utmp;                                          // ss1 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SS2_ACT_IOO_MASK, &utmp);
        m_apio->prm.ss2_act_ioo_mask                 =   utmp;                                          // ss2 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS1_ACT_IOO_MASK, &utmp);
        m_apio->prm.sls1_act_ioo_mask                =   utmp;                                           // sls1 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS2_ACT_IOO_MASK, &utmp);
        m_apio->prm.sls2_act_ioo_mask                =   utmp;                                           // sls2 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS3_ACT_IOO_MASK, &utmp);
        m_apio->prm.sls3_act_ioo_mask                =   utmp;                                          // sls3 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SLS4_ACT_IOO_MASK, &utmp);
        m_apio->prm.sls4_act_ioo_mask                =   utmp;                                          // sls4 command IO mask value

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_SOS_ACT_IOO_MASK, &utmp);
        m_apio->prm.sos_act_ioo_mask                 =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_POS_APIO_PRM_STO_ACT_IOO_MASK, &utmp);
        m_apio->prm.sto_act_ioo_mask                 =   utmp;
//---------------------------------------------------------------------------------------------------------
    }
    else
    {
        m_apio->prm.mask_flag.all           =       0;

        m_apio->prm.start_ioi_mask          =       0x01;
        m_apio->prm.stop_ioi_mask           =       0x02;
        m_apio->prm.clear_ioi_mask          =       0x04;
        m_apio->prm.mode_sw_ioi_mask        =       0x08;
        m_apio->prm.fix_ioi_mask            =       0x10;
        m_apio->prm.home_ioi_mask           =       0x20;

        m_apio->prm.alarm_ioo_mask          =       0x01;
        m_apio->prm.running_ioo_mask        =       0x02;
        m_apio->prm.place_in_ioo_mask       =       0x04;
        m_apio->prm.spd_reach_ioo_mask      =       0x08;
        m_apio->prm.zcap_sts_ioo_mask       =       0x10;
    //---------------------------------------------------------------------------------------------------------
        m_apio->prm.grad_sw_delay_tim       =       10;
        m_apio->prm.servo_off_delay_tim     =       2000;

        m_apio->prm.usr_option              =       DEFAULT_OPTION_APIO;

        m_apio->prm.grad_one_task           =       IDLE_SEQ_WORK;                      // initialization from flash
        m_apio->prm.grad_two_task           =       IDLE_SEQ_WORK;
        m_apio->prm.grad_three_task         =       STOP_VCTL_SEQ_WORK;
        m_apio->prm.init_stage              =       INIT_STAGE_APIO;

//---------------------------------------------------------------------------------------------------------
        m_apio->prm.mipa_curr_cmd               =       1500;

        m_apio->prm.k_vadc_to_cmd               =       IQ12(1.0);
        m_apio->prm.k_vadc_ofst                 =       0;
        m_apio->prm.spd_err_ulim                =       100;
        m_apio->prm.spd_err_llim                =       27;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.pos_lim_sw_ioi_mask         =       0x40;
        m_apio->prm.neg_lim_sw_ioi_mask         =       0x80;
        m_apio->prm.home_sw_ioi_mask            =       0x100;

        m_apio->prm.servo_ready_ioo_mask        =       0x20;
        m_apio->prm.home_finish_ioo_mask        =       0x40;
        m_apio->prm.phase_finded_ioo_mask       =       0x80;
        m_apio->prm.curr_retra_ioo_mask         =       0x100;
		
		m_apio->prm.res1_out_ioo_mask			=		0x200;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.io_point_pos_bits           =       0;

        m_apio->prm.pp_bit_ioi_mask[0]          =       0;
        m_apio->prm.pp_bit_ioi_mask[1]          =       0;
        m_apio->prm.pp_bit_ioi_mask[2]          =       0;
        m_apio->prm.pp_bit_ioi_mask[3]          =       0;
        m_apio->prm.pp_bit_ioi_mask[4]          =       0;
        m_apio->prm.pp_bit_ioi_mask[5]          =       0;

        m_apio->prm.pp_finished_ioo_mask        =       0;
		
		m_apio->prm.pp_bit_ioo_mask[0]          =       0;
        m_apio->prm.pp_bit_ioo_mask[1]          =       0;
        m_apio->prm.pp_bit_ioo_mask[2]          =       0;
        m_apio->prm.pp_bit_ioo_mask[3]          =       0;
        m_apio->prm.pp_bit_ioo_mask[4]          =       0;
        m_apio->prm.pp_bit_ioo_mask[5]          =       0;
		
		m_apio->prm.en_opera_ioi_mask			=		0;

        for (i = 0; i < IO_POINT_POS_TASK_NUM; i++)
        {
            m_apio->prm.io_task_ioi_mask[i]         =   0;
        }
		m_apio->prm.ioo_visit_bits_mask			=		0;

        m_apio->prm.pause_ioi_mask              =       0;

        m_apio->prm.hwp_opt.all                 =       0;

        m_apio->prm.curr_reach_ioo_mask         =       0x400;
        m_apio->prm.curr_level_ulim             =       15000;
        m_apio->prm.curr_level_llim             =       13000;

        m_apio->prm.ctl_prm_sw_ioi_mask         =       0;
        m_apio->prm.lim_sw_warn_ioo_mask        =       0;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.tqr_abs_rat_lim_sec         =       0;
        m_apio->prm.abs_tqr_lim_ioi_mask        =       0;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.pos_cmp_fst_ioo_mask        =       0x400;
        m_apio->prm.pos_cmp_sec_ioo_mask        =       0x800;
        m_apio->prm.stop_sec_ioi_mask           =       0x00;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.homed_pulse_ioo_mask        =       0x1000;
        m_apio->prm.homed_pulse_wd_tim          =       200;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.ext_falt_ioi_mask           =       0;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.cfg_opt.all                 =       0;
        m_apio->prm.k_cmd_to_dac                =       0;
        m_apio->prm.vdac_ofst                   =       0;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.vadc_ofst2                       =   0;
        m_apio->prm.adc_sfpl_ulim                    =   5000;
        m_apio->prm.adc_sfpl_llim                    =   4000;
//---------------------------------------------------------------------------------------------------------
        m_apio->prm.ss1_cmd_ioi_mask                 =   1;                                           // ss1 command IO mask value
        m_apio->prm.ss2_cmd_ioi_mask                 =   2;                                           // ss2 command IO mask value

        m_apio->prm.sls1_cmd_ioi_mask                =   4;                                           // sls1 command IO mask value
        m_apio->prm.sls2_cmd_ioi_mask                =   8;                                           // sls2 command IO mask value
        m_apio->prm.sls3_cmd_ioi_mask                =   16;                                          // sls3 command IO mask value
        m_apio->prm.sls4_cmd_ioi_mask                =   32;                                          // sls4 command IO mask value

        m_apio->prm.ack_cmd_ioi_mask                 =   64;                                          // ack command IO mask value

        m_apio->prm.ss1_act_ioo_mask                 =   1;                                           // ss1 command IO mask value
        m_apio->prm.ss2_act_ioo_mask                 =   2;                                           // ss2 command IO mask value

        m_apio->prm.sls1_act_ioo_mask                =   4;                                           // sls1 command IO mask value
        m_apio->prm.sls2_act_ioo_mask                =   8;                                           // sls2 command IO mask value
        m_apio->prm.sls3_act_ioo_mask                =   16;                                          // sls3 command IO mask value
        m_apio->prm.sls4_act_ioo_mask                =   32;                                          // sls4 command IO mask value

        m_apio->prm.sos_act_ioo_mask                 =   64;
        m_apio->prm.sto_act_ioo_mask                 =   128;
//---------------------------------------------------------------------------------------------------------
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// variable initialization
    m_apio->io_in_reg                       =       0;
    m_apio->io_out_reg                      =       0;

    m_apio->curr_stage                      =       m_apio->prm.init_stage;
    m_apio->task_mode_cmd                   =       IDLE_SEQ_WORK;
    m_apio->task_mode_out                   =       IDLE_SEQ_WORK;

    m_apio->servo_act_on                    =       FALSE;
    m_apio->stage_delay_cnt                 =       0;
    m_apio->servo_off_delay_cnt             =       0;

    m_apio->vadc_in                         =       0;
    m_apio->vadc_out                        =       0;
// motor phase find variable initialization
    m_apio->mot_pha_find_flag               =       FALSE;

    m_apio->pp_io_inx                       =       0;
	
	m_apio->opera_en_flag					=		FALSE;
	m_apio->opera_en_flag_lst				=		FALSE;	

    m_apio->io_task_io_flag.all             =       0;
    m_apio->io_task_io_flag_lst.all         =       0;
    m_apio->io_task_en_flag.all             =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_apio->io_in_reg_lst                   =       0;
    m_apio->home_n35_en_flag                =       FALSE;
    m_apio->sync_pos_in                     =       0;

    m_apio->clear_slv_flag                  =       FALSE;
    m_apio->ctl_prm_sw_flag                 =       FALSE;

    m_apio->pos_lim_io_flag                 =       FALSE;
    m_apio->neg_lim_io_flag                 =       FALSE;

    m_apio->pompf_finish_flag               =       FALSE;

    m_apio->homed_delay_cnt                 =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_apio->vdac_in                         =       0;
    m_apio->vdac_out                        =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_apio->vadc_in2                        =       0;
    m_apio->vadc_out2                       =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//*********************************************************************************************************
//*                               ADC&PULSE&IO CONTROL VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize adc&pulse&IO control variable in servo system
//*
//*
//* Arguments  : m_apio		is a pointer to servo system adc&pulse*IO control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitApioCtlVar(APIO_CONF * m_apio)
{
// variable initialization
//    m_apio->io_in_reg                       =       0;
//    m_apio->io_out_reg                      =       0;

//    m_apio->curr_stage                      =       m_apio->prm.init_stage;
//    m_apio->task_mode_cmd                   =       IDLE_SEQ_WORK;
//    m_apio->task_mode_out                   =       IDLE_SEQ_WORK;

//    m_apio->servo_act_on                    =       FALSE;
//    m_apio->stage_delay_cnt                 =       0;
//    m_apio->servo_off_delay_cnt             =       0;

    m_apio->vadc_in                         =       0;
    m_apio->vadc_out                        =       0;
    m_apio->pp_io_inx                       =       0;
	
	m_apio->opera_en_flag					=		FALSE;
	m_apio->opera_en_flag_lst				=		FALSE;

    m_apio->io_task_io_flag.all             =       0;
    m_apio->io_task_io_flag_lst.all         =       0;
    m_apio->io_task_en_flag.all             =       0;
    m_apio->home_n35_en_flag                =       FALSE;

    m_apio->clear_slv_flag                  =       FALSE;
    m_apio->ctl_prm_sw_flag                 =       FALSE;

    m_apio->pos_lim_io_flag                 =       FALSE;
    m_apio->neg_lim_io_flag                 =       FALSE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

//*********************************************************************************************************
//*                               ADC&PULSE&IO COMMAND RECEIVE
//*
//* Description: This function is used to initialize adc&pulse&IO control variable in servo system
//*
//*
//* Arguments  : m_apio		is a pointer to servo system adc&pulse*IO control object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiApioBackGroundRout(APIO_CONF * m_apio, void * m_sev, void * m_schd, int16 n_axis)
{
    int32           ltmp, kx, ky;
    int16           i, inx_tmp;
    Uint16          utmp;
    SERVO_OBJ       * p_sev;
    SERVO_SCHD      * p_schd;

    p_sev		=	(SERVO_OBJ *)(m_sev);
    p_schd		=	(SERVO_SCHD *)(m_schd);
    inx_tmp     =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    HalGetIoInputValue(&m_apio->io_in_reg, n_axis);

    switch (p_sev->pos.seq.prm.cmd_src_sel)
    {
        case DRV_CMD_PULSE_ADC_SRC:
        {
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if (((m_apio->io_in_reg & m_apio->prm.stop_ioi_mask) || (m_apio->io_in_reg & m_apio->prm.stop_sec_ioi_mask)) && (m_apio->prm.mask_flag.bit.STOP == FALSE))
            {
                m_apio->task_mode_cmd               =       STOP_VCTL_SEQ_WORK;
            }
            else if (m_apio->io_in_reg & m_apio->prm.pause_ioi_mask)
            {
                m_apio->task_mode_cmd               =       PAUSE_SEQ_WORK;
            }
            else if ((m_apio->io_in_reg & m_apio->prm.home_ioi_mask) &&(m_apio->prm.mask_flag.bit.HOME == FALSE) && (p_sev->mfj.prm.home_type != HOME_TYPE_NUM_35_DS402))
            {
                m_apio->task_mode_cmd               =       HOME_SEQ_WORK;
            }
            else if (m_apio->io_in_reg & m_apio->prm.fix_ioi_mask)
            {
                ltmp        =   IQAbsCal(p_sev->cur.rsv.spd);

                if ((p_sev->mfj.zpcap_finish_flag == FALSE) && (m_apio->prm.mask_flag.bit.ZCEN == FALSE) && (ltmp < p_sev->pos.seq.prm.zcap_spd_lim))
                {
                    m_apio->task_mode_cmd               =       ZPCAP_SEQ_WORK;
                }
                else
                {
                    m_apio->task_mode_cmd               =       FIX_PCTL_SEQ_WORK;
                }
            }
            else if (m_apio->io_in_reg & m_apio->prm.mode_sw_ioi_mask)
            {
                if (m_apio->prm.mask_flag.bit.AORP == FALSE)
                {
                    m_apio->task_mode_cmd           =       CLOSED_VCTL_SEQ_WORK;
                }
                else
                {
                    m_apio->task_mode_cmd           =       TRA_PCTL_SEQ_WORK;
                }
            }
            else
            {
                m_apio->task_mode_cmd               =       OPEN_VCTL_SEQ_WORK;
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if (m_apio->io_in_reg & m_apio->prm.start_ioi_mask)
            {
                m_apio->servo_act_on            =       TRUE;
                m_apio->servo_off_delay_cnt     =       0;
            }
            else
            {
                if (m_apio->servo_act_on == TRUE)
                {
                    m_apio->servo_off_delay_cnt++;

                    if (m_apio->servo_off_delay_cnt >= m_apio->prm.servo_off_delay_tim)
                    {
                        m_apio->servo_act_on            =   FALSE;
                        m_apio->servo_off_delay_cnt     =   0;
                    }
                }
                m_apio->task_mode_cmd               =   STOP_VCTL_SEQ_WORK;
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if ((m_apio->io_in_reg & m_apio->prm.clear_ioi_mask) && (m_apio->prm.mask_flag.bit.CLEAR == FALSE) && ((m_apio->io_in_reg_lst & m_apio->prm.clear_ioi_mask) == 0))
            {
                // clear servo alarm code variable
                if (p_sev->cur.pro.alm_flag == TRUE)
                {
                    p_sev->cur.pro.pfInitAlarmVar(&p_sev->cur.pro, n_axis);
                    KpiInitSafeFuncVar(&p_sev->safe);

                    m_apio->clear_slv_flag              =   TRUE;
                }
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if ((p_sev->mfj.prm.home_type == HOME_TYPE_NUM_35_DS402) && (m_apio->io_in_reg & m_apio->prm.home_ioi_mask)  && ((m_apio->io_in_reg_lst & m_apio->prm.home_ioi_mask) == 0))
            {
                m_apio->home_n35_en_flag                =   TRUE;
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if (m_apio->io_in_reg & m_apio->prm.en_opera_ioi_mask)
            {
                m_apio->opera_en_flag					=	TRUE;
            }
            else
            {
                m_apio->opera_en_flag					=	FALSE;
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if (m_apio->io_in_reg & m_apio->prm.ctl_prm_sw_ioi_mask)
            {
                m_apio->ctl_prm_sw_flag                 =   TRUE;
            }
            else
            {
                m_apio->ctl_prm_sw_flag                 =   FALSE;
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if ((m_apio->prm.mask_flag.bit.ATLSW == TRUE) || (m_apio->prm.mask_flag.bit.AITQL == TRUE))
            {
                if (m_apio->prm.mask_flag.bit.ATLSW == TRUE)
                {
                    if (m_apio->io_in_reg & m_apio->prm.abs_tqr_lim_ioi_mask)
                    {
                        kx						=	(int32)(m_apio->prm.tqr_abs_rat_lim_sec) * (int32)(p_sev->vel.ctl.prm.pos_rat_5);				// Q24 = Q12 * Q12
                        ky						=	-((int32)(m_apio->prm.tqr_abs_rat_lim_sec) * (int32)(p_sev->vel.ctl.prm.neg_rat_5));			// Q24 = Q12 * Q12
                    }
                    else
                    {
                        kx						=	(int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.pos_rat_5);                  // Q24 = Q12 * Q12
                        ky						=	-((int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.neg_rat_5));               // Q24 = Q12 * Q12
                    }
                }
                else
                {
                    HalGetVoltageCmdSensorValue(&m_apio->vadc_in, p_sev->cur.prm.axis_sn);
                    ltmp                        =	IQmpy((m_apio->vadc_in - m_apio->prm.k_vadc_ofst), m_apio->prm.k_vadc_to_cmd, 12);

                    m_apio->vadc_out            =	IQSatLimit(ltmp, 32767, -32767);
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                    ltmp                                =   IQdiv(ltmp, 15000, 12);
                    p_sev->vel.ctl.prm.abs_rat_5        =   IQSatLimit(ltmp, 4096, 0);
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

                    kx                                  =	(int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.pos_rat_5);                  // Q24 = Q12 * Q12
                    ky                                  =	-((int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.neg_rat_5));               // Q24 = Q12 * Q12
                }

                p_sev->vel.ctl.prm.vo_ulim		=	IQSatLimit(kx,0x04000000,0);
                p_sev->vel.ctl.prm.vo_llim		=	IQSatLimit(ky,0,-0x04000000);

                p_sev->vel.ctl.prm.vi_ulim		=	p_sev->vel.ctl.prm.vo_ulim << 1;
                p_sev->vel.ctl.prm.vi_llim		=	p_sev->vel.ctl.prm.vo_llim << 1;
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if (m_apio->prm.io_point_pos_bits > 0)
            {
                for (i = 0; i < m_apio->prm.io_point_pos_bits; i++)
                {
                    if (m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[i])
                    {
                        inx_tmp                     =   inx_tmp +   (1 << i);
                    }
                }
            }
            m_apio->pp_io_inx               =   IQSatLimit(inx_tmp, 255, 0);
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if (m_apio->io_in_reg & m_apio->prm.io_task_ioi_mask[0])
            {
                m_apio->io_task_io_flag.bit.TASK0       =   TRUE;
            }
            else
            {
                m_apio->io_task_io_flag.bit.TASK0       =   FALSE;
            }

            if (m_apio->io_in_reg & m_apio->prm.io_task_ioi_mask[1])
            {
                m_apio->io_task_io_flag.bit.TASK1       =   TRUE;
            }
            else
            {
                m_apio->io_task_io_flag.bit.TASK1       =   FALSE;
            }

            if (m_apio->io_in_reg & m_apio->prm.io_task_ioi_mask[2])
            {
                m_apio->io_task_io_flag.bit.TASK2       =   TRUE;
            }
            else
            {
                m_apio->io_task_io_flag.bit.TASK2       =   FALSE;
            }

            if (m_apio->io_in_reg & m_apio->prm.io_task_ioi_mask[3])
            {
                m_apio->io_task_io_flag.bit.TASK3       =   TRUE;
            }
            else
            {
                m_apio->io_task_io_flag.bit.TASK3      =   FALSE;
            }
//----------------------------------------------------------------------------------------------------------------
            if ((m_apio->io_task_io_flag.bit.TASK0 == TRUE) && (m_apio->io_task_io_flag_lst.bit.TASK0 == FALSE))
            {
                m_apio->io_task_en_flag.bit.TASK0       =   TRUE;
            }

            if ((m_apio->io_task_io_flag.bit.TASK1 == TRUE) && (m_apio->io_task_io_flag_lst.bit.TASK1 == FALSE))
            {
                m_apio->io_task_en_flag.bit.TASK1       =   TRUE;
            }

            if ((m_apio->io_task_io_flag.bit.TASK2 == TRUE) && (m_apio->io_task_io_flag_lst.bit.TASK2 == FALSE))
            {
                m_apio->io_task_en_flag.bit.TASK2       =   TRUE;
            }

            if ((m_apio->io_task_io_flag.bit.TASK3 == TRUE) && (m_apio->io_task_io_flag_lst.bit.TASK3 == FALSE))
            {
                m_apio->io_task_en_flag.bit.TASK3       =   TRUE;
            }

            m_apio->io_task_io_flag_lst.all             =   m_apio->io_task_io_flag.all;
//----------------------------------------------------------------------------------------------------------------
            m_apio->io_in_reg_lst                       =   m_apio->io_in_reg;

            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case DRV_CMD_GLINK2_SRC:
        {
//--------------------------------------------------------------------------------------------------------
            if (((p_sev->cur.pro.power_alm_inf.bit.STO == TRUE) && (p_sev->pos.seq.prm.mask_flag.bit.STO == FALSE)) \
                    || ((p_sev->cur.pro.power_alm_inf.bit.GLINK == TRUE) && (p_sev->pos.seq.prm.mask_flag.bit.GLE == FALSE)) \
                    || ((m_apio->io_in_reg & m_apio->prm.stop_ioi_mask) && (m_apio->prm.mask_flag.bit.STOP == FALSE)))
            {
                m_apio->task_mode_cmd		=	STOP_VCTL_SEQ_WORK;
            }
            else
            {
                if (p_sev->pos.seq.prm.usr_mode_cfg == USR_MODE_FROM_CMD)
                {
                    switch	(p_sev->pos.seq.ctl_word.bit.OMS)
                    {
                        case	IDLE_INS_MODE:
                        {
                            m_apio->task_mode_cmd			=	m_apio->task_mode_cmd;
                            break;
                        }
                        case	SYN_POS_INS_MODE:
                        {
                            m_apio->task_mode_cmd			=	TRA_PCTL_SEQ_WORK;
                            break;
                        }
                        case	SYN_VEL_INS_MODE:
                        {
                            m_apio->task_mode_cmd			=	CLOSED_VCTL_SEQ_WORK;
                            break;
                        }
                        case	SYN_TQR_INS_MODE:
                        {
                            m_apio->task_mode_cmd			=	TQR_DISCHARGE_SEQ_WORK;
                            break;
                        }
                        case	PROF_VEL_INS_MODE:
                        {
                            m_apio->task_mode_cmd			=	OPEN_VCTL_SEQ_WORK;
                            break;
                        }
                        case    INTEP_POS_INS_MODE:
                        {
                            m_apio->task_mode_cmd			=	TRA_PCTL_SEQ_WORK;
                            break;
                        }
                        case	HOME_INS_MODE:
                        {
                            m_apio->task_mode_cmd			=	HOME_SEQ_WORK;
                            break;
                        }
                        default:
                        {
                            m_apio->task_mode_cmd			=	STOP_VCTL_SEQ_WORK;
                            break;
                        }
                    }
                }
                else
                {
                    m_apio->task_mode_cmd                   =	p_sev->pos.seq.prm.usr_mode_fixed;
                }
            }

            m_apio->servo_act_on		=	p_sev->pos.seq.ctl_word.bit.SO;
//---------------------------------------------------------------------------------------------------------
// clear servo alarm flag
            if ((p_sev->pos.seq.ctl_word.bit.FR == 1) && (p_sev->pos.seq.ctl_word_lst.bit.FR == 0))
            {
            // clear servo alarm code variable
                if (p_sev->cur.pro.alm_flag == TRUE)
                {
                    p_sev->cur.pro.pfInitAlarmVar(&p_sev->cur.pro, p_sev->cur.prm.axis_sn);
                    KpiInitSafeFuncVar(&p_sev->safe);

                    m_apio->clear_slv_flag              =   TRUE;
                }
            }
//---------------------------------------------------------------------------------------------------------
            if (p_sev->pos.seq.ctl_word.bit.EO == TRUE)
            {
                m_apio->opera_en_flag					=	TRUE;
            }
            else
            {
                m_apio->opera_en_flag					=	FALSE;
            }
//---------------------------------------------------------------------------------------------------------
            p_sev->pos.seq.sts_word.bit.RTSO		=	(p_schd->serv_ready  == TRUE) ? TRUE : FALSE;
            p_sev->pos.seq.sts_word.bit.RSS			=	(p_sev->cur.rsv.spd != 0) ? TRUE : FALSE;
            p_sev->pos.seq.sts_word.bit.OMSS		=	p_sev->pos.seq.ctl_word.bit.OMS;
            p_sev->pos.seq.sts_word.bit.OES			=	p_sev->pos.seq.ctl_word.bit.EO;
//---------------------------------------------------------------------------------------------------------
            if ((p_sev->cur.pro.alm_flag == TRUE) || (p_sev->cur.pwr.soft_start_flag != TRUE))
            {
                p_sev->pos.seq.sts_word.bit.FALT    =   TRUE;
            }
            else
            {
                p_sev->pos.seq.sts_word.bit.FALT    =   FALSE;
            }
//---------------------------------------------------------------------------------------------------------
            if ((p_sev->pos.apio.curr_stage == GRAD_THREE_STATE_APIO) && (p_schd->curr_state == ON))
            {
                p_sev->pos.seq.sts_word.bit.SOS     =   TRUE;
            }
            else
            {
                p_sev->pos.seq.sts_word.bit.SOS		=	FALSE;
            }

            if ( ((p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO) && (p_schd->curr_id == POSCLD) &&\
                  (p_sev->pos.seq.pcmd_set_reached_flag == TRUE) && (p_schd->curr_state == ON)) || \
                  ((p_sev->pos.seq.prm.sev_mode == FIX_PCTL_SERVO) && (p_schd->curr_id == POSCLD) &&\
                  (p_sev->pos.seq.fix_pos_flag == TRUE)) )
            {
                p_sev->pos.seq.sts_word.bit.TRS		=	TRUE;
            }
            else
            {
                p_sev->pos.seq.sts_word.bit.TRS		=	FALSE;
            }
//---------------------------------------------------------------------------------------------------------
            p_sev->pos.seq.ctl_word_lst.all        =   p_sev->pos.seq.ctl_word.all;
//---------------------------------------------------------------------------------------------------------
            break;
// update servo state to status word
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case DRV_CMD_IO_PLUS_PC_PFIT_SRC:
        {
//---------------------------------------------------------------------------------------------------------------
            if ((m_apio->io_in_reg & m_apio->prm.stop_ioi_mask) || (p_sev->prft.qua_ng_flag == TRUE) || (m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[3]))
            {
                m_apio->task_mode_cmd                       =   STOP_VCTL_PFP_WORK;
            }
            else
            {
                if (((m_apio->io_in_reg & m_apio->prm.home_ioi_mask) || (p_sev->prft.io_out_sts.bit.HOME == TRUE)) &&(m_apio->prm.mask_flag.bit.HOME == FALSE))
                {
                    m_apio->task_mode_cmd                       =   HOME_PFP_WORK;
                }
                else if ((m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[2]) || (p_sev->prft.io_out_sts.bit.ATMOD == TRUE))
                {
                    m_apio->task_mode_cmd                       =   MIX_AUTO_PFP_WORK;
                }
                else
                {
                    if ((m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[0]) || (p_sev->prft.io_out_sts.bit.LFBUT == TRUE))
                    {
                        m_apio->task_mode_cmd                   =   JOG_VCTL_PFP_WORK;
                        p_sev->pos.seq.prm.vcmd_set_inx         =   0;
                    }
                    else if ((m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[1]) || (p_sev->prft.io_out_sts.bit.RTBUT == TRUE))
                    {
                        m_apio->task_mode_cmd                   =   JOG_VCTL_PFP_WORK;
                        p_sev->pos.seq.prm.vcmd_set_inx         =   1;
                    }
                    else
                    {
                        m_apio->task_mode_cmd                   =   JOG_VCTL_PFP_WORK;
                        p_sev->pos.seq.prm.vcmd_set_inx         =   2;
                    }
                }
            }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            if ((m_apio->io_in_reg & m_apio->prm.start_ioi_mask) || (p_sev->prft.io_out_sts.bit.SEVEN == TRUE))
            {
                m_apio->servo_act_on            =       TRUE;
                m_apio->servo_off_delay_cnt     =       0;
            }
            else
            {
                if (m_apio->servo_act_on == TRUE)
                {
                    m_apio->servo_off_delay_cnt++;

                    if (m_apio->servo_off_delay_cnt >= m_apio->prm.servo_off_delay_tim)
                    {
                        m_apio->servo_act_on            =   FALSE;
                        m_apio->servo_off_delay_cnt     =   0;
                    }
                }
                m_apio->task_mode_cmd               =   STOP_VCTL_PFP_WORK;
            }
//----------------------------------------------------------------------------------------------------------------
            if ((((m_apio->io_in_reg & m_apio->prm.clear_ioi_mask) && ((m_apio->io_in_reg_lst & m_apio->prm.clear_ioi_mask) == 0))||\
                ((p_sev->prft.io_out_sts.bit.CLEAR == TRUE) && (p_sev->prft.io_out_sts_lst.bit.CLEAR == FALSE)))\
                && (m_apio->prm.mask_flag.bit.CLEAR == FALSE))
            {
                // clear servo alarm code variable
                if (p_sev->cur.pro.alm_flag == TRUE)
                {
                    p_sev->cur.pro.pfInitAlarmVar(&p_sev->cur.pro, n_axis);
                    KpiInitSafeFuncVar(&p_sev->safe);

                    m_apio->clear_slv_flag              =   TRUE;
                }

                if (p_sev->prft.qua_ng_flag == TRUE)
                {
                    p_sev->prft.pfit_sts.all                =   0;
                    p_sev->prft.pfit_sts_sec.bit.PFIPED     =   FALSE;
                    p_sev->prft.pfit_sts_sec.bit.FBCPED     =   FALSE;
                
                    p_sev->prft.qua_ng_flag             =   FALSE;
                    p_sev->prft.auto_run_en_flag        =   FALSE;
                }
            }
//----------------------------------------------------------------------------------------------------------------
            if ((p_sev->prft.pfit_sev_mode == AUTO_MIX_CTL_PFSM) && (p_schd->curr_id == PFITCLD) && (p_schd->curr_state == ON))
            {
                if (p_sev->prft.auto_mode == INIT_STAGE_ATPF)
                {
//----------------------------------------------------------------------------------------------------------------
                    if (p_sev->prft.prm.qua_insp_opt.bit.ATOM == FALSE)
                    {
                        if ((m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[0]) && (m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[1]))
                        {
                            p_sev->prft.auto_run_en_flag      =   TRUE;
                        }
                    }
                    else
                    {
                        if ((((m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[0])) && ((m_apio->io_in_reg_lst & m_apio->prm.pp_bit_ioi_mask[0]) == 0))||\
                            (((m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[1])) && ((m_apio->io_in_reg_lst & m_apio->prm.pp_bit_ioi_mask[1]) == 0)))
                        {
                            p_sev->prft.auto_run_en_flag      =   TRUE;
                        }
                    }
//----------------------------------------------------------------------------------------------------------------
                }
                else
                {
                    KpiPreFitQuaInspTreat(&p_sev->prft, m_sev);
                }
            }
//----------------------------------------------------------------------------------------------------------------
            if (((p_sev->prft.pfit_sts.all != 0) && (p_sev->prft.prm.qua_insp_opt.bit.QJDG == TRUE)) ||\
                (p_sev->prft.pfit_sts.bit.OVPOS == TRUE) || (p_sev->prft.pfit_sts.bit.OVPRE == TRUE))
            {
                p_sev->prft.qua_ng_flag                 =   TRUE;
            }
//----------------------------------------------------------------------------------------------------------------
            if (m_apio->io_in_reg & m_apio->prm.pp_bit_ioi_mask[4])
            {
                p_sev->prft.io_out_sts.bit.RETRAEN      =   TRUE;
            }
            else
            {
                p_sev->prft.io_out_sts.bit.RETRAEN      =   FALSE;
            }
//----------------------------------------------------------------------------------------------------------------
            m_apio->io_in_reg_lst                       =   m_apio->io_in_reg;
            p_sev->prft.io_out_sts_lst.all              =   p_sev->prft.io_out_sts.all;
//----------------------------------------------------------------------------------------------------------------
            if (p_sev->prft.qua_ok_flag == TRUE)
            {
                m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.pp_bit_ioo_mask[0];
            }
            else
            {
                m_apio->io_out_reg          =       m_apio->io_out_reg &(~m_apio->prm.pp_bit_ioo_mask[0]);
            }

            if (p_sev->prft.qua_ng_flag == TRUE)
            {
                m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.pp_bit_ioo_mask[1];
            }
            else
            {
                m_apio->io_out_reg          =       m_apio->io_out_reg &(~m_apio->prm.pp_bit_ioo_mask[1]);
            }


            if (p_sev->prft.pfit_sts_sec.bit.PFIPED    ==  TRUE)
            {
                m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.pp_bit_ioo_mask[2];
            }
            else
            {
                m_apio->io_out_reg          =       m_apio->io_out_reg &(~m_apio->prm.pp_bit_ioo_mask[2]);
            }

            if (((p_sev->prft.pfit_sts_sec.bit.FBCPED  == TRUE) && (p_sev->prft.pfit_sev_mode == AUTO_MIX_CTL_PFSM) \
                && (p_schd->curr_id == PFITCLD) && (p_schd->curr_state == ON)))
            {
                m_apio->io_out_reg          =      m_apio->io_out_reg | m_apio->prm.pp_bit_ioo_mask[3];
            }
            else
            {
                m_apio->io_out_reg          =       m_apio->io_out_reg &(~m_apio->prm.pp_bit_ioo_mask[3]);
            }
//----------------------------------------------------------------------------------------------------------------
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case DRV_CMD_EMBEDED_APP_SRC:
        {
            ApiDoEmbeddedApp(&p_sev->ebap, m_sev, m_schd);
//----------------------------------------------------------------------------------------------------------------
            m_apio->io_in_reg_lst           =   m_apio->io_in_reg;
            m_apio->task_mode_cmd           =   p_sev->ebap.task_mode_out;
            m_apio->servo_act_on            =   p_sev->ebap.act_on_out;
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case DRV_CMD_SENLES_PMSM_SRC:
        {
//----------------------------------------------------------------------------------------------------------------
            switch (p_sev->pos.seq.prm.usr_cmd_src)
            {
                case    PC_CMD_USCS:
                {
                    break;
                }
                case    FIELD_BUS_CMD_USCS:
                {
                    p_sev->pos.seq.usr_ctl_word.all     =   p_sev->pos.seq.ctl_word.all;
                    break;
                }
                case    IO_CMD_USCS:
                {
                    if (((m_apio->io_in_reg & m_apio->prm.stop_ioi_mask) || (m_apio->io_in_reg & m_apio->prm.stop_sec_ioi_mask)) && (m_apio->prm.mask_flag.bit.STOP == FALSE))
                    {
                        p_sev->pos.seq.usr_ctl_word.bit.OMS             =   QUIK_STOP_INS_MODE;
                    }
                    else
                    {
                        p_sev->pos.seq.usr_ctl_word.bit.OMS             =   PROF_VEL_INS_MODE;
                    }

                    if (m_apio->io_in_reg & m_apio->prm.start_ioi_mask)
                    {
                        p_sev->pos.seq.usr_ctl_word.bit.SO              =       TRUE;
                        m_apio->servo_off_delay_cnt                     =       0;
                    }
                    else
                    {
                        if (p_sev->pos.seq.usr_ctl_word.bit.SO == TRUE)
                        {
                            m_apio->servo_off_delay_cnt++;

                            if (m_apio->servo_off_delay_cnt >= m_apio->prm.servo_off_delay_tim)
                            {
                                p_sev->pos.seq.usr_ctl_word.bit.SO          =   FALSE;
                                m_apio->servo_off_delay_cnt                 =   0;
                            }
                        }
                        p_sev->pos.seq.usr_ctl_word.bit.OMS             =   QUIK_STOP_INS_MODE;
                    }

                    if (m_apio->io_in_reg & m_apio->prm.clear_ioi_mask)
                    {
                        p_sev->pos.seq.usr_ctl_word.bit.FR          =   1;
                    }
                    else
                    {
                        p_sev->pos.seq.usr_ctl_word.bit.FR          =   0;
                    }
//----------------------------------------------------------------------------------------------------------------
                    break;
                }
                default:
                {
                    break;
                }
            }
//----------------------------------------------------------------------------------------------------------------
            // clear servo alarm flag
            if ((p_sev->pos.seq.usr_ctl_word.bit.FR == 1) && (p_sev->pos.seq.usr_ctl_word_lst.bit.FR == 0))
            {
                // clear servo alarm code variable
                if (p_sev->cur.pro.alm_flag == TRUE)
                {
                    AlmInitAlarmVar(&p_sev->cur.pro, p_sev->cur.prm.axis_sn);
                    KpiInitSafeFuncVar(&p_sev->safe);
                }
            }
//---------------------------------------------------------------------------------------------------------
            p_sev->pos.seq.sts_word.bit.RTSO		=	(p_schd->serv_ready  == TRUE) ? TRUE : FALSE;
            p_sev->pos.seq.sts_word.bit.FALT		=	(p_sev->cur.pro.alm_flag == TRUE) ? TRUE : FALSE;
            p_sev->pos.seq.sts_word.bit.OMSS		=	p_sev->pos.seq.ctl_word.bit.OMS;
            p_sev->pos.seq.sts_word.bit.OES			=	p_sev->pos.seq.ctl_word.bit.EO;

            if ((p_sev->pos.apio.curr_stage == GRAD_THREE_STATE_APIO) && (p_schd->curr_state == ON))
            {
                p_sev->pos.seq.sts_word.bit.SOS     =   TRUE;
            }
            else
            {
                p_sev->pos.seq.sts_word.bit.SOS		=	FALSE;
            }

            p_sev->pos.seq.usr_sts_word.all         =   p_sev->pos.seq.sts_word.all;
//----------------------------------------------------------------------------------------------------------------
            p_sev->pos.seq.usr_ctl_word_lst.all     =   p_sev->pos.seq.usr_ctl_word.all;
            m_apio->io_in_reg_lst                   =   m_apio->io_in_reg;
//----------------------------------------------------------------------------------------------------------------
            switch	(p_sev->pos.seq.usr_ctl_word.bit.OMS)
            {
                case	PROF_VEL_INS_MODE:
                {
                    m_apio->task_mode_cmd			=	SENS_LESS_SEQ_WORK;
                    break;
                }
                default:
                {
                    m_apio->task_mode_cmd			=	STOP_SENS_LESS_SEQ_WORK;
                    break;
                }
            }
            m_apio->servo_act_on                    =   p_sev->pos.seq.usr_ctl_word.bit.SO;
//----------------------------------------------------------------------------------------------------------------
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        case DRV_CMD_IM_DRV_SRC:
        {
//----------------------------------------------------------------------------------------------------------------
            switch (p_sev->pos.seq.prm.usr_cmd_src)
            {
                case    PC_CMD_USCS:
                {
                    break;
                }
                case    FIELD_BUS_CMD_USCS:
                {
                    p_sev->pos.seq.usr_ctl_word.all     =   p_sev->pos.seq.ctl_word.all;
                    break;
                }
                default:
                {
                    break;
                }
            }
//----------------------------------------------------------------------------------------------------------------
 // clear servo alarm flag
            if ((p_sev->pos.seq.usr_ctl_word.bit.FR == 1) && (p_sev->pos.seq.usr_ctl_word_lst.bit.FR == 0))
            {
                // clear servo alarm code variable
                if (p_sev->cur.pro.alm_flag == TRUE)
                {
                    AlmInitAlarmVar(&p_sev->cur.pro, p_sev->cur.prm.axis_sn);
                    KpiInitSafeFuncVar(&p_sev->safe);
                }
            }
//---------------------------------------------------------------------------------------------------------
            p_sev->pos.seq.sts_word.bit.RTSO		=	(p_schd->serv_ready  == TRUE) ? TRUE : FALSE;
            p_sev->pos.seq.sts_word.bit.FALT		=	(p_sev->cur.pro.alm_flag == TRUE) ? TRUE : FALSE;
            p_sev->pos.seq.sts_word.bit.OMSS		=	p_sev->pos.seq.ctl_word.bit.OMS;
            p_sev->pos.seq.sts_word.bit.OES			=	p_sev->pos.seq.ctl_word.bit.EO;

            if ((p_sev->pos.apio.curr_stage == GRAD_THREE_STATE_APIO) && (p_schd->curr_state == ON))
            {
                p_sev->pos.seq.sts_word.bit.SOS     =   TRUE;
            }
            else
            {
                p_sev->pos.seq.sts_word.bit.SOS		=	FALSE;
            }

            p_sev->pos.seq.usr_sts_word.all         =   p_sev->pos.seq.sts_word.all;
//----------------------------------------------------------------------------------------------------------------
            p_sev->pos.seq.usr_ctl_word_lst.all     =   p_sev->pos.seq.usr_ctl_word.all;
            m_apio->io_in_reg_lst                   =   m_apio->io_in_reg;
//----------------------------------------------------------------------------------------------------------------
            switch	(p_sev->pos.seq.usr_ctl_word.bit.OMS)
            {
                case	PROF_VEL_INS_MODE:
                {
                    m_apio->task_mode_cmd			=	PROF_VCTL_IM_SEQ_WORK;
                    break;
                }
                default:
                {
                    m_apio->task_mode_cmd			=	STOP_VCTL_IM_SEQ_WORK;
                    break;
                }
            }
            m_apio->servo_act_on                    =   p_sev->pos.seq.usr_ctl_word.bit.SO;
//----------------------------------------------------------------------------------------------------------------
            break;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        default:
        {
            m_apio->task_mode_cmd           =   STOP_VCTL_SEQ_WORK;
            m_apio->servo_act_on            =   FALSE;
            break;
        }
    }
//#########################################################################################################
// servo PLC state logic
//#########################################################################################################
    if (m_apio->servo_act_on == TRUE)
    {
        switch (m_apio->curr_stage)
        {
            case    INIT_STAGE_APIO:
            {
                m_apio->stage_delay_cnt++;
                if (m_apio->stage_delay_cnt >= m_apio->prm.grad_sw_delay_tim)
                {
                    m_apio->curr_stage              =   GRAD_ONE_STAGE_APIO;
                    m_apio->sync_pos_in             =   p_sev->cur.rsv.pos_in;
                    m_apio->stage_delay_cnt         =   0;
                }
                m_apio->task_mode_out           =   IDLE_SEQ_WORK;
                break;
            }
            case    GRAD_ONE_STAGE_APIO:
            {
                if ((m_apio->prm.grad_one_task == MIPA_SEQ_WORK) && (p_sev->mfj.pos_adj_flag == FALSE))
                {
                    p_schd->pos_adjr_tmp        =   m_apio->prm.mipa_curr_cmd;
                    m_apio->task_mode_out       =   MIPA_SEQ_WORK;
                }
                else
                {
                    m_apio->task_mode_out       =   IDLE_SEQ_WORK;
                    m_apio->curr_stage          =   GRAD_ONE_RELAY_STATE_APIO;
                }
                break;
            }
            case    GRAD_ONE_RELAY_STATE_APIO:
            {
                m_apio->stage_delay_cnt++;
                if (m_apio->stage_delay_cnt >= m_apio->prm.grad_sw_delay_tim)
                {
                    m_apio->curr_stage          =   GRAD_TWO_STATE_APIO;
                    m_apio->stage_delay_cnt     =   0;
                }
                break;
            }
            case    GRAD_TWO_STATE_APIO:
            {
                m_apio->curr_stage          =   GRAD_TWO_RELAY_STATE_APIO;
                m_apio->task_mode_out       =   IDLE_SEQ_WORK;

                break;
            }
            case    GRAD_TWO_RELAY_STATE_APIO:
            {
                m_apio->stage_delay_cnt++;
                if (m_apio->stage_delay_cnt >= m_apio->prm.grad_sw_delay_tim)
                {
                    m_apio->curr_stage          =   GRAD_THREE_STATE_APIO;
                    m_apio->stage_delay_cnt     =   0;
                }
                break;
            }
            case    GRAD_THREE_STATE_APIO:
            {
                if (m_apio->prm.mask_flag.bit.EXOIN ==  FALSE)
                {
                    m_apio->task_mode_out           =   m_apio->task_mode_cmd;
                }
                else
                {
                    m_apio->task_mode_out           =   m_apio->prm.grad_three_task;
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    else
    {
        m_apio->curr_stage                  =       m_apio->prm.init_stage;
        m_apio->stage_delay_cnt             =       0;
//----------------------------------------------------------------------------------------------------------------
        if ((m_apio->prm.grad_one_task == MIPA_SEQ_WORK) && (p_sev->mfj.pos_adj_flag == FALSE))
        {
            m_apio->task_mode_out           =   MIPA_SEQ_WORK;
        }
        else
        {
            if (m_apio->prm.mask_flag.bit.EXOIN ==  FALSE)
            {
                m_apio->task_mode_out           =   m_apio->task_mode_cmd;
            }
            else
            {
                m_apio->task_mode_out           =   m_apio->prm.grad_three_task;
            }
        }
//----------------------------------------------------------------------------------------------------------------
    }
//#########################################################################################################
// position limit sw flag set
//#########################################################################################################
    if (m_apio->io_in_reg & m_apio->prm.pos_lim_real_ioi_mask)
    {
        m_apio->pos_lim_io_flag                 =   TRUE;
    }
    else
    {
        m_apio->pos_lim_io_flag                 =   FALSE;
    }

    if (m_apio->io_in_reg & m_apio->prm.neg_lim_real_ioi_mask)
    {
        m_apio->neg_lim_io_flag                 =   TRUE;
    }
    else
    {
        m_apio->neg_lim_io_flag                 =   FALSE;
    }
//#########################################################################################################
// servo safety function input IO
//#########################################################################################################
    if (p_sev->pos.seq.prm.cfg_opt3.bit.SAFEFUNCEN != FALSE)
    {
        if (m_apio->io_in_reg & m_apio->prm.ss1_cmd_ioi_mask)
        {
           p_sev->safe.cmd_in.bit.SS1              =   TRUE;
        }
        else
        {
           p_sev->safe.cmd_in.bit.SS1              =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
        if (m_apio->io_in_reg & m_apio->prm.ss2_cmd_ioi_mask)
        {
           p_sev->safe.cmd_in.bit.SS2              =   TRUE;
        }
        else
        {
           p_sev->safe.cmd_in.bit.SS2              =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
        if (m_apio->io_in_reg & m_apio->prm.sls1_cmd_ioi_mask)
        {
           p_sev->safe.cmd_in.bit.SLS1              =   TRUE;
        }
        else
        {
           p_sev->safe.cmd_in.bit.SLS1              =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
        if (m_apio->io_in_reg & m_apio->prm.sls2_cmd_ioi_mask)
        {
           p_sev->safe.cmd_in.bit.SLS2              =   TRUE;
        }
        else
        {
           p_sev->safe.cmd_in.bit.SLS2              =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
        if (m_apio->io_in_reg & m_apio->prm.sls3_cmd_ioi_mask)
        {
           p_sev->safe.cmd_in.bit.SLS3              =   TRUE;
        }
        else
        {
           p_sev->safe.cmd_in.bit.SLS3              =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
        if (m_apio->io_in_reg & m_apio->prm.sls4_cmd_ioi_mask)
        {
           p_sev->safe.cmd_in.bit.SLS4              =   TRUE;
        }
        else
        {
           p_sev->safe.cmd_in.bit.SLS4              =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
        if (m_apio->io_in_reg & m_apio->prm.ack_cmd_ioi_mask)
        {
           p_sev->safe.cmd_in.bit.ACK               =   TRUE;
        }
        else
        {
           p_sev->safe.cmd_in.bit.ACK               =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->cur.pro.power_alm_inf.bit.STOHDFL != FALSE)
        {
            p_sev->safe.safe_alm_code.bit.STOERR    =   TRUE;
        }

        if (p_sev->cur.pro.power_alm_inf.bit.STOHDIN != FALSE)
        {
            p_sev->safe.cmd_in.bit.STO              =   TRUE;
        }
        else
        {
            p_sev->safe.cmd_in.bit.STO              =   FALSE;
        }
//--------------------------------------------------------------------------------------------------------
    }
//#########################################################################################################
// servo safety function output IO
//#########################################################################################################
    if (p_sev->pos.seq.prm.cfg_opt3.bit.SAFEFUNCEN != FALSE)
    {
        if (p_sev->safe.ss1_sts == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.ss1_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.ss1_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.ss2_sts == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.ss2_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.ss2_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.sto_sts == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.sto_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.sto_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.sos_sts == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.sos_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.sos_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.sls_sts.bit.SLS1 == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.sls1_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.sls1_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.sls_sts.bit.SLS2 == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.sls2_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.sls2_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.sls_sts.bit.SLS3 == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.sls3_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.sls3_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.sls_sts.bit.SLS4 == TRUE)
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.sls4_act_ioo_mask;
        }
        else
        {
            m_apio->io_out_reg         =      m_apio->io_out_reg &(~m_apio->prm.sls4_act_ioo_mask);
        }
//--------------------------------------------------------------------------------------------------------
        if (p_sev->safe.sto_sts != FALSE)
        {
            HalEnableStoOutput(n_axis);
        }
        else
        {
            HalDisableStoOutput(n_axis);
        }
//--------------------------------------------------------------------------------------------------------
    }
//#########################################################################################################
// servo state output through IO
//#########################################################################################################
    if (p_sev->cur.pro.alm_flag ==  TRUE)
    {
         m_apio->io_out_reg         =      m_apio->io_out_reg | m_apio->prm.alarm_ioo_mask;
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg &(~m_apio->prm.alarm_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
    if ( ((p_schd->curr_id == POSCLD) || (p_schd->curr_id == PFITCLD)) &&\
         (p_sev->pos.seq.fix_pos_flag == TRUE) && (p_schd->curr_state == ON))
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg | m_apio->prm.place_in_ioo_mask;
        m_apio->io_out_reg          =       m_apio->io_out_reg | m_apio->prm.home_finish_ioo_mask;

        if (m_apio->homed_delay_cnt <= 0x1000000)
        {
            m_apio->homed_delay_cnt++;
        }
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.place_in_ioo_mask);
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.home_finish_ioo_mask);

        m_apio->homed_delay_cnt     =       0;
    }
//--------------------------------------------------------------------------------------------------------
    if ((m_apio->homed_delay_cnt > 0) && (m_apio->homed_delay_cnt <= m_apio->prm.homed_pulse_wd_tim))
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg | m_apio->prm.homed_pulse_ioo_mask;
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.homed_pulse_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
    if ( (p_sev->pos.seq.prm.sev_mode == OPEN_VCTL_SERVO) && (p_schd->curr_state == ON) && (p_schd->curr_id == POSCLD))
    {
        ltmp        =   (p_sev->pos.ffd.spdr >> 10);
        ltmp        =   IQAbsCal(ltmp - p_sev->cur.pro.spd_out);

        if (ltmp <= m_apio->prm.spd_err_llim)
        {
            m_apio->io_out_reg      =       m_apio->io_out_reg | m_apio->prm.spd_reach_ioo_mask;
        }
        else if (ltmp > m_apio->prm.spd_err_ulim)
        {
            m_apio->io_out_reg      =       m_apio->io_out_reg & (~m_apio->prm.spd_reach_ioo_mask);
        }
        else
        {}
    }
    else
    {
        m_apio->io_out_reg      =       m_apio->io_out_reg & (~m_apio->prm.spd_reach_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
    ltmp    =    IQAbsCal(p_sev->cur.pro.spd_out);
    if (ltmp > m_apio->prm.spd_err_ulim)
    {
        m_apio->io_out_reg      =       m_apio->io_out_reg | m_apio->prm.running_ioo_mask;
    }
    else if (ltmp <= m_apio->prm.spd_err_llim)
    {
        m_apio->io_out_reg      =       m_apio->io_out_reg &(~m_apio->prm.running_ioo_mask);
    }
    else
    {}
//--------------------------------------------------------------------------------------------------------
    if (p_sev->mfj.pos_adj_flag == TRUE)
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg | m_apio->prm.phase_finded_ioo_mask;
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.phase_finded_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
    if ((p_schd->curr_state == ON) && (p_schd->curr_id == POSCLD) && (m_apio->curr_stage == GRAD_THREE_STATE_APIO))
    {
        m_apio->io_out_reg      	=       m_apio->io_out_reg | m_apio->prm.zcap_sts_ioo_mask;
        m_apio->io_out_reg          =       m_apio->io_out_reg | m_apio->prm.servo_ready_ioo_mask;
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.zcap_sts_ioo_mask);
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.servo_ready_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
    if ((p_sev->cur.pwr.out_brak_flag == FALSE) && (p_sev->cur.pwr.act_res_ob_flag == FALSE))
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.res1_out_ioo_mask);	  
    }
    else
    {
        m_apio->io_out_reg      	=       m_apio->io_out_reg | m_apio->prm.res1_out_ioo_mask;
    }
//--------------------------------------------------------------------------------------------------------
    if (( (p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO) && (p_schd->curr_id == POSCLD) &&\
         (p_sev->pos.seq.pcmd_set_reached_flag == TRUE) && (p_schd->curr_state == ON)) || \
		 ((p_sev->pos.seq.prm.sev_mode == FIX_PCTL_SERVO) && (p_schd->curr_id == POSCLD) &&\
         (p_sev->pos.seq.fix_pos_flag   ==	TRUE) && (p_schd->curr_state == ON)) ) 
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg | m_apio->prm.pp_finished_ioo_mask;
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.pp_finished_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
    if ((m_apio->pos_lim_io_flag == TRUE) || (m_apio->neg_lim_io_flag == TRUE))
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg | m_apio->prm.lim_sw_warn_ioo_mask;
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.lim_sw_warn_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
    if ( (p_schd->curr_state == ON) && (p_schd->curr_id == POSCLD))
    {
        ltmp        =   IQAbsCal(p_sev->cur.ctl.iq_ref);

        if (ltmp >= m_apio->prm.curr_level_ulim)
        {
            m_apio->io_out_reg      =       m_apio->io_out_reg | m_apio->prm.curr_reach_ioo_mask;
        }
        else if (ltmp <= m_apio->prm.curr_level_llim)
        {
            m_apio->io_out_reg      =       m_apio->io_out_reg & (~m_apio->prm.curr_reach_ioo_mask);
        }
        else
        {}
    }
    else
    {
        m_apio->io_out_reg          =       m_apio->io_out_reg & (~m_apio->prm.curr_reach_ioo_mask);
    }
//--------------------------------------------------------------------------------------------------------
	m_apio->opera_en_flag_lst		=	m_apio->opera_en_flag;
//--------------------------------------------------------------------------------------------------------
//////////////////////////////////////////////////////////////////////////////////////////////////////////
    HalSetIoOutputValue(&m_apio->io_out_reg, n_axis);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_apio->prm.cfg_opt.bit.AOTQR == TRUE)
    {
        m_apio->vdac_in                     =   p_sev->cur.ctl.iq_ref;
        ltmp                                =   IQmpy(m_apio->vdac_in, m_apio->prm.k_cmd_to_dac, 12);

        m_apio->vdac_out                    =   ltmp - m_apio->prm.vdac_ofst;

        HalSetDacOutputValue(&m_apio->vdac_out, n_axis);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

int16   KpiApioPowerOnMotPhaseFind(APIO_CONF * m_apio, void * m_sev, void * m_schd)
{
    SERVO_OBJ       * p_sev;
    SERVO_SCHD      * p_schd;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    p_sev		=	(SERVO_OBJ *)(m_sev);
    p_schd		=	(SERVO_SCHD *)(m_schd);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (p_sev->mfj.pos_adj_flag == FALSE)
    {
        m_apio->task_mode_out           =   MIPA_SEQ_WORK;
        p_schd->pos_adjr_tmp            =   m_apio->prm.mipa_curr_cmd;
        m_apio->servo_act_on            =   TRUE;
    }
    else
    {
        m_apio->task_mode_out           =   IDLE_SEQ_WORK;
        m_apio->servo_act_on            =   FALSE;

        m_apio->pompf_finish_flag       =   TRUE;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//#########################################################################################################
// delta position calculate for master and slave encoder feedback
//#########################################################################################################




/////////////////////////////////////////////////  no more ////////////////////////////////////////////////////
