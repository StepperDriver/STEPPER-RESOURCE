//=========================================================================================================
// project		:	Iterative learning control algorithm design
// File			:	IteratLearnCtl.c
// discription	:	use in servo system iterative learning control design
//
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g
// date			:	2021/07/20
// copyright(C)	:	googoltech	(2022-2030)
//=========================================================================================================


#include	"DspCpu.h"
#include	"VirFloatMath.h"
#include	"Kernel.h"
#include	"HalResource.h"
#include	"SevObjMang.h"
#include	"SevTaskSched.h"

#include    "IteratLearnCtl.h"

#if (ILC_FUNCTION_MODULE_EN == TRUE)
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int16   gIlcTqrCmpIn[ILC_DATA_BUF_NUM_MAX];
int16   gIlcSpdErr[ILC_DATA_BUF_NUM_MAX];
int16   gIlcPosErr[ILC_DATA_BUF_NUM_MAX];
int16   gIlcTqrCmpOut[ILC_DATA_BUF_NUM_MAX];
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif

//*********************************************************************************************************
//*                              ITERATIVE LEARNING CONTROL MODULE INITIALIZATION
//*
//* Description: This function is used to initialize iterative learning control module
//*
//*
//* Arguments  : m_ilc		is a pointer to servo system iterative learning control module
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiInitIteratLearnCtlModule(ILC_CPS * m_ilc, int16 n_axis)
{
    int32	insel;
    int16   i;
    Uint16	utmp;
    Uint32	lutmp;
//////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
    {
        SclFramInit_Read16(n_axis, SEV_OBJ_ILC_PRM_ITER_NUM, &utmp);
        m_ilc->prm.iter_num             =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_ILC_PRM_KPVE, &utmp);
        m_ilc->prm.kpve                 =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_ILC_PRM_NQVE, &utmp);
        m_ilc->prm.nqve                 =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_ILC_PRM_KPPE, &utmp);
        m_ilc->prm.kppe                 =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read16(n_axis, SEV_OBJ_ILC_PRM_NQPE, &utmp);
        m_ilc->prm.nqpe                 =   IQSatLimit(utmp, 32767, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_ILC_PRM_LPF_FN2, &lutmp);
        m_ilc->prm.fn2                  =   IQSatLimit(lutmp, 0x70000000, 1);

        SclFramInit_Read32(n_axis, SEV_OBJ_ILC_PRM_LPF_QX2, &lutmp);
        m_ilc->prm.qx2                  =   IQSatLimit(lutmp, 0x70000000, 1);
    }
    else
    {
        m_ilc->prm.iter_num             =   20;
        m_ilc->prm.kpve                 =   IQ15(0.1);
        m_ilc->prm.nqve                 =   1;
        m_ilc->prm.kppe                 =   IQ15(0.1);
        m_ilc->prm.nqpe                 =   1;

        m_ilc->prm.fn2                  =   1000;
        m_ilc->prm.qx2                  =   1000;
    }
//////////////////////////////////////////////////////////////////////////////////////////////////////////
    m_ilc->prm.ts                   =   125;
    m_ilc->prm.un_sel               =   0xF0F;

    insel                           =	m_ilc->prm.un_sel & 0x00FF;
    KENPcalKf2gain(m_ilc->prm.fn2, m_ilc->prm.qx2, m_ilc->prm.ts, m_ilc->prm.kf2, insel);
//////////////////////////////////////////////////////////////////////////////////////////////////////////
    m_ilc->learn_state              =   INIT_STAGE_ILC;
    m_ilc->learn_finish_flag        =   FALSE;
    m_ilc->learn_flag               =   FALSE;

    m_ilc->spd_err_rt               =   0;
    m_ilc->pos_err_rt               =   0;

    m_ilc->iter_cnt                 =   0;
    m_ilc->data_inx                 =   0;
    m_ilc->data_lth                 =   1;

#if (ILC_FUNCTION_MODULE_EN == TRUE)	
//////////////////////////////////////////////////////////////////////////////////////////////////////////	
    for (i = 0; i < ILC_DATA_BUF_NUM_MAX; i++)
    {
        gIlcTqrCmpIn[i]                     =   0;
        gIlcSpdErr[i]                       =   0;
        gIlcTqrCmpOut[i]                    =   0;
        gIlcPosErr[i]                       =   0;
    }
//////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
	
    return  TRUE;
}



//*********************************************************************************************************
//*                              ITERATIVE LEARNING CONTROL VARIABLE INITIALIZATION
//*
//* Description: This function is used to initialize iterative learning control variable
//*
//*
//* Arguments  : m_ilc		is a pointer to servo system iterative learning control variable
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16   KpiInitIteratLearnCtlVar(ILC_CPS * m_ilc)
{
    int16   i;
 //////////////////////////////////////////////////////////////////////////////////////////////////////////
    m_ilc->learn_state              =   INIT_STAGE_ILC;
    m_ilc->learn_finish_flag        =   FALSE;
    m_ilc->learn_flag               =   FALSE;

    m_ilc->pos_err_rt               =   0;
    m_ilc->spd_err_rt               =   0;

    m_ilc->iter_cnt                 =   0;
    m_ilc->data_inx                 =   0;
    m_ilc->data_lth                 =   1;
//--------------------------------------------------------------------------------------------------------
#if (ILC_FUNCTION_MODULE_EN == TRUE)	
//////////////////////////////////////////////////////////////////////////////////////////////////////////	
    for (i = 0; i < ILC_DATA_BUF_NUM_MAX; i++)
    {
        gIlcTqrCmpIn[i]                     =   0;
        gIlcSpdErr[i]                       =   0;
        gIlcTqrCmpOut[i]                    =   0;
        gIlcPosErr[i]                       =   0;
    }
//////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif	
	
    return  TRUE;
}



//*********************************************************************************************************
//*                              ITERATIVE LEARNING CONTROL REALIZATION
//*
//* Description: This function is used to do iterative learning control realizatioin
//*
//*
//* Arguments  : m_ilc		is a pointer to servo system iterative learning control variable
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16   KpiIteratLearnCcontrol(ILC_CPS * m_ilc, void * m_sev, void * m_schd)
{
    int32           ltmp;
    int16           spd_err_tmp, pos_err_tmp, inx_tmp;
//--------------------------------------------------------------------------------------------------------
    SERVO_OBJ       *p_sev;
    SERVO_SCHD      *p_schd;

    p_sev                               =	(SERVO_OBJ *)(m_sev);
    p_schd                              =	(SERVO_SCHD *)(m_schd);
#if (ILC_FUNCTION_MODULE_EN == TRUE)	
//////////////////////////////////////////////////////////////////////////////////////////////////////////
    ltmp                                =   p_sev->vel.ctl.spd_err >> 6;
    m_ilc->spd_err_rt                   =   IQSatLimit(ltmp,32767,-32767);

    ltmp                                =   p_sev->pos.ctl.err;
    m_ilc->pos_err_rt                   =   IQSatLimit(ltmp,32767,-32767);

    m_ilc->iter_cnt                     =   p_sev->pos.seq.rec_mov_cnt >> 2;
    m_ilc->learn_state                  =   (tIlcStateMode)(p_sev->pos.seq.rec_mov_cnt & 0x0003);

    m_ilc->data_inx                     =   IQSatLimit(p_sev->pos.seq.rec_mov_inx,(ILC_DATA_BUF_NUM_MAX-1),0);

    m_ilc->data_lth                     =   IQSatLimit(p_sev->pos.seq.rec_mov_lth, (ILC_DATA_BUF_NUM_MAX-1),0);

    p_sev->pos.seq.ilc_iqrc             =   gIlcTqrCmpOut[m_ilc->data_inx];
//--------------------------------------------------------------------------------------------------------
    if ((p_sev->pos.seq.rec_mov_cnt == 4) && (p_sev->pos.seq.rec_mov_inx == 0))
    {
        m_ilc->learn_flag               =   TRUE;
    }

    if (p_sev->pos.seq.rec_mov_inx >= ILC_DATA_BUF_NUM_MAX)
    {
         m_ilc->learn_flag              =   FALSE;
    }

    if (m_ilc->iter_cnt > m_ilc->prm.iter_num)
    {
        m_ilc->learn_flag               =   FALSE;
        m_ilc->learn_finish_flag        =   TRUE;
    }
//--------------------------------------------------------------------------------------------------------

    if ((m_ilc->learn_flag == TRUE) && (p_schd->curr_state == ON) && (p_sev->pos.seq.prm.sev_mode ==  TRA_PCTL_SERVO) && (p_sev->pos.seq.prm.rec_mov_en == TRUE))
    {
        switch (m_ilc->learn_state)
        {
            case    INIT_STAGE_ILC:
            {
                gIlcSpdErr[m_ilc->data_inx]                 =   m_ilc->spd_err_rt;
                gIlcPosErr[m_ilc->data_inx]                 =   m_ilc->pos_err_rt;

                break;
            }
            case    RECORD_STAGE_ILC:
            {
//---------------------------------------------------------------------------------------------------------
                inx_tmp                                     =   m_ilc->data_inx + m_ilc->prm.nqve;
                if (inx_tmp <= m_ilc->data_lth)
                {
                    spd_err_tmp                             =   gIlcSpdErr[inx_tmp];
                }
                else
                {
                    spd_err_tmp                             =   0;
                }
//---------------------------------------------------------------------------------------------------------
                inx_tmp                                     =   m_ilc->data_inx + m_ilc->prm.nqpe;
                if (inx_tmp <= m_ilc->data_lth)
                {
                    pos_err_tmp                             =   gIlcPosErr[inx_tmp];
                }
                else
                {
                    pos_err_tmp                             =   0;
                }
//---------------------------------------------------------------------------------------------------------

                ltmp                                       =   gIlcTqrCmpOut[m_ilc->data_inx] + IQmpy(m_ilc->prm.kpve, spd_err_tmp, 15) + IQmpy(m_ilc->prm.kppe, pos_err_tmp, 15);
//---------------------------------------------------------------------------------------------------------
                gIlcTqrCmpIn[m_ilc->data_inx]              =   IQSatLimit(ltmp, 32767, -32767);
                break;
            }
            case    LPF2_STAGE_ILC:
            {
                ltmp                                        =   gIlcTqrCmpIn[m_ilc->data_inx];
                gIlcTqrCmpIn[m_ilc->data_inx]               =   KENLpfilter2(ltmp, m_ilc->prm.kf2, m_ilc->x2);
                break;
            }
            case    OUT_STAGE_ILC:
            {
                inx_tmp                                     =   m_ilc->data_lth - m_ilc->data_inx;
                inx_tmp                                     =   IQSatLimit(inx_tmp,m_ilc->data_lth,0);
                ltmp                                        =   gIlcTqrCmpIn[inx_tmp];
                gIlcTqrCmpOut[inx_tmp]                      =   KENLpfilter2(ltmp, m_ilc->prm.kf2, m_ilc->x2);
                break;
            }
            default:
            {
                break;
            }
        }
    }
////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif	
	
    return  TRUE;
}



































////////////////////////////////////////////////////////////////////// no more ////////////////////////////////////////////////////////////////////
