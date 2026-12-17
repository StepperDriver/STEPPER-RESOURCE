#include	"DspCpu.h"
#include	"VirFloatMath.h"
#include	"Kernel.h"
#include	"HalResource.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include    "PreFitCtlKernel.h"


//*********************************************************************************************************
//*                               INITIALIZATION OF PRE-FIT CONTROL MODULE
//*
//* Description: This function is used to initializte the pre-fit control module
//*
//*
//* Arguments  : m_pfit		is a pointer to pre-fit control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiInitPreFitCtlModule(PRE_FTP * m_ctl, int16 n_axis)
{
    Uint16	utmp;
    Uint32	lutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter initialization
    if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
    {
        SclFramInit_Read16(n_axis, SEV_OBJ_PRFT_PRM_PRE_MAX, &utmp);
        m_ctl->prm.pre_max                                  =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_PRFT_PRM_CFG_OPT_ALL, &utmp);
        m_ctl->prm.cfg_opt.all                              =   utmp;

        SclFramInit_Read16(n_axis, SEV_OBJ_PRFT_PRM_QUA_INSP_OPT_ALL, &utmp);
        m_ctl->prm.qua_insp_opt.all                         =   utmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_SET_VALUE, &lutmp);
        m_ctl->prm.qua_insp_cfg[0].set_value                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_UPPER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[0].upper_lim                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG0_LOWER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[0].lower_lim                =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_SET_VALUE, &lutmp);
        m_ctl->prm.qua_insp_cfg[1].set_value                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_UPPER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[1].upper_lim                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG1_LOWER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[1].lower_lim                =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_SET_VALUE, &lutmp);
        m_ctl->prm.qua_insp_cfg[2].set_value                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_UPPER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[2].upper_lim                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG2_LOWER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[2].lower_lim                =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_SET_VALUE, &lutmp);
        m_ctl->prm.qua_insp_cfg[3].set_value                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_UPPER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[3].upper_lim                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG3_LOWER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[3].lower_lim                =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_SET_VALUE, &lutmp);
        m_ctl->prm.qua_insp_cfg[4].set_value                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_UPPER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[4].upper_lim                =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_INSP_QUA_CFG4_LOWER_LIM, &lutmp);
        m_ctl->prm.qua_insp_cfg[4].lower_lim                =   lutmp;
//--------------------------------------------------------------------------------------------------------
        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PROB_PRE_LIM, &lutmp);
        m_ctl->prm.prob_pre_lim                             =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PRE_TRACE_CMD, &lutmp);
        m_ctl->prm.pre_trace_cmd                            =   IQSatLimit(lutmp, 0x70000000, 0);

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PRE_PRO_LIM, &lutmp);
        m_ctl->prm.pre_pro_lim                              =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PMV_PRO_LIM, &lutmp);
        m_ctl->prm.pmv_pro_lim                              =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PRE_HOLD_CMD, &lutmp);
        m_ctl->prm.pre_hold_cmd                             =   IQSatLimit(lutmp, 0x70000000, 0);

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PRE_HOLD_TIM, &lutmp);
        m_ctl->prm.pre_hold_tim                             =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PROB_POS_MAX, &lutmp);
        m_ctl->prm.prob_pos_max                             =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PROB_POS_MIN, &lutmp);
        m_ctl->prm.prob_pos_min                             =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_IFC_POS_MAX, &lutmp);
        m_ctl->prm.ifc_pos_max                              =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_IFC_POS_MIN, &lutmp);
        m_ctl->prm.ifc_pos_min                              =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_TERM_PRE_MAX, &lutmp);
        m_ctl->prm.term_pre_max                             =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_TERM_PRE_MIN, &lutmp);
        m_ctl->prm.term_pre_min                             =   IQSatLimit(lutmp, 0x70000000, 0);

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_TERM_POS_MAX, &lutmp);
        m_ctl->prm.term_pos_max                             =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_TERM_POS_MIN, &lutmp);
        m_ctl->prm.term_pos_min                             =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PFIT_POS_MAX, &lutmp);
        m_ctl->prm.pfit_pos_max                             =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PFIT_POS_MIN, &lutmp);
        m_ctl->prm.pfit_pos_min                             =   lutmp;

        SclFramInit_Read32(n_axis, SEV_OBJ_PRFT_PRM_PRE_ERR_LIM, &lutmp);
        m_ctl->prm.pre_err_lim                              =   lutmp;
//--------------------------------------------------------------------------------------------------------
    }
    else
    {
        m_ctl->prm.pre_max                                  =   1000;
        m_ctl->prm.cfg_opt.all                              =   0;
        m_ctl->prm.qua_insp_opt.all                         =   0;                                          // quality inspection select parameter

        m_ctl->prm.qua_insp_cfg[0].set_value                =   0;
        m_ctl->prm.qua_insp_cfg[0].upper_lim                =   1000;
        m_ctl->prm.qua_insp_cfg[0].lower_lim                =   0;

        m_ctl->prm.qua_insp_cfg[1].set_value                =   0;
        m_ctl->prm.qua_insp_cfg[1].upper_lim                =   1000;
        m_ctl->prm.qua_insp_cfg[1].lower_lim                =   0;

        m_ctl->prm.qua_insp_cfg[2].set_value                =   0;
        m_ctl->prm.qua_insp_cfg[2].upper_lim                =   1000;
        m_ctl->prm.qua_insp_cfg[2].lower_lim                =   0;

        m_ctl->prm.qua_insp_cfg[3].set_value                =   0;
        m_ctl->prm.qua_insp_cfg[3].upper_lim                =   1000;
        m_ctl->prm.qua_insp_cfg[3].lower_lim                =   0;

        m_ctl->prm.qua_insp_cfg[4].set_value                =   0;
        m_ctl->prm.qua_insp_cfg[4].upper_lim                =   1000;
        m_ctl->prm.qua_insp_cfg[4].lower_lim                =   0;

        m_ctl->prm.prob_pre_lim                             =   1000;                                       // contact pressure probe upper value
        m_ctl->prm.pre_trace_cmd                            =   1000;                                       // target pressure command
        m_ctl->prm.pre_pro_lim                              =   10000;                                      // protect limit value of pressure
        m_ctl->prm.pmv_pro_lim                              =   10000;                                      // protect limit value of position move

        m_ctl->prm.pre_hold_cmd                             =   1000;                                       // hold pressure command
        m_ctl->prm.pre_hold_tim                             =   1000;                                       // hold pressure time | unit[ms]

        m_ctl->prm.prob_pos_max                             =   10000;                                      // maximum value of probe position
        m_ctl->prm.prob_pos_min                             =   0;                                          // minimum value of probe position

        m_ctl->prm.ifc_pos_max                              =   10000;                                      // maximum value of inflection point position
        m_ctl->prm.ifc_pos_min                              =   0;                                          // minimum value of inflection point position

        m_ctl->prm.term_pre_max                             =   10000;                                      // maximum value of termination pressure
        m_ctl->prm.term_pre_min                             =   0;                                          // minimum value of termination pressure

        m_ctl->prm.term_pos_max                             =   10000;                                      // maximum value of termination position
        m_ctl->prm.term_pos_min                             =   0;                                          // minimum value of termination position

        m_ctl->prm.pfit_pos_max                             =   10000;                                      // maximum value of position in pre-fit mode
        m_ctl->prm.pfit_pos_min                             =   0;                                          // minimum value of position in pre-fit mode

        m_ctl->prm.pre_err_lim                              =   1000;
    }

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// variable initialization
    m_ctl->auto_mode                                    =   INIT_STAGE_ATPF;
    m_ctl->pfit_sev_mode                                =   STOP_VCTL_PFSM;
    m_ctl->pfit_sev_mode_tmp                            =   STOP_VCTL_PFSM;
    m_ctl->pvp_mode                                     =   VEL_CTL_PFITCLD;
    m_ctl->pfit_sts.all                                 =   0;
    m_ctl->pfit_sts_sec.all                             =   0;

    m_ctl->acc_pos_cood                                 =   0;
    m_ctl->acc_pos_cood_lst                             =   0;
    m_ctl->pre_fb_lst                                   =   0;

    m_ctl->pre_cmd_in                                   =   0;

    m_ctl->qua_insp_data[0]                             =   0;
    m_ctl->qua_insp_data[1]                             =   0;
    m_ctl->qua_insp_data[2]                             =   0;
    m_ctl->qua_insp_data[3]                             =   0;
    m_ctl->qua_insp_data[4]                             =   0;

    m_ctl->prob_pos                                     =   0;
    m_ctl->ifc_pos                                      =   0;
    m_ctl->term_pos                                     =   0;
    m_ctl->term_pre                                     =   0;
    m_ctl->pfit_pos                                     =   0;

    m_ctl->auto_mode_cnt                                =   0;
    m_ctl->auto_run_en_flag                             =   0;
    m_ctl->io_out_sts.all                               =   0;
    m_ctl->io_out_sts_lst.all                           =   0;

    m_ctl->qua_ng_flag                                  =   FALSE;
    m_ctl->qua_ok_flag                                  =   FALSE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

//*********************************************************************************************************
//*                               INITIALIZATION OF PRE-FIT CONTROL VARIABLE
//*
//* Description: This function is used to initializte the pre-fit control variable
//*
//*
//* Arguments  : m_pfit		is a pointer to pre-fit control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiInitPreFitCtlVar(PRE_FTP * m_ctl)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_ctl->auto_mode                                    =   INIT_STAGE_ATPF;
    m_ctl->pfit_sev_mode                                =   STOP_VCTL_PFSM;
    m_ctl->pfit_sev_mode_tmp                            =   STOP_VCTL_PFSM;
    m_ctl->pvp_mode                                     =   VEL_CTL_PFITCLD;
    m_ctl->pfit_sts.all                                 =   0;
    m_ctl->pfit_sts_sec.all                             =   0;

    m_ctl->acc_pos_cood                                 =   0;
    m_ctl->acc_pos_cood                                 =   0;
    m_ctl->acc_pos_cood_lst                             =   0;
    m_ctl->pre_fb_lst                                   =   0;

    m_ctl->pre_cmd_in                                   =   0;

    m_ctl->qua_insp_data[0]                             =   0;
    m_ctl->qua_insp_data[1]                             =   0;
    m_ctl->qua_insp_data[2]                             =   0;
    m_ctl->qua_insp_data[3]                             =   0;
    m_ctl->qua_insp_data[4]                             =   0;

    m_ctl->prob_pos                                     =   0;
    m_ctl->ifc_pos                                      =   0;
    m_ctl->term_pos                                     =   0;
    m_ctl->term_pre                                     =   0;
    m_ctl->pfit_pos                                     =   0;

    m_ctl->auto_mode_cnt                                =   0;
    m_ctl->auto_run_en_flag                             =   0;
//    m_ctl->io_out_sts.all                               =   0;
//    m_ctl->io_out_sts_lst.all                           =   0;

    m_ctl->qua_ng_flag                                  =   FALSE;
    m_ctl->qua_ok_flag                                  =   FALSE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



//*********************************************************************************************************
//*                          PRE-FIT CONTROL SEQUENCE CONTROL INTERRUPT FUNCTION
//*
//* Description: This function is used to do pre-fit sequence control
//*
//*
//* Arguments  : m_pfit		is a pointer to pre-fit control module
//*              m_sev      is a pointer to servo object
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiPreFitSeqCtlIsr(PRE_FTP * m_ctl, void * m_sev, void * m_task)
{
    int32   ltmp;
    int64   lltmp;
    SERVO_OBJ	* p_sev;
    SERVO_TASK	* p_task;
    p_task			=	(SERVO_TASK *)(m_task);
    p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    lltmp                               =   (p_sev->cur.rsv.acc_enc_fb2 * (int64)(p_sev->pos.mkr.prm.rot_res))/(int64)(p_sev->cur.rsv.prm.line_num_pctl);
    m_ctl->acc_pos_cood                 =   (m_ctl->prm.cfg_opt.bit.CODIR == 0) ? lltmp:-lltmp;
//--------------------------------------------------------------------------------------------------------
    switch (m_ctl->pfit_sev_mode)
    {
        case	STOP_VCTL_PFSM:
        {
//----------------------------------------------------------------------------------------------------------
            m_ctl->pvp_mode                             =   VEL_CTL_PFITCLD;
            p_sev->pos.seq.vcmd_in                      =   0;
            p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;

            p_sev->pos.seq.abs_spd                      =	IQAbsCal(p_sev->cur.rsv.mot_spd);
            if (p_sev->pos.seq.abs_spd <= p_sev->pos.seq.prm.stop_vel_lim)
            {
                p_sev->pos.seq.stop_flag		=	TRUE;
            }
            else
            {
                p_sev->pos.seq.stop_flag		=	FALSE;
            }
//----------------------------------------------------------------------------------------------------------
            if ((m_ctl->pfit_sev_mode != m_ctl->pfit_sev_mode_tmp) && (p_sev->pos.seq.stop_flag == TRUE))
            {
                switch (m_ctl->pfit_sev_mode_tmp)
                {
                case	JOG_VCTL_PFSM:
                    {
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
                        m_ctl->pfit_sev_mode                        =	JOG_VCTL_PFSM;
                        break;
                    }
                case    PRE_CTL_PFSM:
                    {
                        KpiInitPreLoopVar(&p_sev->prec, &p_sev->cur);
                        m_ctl->pfit_sev_mode                        =   PRE_CTL_PFSM;
                        break;
                    }
                case    AUTO_MIX_CTL_PFSM:
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        m_ctl->pfit_sev_mode                        =   AUTO_MIX_CTL_PFSM;
                        m_ctl->auto_mode                            =   INIT_STAGE_ATPF;
                        break;
                    }
                case    HOME_VCTL_PFSM:
                    {
                        KpiInitMechHomeSeachVar(&p_sev->mfj);
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
                        m_ctl->pfit_sev_mode                        =   HOME_VCTL_PFSM;
                        break;
                    }
                default:
                    {
                        break;
                    }
                }
            }
//----------------------------------------------------------------------------------------------------------
            break;
        }
        case    JOG_VCTL_PFSM:
        {
//----------------------------------------------------------------------------------------------------------
            m_ctl->pvp_mode                         =   VEL_CTL_PFITCLD;

            if ((p_sev->pos.seq.prm.vcmd_set_inx >= 0) && (p_sev->pos.seq.prm.vcmd_set_inx < 2))
            {
                p_sev->pos.seq.vcmd_in              =   p_sev->pos.seq.prm.vcmd_set[p_sev->pos.seq.prm.vcmd_set_inx];
            }
            else
            {
                p_sev->pos.seq.vcmd_in              =   0;
            }

            if (m_ctl->pfit_sev_mode != m_ctl->pfit_sev_mode_tmp)
            {
                p_sev->pos.seq.stop_flag            =	FALSE;
                m_ctl->pfit_sev_mode                =   STOP_VCTL_PFSM;
            }
//----------------------------------------------------------------------------------------------------------
            break;
        }
        case    FIX_PCTL_PFSM:
        {
            m_ctl->pvp_mode                     =   POS_CTL_PFITCLD;

            p_sev->pos.seq.pcmd_in				=	p_sev->pos.seq.pcmd_fix;
            KpiPcmdMaker(&p_sev->pos.mkr,p_sev->pos.seq.pcmd_in, &p_sev->pos.seq.dpcmd_in);
            p_sev->pos.seq.dpcmd				=	p_sev->pos.seq.dpcmd_in;
//--------------------------------------------------------------------------------------------------------
            lltmp                               =	p_sev->mfj.home_pos + p_sev->mfj.prm.home_pos_offset - p_sev->cur.rsv.acc_enc_fb2;
            p_sev->pos.seq.fix_pos_err          =   lltmp;

            lltmp                               =	IQAbsCal(p_sev->pos.seq.fix_pos_err);

            p_sev->pos.seq.abs_spd              =	IQAbsCal(p_sev->cur.rsv.mot_spd);

            if ((p_sev->pos.seq.fix_pos_flag !=	TRUE) && (lltmp < p_sev->pos.seq.prm.fix_err_lim) && (p_sev->pos.seq.abs_spd <= p_sev->pos.seq.prm.stop_vel_lim))
            {
                p_sev->pos.seq.fix_pos_cnt++;

                if (p_sev->pos.seq.fix_pos_cnt >= p_sev->pos.seq.prm.fix_pos_times)
                {
                    p_sev->pos.seq.fix_pos_flag                         =	TRUE;
                    p_sev->pos.seq.fix_pos_cnt                          =	0;
                    p_sev->cur.rsv.sts_flag.bit.CLR_ENC_ACC             =   TRUE;
                }
            }
//--------------------------------------------------------------------------------------------------------
            if ((p_sev->pos.seq.fix_pos_flag == TRUE) && (m_ctl->pfit_sev_mode != m_ctl->pfit_sev_mode_tmp))
            {
                switch (m_ctl->pfit_sev_mode_tmp)
                {
                    case	JOG_VCTL_PFSM:
                    {
                        p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	0;
                        m_ctl->pfit_sev_mode                        =	JOG_VCTL_PFSM;
                        break;
                    }
                    case    PRE_CTL_PFSM:
                    {
                        KpiInitPreLoopVar(&p_sev->prec, &p_sev->cur);
                        m_ctl->pfit_sev_mode                        =   PRE_CTL_PFSM;
                        break;
                    }
                    case   AUTO_MIX_CTL_PFSM:
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);

                        if (p_sev->pos.seq.prm.cfg_opt.bit.FIXA == TRUE)
                        {
                            KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.nom_max_spd, p_sev->pos.seq.prm.nom_acc, p_sev->pos.seq.prm.nom_dec);
                        }
                        m_ctl->pfit_sev_mode                        =   AUTO_MIX_CTL_PFSM;
                        m_ctl->auto_mode                            =   INIT_STAGE_ATPF;
                        m_ctl->pfit_sts_sec.bit.FBCPED              =   TRUE;
                        break;
                    }
                    case    FIX_PCTL_PFSM:
                    case    HOME_VCTL_PFSM:
                    {
                        break;
                    }
                    default:
                    {
                        p_sev->pos.seq.stop_flag                    =	FALSE;
                        m_ctl->pfit_sev_mode                        =   STOP_VCTL_PFSM;
                        break;
                    }
                }
            }
//--------------------------------------------------------------------------------------------------------

            break;
        }
        case    PRE_CTL_PFSM:
        {
            m_ctl->pvp_mode                         =   PRE_CTL_PFITCLD;
            m_ctl->pre_cmd_in                       =   m_ctl->prm.pre_trace_cmd;
//--------------------------------------------------------------------------------------------------------
            if (m_ctl->pfit_sev_mode != m_ctl->pfit_sev_mode_tmp)
            {
                p_sev->pos.seq.stop_flag            =	FALSE;
                m_ctl->pfit_sev_mode                =   STOP_VCTL_PFSM;
            }
//--------------------------------------------------------------------------------------------------------
            break;
        }
        case    AUTO_MIX_CTL_PFSM:
        {
//---------------------------------------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////////////
            switch (m_ctl->auto_mode)
            {
                case    INIT_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                     =   POS_CTL_PFITCLD;
//--------------------------------------------------------------------------------------------------------
                    if (m_ctl->auto_run_en_flag == TRUE)
                    {
                        if (m_ctl->prm.cfg_opt.bit.FAFD == TRUE)
                        {
                            KpiRstPosCtlObj(&p_sev->pos, p_sev);
                            KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.io_task_cfg[0].max_spd, p_sev->pos.seq.prm.io_task_cfg[0].acc, p_sev->pos.seq.prm.io_task_cfg[0].dec);

                            p_sev->pos.seq.pcmd_in                      =   p_sev->pos.seq.prm.io_task_cfg[0].pos_set  - m_ctl->acc_pos_cood;

                            p_sev->pos.seq.fix_pos_cnt                  =   0;
                            p_sev->pos.seq.pcmd_set_reached_flag        =   FALSE;

                            m_ctl->auto_mode                            =   FAST_FWD_STAGE_ATPF;
                        }
                        else
                        {
                            m_ctl->auto_mode                            =   FAST_FWD_DELAY_STAGE_ATPF;
                        }
                        m_ctl->auto_run_en_flag                     =   FALSE;
                        m_ctl->qua_ok_flag                          =   FALSE;

                        m_ctl->pfit_sts_sec.all                     =   m_ctl->pfit_sts_sec.all & 0xff80;
                    }
//----------------------------------------------------------------------------------------------------------
                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;

                    break;
                }
                case    FAST_FWD_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                     =   POS_CTL_PFITCLD;

                    if (p_sev->pos.seq.pcmd_set_reached_flag == FALSE)
                    {
                        lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);
                        if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= p_sev->pos.seq.prm.fix_err_lim))
                        {
                            p_sev->pos.seq.fix_pos_cnt++;
                            if (p_sev->pos.seq.fix_pos_cnt >= p_sev->pos.seq.prm.fix_pos_times)
                            {
                                p_sev->pos.seq.pcmd_set_reached_flag                =	TRUE;
                                p_sev->pos.seq.fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   FAST_FWD_DELAY_STAGE_ATPF;
                    }
//----------------------------------------------------------------------------------------------------------
                    KpiPcmdMaker(&p_sev->pos.mkr, p_sev->pos.seq.pcmd_in, &p_sev->pos.seq.dpcmd_in);
                    p_sev->pos.seq.dpcmd                =   (m_ctl->prm.cfg_opt.bit.CODIR == 0) ? p_sev->pos.seq.dpcmd_in : -p_sev->pos.seq.dpcmd_in;

                    break;
                }
                case    FAST_FWD_DELAY_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (m_ctl->prm.cfg_opt.bit.PROB == TRUE)
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.io_task_cfg[1].max_spd, p_sev->pos.seq.prm.io_task_cfg[1].acc, p_sev->pos.seq.prm.io_task_cfg[1].dec);

                        p_sev->pos.seq.pcmd_in                      =   p_sev->pos.seq.prm.io_task_cfg[1].pos_set  - m_ctl->acc_pos_cood;

                        p_sev->pos.seq.fix_pos_cnt                  =   0;
                        p_sev->pos.seq.pcmd_set_reached_flag        =   FALSE;

                        m_ctl->auto_mode                            =   PROBE_RUN_STAGE_ATPF;
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   PROBE_DELAY_STAGE_ATPF;
                    }

                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;
                    break;
                }
                case    PROBE_RUN_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (p_sev->cur.adc.pre_fb >= m_ctl->prm.prob_pre_lim)
                    {
                        m_ctl->prob_pos                             =   m_ctl->acc_pos_cood;

                        if ((m_ctl->prm.cfg_opt.bit.CPDEC == TRUE) && ((m_ctl->prob_pos >= m_ctl->prm.prob_pos_max) || (m_ctl->prob_pos <= m_ctl->prm.prob_pos_min)))
                        {
                            m_ctl->pfit_sts.bit.QCTCPOS             =   TRUE;
                        }
                        m_ctl->auto_mode                            =   PROBE_STOP_STAGE_ATPF;
                    }
//----------------------------------------------------------------------------------------------------------
                    KpiPcmdMaker(&p_sev->pos.mkr, p_sev->pos.seq.pcmd_in, &p_sev->pos.seq.dpcmd_in);
                    p_sev->pos.seq.dpcmd                            =   (m_ctl->prm.cfg_opt.bit.CODIR == 0) ? p_sev->pos.seq.dpcmd_in : -p_sev->pos.seq.dpcmd_in;

                    break;
                }
                case    PROBE_STOP_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =       POS_CTL_PFITCLD;

                    p_sev->pos.seq.dpcmd                            =   	IQRmpFilter(0, p_sev->pos.seq.dpcmd, p_sev->pos.seq.prm.vpdec);
                    p_sev->pos.seq.dpcmd_in                         =       p_sev->pos.seq.dpcmd;

                    if (p_sev->pos.seq.pcmd_set_reached_flag == FALSE)
                    {
                        lltmp                                       =       IQAbsCal(p_sev->cur.rsv.mot_spd);
                        if ((p_sev->pos.seq.dpcmd == 0) && (lltmp <= p_sev->pos.seq.prm.stop_vel_lim))
                        {
                            p_sev->pos.seq.fix_pos_cnt++;
                            if (p_sev->pos.seq.fix_pos_cnt >= p_sev->pos.seq.prm.fix_pos_times)
                            {
                                p_sev->pos.seq.pcmd_set_reached_flag                =	TRUE;
                                p_sev->pos.seq.fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {
                        m_ctl->auto_mode                            =       PROBE_DELAY_STAGE_ATPF;
                    }

                    break;
                }
                case    PROBE_DELAY_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (m_ctl->prm.cfg_opt.bit.PPRE == TRUE)
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.io_task_cfg[2].max_spd, p_sev->pos.seq.prm.io_task_cfg[2].acc, p_sev->pos.seq.prm.io_task_cfg[2].dec);

                        p_sev->pos.seq.pcmd_in                      =   p_sev->pos.seq.prm.io_task_cfg[2].pos_set  - m_ctl->acc_pos_cood;

                        p_sev->pos.seq.fix_pos_cnt                  =   0;
                        p_sev->pos.seq.pcmd_set_reached_flag        =   FALSE;

                        m_ctl->auto_mode                            =   PRELOAD_STAGE_ATPF;
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   PRELOAD_DELAY_STAGE_ATPF;
                    }

                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;
                    break;
                }
                case    PRELOAD_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (p_sev->pos.seq.pcmd_set_reached_flag == FALSE)
                    {
                        lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);
                        if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= p_sev->pos.seq.prm.fix_err_lim))
                        {
                            p_sev->pos.seq.fix_pos_cnt++;
                            if (p_sev->pos.seq.fix_pos_cnt >= p_sev->pos.seq.prm.fix_pos_times)
                            {
                                p_sev->pos.seq.pcmd_set_reached_flag                =	TRUE;
                                p_sev->pos.seq.fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   PRELOAD_DELAY_STAGE_ATPF;
                    }
//----------------------------------------------------------------------------------------------------------
                    KpiPcmdMaker(&p_sev->pos.mkr, p_sev->pos.seq.pcmd_in, &p_sev->pos.seq.dpcmd_in);
                    p_sev->pos.seq.dpcmd                =   (m_ctl->prm.cfg_opt.bit.CODIR == 0) ? p_sev->pos.seq.dpcmd_in : -p_sev->pos.seq.dpcmd_in;
                    break;
                }
                case    PRELOAD_DELAY_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (m_ctl->prm.cfg_opt.bit.PREFM == 1)
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.io_task_cfg[3].max_spd, p_sev->pos.seq.prm.io_task_cfg[3].acc, p_sev->pos.seq.prm.io_task_cfg[3].dec);

                        p_sev->pos.seq.pcmd_in                      =   p_sev->pos.seq.prm.io_task_cfg[3].pos_set  - m_ctl->acc_pos_cood;

                        p_sev->pos.seq.fix_pos_cnt                  =   0;
                        p_sev->pos.seq.pcmd_set_reached_flag        =   FALSE;

                        m_ctl->auto_mode                            =   PRE_TRA_POSCLD_STAGE_ATPF;
                    }
                    else if (m_ctl->prm.cfg_opt.bit.PREFM == 2)
                    {
                        KpiInitPreLoopVar(&p_sev->prec, &p_sev->cur);
                        p_sev->pos.seq.fix_pos_cnt                  =   0;
                        p_sev->pos.seq.pcmd_set_reached_flag        =   FALSE;

                        m_ctl->auto_mode                            =   PRE_TRA_PRECLD_STAGE_ATPF;
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   PRE_TRA_DELAY_STAGE_ATPF;
                    }

                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;

                    break;
                }
                case    PRE_TRA_POSCLD_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (p_sev->pos.seq.pcmd_set_reached_flag == FALSE)
                    {
                        lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);
                        if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= p_sev->pos.seq.prm.fix_err_lim))
                        {
                            p_sev->pos.seq.fix_pos_cnt++;
                            if (p_sev->pos.seq.fix_pos_cnt >= p_sev->pos.seq.prm.fix_pos_times)
                            {
                                p_sev->pos.seq.pcmd_set_reached_flag                =	TRUE;
                                p_sev->pos.seq.fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   PRE_HOLD_POSCLD_STAGE_ATPF;
                    }
//----------------------------------------------------------------------------------------------------------
                    KpiPcmdMaker(&p_sev->pos.mkr, p_sev->pos.seq.pcmd_in, &p_sev->pos.seq.dpcmd_in);
                    p_sev->pos.seq.dpcmd                =   (m_ctl->prm.cfg_opt.bit.CODIR == 0) ? p_sev->pos.seq.dpcmd_in : -p_sev->pos.seq.dpcmd_in;

                    break;
                }
                case    PRE_TRA_PRECLD_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   PRE_CTL_PFITCLD;
                    m_ctl->pre_cmd_in                               =   m_ctl->prm.pre_trace_cmd;

                    if (p_sev->pos.seq.pcmd_set_reached_flag == FALSE)
                    {
                        ltmp                                        =   IQAbsCal(p_sev->prec.pre_err);
                        if ((p_sev->prec.pre_ref == m_ctl->pre_cmd_in) && (ltmp <= m_ctl->prm.pre_err_lim))
                        {
                            p_sev->pos.seq.pcmd_set_reached_flag                =	TRUE;
                        }
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   PRE_HOLD_PRECLD_STAGE_ATPF;
                    }
                    break;
                }
                case    PRE_TRA_DELAY_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (m_ctl->prm.cfg_opt.bit.PREHD == 1)
                    {
                        m_ctl->auto_mode                            =   PRE_HOLD_POSCLD_STAGE_ATPF;
                    }
                    else if (m_ctl->prm.cfg_opt.bit.PREHD == 2)
                    {
                        m_ctl->auto_mode                            =   PRE_HOLD_PRECLD_STAGE_ATPF;
                    }
                    else
                    {
                        m_ctl->term_pre                             =   p_sev->cur.adc.pre_fb;
                        m_ctl->term_pos                             =   m_ctl->acc_pos_cood;

                        m_ctl->auto_mode                            =   PRE_HOLD_DELAY_ATPF;
                    }

                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;
                    break;
                }
                case    PRE_HOLD_PRECLD_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   PRE_CTL_PFITCLD;
                    m_ctl->pre_cmd_in                               =   m_ctl->prm.pre_hold_cmd;
                    
                    if (p_sev->prec.pre_ref == m_ctl->pre_cmd_in)
                    {
                        m_ctl->auto_mode_cnt++;                      
                    }

                    lltmp                                           =   m_ctl->auto_mode_cnt >> 3;
                    if ((lltmp) >= m_ctl->prm.pre_hold_tim)
                    {
                        m_ctl->term_pre                             =   p_sev->cur.adc.pre_fb;
                        m_ctl->term_pos                             =   m_ctl->acc_pos_cood;

                        m_ctl->auto_mode_cnt                        =   0;
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);
                        m_ctl->auto_mode                            =   PRE_HOLD_DELAY_ATPF;
                    }
                    break;
                }
                case    PRE_HOLD_POSCLD_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;
                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;

                    m_ctl->auto_mode_cnt++;
                    lltmp                                           =   m_ctl->auto_mode_cnt >> 3;
                    if (lltmp >= m_ctl->prm.pre_hold_tim)
                    {
                        m_ctl->term_pre                             =   p_sev->cur.adc.pre_fb;
                        m_ctl->term_pos                             =   m_ctl->acc_pos_cood;

                        m_ctl->auto_mode_cnt                        =   0;
                        m_ctl->auto_mode                            =   PRE_HOLD_DELAY_ATPF;
                    }

                    break;
                }
                case    PRE_HOLD_DELAY_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;
//-----------------------------------------------------------------------------------------------------------------------------------------------
                    if ((m_ctl->prm.cfg_opt.bit.TPOSD == TRUE) && ((m_ctl->term_pos >= m_ctl->prm.term_pos_max) || (m_ctl->term_pos <= m_ctl->prm.term_pos_min)))
                    {
                        m_ctl->pfit_sts.bit.QTEMPOS                 =   TRUE;
                    }

                    if ((m_ctl->prm.cfg_opt.bit.TPRED == TRUE) && ((m_ctl->term_pre >= m_ctl->prm.term_pre_max) || (m_ctl->term_pre <= m_ctl->prm.term_pre_min)))
                    {
                        m_ctl->pfit_sts.bit.QTEMPRE                 =   TRUE;
                    }
//-----------------------------------------------------------------------------------------------------------------------------------------------
                    if ((m_ctl->prm.cfg_opt.bit.RETRA == TRUE) || ((m_ctl->prm.cfg_opt.bit.RETRA == FALSE) && (m_ctl->io_out_sts.bit.RETRAEN == TRUE)))
                    {
                        KpiRstPosCtlObj(&p_sev->pos, p_sev);

                        KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.nom_max_spd, p_sev->pos.seq.prm.nom_acc, p_sev->pos.seq.prm.nom_dec);

                        p_sev->pos.seq.pcmd_in                      =   p_sev->pos.seq.prm.pcmd_set[0]  - m_ctl->acc_pos_cood;

                        p_sev->pos.seq.fix_pos_cnt                  =   0;
                        p_sev->pos.seq.pcmd_set_reached_flag        =   FALSE;

                        m_ctl->auto_mode                            =   RETRA_STAGE_ATPF;
                    }
                    else
                    {
                        ;
                    }

                    m_ctl->pfit_sts_sec.bit.PFIPED                  =   TRUE;
                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;
                    break;
                }
                case    RETRA_STAGE_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;

                    if (p_sev->pos.seq.pcmd_set_reached_flag == FALSE)
                    {
                        lltmp                               =	IQAbsCal(p_sev->pos.ctl.err);
                        if ((p_sev->pos.mkr.var.endf == TRUE) && (lltmp <= p_sev->pos.seq.prm.fix_err_lim))
                        {
                            p_sev->pos.seq.fix_pos_cnt++;
                            if (p_sev->pos.seq.fix_pos_cnt >= p_sev->pos.seq.prm.fix_pos_times)
                            {
                                p_sev->pos.seq.pcmd_set_reached_flag                =	TRUE;
                                p_sev->pos.seq.fix_pos_cnt                          =	0;
                            }
                        }
                    }
                    else
                    {
                        m_ctl->auto_mode                            =   RETRA_DELAY_ATPF;
                    }
//----------------------------------------------------------------------------------------------------------
                    KpiPcmdMaker(&p_sev->pos.mkr, p_sev->pos.seq.pcmd_in, &p_sev->pos.seq.dpcmd_in);
                    p_sev->pos.seq.dpcmd                =   (m_ctl->prm.cfg_opt.bit.CODIR == 0) ? p_sev->pos.seq.dpcmd_in : -p_sev->pos.seq.dpcmd_in;
                    break;
                }
                case    RETRA_DELAY_ATPF:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;
                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;
//-----------------------------------------------------------------------------------------------------------
                    if ((m_ctl->pfit_sts_sec.bit.QJD1ED == FALSE) && (m_ctl->prm.qua_insp_opt.bit.QISP1 != 0))
                    {
                        m_ctl->pfit_sts.bit.QJDS1       =   TRUE;
                    }
                    if ((m_ctl->pfit_sts_sec.bit.QJD2ED == FALSE) && (m_ctl->prm.qua_insp_opt.bit.QISP2 != 0))
                    {
                        m_ctl->pfit_sts.bit.QJDS2       =   TRUE;
                    }
                    if ((m_ctl->pfit_sts_sec.bit.QJD3ED == FALSE) && (m_ctl->prm.qua_insp_opt.bit.QISP3 != 0))
                    {
                        m_ctl->pfit_sts.bit.QJDS3       =   TRUE;
                    }
                    if ((m_ctl->pfit_sts_sec.bit.QJD4ED == FALSE) && (m_ctl->prm.qua_insp_opt.bit.QISP4 != 0))
                    {
                        m_ctl->pfit_sts.bit.QJDS4       =   TRUE;
                    }
                    if ((m_ctl->pfit_sts_sec.bit.QJD5ED == FALSE) && (m_ctl->prm.qua_insp_opt.bit.QISP5 != 0))
                    {
                        m_ctl->pfit_sts.bit.QJDS5       =   TRUE;
                    }

                    if (((m_ctl->pfit_sts.all ==  0) || (m_ctl->prm.qua_insp_opt.bit.QJDG == FALSE)) &&\
                        (m_ctl->pfit_sts.bit.OVPOS == FALSE) && (m_ctl->pfit_sts.bit.OVPRE == FALSE))
                    {
                        m_ctl->qua_ok_flag              =   TRUE;
                    }
                    m_ctl->pfit_sts_sec.bit.FBCPED                  =   TRUE;
//-----------------------------------------------------------------------------------------------------------
                    m_ctl->auto_mode                                =   INIT_STAGE_ATPF;

                    break;
                }
                default:
                {
                    m_ctl->pvp_mode                                 =   POS_CTL_PFITCLD;
                    p_sev->pos.seq.dpcmd_in                         =   0;
                    p_sev->pos.seq.dpcmd                            =   0;

                    m_ctl->auto_mode                                =   INIT_STAGE_ATPF;
                    break;
                }
            }
            
            if (m_ctl->pfit_sev_mode != m_ctl->pfit_sev_mode_tmp)
            {
                p_sev->pos.seq.stop_flag            =	FALSE;
                m_ctl->pfit_sev_mode                =   STOP_VCTL_PFSM;
            }
            break;
        }
        case    HOME_VCTL_PFSM:
        {
//----------------------------------------------------------------------------------------------------------
            m_ctl->pvp_mode                         =   VEL_CTL_PFITCLD;
            if (p_sev->mfj.home_finish_flag == FALSE)
            {
                KpiSearchMechHome(&p_sev->mfj, p_sev, &p_sev->pos.seq.vcmd_in);
            }
            else
            {
                p_sev->pos.seq.vcmd_in          =   0;
                KpiRstPosCtlObj(&p_sev->pos, p_sev);
                p_sev->vel.vrf.prm.mask_flag.bit.RMP		=	1;

                lltmp                           =	p_sev->mfj.home_pos  - p_sev->cur.rsv.acc_enc_fb2 + p_sev->mfj.prm.home_pos_offset;

                p_sev->pos.seq.pcmd_fix         =   ((int64)(lltmp) << (24 - p_sev->pos.mkr.prm.pshlx_real)) / (int64)(p_sev->cur.rsv.prm.line_num_pctl);

                if (p_sev->pos.seq.prm.cfg_opt.bit.FIXA == TRUE)
                {
                    KpiCalaPcmdMakerPrm(&p_sev->pos.mkr, p_sev->pos.seq.prm.fix_max_spd, p_sev->pos.seq.prm.fix_acc, p_sev->pos.seq.prm.fix_dec);
                }
                m_ctl->pfit_sev_mode            =   FIX_PCTL_PFSM;
            }
            p_sev->pos.seq.fix_pos_flag         =   FALSE;
            
            if (m_ctl->pfit_sev_mode_tmp == STOP_VCTL_PFSM)
            {
                p_sev->pos.seq.stop_flag            =	FALSE;
                m_ctl->pfit_sev_mode                =   STOP_VCTL_PFSM;
            }
//----------------------------------------------------------------------------------------------------------
            break;
        }
        default:
        {
            p_sev->pos.seq.stop_flag            =	FALSE;
            m_ctl->pfit_sev_mode                =   STOP_VCTL_PFSM;
            break;
        }
    }

    return  TRUE;
}



//*********************************************************************************************************
//*                          PRE-FIT CONTROL QUALITY INSPECTION ANT TREATMENT
//*
//* Description: This function is used to do do quality inspection and treatment
//*
//*
//* Arguments  : m_pfit		is a pointer to pre-fit control module
//*              m_sev      is a pointer to servo object
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16   KpiPreFitQuaInspTreat(PRE_FTP * m_ctl, void * m_sev)
{
    SERVO_OBJ	* p_sev;
    p_sev			=	(SERVO_OBJ *)(m_sev);
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (m_ctl->pfit_sts_sec.bit.QJD1ED == FALSE)
    {
        if (m_ctl->prm.qua_insp_opt.bit.QISP1   ==  1)
        {
            if ((m_ctl->acc_pos_cood > m_ctl->prm.qua_insp_cfg[0].set_value) && (m_ctl->acc_pos_cood_lst <= m_ctl->prm.qua_insp_cfg[0].set_value))
            {
                m_ctl->qua_insp_data[0]                     =   p_sev->cur.adc.pre_fb;

                if ((m_ctl->qua_insp_data[0] <= m_ctl->prm.qua_insp_cfg[0].lower_lim) || (m_ctl->qua_insp_data[0] >= m_ctl->prm.qua_insp_cfg[0].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS1               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD1ED          =   TRUE;
            }
        }
        else if (m_ctl->prm.qua_insp_opt.bit.QISP1   ==  2)
        {
            if ((p_sev->cur.adc.pre_fb > m_ctl->prm.qua_insp_cfg[0].set_value) && (m_ctl->pre_fb_lst <= m_ctl->prm.qua_insp_cfg[0].set_value))
            {
                m_ctl->qua_insp_data[0]                     =   m_ctl->acc_pos_cood;

                if ((m_ctl->qua_insp_data[0] <= m_ctl->prm.qua_insp_cfg[0].lower_lim) || (m_ctl->qua_insp_data[0] >= m_ctl->prm.qua_insp_cfg[0].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS1               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD1ED          =   TRUE;
            }
        }
        else
        {
            m_ctl->pfit_sts_sec.bit.QJD1ED          =   TRUE;
        }
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (m_ctl->pfit_sts_sec.bit.QJD2ED == FALSE)
    {
        if (m_ctl->prm.qua_insp_opt.bit.QISP2   ==  1)
        {
            if ((m_ctl->acc_pos_cood > m_ctl->prm.qua_insp_cfg[1].set_value) && (m_ctl->acc_pos_cood_lst <= m_ctl->prm.qua_insp_cfg[1].set_value))
            {
                m_ctl->qua_insp_data[1]                     =   p_sev->cur.adc.pre_fb;

                if ((m_ctl->qua_insp_data[1] <= m_ctl->prm.qua_insp_cfg[1].lower_lim) || (m_ctl->qua_insp_data[1] >= m_ctl->prm.qua_insp_cfg[1].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS2               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD2ED          =   TRUE;
            }
        }
        else if (m_ctl->prm.qua_insp_opt.bit.QISP2   ==  2)
        {
            if ((p_sev->cur.adc.pre_fb > m_ctl->prm.qua_insp_cfg[1].set_value) && (m_ctl->pre_fb_lst <= m_ctl->prm.qua_insp_cfg[1].set_value))
            {
                m_ctl->qua_insp_data[1]                     =   m_ctl->acc_pos_cood;

                if ((m_ctl->qua_insp_data[1] <= m_ctl->prm.qua_insp_cfg[1].lower_lim) || (m_ctl->qua_insp_data[1] >= m_ctl->prm.qua_insp_cfg[1].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS2               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD2ED          =   TRUE;
            }
        }
        else
        {
            m_ctl->pfit_sts_sec.bit.QJD2ED          =   TRUE;
        }
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (m_ctl->pfit_sts_sec.bit.QJD3ED == FALSE)
    {
        if (m_ctl->prm.qua_insp_opt.bit.QISP3   ==  1)
        {
            if ((m_ctl->acc_pos_cood > m_ctl->prm.qua_insp_cfg[2].set_value) && (m_ctl->acc_pos_cood_lst <= m_ctl->prm.qua_insp_cfg[2].set_value))
            {
                m_ctl->qua_insp_data[2]                     =   p_sev->cur.adc.pre_fb;

                if ((m_ctl->qua_insp_data[2] <= m_ctl->prm.qua_insp_cfg[2].lower_lim) || (m_ctl->qua_insp_data[2] >= m_ctl->prm.qua_insp_cfg[2].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS3               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD3ED          =   TRUE;
            }
        }
        else if (m_ctl->prm.qua_insp_opt.bit.QISP3   ==  2)
        {
            if ((p_sev->cur.adc.pre_fb > m_ctl->prm.qua_insp_cfg[2].set_value) && (m_ctl->pre_fb_lst <= m_ctl->prm.qua_insp_cfg[2].set_value))
            {
                m_ctl->qua_insp_data[2]                     =   m_ctl->acc_pos_cood;

                if ((m_ctl->qua_insp_data[2] <= m_ctl->prm.qua_insp_cfg[2].lower_lim) || (m_ctl->qua_insp_data[2] >= m_ctl->prm.qua_insp_cfg[2].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS3               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD3ED          =   TRUE;
            }
        }
        else
        {
            m_ctl->pfit_sts_sec.bit.QJD3ED          =   TRUE;
        }
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (m_ctl->pfit_sts_sec.bit.QJD4ED == FALSE)
    {
        if (m_ctl->prm.qua_insp_opt.bit.QISP4   ==  1)
        {
            if ((m_ctl->acc_pos_cood > m_ctl->prm.qua_insp_cfg[3].set_value) && (m_ctl->acc_pos_cood_lst <= m_ctl->prm.qua_insp_cfg[3].set_value))
            {
                m_ctl->qua_insp_data[3]                     =   p_sev->cur.adc.pre_fb;

                if ((m_ctl->qua_insp_data[3] <= m_ctl->prm.qua_insp_cfg[3].lower_lim) || (m_ctl->qua_insp_data[3] >= m_ctl->prm.qua_insp_cfg[3].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS4               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD4ED          =   TRUE;
            }
        }
        else if (m_ctl->prm.qua_insp_opt.bit.QISP4   ==  2)
        {
            if ((p_sev->cur.adc.pre_fb > m_ctl->prm.qua_insp_cfg[3].set_value) && (m_ctl->pre_fb_lst <= m_ctl->prm.qua_insp_cfg[3].set_value))
            {
                m_ctl->qua_insp_data[3]                     =   m_ctl->acc_pos_cood;

                if ((m_ctl->qua_insp_data[3] <= m_ctl->prm.qua_insp_cfg[3].lower_lim) || (m_ctl->qua_insp_data[3] >= m_ctl->prm.qua_insp_cfg[3].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS4               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD4ED          =   TRUE;
            }
        }
        else
        {
            m_ctl->pfit_sts_sec.bit.QJD4ED          =   TRUE;
        }
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (m_ctl->pfit_sts_sec.bit.QJD5ED == FALSE)
    {
        if (m_ctl->prm.qua_insp_opt.bit.QISP5   ==  1)
        {
            if ((m_ctl->acc_pos_cood > m_ctl->prm.qua_insp_cfg[4].set_value) && (m_ctl->acc_pos_cood_lst <= m_ctl->prm.qua_insp_cfg[4].set_value))
            {
                m_ctl->qua_insp_data[4]                     =   p_sev->cur.adc.pre_fb;

                if ((m_ctl->qua_insp_data[4] <= m_ctl->prm.qua_insp_cfg[4].lower_lim) || (m_ctl->qua_insp_data[4] >= m_ctl->prm.qua_insp_cfg[4].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS5               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD5ED          =   TRUE;
            }
        }
        else if (m_ctl->prm.qua_insp_opt.bit.QISP5   ==  2)
        {
            if ((p_sev->cur.adc.pre_fb > m_ctl->prm.qua_insp_cfg[4].set_value) && (m_ctl->pre_fb_lst <= m_ctl->prm.qua_insp_cfg[4].set_value))
            {
                m_ctl->qua_insp_data[4]                     =   m_ctl->acc_pos_cood;

                if ((m_ctl->qua_insp_data[4] <= m_ctl->prm.qua_insp_cfg[4].lower_lim) || (m_ctl->qua_insp_data[4] >= m_ctl->prm.qua_insp_cfg[4].upper_lim))
                {
                    m_ctl->pfit_sts.bit.QJDS5               =   TRUE;
                }
                m_ctl->pfit_sts_sec.bit.QJD5ED          =   TRUE;
            }
        }
        else
        {
            m_ctl->pfit_sts_sec.bit.QJD5ED          =   TRUE;
        }
    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if ((m_ctl->prm.cfg_opt.bit.MVPRO == TRUE) && (m_ctl->acc_pos_cood >= m_ctl->prm.pmv_pro_lim))
    {
        m_ctl->pfit_sts.bit.OVPOS               =   TRUE;
    }

    if ((m_ctl->prm.cfg_opt.bit.PREPRO == TRUE) && (p_sev->cur.adc.pre_fb >= m_ctl->prm.pre_pro_lim))
    {
        m_ctl->pfit_sts.bit.OVPRE               =   TRUE;
    }
//---------------------------------------------------------------------------------------------------------
    m_ctl->acc_pos_cood_lst             =   m_ctl->acc_pos_cood;
    m_ctl->pre_fb_lst                   =   p_sev->cur.adc.pre_fb;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



///////////////////////////////////////////////////////////////// NO MORE ////////////////////////////////////////////////////////////
