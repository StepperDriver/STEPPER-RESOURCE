//=========================================================================================================
// project		:	reference filter design in servo system
// File			:	RefFilt.c
// discription	:	reference filter algorithm design in servo system
//
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g/1487
// date			:	2016/02/22
// copyright(C)	:	googoltech	(2016-2020)
//=========================================================================================================
#include	"DspCpu.h"
#include	"VirFloatMath.h"
#include	"Kernel.h"
#include	"HalResource.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"

#include    "EmbdAppKernel.h"




//*********************************************************************************************************
//*                             INITIALIZATION OF FORCE-POSITION CONTROL MODULE
//*
//* Description: This function is used to initializte the force-position control module
//*
//*
//* Arguments  : m_fpc		is a pointer to force-position control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   ApiInitForcePosCtlModule(FPC_ART * m_fpc, int16 n_axis)
{
    Uint16	utmp;
    Uint32	lutmp;
    int16   i;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter initialization
///////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
    {
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_CFG_OPT_ALL, &utmp);
        m_fpc->prm.cfg_opt.all                          =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_VEL_CTL_PRM_POS_RAT_5, &utmp);
        m_fpc->prm.tqr_ulim_rat_init                    =   IQSatLimit(utmp, 4096, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_VEL_CTL_PRM_NEG_RAT_5, &utmp);
        m_fpc->prm.tqr_llim_rat_init                    =   IQSatLimit(utmp, 4096, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_TQR_ULIM_RAT, &utmp);
        m_fpc->prm.tqr_ulim_rat                         =   IQSatLimit(utmp, 4096, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_TQR_LLIM_RAT, &utmp);
        m_fpc->prm.tqr_llim_rat                         =   IQSatLimit(utmp, 4096, 1);
//----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_CMD, &lutmp);
        m_fpc->prm.ffwd_pos_cmd                         =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_RETRA_POS_CMD, &lutmp);
        m_fpc->prm.retra_pos_cmd                        =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_VCMD_SW_POS_THD, &lutmp);
        m_fpc->prm.vcmd_sw_pos_thd                      =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PROF_MAX_SPD, &lutmp);
        m_fpc->prm.prof_max_spd                         =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PROF_ACC, &lutmp);
        m_fpc->prm.prof_acc                             =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PROF_DEC, &lutmp);
        m_fpc->prm.prof_dec                             =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_FST, &lutmp);
        m_fpc->prm.prof_vel_cmd_fst                     =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PROF_VEL_CMD_SEC, &lutmp);
        m_fpc->prm.prof_vel_cmd_sec                     =   lutmp;
//-----------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM, &utmp);
        m_fpc->prm.force_hold_tim                       =   IQSatLimit(utmp, 0x7fff, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_STOP_JDG_TIM, &utmp);
        m_fpc->prm.stop_jdg_tim                         =   IQSatLimit(utmp, 0x7fff, 1);
//------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_VEL_ULIM, &lutmp);
        m_fpc->prm.force_stop_vel_ulim                  =   IQSatLimit(lutmp, 0x1000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_POS_MV_LIM, &lutmp);
        m_fpc->prm.pos_mv_lim                           =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_EN_OP_PCMD_LIM, &lutmp);
        m_fpc->prm.en_op_pcmd_lim                       =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRES_CMD, &lutmp);
        m_fpc->prm.pres_cmd                             =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_K_G_TO_TQR, &lutmp);
        m_fpc->prm.k_g_to_tqr                           =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_FTC_POS_INTV, &lutmp);
        m_fpc->prm.ftc_pos_intv                         =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRE_G_CMD, &utmp);
        m_fpc->prm.pre_g_cmd                            =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_NUM, &utmp);
        m_fpc->prm.ftc_tbl_num                          =   IQSatLimit(utmp, TQR_POS_COMP_TBL_NUM, 1);


        if (m_fpc->prm.cfg_opt.bit.FPCOMP == TRUE)
        {
            for (i = 0; i < TQR_POS_COMP_TBL_NUM; i++)
            {
                SclFramInit_Read16(n_axis, (i + TQR_POS_COMP_TBL_ADR_OFST), &utmp);
                m_fpc->prm.ftc_tbl[i]		=	utmp;
            }
        }
        else
        {
            for (i = 0; i < TQR_POS_COMP_TBL_NUM; i++)
            {
                m_fpc->prm.ftc_tbl[i]		=	0;
            }
        }
//-----------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_EXT_MODE, &utmp);
        m_fpc->prm.ext_mode                             =   (tFrcPosExtMode)(utmp);
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_RETRA_ERR_LIM, &lutmp);
        m_fpc->prm.retra_err_lim                        =   IQSatLimit(lutmp, 0x70000000, 1);
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_LIM, &lutmp);
        m_fpc->prm.pre_reach_lim                        =   IQSatLimit(lutmp, 0x1000000, 1);
//-----------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_FORCE_STOP_IQR_LIM, &utmp);
        m_fpc->prm.force_stop_iqr_lim                   =   IQSatLimit(utmp, 15000, 0);
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_FORCE_HOLD_TIM2, &lutmp);
        m_fpc->prm.force_hold_tim2                      =   IQSatLimit(lutmp, 0x70000000, 1);
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_DELTA_POS_MV_LIM, &lutmp);
        m_fpc->prm.delta_pos_mv_lim                     =   IQSatLimit(lutmp, 0x70000000, 1);
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRES_CMD_OFST, &lutmp);
        m_fpc->prm.pres_cmd_ofst                        =   lutmp;
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_FTC_TBL_OFST, &lutmp);
        m_fpc->prm.ftc_tbl_ofst                         =   lutmp;
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRE_RISE_LIM, &lutmp);
        m_fpc->prm.pre_rise_lim                         =   lutmp;
//-----------------------------------------------------------------------------------------        
        m_fpc->prm.pre_ovshot_ulim                      =   16777216;
        m_fpc->prm.ovshot_pro_win_tim                   =   10;
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRE_HOLD_DELAY_TIM, &lutmp);
        m_fpc->prm.pre_hold_delay_tim                   =   IQSatLimit(lutmp, 0x70000000, 1);                   // pressure hold delay time | unit[ms]

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_FFWD_POS_SPACE, &lutmp);
        m_fpc->prm.ffwd_pos_space                       =   IQSatLimit(lutmp, 0x40000000, 1);                   // fast forward position space

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_VSW_POS_SPACE, &lutmp);
        m_fpc->prm.vsw_pos_space                        =   IQSatLimit(lutmp, 0x40000000, 1);                   // velocity switch positon space
//-----------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRE_REACH_WIN_TIM, &utmp);
        m_fpc->prm.pre_reach_win_tim                    =   IQSatLimit(utmp, 0x7fff, 0);
//-----------------------------------------------------------------------------------------
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_FPC_PRM_CFG_OPT2_ALL, &utmp);
        m_fpc->prm.cfg_opt2.all                         =   utmp;
//-----------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_K_POS_TO_PRE, &lutmp);
        m_fpc->prm.k_pos_to_pre                         =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_FPC_PRM_PRE_OBS_OFST, &lutmp);
        m_fpc->prm.pre_obs_ofst                         =   lutmp;
//-----------------------------------------------------------------------------------------
    }
    else
    {
        m_fpc->prm.cfg_opt.all                          =   0;

        m_fpc->prm.tqr_ulim_rat_init                    =   4096;                                                // real value of torque upper limit rate | unit[Q12]
        m_fpc->prm.tqr_llim_rat_init                    =   4096;                                                // real value of torque lower limit rate | unit[Q12]

        m_fpc->prm.tqr_ulim_rat                         =   4096;                                                // positive limit rate | unit[Q12]
        m_fpc->prm.tqr_llim_rat                         =   4096;                                                // negative limit rate | unit[Q12]
//-----------------------------------------------------------------------------------------
        m_fpc->prm.ffwd_pos_cmd                         =   1000;                                                // fast forward position command value
        m_fpc->prm.retra_pos_cmd                        =   0;                                                   // retra position command value
        m_fpc->prm.vcmd_sw_pos_thd                      =   1200;                                                // probe position threshold value

        m_fpc->prm.prof_max_spd                         =   0x800000;                                            // maximum speed for profile position mode
        m_fpc->prm.prof_acc                             =   4800;                                                // accrate of for profile position mode
        m_fpc->prm.prof_dec                             =   4800;                                                // decrate of for profile position mode
//-----------------------------------------------------------------------------------------
        m_fpc->prm.prof_vel_cmd_fst                     =   0x10000;                                             // the first velocity command in profile velocity mode | Nos[2^24]
        m_fpc->prm.prof_vel_cmd_sec                     =   0x8000;                                              // the second velocity command in profile velocity mode | Nos[2^24]

        m_fpc->prm.force_hold_tim                       =   1000;                                                // the hold time for force control | unit[ms]
        m_fpc->prm.stop_jdg_tim                         =   10;

        m_fpc->prm.force_stop_vel_ulim                  =   0x1000;                                              // the velocity limit for judge stopped | Nos[2^24]

        m_fpc->prm.pos_mv_lim                           =   2000;                                                // the total move limit of position mode

        m_fpc->prm.en_op_pcmd_lim                       =   0x100;

        m_fpc->prm.pres_cmd                             =   0;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.k_g_to_tqr                           =   IQ13(1.0);
        m_fpc->prm.ftc_pos_intv                         =   65536;
        m_fpc->prm.ftc_tbl_num                          =   64;
        m_fpc->prm.pre_g_cmd                            =   100;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.ext_mode                             =   AUTO_FP_MODE_FPEM;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.retra_err_lim                        =   10;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.pre_reach_lim                        =   100000;
        m_fpc->prm.force_stop_iqr_lim                   =   1500;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.force_hold_tim2                      =   1000;
        m_fpc->prm.delta_pos_mv_lim                     =   10000;

        m_fpc->prm.pres_cmd_ofst                        =   0;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.ftc_tbl_ofst                         =   0;

        m_fpc->prm.pre_rise_lim                         =   16777;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.pre_ovshot_ulim                      =   16777216;
        m_fpc->prm.ovshot_pro_win_tim                   =   10;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.pre_hold_delay_tim                   =   1;                                                  // pressure hold delay time | unit[ms]

        m_fpc->prm.ffwd_pos_space                       =   1000;                                               // fast forward position space
        m_fpc->prm.vsw_pos_space                        =   1000;                                               // velocity switch positon space

        m_fpc->prm.pre_reach_win_tim                    =   10;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.cfg_opt2.all                         =   0;
//-----------------------------------------------------------------------------------------
        m_fpc->prm.k_pos_to_pre                         =   0;
        m_fpc->prm.pre_obs_ofst                         =   0;
//-----------------------------------------------------------------------------------------
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// variable initialization
    m_fpc->work_mode                                =   INIT_STAGE_FPCM;

    m_fpc->force_hold_cnt                           =   0;
    m_fpc->stop_cnt                                 =   0;

    m_fpc->stop_flag                                =   FALSE;
    m_fpc->en_opera_flag                            =   FALSE;
    m_fpc->pml_flag                                 =   FALSE;

    m_fpc->acc_cood_pos_rt                          =   0;

    m_fpc->comp_tqr                                 =   0;
    m_fpc->tqr_cmd                                  =   0;

    m_fpc->iqr_comp_left                            =   0;
    m_fpc->iqr_comp_right                           =   0;

    m_fpc->usr_retra_flag                           =   FALSE;
    m_fpc->pre_reach_flag                           =   FALSE;

    m_fpc->force_hold_cnt2                          =   0;
    m_fpc->hold_pre_pos                             =   0;

    m_fpc->dpml_flag                                =   FALSE;
    m_fpc->ovshot_pro_cnt                           =   0;

    m_fpc->pre_hold_flag                            =   FALSE;
    m_fpc->pre_obs                                  =   0;
    m_fpc->pre_obs_cmp                              =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//*********************************************************************************************************
//*                             FORCE-POSITION CONTROL REALIZATION
//*
//* Description: This function is used to initializte the force-position control variable
//*
//*
//* Arguments  : m_fpc		is a pointer to force-position control variable
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   ApiInitForcePosCtlVar(FPC_ART * m_fpc)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_fpc->work_mode                                =   INIT_STAGE_FPCM;
    m_fpc->force_hold_cnt                           =   0;
    m_fpc->stop_cnt                                 =   0;

    m_fpc->stop_flag                                =   FALSE;
    m_fpc->en_opera_flag                            =   FALSE;
    m_fpc->pml_flag                                 =   FALSE;

    m_fpc->acc_cood_pos_rt                          =   0;

    m_fpc->comp_tqr                                 =   0;
    m_fpc->tqr_cmd                                  =   0;

    m_fpc->iqr_comp_left                            =   0;
    m_fpc->iqr_comp_right                           =   0;

    m_fpc->usr_retra_flag                           =   FALSE;
    m_fpc->pre_reach_flag                           =   FALSE;

    m_fpc->force_hold_cnt2                          =   0;
    m_fpc->hold_pre_pos                             =   0;
    m_fpc->dpml_flag                                =   FALSE;

    m_fpc->ovshot_pro_cnt                           =   0;

    m_fpc->pre_hold_flag                            =   FALSE;

    m_fpc->pre_obs                                  =   0;
    m_fpc->pre_obs_cmp                              =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

int16   ApiDoForcePosCtl(EMBD_INDP * m_embd, void * m_sev)
{
    int32		kx, ky;
    int32       ltmp, ltmp2;
    int64       lltmp;
    SERVO_OBJ	* p_sev;
    p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    lltmp                                       =   (p_sev->cur.rsv.acc_enc_fb2 * (int64)(p_sev->pos.mkr.prm.rot_res))/(int64)(p_sev->cur.rsv.prm.line_num_pctl);
    m_embd->fpc.acc_cood_pos_rt                 =   (p_sev->pos.seq.prm.posr_dir == 0) ? lltmp:-lltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch (m_embd->fpc.work_mode)
    {
        case    INIT_STAGE_FPCM:
        {
            KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_embd->fpc.prm.prof_max_spd, m_embd->fpc.prm.prof_acc, m_embd->fpc.prm.prof_dec);

            m_embd->pos_target              =   0;

            m_embd->pcmd_set_cnt            =   0;
            m_embd->pcmd_reach_flag         =   FALSE;

            m_embd->fpc.stop_flag           =   FALSE;
            m_embd->fpc.stop_cnt            =   0;
            m_embd->fpc.force_hold_cnt2     =   0;

            m_embd->fpc.pml_flag            =   FALSE;
            m_embd->fpc.dpml_flag           =   FALSE;
            m_embd->fpc.usr_retra_flag      =   FALSE;
            m_embd->fpc.pre_reach_flag      =   FALSE;

            m_embd->fpc.pre_hold_flag       =   FALSE;
//---------------------------------------------------------------------------------------------------------
            p_sev->vel.ctl.prm.pos_rat_5            =   m_embd->fpc.prm.tqr_ulim_rat_init;
            p_sev->vel.ctl.prm.neg_rat_5            =   m_embd->fpc.prm.tqr_llim_rat_init;

            kx                                      =	(int32)(p_sev->vel.ctl.prm.abs_rat_5) *  (int32)(p_sev->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
            ky                                      =	-((int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

            p_sev->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
            p_sev->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

            p_sev->vel.ctl.prm.vi_ulim              =	p_sev->vel.ctl.prm.vo_ulim << 1;
            p_sev->vel.ctl.prm.vi_llim              =	p_sev->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
            SclGetCycCmdPosRef(&p_sev->pos.seq.pcmd_in, p_sev->cur.prm.axis_sn);
            p_sev->pos.seq.pcmd_in_lst                 =   p_sev->pos.seq.pcmd_in;

            m_embd->fpc.work_mode           =   READY_PP_STAGE_FPCM;
            m_embd->task_mode_out           =   TRA_PCTL_SEQ_WORK;

            break;
        }
        case    READY_PP_STAGE_FPCM:
        {
            if (m_embd->fpc.prm.cfg_opt.bit.OPESRC == 0)
            {
                if ((m_embd->ctl_word.bit.EO == TRUE) && (m_embd->ctl_word_lst.bit.EO == FALSE))
                {
                    m_embd->fpc.en_opera_flag               =   TRUE;
                }
            }
            else
            {
                SclGetCycCmdPosRef(&p_sev->pos.seq.pcmd_in, p_sev->cur.prm.axis_sn);

                ltmp                                        =   IQAbsCal(p_sev->pos.seq.pcmd_in);
                ltmp2                                       =   IQAbsCal(p_sev->pos.seq.pcmd_in_lst);

                if ((ltmp > m_embd->fpc.prm.en_op_pcmd_lim) && (ltmp2 <= m_embd->fpc.prm.en_op_pcmd_lim))
                {
                    m_embd->fpc.en_opera_flag               =   TRUE;
                }
                p_sev->pos.seq.pcmd_in_lst                 =   p_sev->pos.seq.pcmd_in;
            }
 //-----------------------------------------------------------------------------------------------------------------------
            if (m_embd->fpc.en_opera_flag == TRUE)
            {
                KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_embd->fpc.prm.prof_max_spd, m_embd->fpc.prm.prof_acc, m_embd->fpc.prm.prof_dec);
 //-----------------------------------------------------------------------------------------------------------------------
                if ((m_embd->fpc.prm.cfg_opt.bit.FASTDETC == FALSE) && (m_embd->fpc.prm.cfg_opt.bit.AUTODETC != TRUE))
                {
                    m_embd->pos_target                          =   m_embd->fpc.prm.ffwd_pos_cmd  - m_embd->fpc.acc_cood_pos_rt;
                }
                else
                {
                    m_embd->pos_target                          =   0;
                    m_embd->fpc.prm.vcmd_sw_pos_thd             =   IQAbsCal(m_embd->fpc.acc_cood_pos_rt);
                }
 //-----------------------------------------------------------------------------------------------------------------------
                m_embd->pcmd_set_cnt                        =   0;
                m_embd->pcmd_reach_flag                     =   FALSE;
                m_embd->fpc.en_opera_flag                   =   FALSE;
                p_sev->pos.seq.pcmd_set_reached_flag        =   FALSE;

                m_embd->fpc.work_mode                       =   FFWD_PP_STAGE_FPCM;
            }
            else
            {
                if (m_embd->fpc.prm.ext_mode == CSP_FP_MODE_FPEM)
                {
                    SclGetCycCmdPosRef(&p_sev->pos.seq.pcmd_in, p_sev->cur.prm.axis_sn);
                    p_sev->pos.seq.pcmd_in_lst                 =   p_sev->pos.seq.pcmd_in;

                    m_embd->fpc.work_mode                       =   CSP_EXM_STAGE_FPCM;
                }
                m_embd->pos_target                          =   0;
            }

            m_embd->task_mode_out           =   TRA_PCTL_SEQ_WORK;
            break;
        }
        case    FFWD_PP_STAGE_FPCM:
        {
            if (m_embd->pcmd_reach_flag == FALSE)
            {
                lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);
                ltmp                                =   IQAbsCal(p_sev->cur.rsv.mot_spd);

                if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= p_sev->pos.seq.prm.fix_err_lim) && (ltmp <= p_sev->pos.seq.prm.stop_vel_lim))
                {
                    m_embd->pcmd_set_cnt++;
                    if (m_embd->pcmd_set_cnt >= m_embd->prm.pos_setting_tim)
                    {
                        m_embd->pcmd_reach_flag                 = TRUE;
                        m_embd->pcmd_set_cnt                    = 0;
                    }
                }
//---------------------------------------------------------------------------------------------------------
                if (m_embd->fpc.prm.cfg_opt.bit.OLORCL == TRUE)
                {
                    if (m_embd->fpc.prm.cfg_opt.bit.PCMDOFST == TRUE)
                    {
                        m_embd->pre_target                      =   m_embd->fpc.prm.pres_cmd - m_embd->fpc.prm.pres_cmd_ofst;
                    }
                    else
                    {
                        m_embd->pre_target                      =   m_embd->fpc.prm.pres_cmd;
                    }

                    if ((p_sev->cur.adc.pre_fb > m_embd->pre_target) && (m_embd->fpc.prm.cfg_opt.bit.PREALM == FALSE))
                    {
                        p_sev->cur.pro.alm_code.bit.OPRE        =   TRUE;
                    }
                }
//---------------------------------------------------------------------------------------------------------
                m_embd->task_mode_out                       =   TRA_PCTL_SEQ_WORK;
            }
            else
            {
                m_embd->pcmd_reach_flag                 =   FALSE;
                m_embd->pcmd_set_cnt                    =   0;
//---------------------------------------------------------------------------------------------------------
                if (m_embd->fpc.prm.cfg_opt.bit.FPCOMP == FALSE)
                {
                    p_sev->vel.ctl.prm.pos_rat_5            =   m_embd->fpc.prm.tqr_ulim_rat;
                    p_sev->vel.ctl.prm.neg_rat_5            =   m_embd->fpc.prm.tqr_llim_rat;

                    kx                                      =	(int32)(p_sev->vel.ctl.prm.abs_rat_5) *  (int32)(p_sev->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                    ky                                      =	-((int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12
                }
                else
                {
//------------------------------------------------------------------------------------------------------
                    if (m_embd->fpc.prm.cfg_opt.bit.FTCOFST == FALSE)
                    {
                        lltmp                                   =   IQAbsCal(m_embd->fpc.acc_cood_pos_rt);
                    }
                    else
                    {
                        lltmp                                   =   IQAbsCal(m_embd->fpc.acc_cood_pos_rt) - m_embd->fpc.prm.ftc_tbl_ofst;
                    }
//---------------------------------------------------------------------------------------------------------
                    if (lltmp >= 0)
                    {
                        ltmp                                    =   lltmp / m_embd->fpc.prm.ftc_pos_intv;
                        if (ltmp < (m_embd->fpc.prm.ftc_tbl_num-1))
                        {
                            m_embd->fpc.iqr_comp_left           =   m_embd->fpc.prm.ftc_tbl[ltmp];
                            m_embd->fpc.iqr_comp_right          =   m_embd->fpc.prm.ftc_tbl[ltmp+1];
                        }
                        else
                        {
                            m_embd->fpc.iqr_comp_left           =   m_embd->fpc.prm.ftc_tbl[m_embd->fpc.prm.ftc_tbl_num-1];
                            m_embd->fpc.iqr_comp_right          =   m_embd->fpc.prm.ftc_tbl[m_embd->fpc.prm.ftc_tbl_num-1];
                        }

                        ltmp2                                   =   lltmp - (ltmp * m_embd->fpc.prm.ftc_pos_intv);
                        ltmp                                    =   m_embd->fpc.prm.ftc_pos_intv - ltmp2;

                        lltmp                                   =   ((int64)(m_embd->fpc.iqr_comp_left) * (int64)(ltmp) + \
                                                                     (int64)(m_embd->fpc.iqr_comp_right) * (int64)(ltmp2)) /\
                                                                      m_embd->fpc.prm.ftc_pos_intv;

                        m_embd->fpc.comp_tqr                    =   (lltmp << 24)/15000;
                    }
                    else
                    {
                        m_embd->fpc.comp_tqr                    =   0;
                    }
//------------------------------------------------------------------------------------------------------
                    ltmp                                    =   IQmpy(m_embd->fpc.prm.pre_g_cmd, m_embd->fpc.prm.k_g_to_tqr, 3);
                    m_embd->fpc.tqr_cmd                     =   m_embd->fpc.comp_tqr + ltmp;

                    kx                                      =   m_embd->fpc.tqr_cmd;
                    ky                                      =   -m_embd->fpc.tqr_cmd;

                    p_sev->vel.ctl.prm.pos_rat_5            =   (m_embd->fpc.tqr_cmd >> 12);
                    p_sev->vel.ctl.prm.neg_rat_5            =   p_sev->vel.ctl.prm.pos_rat_5;

                }
//---------------------------------------------------------------------------------------------------------
                p_sev->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                p_sev->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                p_sev->vel.ctl.prm.vi_ulim              =	p_sev->vel.ctl.prm.vo_ulim << 1;
                p_sev->vel.ctl.prm.vi_llim              =	p_sev->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                m_embd->vel_target                      =   m_embd->fpc.prm.prof_vel_cmd_fst;
                m_embd->fpc.work_mode                   =   PROB_PV_STAGE_FPCM;

                m_embd->task_mode_out                   =   OPEN_VCTL_SEQ_WORK;
            }

            break;
        }
        case    PROB_PV_STAGE_FPCM:
        {
            ltmp                =   IQAbsCal(p_sev->cur.rsv.mot_spd);

            if (m_embd->fpc.stop_flag == FALSE)
            {
                if (ltmp <= m_embd->fpc.prm.force_stop_vel_ulim)
                {
                    if (m_embd->fpc.prm.cfg_opt.bit.HOLDCJD == TRUE)
                    {
                        ltmp2               =   IQAbsCal(p_sev->cur.ctl.iq_ref);
                        if (ltmp2 >= m_embd->fpc.prm.force_stop_iqr_lim)
                        {
                            m_embd->fpc.stop_cnt++;
                        }
                    }
                    else
                    {
                        m_embd->fpc.stop_cnt++;
                    }
                }

                if (m_embd->fpc.stop_cnt >= m_embd->fpc.prm.stop_jdg_tim)
                {
                    m_embd->fpc.stop_flag = TRUE;
                }
            }
//////////////////////////////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------------------------------
            if ((m_embd->fpc.prm.cfg_opt.bit.OLORCL == FALSE) && (m_embd->fpc.prm.cfg_opt.bit.FPCOMP == TRUE))
            {
                if (m_embd->fpc.prm.cfg_opt.bit.FTCOFST == FALSE)
                {
                    lltmp                                   =   IQAbsCal(m_embd->fpc.acc_cood_pos_rt);
                }
                else
                {
                    lltmp                                   =   IQAbsCal(m_embd->fpc.acc_cood_pos_rt) - m_embd->fpc.prm.ftc_tbl_ofst;
                }
//---------------------------------------------------------------------------------------------------------
                if (lltmp >= 0)
                {
                    ltmp                                    =   lltmp / m_embd->fpc.prm.ftc_pos_intv;
                    if (ltmp < (m_embd->fpc.prm.ftc_tbl_num-1))
                    {
                        m_embd->fpc.iqr_comp_left           =   m_embd->fpc.prm.ftc_tbl[ltmp];
                        m_embd->fpc.iqr_comp_right          =   m_embd->fpc.prm.ftc_tbl[ltmp+1];
                    }
                    else
                    {
                        m_embd->fpc.iqr_comp_left           =   m_embd->fpc.prm.ftc_tbl[m_embd->fpc.prm.ftc_tbl_num-1];
                        m_embd->fpc.iqr_comp_right          =   m_embd->fpc.prm.ftc_tbl[m_embd->fpc.prm.ftc_tbl_num-1];
                    }

                    ltmp2                                   =   lltmp - (ltmp * m_embd->fpc.prm.ftc_pos_intv);
                    ltmp                                    =   m_embd->fpc.prm.ftc_pos_intv - ltmp2;

                    lltmp                                   =   ((int64)(m_embd->fpc.iqr_comp_left) * (int64)(ltmp) + \
                                                                 (int64)(m_embd->fpc.iqr_comp_right) * (int64)(ltmp2)) /\
                                                                 m_embd->fpc.prm.ftc_pos_intv;

                    m_embd->fpc.comp_tqr                    =   (lltmp << 24)/15000;
                }
                else
                {
                    m_embd->fpc.comp_tqr                    =   0;
                }
//---------------------------------------------------------------------------------------------------------
                ltmp                                    =   IQmpy(m_embd->fpc.prm.pre_g_cmd, m_embd->fpc.prm.k_g_to_tqr, 3);
                m_embd->fpc.tqr_cmd                     =   m_embd->fpc.comp_tqr + ltmp;

                kx                                      =   m_embd->fpc.tqr_cmd;
                ky                                      =   -m_embd->fpc.tqr_cmd;

                p_sev->vel.ctl.prm.pos_rat_5            =   (m_embd->fpc.tqr_cmd >> 12);
                p_sev->vel.ctl.prm.neg_rat_5            =   p_sev->vel.ctl.prm.pos_rat_5;
//---------------------------------------------------------------------------------------------------------
                p_sev->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                p_sev->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                p_sev->vel.ctl.prm.vi_ulim              =	p_sev->vel.ctl.prm.vo_ulim << 1;
                p_sev->vel.ctl.prm.vi_llim              =	p_sev->vel.ctl.prm.vo_llim << 1;
            }
//------------------------------------------------------------------------------------------------------
//////////////////////////////////////////////////////////////////////////////////////////////////////////
            ltmp2               =  IQAbsCal(m_embd->fpc.acc_cood_pos_rt);
            if ((ltmp2 >= m_embd->fpc.prm.vcmd_sw_pos_thd) || (m_embd->fpc.stop_flag == TRUE))
            {
                m_embd->vel_target                          =   m_embd->fpc.prm.prof_vel_cmd_sec;
                m_embd->fpc.work_mode                       =   FORCE_PV_STAGE_FPCM;

                m_embd->fpc.stop_flag                       =   FALSE;
                m_embd->fpc.stop_cnt                        =   0;
            }

            m_embd->task_mode_out                   =   OPEN_VCTL_SEQ_WORK;
            break;
        }
        case    FORCE_PV_STAGE_FPCM:
        {
//------------------------------------------------------------------------------------------------------
            ltmp2               =  IQAbsCal(m_embd->fpc.acc_cood_pos_rt);
            if (((m_embd->fpc.prm.cfg_opt.bit.PMVLIM == TRUE) && (ltmp2 >= m_embd->fpc.prm.pos_mv_lim)) || (m_embd->fpc.usr_retra_flag == TRUE))
            {
                m_embd->vel_target                  =   0;
                m_embd->fpc.pml_flag                =   TRUE;
            }
//------------------------------------------------------------------------------------------------------
            ltmp                =   IQAbsCal(p_sev->cur.rsv.mot_spd);

            if (m_embd->fpc.stop_flag == FALSE)
            {
                if (ltmp <= m_embd->fpc.prm.force_stop_vel_ulim)
                {
                    if ((m_embd->fpc.prm.cfg_opt.bit.HOLDCJD == TRUE) && (m_embd->fpc.pml_flag != TRUE))
                    {
                        if ((m_embd->fpc.prm.cfg_opt.bit.OLORCL != FALSE) && (m_embd->fpc.prm.cfg_opt.bit.PRERISE == TRUE))
                        {
                            if (m_embd->fpc.prm.cfg_opt2.bit.PRERISESEL != FALSE)
                            {
                                ltmp                =   m_embd->fpc.pre_obs;
                            }
                            else
                            {
                                ltmp                =   p_sev->cur.adc.pre_fb;
                            }

                            if (ltmp > m_embd->fpc.prm.pre_rise_lim)
                            {
                                m_embd->fpc.stop_cnt++;
                            }
                        }
                        else
                        {
                            ltmp2               =   IQAbsCal(p_sev->cur.ctl.iq_ref);
                            if (ltmp2 >= m_embd->fpc.prm.force_stop_iqr_lim)
                            {
                                m_embd->fpc.stop_cnt++;
                            }
                        }

                    }
                    else
                    {
                        m_embd->fpc.stop_cnt++;
                    }
                }

                if (m_embd->fpc.stop_cnt >= m_embd->fpc.prm.stop_jdg_tim)
                {
                    m_embd->fpc.stop_flag           =   TRUE;
                    m_embd->fpc.hold_pre_pos        =   m_embd->fpc.acc_cood_pos_rt;

                    if (m_embd->fpc.prm.cfg_opt.bit.AUTODETC != FALSE)
                    {
                        ltmp                                    =   m_embd->fpc.hold_pre_pos - m_embd->fpc.prm.ffwd_pos_space;
                        m_embd->fpc.prm.ffwd_pos_cmd            =   IQSatLimit(ltmp, 0x7fffffff, 0);

                        ltmp                                    =   m_embd->fpc.hold_pre_pos - m_embd->fpc.prm.vsw_pos_space;
                        m_embd->fpc.prm.vcmd_sw_pos_thd         =   IQSatLimit(ltmp, 0x7fffffff, 0);
                    }
//------------------------------------------------------------------------------------------------------
                }
            }
//////////////////////////////////////////////////////////////////////////////////////////////////////////
//--------------------------------------------------------------------------------------------------------
            if ((m_embd->fpc.prm.cfg_opt.bit.OLORCL == FALSE) && (m_embd->fpc.prm.cfg_opt.bit.FPCOMP == TRUE))
            {
                if (m_embd->fpc.prm.cfg_opt.bit.FTCOFST == FALSE)
                {
                    lltmp                                   =   IQAbsCal(m_embd->fpc.acc_cood_pos_rt);
                }
                else
                {
                    lltmp                                   =   IQAbsCal(m_embd->fpc.acc_cood_pos_rt) - m_embd->fpc.prm.ftc_tbl_ofst;
                }
//---------------------------------------------------------------------------------------------------------
                if (lltmp >= 0)
                {
                    ltmp                                    =   lltmp / m_embd->fpc.prm.ftc_pos_intv;
                    if (ltmp < (m_embd->fpc.prm.ftc_tbl_num-1))
                    {
                        m_embd->fpc.iqr_comp_left           =   m_embd->fpc.prm.ftc_tbl[ltmp];
                        m_embd->fpc.iqr_comp_right          =   m_embd->fpc.prm.ftc_tbl[ltmp+1];
                    }
                    else
                    {
                        m_embd->fpc.iqr_comp_left           =   m_embd->fpc.prm.ftc_tbl[m_embd->fpc.prm.ftc_tbl_num-1];
                        m_embd->fpc.iqr_comp_right          =   m_embd->fpc.prm.ftc_tbl[m_embd->fpc.prm.ftc_tbl_num-1];
                    }

                    ltmp2                                   =   lltmp - (ltmp * m_embd->fpc.prm.ftc_pos_intv);
                    ltmp                                    =   m_embd->fpc.prm.ftc_pos_intv - ltmp2;

                    lltmp                                   =   ((int64)(m_embd->fpc.iqr_comp_left) * (int64)(ltmp) + \
                                                                 (int64)(m_embd->fpc.iqr_comp_right) * (int64)(ltmp2)) /\
                                                                  m_embd->fpc.prm.ftc_pos_intv;

                    m_embd->fpc.comp_tqr                    =   (lltmp << 24)/15000;
                }
                else
                {
                    m_embd->fpc.comp_tqr                    =   0;
                }
//---------------------------------------------------------------------------------------------------------
                ltmp                                    =   IQmpy(m_embd->fpc.prm.pre_g_cmd, m_embd->fpc.prm.k_g_to_tqr, 3);
                m_embd->fpc.tqr_cmd                     =   m_embd->fpc.comp_tqr + ltmp;

                kx                                      =   m_embd->fpc.tqr_cmd;
                ky                                      =   -m_embd->fpc.tqr_cmd;

                p_sev->vel.ctl.prm.pos_rat_5            =   (m_embd->fpc.tqr_cmd >> 12);
                p_sev->vel.ctl.prm.neg_rat_5            =   p_sev->vel.ctl.prm.pos_rat_5;
//-------------------------------------------------------------------------------------------------------------------
                p_sev->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                p_sev->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                p_sev->vel.ctl.prm.vi_ulim              =	p_sev->vel.ctl.prm.vo_ulim << 1;
                p_sev->vel.ctl.prm.vi_llim              =	p_sev->vel.ctl.prm.vo_llim << 1;
            }
//-------------------------------------------------------------------------------------------------------
//////////////////////////////////////////////////////////////////////////////////////////////////////////

            if (m_embd->fpc.stop_flag == TRUE)
            {
                if (m_embd->fpc.prm.cfg_opt.bit.OLORCL == FALSE)
                {
                    m_embd->fpc.force_hold_cnt2++;
//-------------------------------------------------------------------------------------------------------
                    ltmp2               =  m_embd->fpc.acc_cood_pos_rt - m_embd->fpc.hold_pre_pos;
                    if (ltmp2 > m_embd->fpc.prm.delta_pos_mv_lim)
                    {
                        m_embd->fpc.dpml_flag                       =   TRUE;
                    }
//-------------------------------------------------------------------------------------------------------
                    if ((m_embd->fpc.pre_hold_flag == FALSE) && (m_embd->fpc.force_hold_cnt2 >= m_embd->fpc.prm.pre_hold_delay_tim))
                    {
                        m_embd->fpc.pre_hold_flag                   =   TRUE;
                    }
//-------------------------------------------------------------------------------------------------------
                    if (((m_embd->fpc.prm.cfg_opt.bit.HDPREST == FALSE) && (m_embd->fpc.force_hold_cnt2 >= m_embd->fpc.prm.force_hold_tim)) ||\
                        ((m_embd->fpc.prm.cfg_opt.bit.HDPREST == TRUE) && (m_embd->fpc.force_hold_cnt2 >= m_embd->fpc.prm.force_hold_tim2)) ||\
                        ((m_embd->fpc.prm.cfg_opt.bit.DPMVLIM == TRUE) && (m_embd->fpc.dpml_flag == TRUE))||\
                        (m_embd->fpc.usr_retra_flag == TRUE) || (m_embd->fpc.prm.cfg_opt.bit.AUTODETC != FALSE))
                    {
                        m_embd->pos_target                          =   0;
                        m_embd->pcmd_set_cnt                        =   0;
                        m_embd->pcmd_reach_flag                     =   FALSE;

                        m_embd->fpc.stop_flag                       =   FALSE;
                        m_embd->fpc.stop_cnt                        =   0;
                        m_embd->fpc.force_hold_cnt2                 =   0;

                        m_embd->vel_target                          =   0;

                        m_embd->fpc.work_mode                       =   RETRA_PP_STAGE_FPCM;
                    }
                }
                else
                {
                    m_embd->vel_target                  =   0;

                    if ((m_embd->fpc.pml_flag == FALSE) && (m_embd->fpc.usr_retra_flag == FALSE))
                    {
//---------------------------------------------------------------------------------------------------------
                        p_sev->vel.ctl.prm.pos_rat_5            =   m_embd->fpc.prm.tqr_ulim_rat_init;
                        p_sev->vel.ctl.prm.neg_rat_5            =   m_embd->fpc.prm.tqr_llim_rat_init;

                        kx                                      =	(int32)(p_sev->vel.ctl.prm.abs_rat_5) *  (int32)(p_sev->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                        ky                                      =	-((int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                        p_sev->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                        p_sev->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                        p_sev->vel.ctl.prm.vi_ulim              =	p_sev->vel.ctl.prm.vo_ulim << 1;
                        p_sev->vel.ctl.prm.vi_llim              =	p_sev->vel.ctl.prm.vo_llim << 1;
//---------------------------------------------------------------------------------------------------------
                        m_embd->fpc.work_mode                   =   FORCE_PPRE_STAGE_FPCM;
                    }
                    else
                    {
                        m_embd->fpc.work_mode                   =   STOP_PV_STAGE_FPCM;
                    }
                }

            }
//-------------------------------------------------------------------------------------------------------
            m_embd->task_mode_out                   =   OPEN_VCTL_SEQ_WORK;
            break;
        }
        case    FORCE_PPRE_STAGE_FPCM:
        {
            if (m_embd->fpc.prm.cfg_opt.bit.PCMDOFST == TRUE)
            {
                if (p_sev->pos.seq.prm.cfg_opt3.bit.PRESPRFESTEN != TRUE)
                {
                    m_embd->pre_target                      =   m_embd->fpc.prm.pres_cmd - m_embd->fpc.prm.pres_cmd_ofst;
                }
                else
                {
                    m_embd->pre_target                      =   m_embd->fpc.prm.pres_cmd - m_embd->fpc.pre_obs_cmp - m_embd->fpc.prm.pres_cmd_ofst;
                }

            }
            else
            {
                m_embd->pre_target                      =   m_embd->fpc.prm.pres_cmd;
            }
//-------------------------------------------------------------------------------------------------------
            ltmp2                                   =  IQAbsCal(m_embd->fpc.acc_cood_pos_rt);
            if ((m_embd->fpc.prm.cfg_opt.bit.PMVLIM == TRUE) && (ltmp2 >= m_embd->fpc.prm.pos_mv_lim))
            {
                m_embd->fpc.pml_flag                =   TRUE;
            }
//-------------------------------------------------------------------------------------------------------
            ltmp2                                   =   m_embd->pre_target - p_sev->cur.adc.pre_fb;
            ltmp2                                   =   IQAbsCal(ltmp2);

            if (m_embd->fpc.prm.cfg_opt.bit.PREREACHWIN != FALSE)
            {
                if (m_embd->fpc.pre_reach_flag != TRUE)
                {
                    if (ltmp2 <= m_embd->fpc.prm.pre_reach_lim)
                    {
                        m_embd->fpc.force_hold_cnt++;
                    }
                    else
                    {
                        m_embd->fpc.force_hold_cnt = 0;
                    }

                    if (m_embd->fpc.force_hold_cnt >= m_embd->fpc.prm.pre_reach_win_tim)
                    {
                        m_embd->fpc.force_hold_cnt          =   0;
                        m_embd->fpc.pre_reach_flag          =   TRUE;
                    }
                }
            }
            else
            {
                if (ltmp2 <= m_embd->fpc.prm.pre_reach_lim)
                {
                    m_embd->fpc.pre_reach_flag          =   TRUE;
                }
            }
//-------------------------------------------------------------------------------------------------------
            if (m_embd->fpc.prm.cfg_opt2.bit.PCTLKGSWEN != FALSE)
            {
                if (m_embd->fpc.pre_reach_flag != TRUE)
                {
                    p_sev->prec.prm.mask_flag.bit.KGSW  =   FALSE;
                }
                else
                {
                    p_sev->prec.prm.mask_flag.bit.KGSW  =   TRUE;
                }
            }
//-------------------------------------------------------------------------------------------------------
            if (m_embd->fpc.prm.cfg_opt.bit.PREHOLD == TRUE)
            {
                if (m_embd->fpc.pre_reach_flag == TRUE)
                {
                    m_embd->fpc.force_hold_cnt2++;
                }
            }
            else
            {
                m_embd->fpc.force_hold_cnt2++;
            }
//-------------------------------------------------------------------------------------------------------
            ltmp2               =  m_embd->fpc.acc_cood_pos_rt - m_embd->fpc.hold_pre_pos;
            if (ltmp2 > m_embd->fpc.prm.delta_pos_mv_lim)
            {
                m_embd->fpc.dpml_flag                       =   TRUE;
            }
//-------------------------------------------------------------------------------------------------------
            if ((m_embd->fpc.pre_hold_flag == FALSE) && (m_embd->fpc.force_hold_cnt2 >= m_embd->fpc.prm.pre_hold_delay_tim))
            {
                m_embd->fpc.pre_hold_flag                   =   TRUE;
            }
//-------------------------------------------------------------------------------------------------------
            if (((m_embd->fpc.prm.cfg_opt.bit.HDPREST == FALSE) && (m_embd->fpc.force_hold_cnt2 >= m_embd->fpc.prm.force_hold_tim)) ||\
                ((m_embd->fpc.prm.cfg_opt.bit.HDPREST == TRUE) && (m_embd->fpc.force_hold_cnt2 >= m_embd->fpc.prm.force_hold_tim2)) ||\
                ((m_embd->fpc.prm.cfg_opt.bit.DPMVLIM == TRUE) && (m_embd->fpc.dpml_flag == TRUE))||\
                (m_embd->fpc.pml_flag == TRUE) || (m_embd->fpc.usr_retra_flag == TRUE) ||\
                (m_embd->fpc.prm.cfg_opt.bit.AUTODETC != FALSE))
            {
                m_embd->fpc.force_hold_cnt2         =   0;
                m_embd->fpc.work_mode               =   STOP_PV_STAGE_FPCM;

                m_embd->fpc.pre_reach_flag          =   FALSE;
            }

            m_embd->task_mode_out                   =   PRES_FCTL_SEQ_WORK;
            break;
        }
        case    STOP_PV_STAGE_FPCM:
        {
            if ((p_sev->pos.seq.stop_flag == TRUE) && (p_sev->pos.seq.prm.sev_mode == STOP_VCTL_SERVO))
            {
                m_embd->pos_target                          =   0;
                m_embd->pcmd_set_cnt                        =   0;
                m_embd->pcmd_reach_flag                     =   FALSE;

                m_embd->fpc.stop_flag                       =   FALSE;
                m_embd->fpc.stop_cnt                        =   0;
                m_embd->fpc.force_hold_cnt2                 =   0;

                m_embd->vel_target                          =   0;
                m_embd->pre_target                          =   0;

                m_embd->fpc.work_mode                       =   RETRA_PP_STAGE_FPCM;
            }

            m_embd->task_mode_out                   =   STOP_VCTL_SEQ_WORK;
            break;
        }
        case    RETRA_PP_STAGE_FPCM:
        {

//---------------------------------------------------------------------------------------------------------
            m_embd->pos_target                      =   0;
            m_embd->task_mode_out                   =   TRA_PCTL_SEQ_WORK;
//---------------------------------------------------------------------------------------------------------
            if (p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO)
            {
//---------------------------------------------------------------------------------------------------------
                p_sev->vel.ctl.prm.pos_rat_5            =   m_embd->fpc.prm.tqr_ulim_rat_init;
                p_sev->vel.ctl.prm.neg_rat_5            =   m_embd->fpc.prm.tqr_llim_rat_init;

                kx                                      =	(int32)(p_sev->vel.ctl.prm.abs_rat_5) *  (int32)(p_sev->vel.ctl.prm.pos_rat_5);                 // Q24 = Q12 * Q12
                ky                                      =	-((int32)(p_sev->vel.ctl.prm.abs_rat_5) * (int32)(p_sev->vel.ctl.prm.neg_rat_5));				// Q24 = Q12 * Q12

                p_sev->vel.ctl.prm.vo_ulim              =	IQSatLimit(kx,0x04000000,0);
                p_sev->vel.ctl.prm.vo_llim              =	IQSatLimit(ky,0,-0x04000000);

                p_sev->vel.ctl.prm.vi_ulim              =	p_sev->vel.ctl.prm.vo_ulim << 1;
                p_sev->vel.ctl.prm.vi_llim              =	p_sev->vel.ctl.prm.vo_llim << 1;

                m_embd->fpc.work_mode                   =   RETRA_PP_RUN_STAGE_FPCM;
            }
//---------------------------------------------------------------------------------------------------------
            break;
        }
        case    RETRA_PP_RUN_STAGE_FPCM:
        {
//---------------------------------------------------------------------------------------------------------
            lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);

            if ((p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO) && (lltmp <= m_embd->fpc.prm.retra_err_lim))
            {
                m_embd->pcmd_set_cnt++;
                if (m_embd->pcmd_set_cnt >= m_embd->prm.pos_setting_tim)
                {
                    m_embd->pcmd_set_cnt                    =       0;

                    KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, m_embd->fpc.prm.prof_max_spd, m_embd->fpc.prm.prof_acc, m_embd->fpc.prm.prof_dec);
//---------------------------------------------------------------------------------------------------------
                    if (m_embd->fpc.prm.cfg_opt.bit.FASTDETC == FALSE)
                    {
                        m_embd->pos_target                  =       m_embd->fpc.prm.retra_pos_cmd  - m_embd->fpc.acc_cood_pos_rt;
                    }
                    else
                    {
                        m_embd->pos_target                  =       0;
                    }
//---------------------------------------------------------------------------------------------------------
                    m_embd->fpc.work_mode                   =       RETRA_PP_DELAY_STAGE_FPCM;
                }
            }
//---------------------------------------------------------------------------------------------------------
            m_embd->task_mode_out                   =   TRA_PCTL_SEQ_WORK;

            break;
        }
        case    RETRA_PP_DELAY_STAGE_FPCM:
        {
            if (m_embd->pcmd_reach_flag == FALSE)
            {
                lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);
                ltmp                                =   IQAbsCal(p_sev->cur.rsv.mot_spd);

                if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= m_embd->fpc.prm.retra_err_lim) &&\
                    (ltmp <= p_sev->pos.seq.prm.stop_vel_lim)  && (p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO))
                {
                    m_embd->pcmd_set_cnt++;
                    if (m_embd->pcmd_set_cnt >= m_embd->prm.pos_setting_tim)
                    {
                        m_embd->pcmd_reach_flag                 = TRUE;
                        m_embd->pcmd_set_cnt                    = 0;
                    }
                }
            }
            else
            {
                m_embd->pcmd_reach_flag                 =   FALSE;
                m_embd->pcmd_set_cnt                    =   0;
                p_sev->pos.seq.pcmd_set_reached_flag    =   TRUE;
                m_embd->fpc.pml_flag                    =   FALSE;
                m_embd->fpc.dpml_flag                   =   FALSE;
                m_embd->fpc.usr_retra_flag              =   FALSE;

                m_embd->fpc.pre_hold_flag               =   FALSE;
//-------------------------------------------------------------------------------------------------------
                p_sev->pos.seq.eap_prof_bypas_flag      =   TRUE;

                m_embd->pos_target                      =   0;
                KpiInitPcmdMakerVar(&p_sev->pos.mkr, 0);

                p_sev->pos.seq.eap_prof_bypas_flag      =   FALSE;

                m_embd->fpc.prm.cfg_opt.bit.AUTODETC    =   FALSE;
//-------------------------------------------------------------------------------------------------------
                m_embd->fpc.work_mode                   =   READY_PP_STAGE_FPCM;

            }

            m_embd->task_mode_out                   =   TRA_PCTL_SEQ_WORK;

            break;
        }
        case    CSP_EXM_STAGE_FPCM:
        {
            if (m_embd->fpc.prm.ext_mode != CSP_FP_MODE_FPEM)
            {
                m_embd->fpc.work_mode               =   STOP_EXM_STAGE_FPCM;
                m_embd->task_mode_out               =   STOP_VCTL_SEQ_WORK;
            }
            else
            {
                m_embd->task_mode_out               =   TRA_PCTL_SEQ_WORK;
            }
            break;
        }
        case    STOP_EXM_STAGE_FPCM:
        {
            if ((p_sev->pos.seq.stop_flag == TRUE) && (p_sev->pos.seq.prm.sev_mode == STOP_VCTL_SERVO))
            {
                m_embd->pos_target                          =   0;
                m_embd->pcmd_set_cnt                        =   0;
                m_embd->pcmd_reach_flag                     =   FALSE;

                m_embd->fpc.stop_flag                       =   FALSE;
                m_embd->fpc.stop_cnt                        =   0;
                m_embd->fpc.force_hold_cnt2                 =   0;

                m_embd->vel_target                          =   0;
                m_embd->pre_target                          =   0;

                m_embd->fpc.work_mode                       =   READY_PP_STAGE_FPCM;
            }

            m_embd->task_mode_out              =   STOP_VCTL_SEQ_WORK;
            break;
        }
        default:
        {
            m_embd->fpc.work_mode               =   INIT_STAGE_FPCM;
            m_embd->task_mode_out               =   TRA_PCTL_SEQ_WORK;
            break;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}



int16   ApiPreSpringForceEst(EMBD_INDP * m_embd, void * m_sev)
{
    int32       ltmp;
    int64       lltmp;
    SERVO_OBJ	* p_sev;
    p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    lltmp                           =   (p_sev->cur.rsv.acc_enc_fb2 * (int64)(p_sev->ebap.fpc.prm.k_pos_to_pre)) >> 16;

    lltmp                           =   lltmp + p_sev->ebap.fpc.prm.pre_obs_ofst;

    ltmp                            =   IQSatLimit(lltmp, 0x1000000, -0x1000000);

    if (m_embd->fpc.prm.cfg_opt2.bit.PREESTCDIR != FALSE)
    {
        m_embd->fpc.pre_obs_cmp     =   -ltmp;
    }
    else
    {
        m_embd->fpc.pre_obs_cmp     =   ltmp;
    }

    m_embd->fpc.pre_obs             =   p_sev->cur.adc.pre_fb + m_embd->fpc.pre_obs_cmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//*********************************************************************************************************
//*                             INITIALIZATION OF EMBEDDED-APPLICATION MODULE
//*
//* Description: This function is used to initializte the embedded-application control module
//*
//*
//* Arguments  : m_embd		is a pointer to force-position control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   ApiInitEmbeddedAppModule(EMBD_INDP * m_embd, int16 n_axis)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter initialization
    Uint16	utmp;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
    {
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_PRM_APP_SEL, &utmp);
        m_embd->prm.app_sel                             =   (tIndArtAppSel)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_PRM_APP_CMD_SRC, &utmp);
        m_embd->prm.app_cmd_src                         =   (tIndArtAppCmdSrc)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_PRM_POS_SETTING_TIM, &utmp);
        m_embd->prm.pos_setting_tim                     =   IQSatLimit(utmp, 0x7fff, 0);
    }
    else
    {
        m_embd->prm.app_sel                             =   FORCE_POS_APP_EIPM;
        m_embd->prm.app_cmd_src                         =   PC_CMD_IAACS;
        m_embd->prm.pos_setting_tim                     =   1;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    ApiInitForcePosCtlModule(&m_embd->fpc, n_axis);
    ApiInitAdvPointPosModule(&m_embd->apm, n_axis);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// variable initialization
    m_embd->ctl_word.all                            =   0;                                                      // control word of application module
    m_embd->ctl_word_lst.all                        =   0;                                                      // the last control word of application module
    m_embd->sts_word.all                            =   0;                                                      // the status word of application module
    m_embd->app_state                               =   OFF_STATE_EAPP;                                         // state of embedded application procedure

    m_embd->pcmd_set_cnt                            =   0;
    m_embd->pcmd_reach_flag                         =   FALSE;

    m_embd->task_mode_out                           =   STOP_VCTL_SEQ_WORK;                                     // servo task mode output of application module
    m_embd->act_on_out                              =   FALSE;                                                  // active on output of application module

    m_embd->pos_target                              =   0;                                                      // the target position output of application module
    m_embd->vel_target                              =   0;                                                      // the target velocity output of application module
    m_embd->tqr_target                              =   0;                                                      // the target torque output of application module
    m_embd->pre_target                              =   0;                                                      // the target pressure output of application module
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

//*********************************************************************************************************
//*                             INITIALIZATION OF EMBEDDED-APPLICATION VARIABLE
//*
//* Description: This function is used to initializte the embedded-application control variable
//*
//*
//* Arguments  : m_embd		is a pointer to embbeded application variable
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   ApiInitEmbeddedVar(EMBD_INDP * m_embd)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//    m_emdb->ctl_word.all                            =   0;                                                      // control word of application module
//    m_emdb->ctl_word_lst.all                        =   0;                                                      // the last control word of application module
//    m_emdb->sts_word.all                            =   0;                                                      // the status word of application module
//    m_emdb->app_state                               =   OFF_STATE_EAPP;                                         // state of embedded application procedure

//    m_emdb->task_mode_out                           =   STOP_VCTL_SEQ_WORK;                                     // servo task mode output of application module
//    m_emdb->act_on_out                              =   FALSE;                                                  // active on output of application module

    m_embd->pos_target                              =   0;                                                        // the target position output of application module
    m_embd->vel_target                              =   0;                                                        // the target velocity output of application module
    m_embd->tqr_target                              =   0;                                                        // the target torque output of application module
    m_embd->pre_target                              =   0;                                                        // the target pressure output of application module
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



//*********************************************************************************************************
//*                             EMBEDDED-APPLICATION REALIZATION
//*
//* Description: This function is used to initializte the embedded-application control variable
//*
//*
//* Arguments  : m_embd		is a pointer to embbeded application variable
//*              m_sev      is a pointer to servo object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   ApiDoEmbeddedApp(EMBD_INDP * m_embd, void * m_sev, void * m_schd)
{
    SERVO_OBJ	* p_sev;
    SERVO_SCHD  * p_schd;
    p_sev			=	(SERVO_OBJ *)(m_sev);
    p_schd          =	(SERVO_SCHD *)(m_schd);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch (m_embd->prm.app_cmd_src)
    {
        case    PC_CMD_IAACS:
        {
            break;
        }
        case    FIELD_BUS_CMD_IAACS:
        {
            m_embd->ctl_word.all                    =   p_sev->pos.seq.ctl_word.all;
            break;
        }
        case    IO_CMD_IAACS:
        {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if ((p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.stop_ioi_mask) && (p_sev->pos.apio.prm.mask_flag.bit.STOP == FALSE))
            {
                m_embd->ctl_word.bit.OMS               =       QUIK_STOP_INS_MODE;
            }
            else if ((p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.home_ioi_mask) &&(p_sev->pos.apio.prm.mask_flag.bit.HOME == FALSE) && (p_sev->mfj.prm.home_type != HOME_TYPE_NUM_35_DS402))
            {
                m_embd->ctl_word.bit.OMS               =       HOME_INS_MODE;
            }
            else
            {
                m_embd->ctl_word.bit.OMS               =       SYN_POS_INS_MODE;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if (p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.start_ioi_mask)
            {
                m_embd->ctl_word.bit.SO                 =       1;
                p_sev->pos.apio.servo_off_delay_cnt     =       0;
            }
            else
            {
                if (m_embd->ctl_word.bit.SO == 1)
                {
                    p_sev->pos.apio.servo_off_delay_cnt++;

                    if (p_sev->pos.apio.servo_off_delay_cnt >= p_sev->pos.apio.prm.servo_off_delay_tim)
                    {
                        m_embd->ctl_word.bit.SO                 =   0;
                        p_sev->pos.apio.servo_off_delay_cnt     =   0;
                    }
                }
                m_embd->ctl_word.bit.OMS               =    QUIK_STOP_INS_MODE;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if ((p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.clear_ioi_mask) && (p_sev->pos.apio.prm.mask_flag.bit.CLEAR == FALSE) )
            {
                m_embd->ctl_word.bit.FR                 =   1;
            }
            else
            {
                m_embd->ctl_word.bit.FR                 =   0;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if (p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.en_opera_ioi_mask)
            {
                m_embd->ctl_word.bit.EO         		=	1;
            }
            else
            {
                m_embd->ctl_word.bit.EO					=	0;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            break;
        }
        default:
        {
            m_embd->ctl_word.all                    =   0;
            break;
        }
    }
//---------------------------------------------------------------------------------------------------------
    // clear servo alarm flag
    if ((m_embd->ctl_word.bit.FR == 1) && (m_embd->ctl_word_lst.bit.FR == 0))
    {
        // clear servo alarm code variable
        if (p_sev->cur.pro.alm_flag == TRUE)
        {
            AlmInitAlarmVar(&p_sev->cur.pro, p_sev->cur.prm.axis_sn);
            KpiInitSafeFuncVar(&p_sev->safe);

            p_sev->pos.apio.clear_slv_flag              =   TRUE;
        }
    }
//---------------------------------------------------------------------------------------------------------
    p_sev->pos.seq.sts_word.bit.RTSO		=	(p_schd->serv_ready  == TRUE) ? TRUE : FALSE;
    p_sev->pos.seq.sts_word.bit.RSS			=	(p_sev->cur.rsv.spd != 0) ? TRUE : FALSE;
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

    if ((p_sev->pos.seq.prm.sev_mode == FIX_PCTL_SERVO) && (p_schd->curr_id == POSCLD) &&\
            (p_sev->pos.seq.fix_pos_flag == TRUE))
    {
        p_sev->pos.seq.sts_word.bit.TRS		=	TRUE;
    }
    else
    {
        p_sev->pos.seq.sts_word.bit.TRS		=	FALSE;
    }

    m_embd->sts_word.all                    =   p_sev->pos.seq.sts_word.all;

//##################################################################################################
// embeded application state process
//##################################################################################################
    switch (m_embd->app_state)
    {
        case    OFF_STATE_EAPP:
        {
            switch	(m_embd->ctl_word.bit.OMS)
            {
                case	SYN_VEL_INS_MODE:
                {
                    m_embd->task_mode_out			=	CLOSED_VCTL_SEQ_WORK;
                    break;
                }
                case	SYN_TQR_INS_MODE:
                {
                    m_embd->task_mode_out			=	TQR_DISCHARGE_SEQ_WORK;
                    break;
                }
                case	PROF_VEL_INS_MODE:
                {
                    m_embd->task_mode_out			=	OPEN_VCTL_SEQ_WORK;
                    break;
                }
                case	HOME_INS_MODE:
                {
                    m_embd->task_mode_out			=	HOME_SEQ_WORK;
                    break;
                }
                case    SYN_POS_INS_MODE:
                {
                    m_embd->task_mode_out                       =       TRA_PCTL_SEQ_WORK;
                    break;
                }
                default:
                {
                    m_embd->task_mode_out			=	STOP_VCTL_SEQ_WORK;
                    break;
                }
            }
//--------------------------------------------------------------------------------------------------------
            if ((m_embd->sts_word.bit.SOS == TRUE) && (m_embd->ctl_word.bit.OMS == SYN_POS_INS_MODE))
            {
                m_embd->app_state           =   INIT_STATE_EAPP;
            }
            break;
        }
        case    INIT_STATE_EAPP:
        {
            ApiInitForcePosCtlVar(&m_embd->fpc);
            ApiInitAdvPointPosVar(&m_embd->apm);
            ApiInitEmbeddedVar(m_embd);

            if ((m_embd->sts_word.bit.SOS == TRUE) && (m_embd->ctl_word.bit.OMS == SYN_POS_INS_MODE))
            {
                m_embd->app_state           =   ON_STATE_EAPP;
            }
            else
            {
                m_embd->app_state           =   OFF_STATE_EAPP;
            }
            break;
        }
        case    ON_STATE_EAPP:
        {
            switch (m_embd->prm.app_sel)
            {
                case    EMPTY_APP_EIPM:
                {
                    m_embd->task_mode_out   =   TRA_PCTL_SEQ_WORK;
                    m_embd->pos_target      =   0;
                    break;
                }
                case    FORCE_POS_APP_EIPM:
                {
                    ApiDoForcePosCtl(m_embd, m_sev);
                    break;
                }
                case    ADV_POINT_POS_APP_EIPM:
                {
                    ApiDoAdvPointPosCtl(m_embd, m_sev);
                    break;
                }
                default:
                {
                    m_embd->task_mode_out   =   STOP_VCTL_SEQ_WORK;
                    break;
                }
            }
//-----------------------------------------------------------------------------------------------------------
            if ((m_embd->sts_word.bit.FALT == TRUE) || ((m_embd->sts_word.bit.SOS != TRUE) && (m_embd->ctl_word.bit.SO != TRUE)) || (m_embd->ctl_word.bit.OMS != SYN_POS_INS_MODE))
            {
                m_embd->task_mode_out       =   STOP_VCTL_SEQ_WORK;
                m_embd->app_state           =   OFF_STATE_EAPP;

                ApiInitForcePosCtlVar(&m_embd->fpc);
                ApiInitAdvPointPosVar(&m_embd->apm);
                ApiInitEmbeddedVar(m_embd);
            }

            break;
        }
        default:
        {
            m_embd->task_mode_out       =   STOP_VCTL_SEQ_WORK;
            m_embd->app_state           =   OFF_STATE_EAPP;
            break;
        }
    }
//---------------------------------------------------------------------------------------------------------
    m_embd->act_on_out                      =   m_embd->ctl_word.bit.SO;
//---------------------------------------------------------------------------------------------------------
    m_embd->ctl_word_lst.all                =   m_embd->ctl_word.all;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

//*********************************************************************************************************
//*                        INITIALIZATION OF ADVANCE POINT POSITION CONTROL MODULE
//*
//* Description: This function is used to initializte the advance point-position control module
//*
//*
//* Arguments  : m_apm		is a pointer to advance point-positio control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   ApiInitAdvPointPosModule(APM_ART * m_apm, int16 n_axis)
{
    Uint16	utmp;
    Uint32	lutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter initialization
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
    {
        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_APM_PRM_CFG_OPT_ALL, &utmp);
        m_apm->prm.cfg_opt.all                      =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_APM_PRM_POS_TAG_SRC_SEL, &utmp);
        m_apm->prm.pos_tag_src_sel                  =   (tApmPosTargSrc)(utmp);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_APM_PRM_MV_DIR_SEL, &utmp);
        m_apm->prm.mv_dir_sel                       =   (tApmMoveDirSel)(utmp);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_APM_PRM_SIG_ABS_ENC_OFST, &lutmp);
        m_apm->prm.sig_abs_enc_ofst                 =   IQSatLimit(lutmp, 0x70000000, 0);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_APM_PRM_MUTI_ABS_ENC_OFST, &lutmp);
        m_apm->prm.muti_abs_enc_ofst                =   IQSatLimit(lutmp, 0x70000000, 0);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_APM_PRM_LOAD_CIRCLE_RES, &lutmp);
        m_apm->prm.load_circle_res                  =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_APM_PRM_LOAD_TRANS_CYCN, &lutmp);
        m_apm->prm.load_trans_cycn                  =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_EBAP_APM_PRM_MOT_TRANS_CYCN, &lutmp);
        m_apm->prm.mot_trans_cycn                   =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_EBAP_APM_PRM_POS_REACH_FLAG_TIM, &utmp);
        m_apm->prm.pos_reach_flag_tim               =   IQSatLimit(utmp, 0x7fff, 1);
    }
    else
    {
        m_apm->prm.cfg_opt.all                      =   0;
        m_apm->prm.pos_tag_src_sel                  =   PC_SET_ADPTS;
        m_apm->prm.mv_dir_sel                       =   CW_DIR_AMDS;

        m_apm->prm.sig_abs_enc_ofst                 =   0;
        m_apm->prm.muti_abs_enc_ofst                =   0;

        m_apm->prm.load_circle_res                  =   36000;
        m_apm->prm.load_trans_cycn                  =   1;
        m_apm->prm.mot_trans_cycn                   =   1;

        m_apm->prm.pos_reach_flag_tim               =   100;
    }

// variable initialization
    m_apm->init_cood_pos_cmd                    =   0;
    m_apm->pcmd_set_out                         =   0;
    m_apm->pcmd_set_rt                          =   0;
    m_apm->pcmd_set_rt_lst                      =   0;
    m_apm->work_state                           =   INIT_STAGE_ADPWM;
    m_apm->en_motion_flag                       =   FALSE;
    m_apm->pcmd_set_tmp                         =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}


//*********************************************************************************************************
//*                       INITIALIZATION OF ADVANCE POINT POSITION CONTROLN VARIABLE
//*
//* Description: This function is used to initialize the advance point-position control variable
//*
//*
//* Arguments  : m_apm		is a pointer to advance point-positio control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   ApiInitAdvPointPosVar(APM_ART * m_apm)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_apm->init_cood_pos_cmd                    =   0;
    m_apm->pcmd_set_out                         =   0;
    m_apm->pcmd_set_rt                          =   0;
    m_apm->pcmd_set_rt_lst                      =   0;
    m_apm->work_state                           =   INIT_STAGE_ADPWM;
    m_apm->en_motion_flag                       =   FALSE;
    m_apm->pcmd_set_tmp                         =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

int16   ApiDoAdvPointPosCtl(EMBD_INDP * m_embd, void * m_sev)
{
    int32       ltmp, ltmp2, dpcmd_tmp;
    Uint32      sig_abs_enc_tmp, muti_abs_enc_tmp;
    int64       lltmp, lltmp2;
    int16       i, inx_tmp;

    SERVO_OBJ	* p_sev;
    p_sev			=	(SERVO_OBJ *)(m_sev);
    inx_tmp         =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch  (m_embd->apm.work_state)
    {
        case    INIT_STAGE_ADPWM:
        {

//---------------------------------------------------------------------------------------------------------
            m_embd->pos_target              =   0;
            m_embd->pcmd_set_cnt            =   0;
            m_embd->pcmd_reach_flag         =   FALSE;
            m_embd->task_mode_out           =   TRA_PCTL_SEQ_WORK;

            if (p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO)
            {
//---------------------------------------------------------------------------------------------------------
                if (m_embd->apm.prm.cfg_opt.bit.ICOSEL == 0)
                {
                    lltmp                                   =   (p_sev->cur.rsv.acc_enc_fb2 * (int64)(m_embd->apm.prm.load_circle_res))/(int64)(p_sev->cur.rsv.prm.line_num_pctl);
                    lltmp                                   =   (lltmp * (int64)(m_embd->apm.prm.load_trans_cycn)) / (m_embd->apm.prm.mot_trans_cycn);

                    lltmp2                                  =   (p_sev->pos.seq.prm.posr_dir == 0) ? lltmp : -lltmp;
                }
                else
                {
                    HalGetAbsPosValue(&sig_abs_enc_tmp, p_sev->cur.prm.axis_sn);

                    if (m_embd->apm.prm.cfg_opt.bit.SOMABS == FALSE)
                    {
                        ltmp                                =   sig_abs_enc_tmp - m_embd->apm.prm.sig_abs_enc_ofst;
                        lltmp                               =   ltmp;
                    }
                    else
                    {
                        HalGetMutiAbsPosValue(&muti_abs_enc_tmp, p_sev->cur.prm.axis_sn);

                        ltmp                                 =   sig_abs_enc_tmp - m_embd->apm.prm.sig_abs_enc_ofst;
                        ltmp2                                =   muti_abs_enc_tmp - m_embd->apm.prm.muti_abs_enc_ofst;

                        lltmp                                =   (int64)(ltmp2) * (int64)(p_sev->cur.rsv.prm.line_num_3) + ltmp;
                    }

                    lltmp                                   =   (lltmp * (int64)(m_embd->apm.prm.load_circle_res)) / (int64)(p_sev->cur.rsv.prm.line_num_3);
                    lltmp                                   =   (lltmp * (int64)(m_embd->apm.prm.load_trans_cycn)) / (int64)(m_embd->apm.prm.mot_trans_cycn);

                    if (((p_sev->pos.seq.prm.posr_dir == 0) && (p_sev->cur.rsv.prm.seq_dir == 0)) ||\
                        ((p_sev->pos.seq.prm.posr_dir == 1) && (p_sev->cur.rsv.prm.seq_dir == 1)))
                    {
                        lltmp2                              =     lltmp;
                    }
                    else
                    {
                        lltmp2                              =    -lltmp;
                    }
                }

                if (m_embd->apm.prm.cfg_opt.bit.LORCS == TRUE)
                {
                    ltmp                                    =   lltmp2 / m_embd->apm.prm.load_circle_res;
                    lltmp                                   =   lltmp2 - m_embd->apm.prm.load_circle_res * (int64)(ltmp);

                    if (lltmp < 0)
                    {
                        m_embd->apm.init_cood_pos_cmd       =   lltmp   +   m_embd->apm.prm.load_circle_res;
                    }
                    else
                    {
                        m_embd->apm.init_cood_pos_cmd       =   lltmp;
                    }
                }
                else
                {
                    m_embd->apm.init_cood_pos_cmd           =   lltmp2;
                }
//---------------------------------------------------------------------------------------------------------
                m_embd->apm.work_state          =   READY_STAGE_ADPWM;
            }
//---------------------------------------------------------------------------------------------------------
            break;
        }
        case    READY_STAGE_ADPWM:
        {
            if (p_sev->pos.seq.prm.sev_mode == TRA_PCTL_SERVO)
            {
//----------------------------------------------------------------------------------------------------------
                switch (m_embd->apm.prm.pos_tag_src_sel)
                {
                    case    PC_SET_ADPTS:
                    {
                        break;
                    }
//----------------------------------------------------------------------------------------------------------
                    case    IO_POINT_SET_ADPTS:
                    {
                        if (m_embd->ctl_word.bit.EO == TRUE && m_embd->ctl_word_lst.bit.EO == FALSE)
                        {
                            m_embd->apm.en_motion_flag          =   TRUE;

                            if (p_sev->pos.apio.prm.io_point_pos_bits > 0)
                            {
                                for (i = 0; i < p_sev->pos.apio.prm.io_point_pos_bits; i++)
                                {
                                    if (p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.pp_bit_ioi_mask[i])
                                    {
                                        inx_tmp                     =   inx_tmp +   (1 << i);
                                    }
                                }
                            }

                            p_sev->pos.apio.pp_io_inx               =   IQSatLimit(inx_tmp, 255, 0);
                            m_embd->apm.pcmd_set_tmp                =   p_sev->pos.seq.prm.pcmd_set[p_sev->pos.apio.pp_io_inx];
                        }
                        break;
                    }
//----------------------------------------------------------------------------------------------------------
                    case    IO_TASK_SET_ADPTS:
                    {
//----------------------------------------------------------------------------------------------------------
                        if ((p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.io_task_ioi_mask[0]) && \
                            ((p_sev->pos.apio.io_in_reg_lst & p_sev->pos.apio.prm.io_task_ioi_mask[0]) == 0))
                        {
                            p_sev->pos.apio.io_task_en_flag.bit.TASK0       =   TRUE;
                        }

                        if ((p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.io_task_ioi_mask[1]) && \
                            ((p_sev->pos.apio.io_in_reg_lst & p_sev->pos.apio.prm.io_task_ioi_mask[1]) == 0))
                        {
                            p_sev->pos.apio.io_task_en_flag.bit.TASK1       =   TRUE;
                        }

                        if ((p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.io_task_ioi_mask[2]) && \
                            ((p_sev->pos.apio.io_in_reg_lst & p_sev->pos.apio.prm.io_task_ioi_mask[2]) == 0))
                        {
                            p_sev->pos.apio.io_task_en_flag.bit.TASK2       =   TRUE;
                        }

                        if ((p_sev->pos.apio.io_in_reg & p_sev->pos.apio.prm.io_task_ioi_mask[3]) && \
                            ((p_sev->pos.apio.io_in_reg_lst & p_sev->pos.apio.prm.io_task_ioi_mask[3]) == 0))
                        {
                            p_sev->pos.apio.io_task_en_flag.bit.TASK3       =   TRUE;
                        }
//------------------------------------------------------------------------------------------------------------
                        if (p_sev->pos.apio.io_task_en_flag.all != 0)
                        {
                            m_embd->apm.en_motion_flag          =   TRUE;

                            if (p_sev->pos.apio.io_task_en_flag.bit.TASK0 == TRUE)
                            {
                                p_sev->pos.seq.curr_io_task         =   0;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK0       =   FALSE;
                            }
                            else if (p_sev->pos.apio.io_task_en_flag.bit.TASK1 == TRUE)
                            {
                                p_sev->pos.seq.curr_io_task         =   1;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK1       =   FALSE;
                            }
                            else if (p_sev->pos.apio.io_task_en_flag.bit.TASK2 == TRUE)
                            {
                                p_sev->pos.seq.curr_io_task         =   2;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK2       =   FALSE;
                            }
                            else if (p_sev->pos.apio.io_task_en_flag.bit.TASK3 == TRUE)
                            {
                                p_sev->pos.seq.curr_io_task         =   3;
                                p_sev->pos.apio.io_task_en_flag.bit.TASK3       =   FALSE;
                            }
                            else
                            {
                                p_sev->pos.seq.curr_io_task                     =   0;
                                m_embd->apm.en_motion_flag                      =   FALSE;
                                p_sev->pos.apio.io_task_en_flag.all             =   0;
                            }
//----------------------------------------------------------------------------------------------------------
                            if (m_embd->apm.en_motion_flag == TRUE)
                            {
                                KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.io_task_cfg[p_sev->pos.seq.curr_io_task].max_spd, \
                                        p_sev->pos.seq.prm.io_task_cfg[p_sev->pos.seq.curr_io_task].acc, p_sev->pos.seq.prm.io_task_cfg[p_sev->pos.seq.curr_io_task].dec);
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                                m_embd->apm.pcmd_set_tmp                        =    p_sev->pos.seq.prm.io_task_cfg[p_sev->pos.seq.curr_io_task].pos_set;
                            }
                        }
                        else
                        {
                            p_sev->pos.seq.curr_io_task                         =   0;
                            m_embd->apm.en_motion_flag                          =   FALSE;
                        }
//----------------------------------------------------------------------------------------------------------
                        break;
                    }
                    default:
                    {
                        m_embd->apm.pcmd_set_tmp                    =   0;
                        break;
                    }
                }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                if (m_embd->apm.en_motion_flag == TRUE)
                {
                    if (m_embd->apm.prm.cfg_opt.bit.MVIORA == TRUE)
                    {
                        m_embd->apm.pcmd_set_rt             =   m_embd->apm.pcmd_set_tmp    -   m_embd->apm.init_cood_pos_cmd;
                        dpcmd_tmp                           =   m_embd->apm.pcmd_set_rt     -   m_embd->apm.pcmd_set_rt_lst;

                        if (m_embd->apm.prm.cfg_opt.bit.LORCS == TRUE)
                        {
                            switch (m_embd->apm.prm.mv_dir_sel)
                            {
                                case    CW_DIR_AMDS:
                                {
                                    if (dpcmd_tmp < 0)
                                    {
                                        dpcmd_tmp           =   dpcmd_tmp + m_embd->apm.prm.load_circle_res;
                                    }
                                    break;
                                }
                                case    CCW_DIR_AMDS:
                                {
                                    if (dpcmd_tmp > 0)
                                    {
                                        dpcmd_tmp           =   dpcmd_tmp - m_embd->apm.prm.load_circle_res;
                                    }
                                    break;
                                }
                                case    SORT_DIR_AMDS:
                                {
                                    ltmp                =   m_embd->apm.prm.load_circle_res >> 1;
                                    dpcmd_tmp           =   (dpcmd_tmp > ltmp) ? (dpcmd_tmp - m_embd->apm.prm.load_circle_res):(dpcmd_tmp < -ltmp) ? (dpcmd_tmp + m_embd->apm.prm.load_circle_res):dpcmd_tmp;
                                    break;
                                }
                                default:
                                {
                                    break;
                                }
                            }
                        }

                        m_embd->apm.pcmd_set_out            =   m_embd->apm.pcmd_set_out   +   dpcmd_tmp;
                        m_embd->apm.pcmd_set_rt_lst         =   m_embd->apm.pcmd_set_rt;
                    }
                    else
                    {
                        if (m_embd->apm.prm.mv_dir_sel == CW_DIR_AMDS)
                        {
                            m_embd->apm.pcmd_set_out        =   m_embd->apm.pcmd_set_out   +   m_embd->apm.pcmd_set_tmp;
                        }
                        else
                        {
                            m_embd->apm.pcmd_set_out        =   m_embd->apm.pcmd_set_out    -   m_embd->apm.pcmd_set_tmp;
                        }
                    }
//---------------------------------------------------------------------------------------------------------
                    lltmp                                   =   (m_embd->apm.pcmd_set_out * (int64)(p_sev->pos.mkr.prm.rot_res)) / (int64)(m_embd->apm.prm.load_circle_res);
                    lltmp                                   =   (lltmp * (int64)(m_embd->apm.prm.mot_trans_cycn)) / (int64)(m_embd->apm.prm.load_trans_cycn);

                    m_embd->pos_target                      =   lltmp;
//---------------------------------------------------------------------------------------------------------
                    p_sev->pos.seq.pcmd_set_reached_flag    =   FALSE;
                    m_embd->pcmd_set_cnt                    =   0;

                    m_embd->apm.en_motion_flag              =   FALSE;
                    m_embd->apm.work_state                  =   MOTION_STAGE_ADPWM;
                }
                else
                {
                    if ((m_embd->apm.prm.cfg_opt.bit.PREACHDTIM != FALSE) && (p_sev->pos.seq.pcmd_set_reached_flag != FALSE))
                    {
                        m_embd->pcmd_set_cnt++;
                        if (m_embd->pcmd_set_cnt >= m_embd->apm.prm.pos_reach_flag_tim)
                        {
                            m_embd->pcmd_set_cnt                    =   0;
                            p_sev->pos.seq.pcmd_set_reached_flag    =   FALSE;
                        }
                    }
                }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            }
            else
            {
                m_embd->pos_target              =   0;
            }

            m_embd->task_mode_out               =   TRA_PCTL_SEQ_WORK;
            break;
        }
        case    MOTION_STAGE_ADPWM:
        {
            if (m_embd->pcmd_reach_flag == FALSE)
            {
                lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);
                ltmp                                =   IQAbsCal(p_sev->cur.rsv.mot_spd);

                if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= p_sev->pos.seq.prm.fix_err_lim) && (ltmp <= p_sev->pos.seq.prm.stop_vel_lim))
                {
                    m_embd->pcmd_set_cnt++;
                    if (m_embd->pcmd_set_cnt >= m_embd->prm.pos_setting_tim)
                    {
                        m_embd->pcmd_reach_flag                 = TRUE;
                        m_embd->pcmd_set_cnt                    = 0;
                    }
                }
            }
            else
            {
                p_sev->pos.seq.pcmd_set_reached_flag    =   TRUE;

                m_embd->apm.work_state                  =   READY_STAGE_ADPWM;
                m_embd->pcmd_reach_flag                 =   FALSE;
                m_embd->pcmd_set_cnt                    =   0;
            }

            m_embd->task_mode_out               =   TRA_PCTL_SEQ_WORK;
            break;
        }
        default:
        {
            break;
        }
    }

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}






////////////////////////////////////////////////// no more //////////////////////////////////////////////////
