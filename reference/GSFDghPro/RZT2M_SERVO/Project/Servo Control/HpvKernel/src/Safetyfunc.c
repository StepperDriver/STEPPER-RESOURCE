//=========================================================================================================
// project		:	Safety function module design in servo system
// File			:	SafetyFunc.c
// discription	:	Safety function module design
//
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g/1487
// date			:	2026/09/04
// copyright(C)	:	googoltech	(2026-2036)
//=========================================================================================================
#include	"DspCpu.h"
#include	"VirFloatMath.h"
#include	"Kernel.h"
#include	"HalResource.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"

#include    "Safetyfunc.h"

//*********************************************************************************************************
//*                             INITIALIZATION OF SAFE-FUNCTION CONTROL MODULE
//*
//* Description: This function is used to initializte the safe-function control module
//*
//*
//* Arguments  : m_safe		is a pointer to safe-function control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiInitSafeFuncModule(SAFE_FUNC * m_safe, int16 n_axis)
{
    Uint16  utmp;
    Uint32  lutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// parameter initialization
    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_CFG_OPT_ALL, &utmp);
    m_safe->prm.cfg_opt.all                 =   utmp;

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SS_TO_STO_TIM, &utmp);
    m_safe->prm.ss_to_sto_tim               =   IQSatLimit(utmp, 32767, 0);                                 // delay time form SS1 to STO (SS2 to SOS) | unit[ms]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SS_ZSPD_LIM, &utmp);
    m_safe->prm.ss_zspd_lim                 =   IQSatLimit(utmp, 32767, 0);                                 // zero speed limit value for SS1&SS2 judge | unit[Nos\16384]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SS_ZSPD_WIN_TIM, &utmp);
    m_safe->prm.ss_zspd_win_tim             =   IQSatLimit(utmp, 32767, 0);                                 // zero speed window time for SS1&SS2 | unit[ms]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SS_DELAY_TIM, &utmp);
    m_safe->prm.ss_delay_tim                =   IQSatLimit(utmp, 32767, 0);                                 // SS1&SS2 active delay time | unit[ms]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SS_RMP_ALM_TIM, &utmp);
    m_safe->prm.ss_rmp_alm_tim              =   IQSatLimit(utmp, 32767, 0);                                 // duration from SS1/SS2 to ramp alarm time | unit[ms]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SS_RMP_SPD_ERR_LIM, &utmp);
    m_safe->prm.ss_rmp_spd_err_lim          =   IQSatLimit(utmp, 32767, 0);                                 // speed error limit in ramp monitor mode | unit[Nos\16384]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SOS_SPD_CHG_LIM, &utmp);
    m_safe->prm.sos_spd_chg_lim             =   IQSatLimit(utmp, 32767, 0);                                 // speed change limit value in SOS state | unit[Nos\16384]

    SclFramInit_Read32(n_axis, SEV_OBJ_SAFE_PRM_SOS_POS_CHG_LIM, &lutmp);
    m_safe->prm.sos_pos_chg_lim             =   IQSatLimit(lutmp, 0x7fffffff, 0);                           // position change limit value in SOS state | unit[pulse]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SOS_ALM_WIN_TIM, &utmp);
    m_safe->prm.sos_alm_win_tim             =   IQSatLimit(utmp, 32767, 0);                                 // the windows time for SOS alarm | unit[ms]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SLS_DELAY_TIM, &utmp);
    m_safe->prm.sls_delay_tim               =   IQSatLimit(utmp, 32767, 0);                                 // SLS active delay time | unit[ms]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SLS_FILT_TIM, &utmp);
    m_safe->prm.sls_filt_tim                =   IQSatLimit(utmp, 32767, 0);                                 // SLS low speed monitor duration time | unit[ms]

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SLS1_SPD_LIM, &utmp);
    m_safe->prm.sls1_spd_lim                =   IQSatLimit(utmp, 32767, 0);

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SLS2_SPD_LIM, &utmp);
    m_safe->prm.sls2_spd_lim                =   IQSatLimit(utmp, 32767, 0);

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SLS3_SPD_LIM, &utmp);
    m_safe->prm.sls3_spd_lim                =   IQSatLimit(utmp, 32767, 0);

    SclFramInit_Read16(n_axis, SEV_OBJ_SAFE_PRM_SLS4_SPD_LIM, &utmp);
    m_safe->prm.sls4_spd_lim                =   IQSatLimit(utmp, 32767, 0);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// variable initialization
    m_safe->safe_alm_code.all               =   0;
    m_safe->safe_func_state                 =   INIT_STAGE_SFS;
    m_safe->sto_state                       =   READY_STO_SWS;
    m_safe->ss1_state                       =   READY_SS1_SWS;
    m_safe->ss2_state                       =   READY_SS2_SWS;
    m_safe->sos_state                       =   READY_SOS_SWS;
    m_safe->sls_state                       =   READY_SLS_SWS;
//-------------------------------------------------------------------------------------
    m_safe->sto_cmd                         =   FALSE;
    m_safe->ss1_cmd                         =   FALSE;
    m_safe->ss2_cmd                         =   FALSE;
    m_safe->sls_cmd.all                     =   0;

    m_safe->sto_sts                         =   FALSE;
    m_safe->ss1_sts                         =   FALSE;
    m_safe->ss2_sts                         =   FALSE;
    m_safe->sos_sts                         =   FALSE;
    m_safe->sls_sts.all                     =   0;

    m_safe->cnt                             =   0;
    m_safe->hold_cnt                        =   0;
    m_safe->delay_cnt                       =   0;
    m_safe->sls3_cnt                        =   0;
    m_safe->sls4_cnt                        =   0;
//-------------------------------------------------------------------------------------
// output command variable
    m_safe->task_cmd_in                     =   IDLE_SEQ_WORK;
    m_safe->task_cmd_out                    =   IDLE_SEQ_WORK;
    m_safe->act_on_in                       =   FALSE;
    m_safe->act_on_out                      =   FALSE;

    m_safe->sos_pos_err                     =   0;
    m_safe->sos_pos_fb                      =   0;

    m_safe->cmd_in.all                      =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}

//*********************************************************************************************************
//*                             INITIALIZATION OF SAFE-FUNCTION CONTROL VARIABLE
//*
//* Description: This function is used to initializte the safe-function control variable
//*
//*
//* Arguments  : m_safe		is a pointer to safe-function control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiInitSafeFuncVar(SAFE_FUNC * m_safe)
{
// variable initialization
    if (m_safe->sto_sts == TRUE)
    {
        m_safe->safe_alm_code.all               =   0;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}



//*********************************************************************************************************
//*                                     SAFE-FUNCTION CONTROL
//*
//* Description: This function is used to do safe-function control
//*
//*
//* Arguments  : m_safe		is a pointer to safe-function control module
//*              n_axis     axis number
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiDoSafeFuncCtl(SAFE_FUNC * m_safe, void * m_sev)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    int32   ltmp, ltmp2;

    SERVO_OBJ	* p_sev;
    p_sev			=	(SERVO_OBJ *)(m_sev);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_safe->task_cmd_out                =   m_safe->task_cmd_in;
    m_safe->act_on_out                  =   m_safe->act_on_in;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_safe->cmd_in.bit.SS2  ==  TRUE)
    {
        m_safe->ss2_cmd                 =   TRUE;
    }
    else
    {
        if (m_safe->prm.cfg_opt.bit.ACKEN != FALSE)
        {
            if ((m_safe->cmd_in.bit.ACK == TRUE) && ((m_safe->sto_sts == TRUE) || (m_safe->sos_sts == TRUE)) )
            {
                m_safe->ss2_cmd                 =   FALSE;
            }
        }
        else
        {
            m_safe->ss2_cmd                 =   FALSE;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_safe->cmd_in.bit.SS1  ==  TRUE)
    {
        m_safe->ss1_cmd                 =   TRUE;
    }
    else
    {
        if (m_safe->sto_sts == TRUE)
        {
            m_safe->ss1_cmd             =   FALSE;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_safe->cmd_in.bit.STO  == TRUE) || (m_safe->safe_alm_code.bit.STOERR == TRUE))
    {
        m_safe->sto_cmd                 =   TRUE;
    }
    else
    {
        if ((m_safe->sto_sts == TRUE) && (m_safe->ss1_cmd != TRUE) && (m_safe->safe_alm_code.all == 0))
        {
            if (m_safe->prm.cfg_opt.bit.ACKEN != FALSE)
            {
                if ((m_safe->cmd_in.bit.ACK == TRUE))
                {
                    m_safe->sto_cmd             =   FALSE;
                }
            }
            else
            {
                m_safe->sto_cmd             =   FALSE;
            }
        }

    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_safe->cmd_in.bit.SLS1 ==  TRUE)
    {
        m_safe->sls_cmd.bit.SLS1        =   TRUE;
    }
    else
    {
        m_safe->sls_cmd.bit.SLS1        =   FALSE;
    }
//---------------------------------------------------------------------------------------------------------
    if (m_safe->cmd_in.bit.SLS2 ==  TRUE)
    {
        m_safe->sls_cmd.bit.SLS2        =   TRUE;
    }
    else
    {
        m_safe->sls_cmd.bit.SLS2        =   FALSE;
    }
//---------------------------------------------------------------------------------------------------------
    if (m_safe->cmd_in.bit.SLS3 ==  TRUE)
    {
        m_safe->sls_cmd.bit.SLS3        =   TRUE;
    }
    else
    {
        m_safe->sls_cmd.bit.SLS3        =   FALSE;
    }
//---------------------------------------------------------------------------------------------------------
    if (m_safe->cmd_in.bit.SLS4 ==  TRUE)
    {
        m_safe->sls_cmd.bit.SLS4        =   TRUE;
    }
    else
    {
        m_safe->sls_cmd.bit.SLS4        =   FALSE;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch (m_safe->safe_func_state)
    {
        case    INIT_STAGE_SFS:
        {
            m_safe->sto_state                   =   READY_STO_SWS;
            m_safe->ss1_state                   =   READY_SS1_SWS;
            m_safe->ss2_state                   =   READY_SS2_SWS;
            m_safe->sos_state                   =   READY_SOS_SWS;
            m_safe->sls_state                   =   READY_SLS_SWS;

            m_safe->delay_cnt                   =   0;
            m_safe->cnt                         =   0;
            m_safe->hold_cnt                    =   0;
            m_safe->sls3_cnt                    =   0;
            m_safe->sls4_cnt                    =   0;

            m_safe->safe_func_state             =   READY_STAGE_SFS;

            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    READY_STAGE_SFS:
        {

            if (m_safe->sto_cmd !=  FALSE)
            {
                m_safe->task_cmd_out            =   STOP_VCTL_SEQ_WORK;
                m_safe->safe_func_state         =   STO_STAGE_SFS;
            }
            else if (m_safe->ss1_cmd != FALSE)
            {
                m_safe->task_cmd_out            =   STOP_VCTL_SEQ_WORK;
                m_safe->safe_func_state         =   SS1_STAGE_SFS;
            }
            else if (m_safe->ss2_cmd != FALSE)
            {
                m_safe->task_cmd_out            =   STOP_VCTL_SEQ_WORK;
                m_safe->safe_func_state         =   SS2_STAGE_SFS;
            }
            else if (m_safe->sls_cmd.all != 0)
            {
                m_safe->safe_func_state         =   SLS_STAGE_SFS;
            }
            else{;}

            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    STO_STAGE_SFS:
        {
            switch (m_safe->sto_state)
            {
                case    READY_STO_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->act_on_out      =   FALSE;
                    m_safe->sto_sts         =   TRUE;

                    m_safe->sto_state       =   ACTION_STO_SWS;
                    break;
                }
                case    ACTION_STO_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->act_on_out      =   FALSE;
                    m_safe->sto_sts         =   TRUE;

                    if (m_safe->sto_cmd == FALSE)
                    {
                        m_safe->sto_state       =   RECOVE_STO_SWS;
                    }
                    break;
                }
                case    RECOVE_STO_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->act_on_out      =   FALSE;

                    m_safe->safe_func_state =   READY_STAGE_SFS;
                    m_safe->sto_state       =   READY_STO_SWS;
                    m_safe->sto_sts         =   FALSE;
                    break;
                }
                default:
                {
                    m_safe->sto_state       =   READY_STO_SWS;
                    break;
                }
            }

            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    SS1_STAGE_SFS:
        {
            switch (m_safe->ss1_state)
            {
                case    READY_SS1_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;

                    m_safe->ss1_sts         =   TRUE;
                    m_safe->delay_cnt++;

                    if ((m_safe->delay_cnt >= m_safe->prm.ss_delay_tim) || (m_safe->sto_cmd == TRUE))
                    {
                        m_safe->delay_cnt       =   0;
                        m_safe->ss1_state       =   SLD_SS1_SWS;
                    }

                    break;
                }
                case    SLD_SS1_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->cnt++;
//----------------------------------------------------------------------------------------------------------------------
                    ltmp    =   IQAbsCal(p_sev->cur.rsv.mot_spd);
                    ltmp    =   ltmp >> 10;

                    if (ltmp <= m_safe->prm.ss_zspd_lim)
                    {
                        m_safe->hold_cnt++;
                    }
//----------------------------------------------------------------------------------------------------------------------
                    if (m_safe->prm.cfg_opt.bit.SS1MODE == TRUE)
                    {
                        ltmp2   =   IQAbsCal(p_sev->vel.ctl.spd_err);
                        ltmp2   =   ltmp2 >> 10;

                        if (ltmp2 > m_safe->prm.ss_rmp_spd_err_lim)
                        {
                            m_safe->delay_cnt++;
                        }

                        if (m_safe->delay_cnt > m_safe->prm.ss_rmp_alm_tim)
                        {
                            m_safe->safe_alm_code.bit.SS1ERR    =   TRUE;
                        }
                    }
//----------------------------------------------------------------------------------------------------------------------
                    if ((m_safe->cnt >= m_safe->prm.ss_to_sto_tim) || \
                        (m_safe->hold_cnt >= m_safe->prm.ss_zspd_win_tim) || (m_safe->safe_alm_code.bit.SS1ERR == TRUE) || (m_safe->sto_cmd == TRUE))
                    {
                        m_safe->ss1_state   =   STOP_SS1_SWS;

                        m_safe->cnt         =   0;
                        m_safe->hold_cnt    =   0;
                        m_safe->delay_cnt   =   0;
                    }
                    break;
                }
                case    STOP_SS1_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;

                    m_safe->ss1_state       =   READY_SS1_SWS;
                    m_safe->safe_func_state =   STO_STAGE_SFS;
                    m_safe->ss1_sts         =   FALSE;

                    m_safe->sto_cmd         =   TRUE;
                    break;
                }
                default:
                {
                    m_safe->ss1_state       =   READY_SS1_SWS;
                    break;
                }
            }

            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    SS2_STAGE_SFS:
        {
            switch (m_safe->ss2_state)
            {
                case    READY_SS2_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->ss2_sts         =   TRUE;

                    m_safe->delay_cnt++;

                    if ((m_safe->delay_cnt >= m_safe->prm.ss_delay_tim) || (m_safe->sto_cmd == TRUE))
                    {
                        m_safe->delay_cnt       =   0;
                        m_safe->ss2_state       =   SLD_SS2_SWS;
                    }

                    break;
                }
                case    SLD_SS2_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->cnt++;
//----------------------------------------------------------------------------------------------------------------------
                    ltmp    =   IQAbsCal(p_sev->cur.rsv.mot_spd);
                    ltmp    =   ltmp >> 10;

                    if (ltmp <= m_safe->prm.ss_zspd_lim)
                    {
                        m_safe->hold_cnt++;
                    }
//----------------------------------------------------------------------------------------------------------------------
                    if (m_safe->prm.cfg_opt.bit.SS2MODE == TRUE)
                    {
                        ltmp2   =   IQAbsCal(p_sev->vel.ctl.spd_err);
                        ltmp2   =   ltmp2 >> 10;

                        if (ltmp2 > m_safe->prm.ss_rmp_spd_err_lim)
                        {
                            m_safe->delay_cnt++;
                        }

                        if (m_safe->delay_cnt > m_safe->prm.ss_rmp_alm_tim)
                        {
                            m_safe->safe_alm_code.bit.SS2ERR    =   TRUE;
                        }
                    }
//----------------------------------------------------------------------------------------------------------------------
                    if ((m_safe->cnt >= m_safe->prm.ss_to_sto_tim) || \
                        (m_safe->hold_cnt >= m_safe->prm.ss_zspd_win_tim) || (m_safe->safe_alm_code.bit.SS2ERR == TRUE) || (m_safe->sto_cmd == TRUE))
                    {
                        m_safe->ss2_state   =   STOP_SS2_SWS;

                        m_safe->cnt         =   0;
                        m_safe->hold_cnt    =   0;
                        m_safe->delay_cnt   =   0;
                    }
                    break;
                }
                case    STOP_SS2_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->ss2_state       =   READY_SS2_SWS;
                    m_safe->ss2_sts         =   FALSE;

                    if ((m_safe->safe_alm_code.bit.SS2ERR == TRUE) || (m_safe->sto_cmd == TRUE) || (m_safe->ss1_cmd == TRUE))
                    {
                        m_safe->safe_func_state =   STO_STAGE_SFS;
                        m_safe->sto_cmd         =   TRUE;
                    }
                    else
                    {
                        m_safe->safe_func_state =   SOS_STAGE_SFS;
                    }

                    break;
                }
                default:
                {
                    m_safe->ss2_state       =   READY_SS2_SWS;
                    break;
                }
            }
            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    SLS_STAGE_SFS:
        {
            switch (m_safe->sls_state)
            {
                case    READY_SLS_SWS:
                {
                    m_safe->sls_state           =   SPDLIM_SLS_SWS;
                    m_safe->sls_sts.all         =   m_safe->sls_cmd.all;
                    break;
                }
                case    SPDLIM_SLS_SWS:
                {
                    m_safe->sls_sts.all         =   m_safe->sls_cmd.all;

                    if (m_safe->delay_cnt <= m_safe->prm.sls_delay_tim)
                    {
                        m_safe->delay_cnt++;
                    }
                    else
                    {
                        ltmp                =   IQAbsCal(p_sev->cur.rsv.mot_spd);
                        ltmp                =   ltmp >> 10;
//--------------------------------------------------------------------------------------------------------
                        if (m_safe->sls_cmd.bit.SLS1 != FALSE)
                        {
                            if (ltmp > m_safe->prm.sls1_spd_lim)
                            {
                                m_safe->cnt++;
                            }
                            else
                            {
                                m_safe->cnt     =   0;
                            }
                        }
//--------------------------------------------------------------------------------------------------------
                        if (m_safe->sls_cmd.bit.SLS2 != FALSE)
                        {
                            if (ltmp > m_safe->prm.sls2_spd_lim)
                            {
                                m_safe->hold_cnt++;
                            }
                            else
                            {
                                m_safe->hold_cnt    =   0;
                            }
                        }
//--------------------------------------------------------------------------------------------------------
                        if (m_safe->sls_cmd.bit.SLS3 != FALSE)
                        {
                            if (ltmp > m_safe->prm.sls3_spd_lim)
                            {
                                m_safe->sls3_cnt++;
                            }
                            else
                            {
                                m_safe->sls3_cnt    =   0;
                            }
                        }
//--------------------------------------------------------------------------------------------------------
                        if (m_safe->sls_cmd.bit.SLS4 != FALSE)
                        {
                            if (ltmp > m_safe->prm.sls4_spd_lim)
                            {
                                m_safe->sls4_cnt++;
                            }
                            else
                            {
                                m_safe->sls4_cnt    =   0;
                            }
                        }
                    }
//---------------------------------------------------------------------------------------------------------
                    if (m_safe->cnt > m_safe->prm.sls_filt_tim)
                    {
                        m_safe->safe_alm_code.bit.SLS1ERR   =   TRUE;
                    }

                    if (m_safe->hold_cnt > m_safe->prm.sls_filt_tim)
                    {
                        m_safe->safe_alm_code.bit.SLS2ERR   =   TRUE;
                    }

                    if (m_safe->sls3_cnt > m_safe->prm.sls_filt_tim)
                    {
                        m_safe->safe_alm_code.bit.SLS3ERR   =   TRUE;
                    }

                    if(m_safe->sls4_cnt > m_safe->prm.sls_filt_tim)
                    {
                        m_safe->safe_alm_code.bit.SLS4ERR       =   TRUE;
                    }
//---------------------------------------------------------------------------------------------------------
                    if ((m_safe->safe_alm_code.all != 0) || (m_safe->ss1_cmd != FALSE) || (m_safe->ss2_cmd != FALSE) || (m_safe->sls_cmd.all == 0) || \
                        (m_safe->sto_cmd != FALSE))
                    {
                        m_safe->cnt                 =   0;
                        m_safe->hold_cnt            =   0;
                        m_safe->sls3_cnt            =   0;
                        m_safe->sls4_cnt            =   0;
                        m_safe->delay_cnt           =   0;
                        m_safe->sls_state           =   STOP_SLS_SWS;
                    }

                    break;
                }
                case    STOP_SLS_SWS:
                {
                    if (m_safe->safe_alm_code.all != 0)
                    {
                        if (m_safe->prm.cfg_opt.bit.SLSFALTMODE != TRUE)
                        {
                            m_safe->ss1_cmd         =   TRUE;
                        }
                        else
                        {
                            m_safe->sto_cmd         =   TRUE;
                        }
                    }

                    m_safe->sls_sts.all             =   0;
                    m_safe->sls_state               =   READY_SLS_SWS;

                    if (m_safe->sto_cmd != FALSE)
                    {
                        m_safe->safe_func_state     =   STO_STAGE_SFS;
                    }
                    else
                    {
                        m_safe->safe_func_state     =   READY_STAGE_SFS;
                    }

                    break;
                }
                default:
                {
                    m_safe->sls_state               =   READY_SLS_SWS;;
                    break;
                }
            }
            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        case    SOS_STAGE_SFS:
        {
            switch (m_safe->sos_state)
            {
                case    READY_SOS_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;
                    m_safe->sos_sts         =   TRUE;

                    m_safe->sos_pos_fb      =   p_sev->cur.rsv.acc_enc_fb2;
                    m_safe->sos_pos_err     =   0;
                    m_safe->sos_state       =   MONIT_SOS_SWS;
                    break;
                }
                case    MONIT_SOS_SWS:
                {
                    m_safe->task_cmd_out    =   STOP_VCTL_SEQ_WORK;

                    m_safe->sos_pos_err     =   p_sev->cur.rsv.acc_enc_fb2  -   m_safe->sos_pos_fb;
                    ltmp                    =   IQAbsCal(m_safe->sos_pos_err);

                    if (ltmp > m_safe->prm.sos_pos_chg_lim)
                    {
                        m_safe->cnt++;
                    }
                    else
                    {
                        m_safe->cnt         =   0;
                    }
//---------------------------------------------------------------------------------------------------------
                    ltmp                    =   IQAbsCal(p_sev->cur.rsv.mot_spd);
                    ltmp                    =   ltmp >> 10;

                    if (ltmp > m_safe->prm.sos_spd_chg_lim)
                    {
                        m_safe->hold_cnt++;
                    }
                    else
                    {
                        m_safe->hold_cnt    =   0;
                    }
//---------------------------------------------------------------------------------------------------------
                    if ((m_safe->cnt > m_safe->prm.sos_alm_win_tim) || (m_safe->hold_cnt > m_safe->prm.sos_alm_win_tim))
                    {
                        m_safe->safe_alm_code.bit.SOSERR        =   TRUE;
                        m_safe->sos_state                       =   STOP_SOS_SWS;
                    }
                    else if ((m_safe->ss2_cmd == FALSE) || (m_safe->ss1_cmd == TRUE) || (m_safe->sto_cmd == TRUE))
                    {
                        m_safe->sos_state                       =   STOP_SOS_SWS;
                    }
//---------------------------------------------------------------------------------------------------------
                    break;
                }
                case    STOP_SOS_SWS:
                {
                    m_safe->task_cmd_out                    =   STOP_VCTL_SEQ_WORK;
                    m_safe->sos_sts                         =   FALSE;

                    m_safe->hold_cnt                        =   0;
                    m_safe->cnt                             =   0;

                    if ((m_safe->sto_cmd == TRUE) || (m_safe->ss1_cmd == TRUE) || (m_safe->safe_alm_code.bit.SOSERR == TRUE))
                    {
                        m_safe->safe_func_state             =   STO_STAGE_SFS;
                        m_safe->sto_cmd                     =   TRUE;
                    }
                    else
                    {
                        m_safe->safe_func_state             =   READY_STAGE_SFS;
                    }

                    m_safe->sos_state                       =   READY_SOS_SWS;

                    break;
                }
                default:
                {
                    m_safe->sos_state               =   READY_SOS_SWS;
                    break;
                }
            }
            break;
        }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        default:
        {
            m_safe->safe_func_state     =   INIT_STAGE_SFS;
            break;
        }
    }

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return  TRUE;
}






//////////////////////////////////////////////// no more //////////////////////////////////////////////////
