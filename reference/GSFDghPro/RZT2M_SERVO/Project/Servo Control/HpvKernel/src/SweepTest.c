//=========================================================================================================
// project		:	servo system sweep frequency test sequence control
// File			:	SweepTest.c
// discription	:	use in sweep frequency test sequence control
//	
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g		
// date		:	2016/03/17
// copyright(C)	:	googoltech	(2016-2020)	
//=========================================================================================================

#include	"DspCpu.h"
#include	"Kernel.h"

#include	"SevObjMang.h"
#include	"SevTaskSched.h"

#include	"SweepTest.h"

//*********************************************************************************************************
//*								SWEEP FREQUENCY TEST MODULE INITIALIZATION
//*
//* Description: This function is used to initialize sweep frequency test module variable in servo system
//*               NOTE: called only once at power on by KpiInitServoObj, must NOT be called in
//*                     servo-on variable reset path, otherwise backup slots would be cleared
//*
//* Arguments  : m_swp		is a pointer to servo system sweep frequency test object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	KpiInitSweepTestModule(SWEEP_TEST * m_swp)
{
//--------------------------------------------------------------------------------------------------------
    m_swp->swp_state            =   IDLE_SWP_SEQ;
    m_swp->swp_req              =   0;
    m_swp->swp_sts              =   0;
    m_swp->swp_tmo_cnt          =   0;
    // m_swp->swp_exci_prev        =   INIT_STAGE_ESPS;
    m_swp->swp_curr_bias        =   0;
//--------------------------------------------------------------------------------------------------------
    m_swp->cmd_src_bk           =   DRV_CMD_DEFAULT_SRC;
    m_swp->swp_usr_mode_bk      =   IDLE_SEQ_WORK;
    m_swp->swp_csrc_sel_bk      =   LINK_NET_CCMD;
    m_swp->swp_task_out_bk      =   IDLE_SEQ_WORK;
    m_swp->swp_act_on_bk        =   FALSE;
    m_swp->swp_lpf_mask_bk      =   0;
    m_swp->swp_trf_fit_sel_bk[0]=   0;
    m_swp->swp_trf_fit_sel_bk[1]=   0;
    m_swp->swp_trf_fit_sel_bk[2]=   0;
    m_swp->swp_trf_fit_sel_bk[3]=   0;
    m_swp->swp_trf_fit_sel_bk[4]=   0;
    m_swp->swp_trf_fit_sel_bk[5]=   0;
    m_swp->swp_psrc_sel_bk      =   0;
    m_swp->swp_vsrc_sel_bk      =   0;
//--------------------------------------------------------------------------------------------------------
	return	TRUE;
}

//*********************************************************************************************************
//*										SWEEP FREQUENCY TEST SEQUENCE ROUTINE
//*
//* Description: This function is used to run sweep frequency test sequence by host request
//*               1. host write 2306H = 1: backup current mode/source, servo off
//*               2. switch to TQR_DISCHARGE_SEQ_WORK & PC_USER_CCMD, servo on, sweep run
//*               3. host write 2306H = 2: servo off, restore backup mode & source
//*               host write 2306H = 0 in active state: cancel & restore
//*               alarm/uv warn/host cmd change/timeout in active state: abort & restore
//*               NOTE: must be called after cmd source branch & before UV alarm interlock,
//*                     so the safety interlock keeps the final adjudication right
//*
//* Arguments  : m_swp		is a pointer to servo system sweep frequency test object
//*				 m_sev		is a pointer to servo system object
//*				 m_schd		is a pointer to servo system schedule object
//*
//* Returns    : TRUE/success
//*********************************************************************************************************
/**
 * @note swp_sts
 * 	 0/1/2/3/4/ : idle /wait_off /sweep_on /sweep_run /sweep_done
 *   -1 :  error idle state
 *   -2 :  alarm during sweeping
 *   -3 :  overtime
 *   -4 :  host interrupt sweep during sweep running
 *   -5 :  host change servo mode / servo off during sweep running
 */
int16	KpiSeqSweepTestRout(SWEEP_TEST * m_swp, void * m_sev, void * m_schd)
{
	SERVO_OBJ	*p_sev;
	SERVO_SCHD	*p_schd;
	SEQ_CTL		*m_ctl;
	int16		swp_exit;
	int16		i;
//--------------------------------------------------------------------------------------------------------
	p_sev		=	(SERVO_OBJ *)(m_sev);
	p_schd		=	(SERVO_SCHD *)(m_schd);
	m_ctl		=	&p_sev->pos.seq;
	swp_exit	=	FALSE;
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	switch (m_swp->swp_state)
	{
		// backup
		case	IDLE_SWP_SEQ:
		{
// trigger by host request rising edge, reject when alarm/uv warn/gantry active
			if (m_swp->swp_req == 1 || m_swp->swp_req == 2)
			{
				if (p_schd->curr_state == ON)
				{
					m_swp->swp_req				=	0;
					m_swp->swp_sts				=	-1;
					break;
				}

				if ((p_sev->cur.pro.alm_flag == FALSE) && (p_sev->cur.pro.warn_code.bit.UV == FALSE) \
					&& (m_ctl->prm.mask_flag.bit.GTRY == FALSE) && (m_ctl->gty_db_home_state == NORMAL_WORK_GTY_SEQ))
				{
                    // backup current user mode & current source & host command state & sweep affected obj words
                    m_swp->cmd_src_bk           =   p_sev->pos.seq.prm.cmd_src_sel;
                    m_swp->swp_usr_mode_bk		=	m_ctl->prm.usr_mode;
                    m_swp->swp_task_out_bk		=	p_sev->pos.apio.task_mode_out;
                    // m_swp->swp_act_on_bk		=	p_sev->pos.apio.servo_act_on;
                    // backup sweep affected object words: 0x206D/0x20A6~CE/0x213A/0x2140/0x214F
                    m_swp->swp_lpf_mask_bk		=	p_sev->cur.lpf.prm.mask_flag.all;
                    for (i = 0; i < 6; i++)	m_swp->swp_trf_fit_sel_bk[i] = p_sev->vel.trf.prm.prmf[i].fit_sel;
                    m_swp->swp_psrc_sel_bk		=	m_ctl->prm.psrc_sel;
                    m_swp->swp_vsrc_sel_bk		=	m_ctl->prm.vsrc_sel;
                    m_swp->swp_csrc_sel_bk		=	m_ctl->prm.csrc_sel;
					m_swp->swp_dob_mask_bk.all  =   p_sev->dob.prm.mask_flag.all;
					m_swp->swp_curr_bias_bk     =   p_sev->dob.prm.iqr_gra;

                    m_swp->swp_tmo_cnt			=	0;

					m_swp->swp_state			=	WAIT_OFF_SWP_SEQ;
					m_swp->swp_sts				=	1;
				}
				else
				{
					m_swp->swp_req				=	0;
					m_swp->swp_sts				=	-1;
					break;
				}
			}
			return TRUE;
		}
		// set sweep param
		case	WAIT_OFF_SWP_SEQ:
		{
			// p_schd->act_on_tmp		=	FALSE;
			if (p_schd->curr_state == OFF)
			{
// switch work mode to torque discharge & current command source to pc, servo on in next cycle
                p_sev->pos.seq.prm.cmd_src_sel = DRV_CMD_DEFAULT_SRC;
				m_ctl->prm.usr_mode		=	TQR_DISCHARGE_SEQ_WORK;
				m_swp->swp_tmo_cnt		=	0;
                m_ctl->prm.psrc_sel     =   0;
                m_ctl->prm.vsrc_sel     =   0;
				m_ctl->prm.csrc_sel		=	EXCI_SIG_CCMD;
                p_sev->cur.lpf.prm.mask_flag.all = 3;
                for (i = 0; i < 6; i++)	p_sev->vel.trf.prm.prmf[i].fit_sel	=	0;

				if (m_swp->swp_curr_bias != 0)
				{
					p_sev->dob.prm.iqr_gra = m_swp->swp_curr_bias;
					p_sev->dob.prm.mask_flag.all |= 0x84;
				}

				m_swp->swp_state		=	SWEEP_ON_SWP_SEQ;
				m_swp->swp_sts			=	2;
				break;
			}
			if (++m_swp->swp_tmo_cnt > SWP_WAIT_OFF_TIM)
			{
				m_swp->swp_sts			=	-3;
				swp_exit				=	TRUE;
				break;
			}
			break;
		}
		// sweep on
		case	SWEEP_ON_SWP_SEQ:
		{
			// m_ctl->prm.usr_mode		=	TQR_DISCHARGE_SEQ_WORK;
			// m_ctl->prm.csrc_sel		=	EXCI_SIG_CCMD;
			
			if (m_swp->swp_req == 2)
			{
				p_schd->act_on_tmp		=	TRUE;
				if (++m_swp->swp_tmo_cnt > SWP_WAIT_ON_TIM)
				{
					m_swp->swp_sts			=	-3;
					swp_exit				=	TRUE;
					break;
				}
			}
			else if(m_swp->swp_req == 4)
			{
				m_swp->swp_sts			=	0;
				swp_exit				=	TRUE;
				break;
			}

			if (p_schd->curr_state == ON)
			{
				m_swp->swp_req = 2;
				m_swp->swp_tmo_cnt		=	0;
				m_swp->swp_state		=	SWEEP_RUN_SWP_SEQ;
				m_swp->swp_sts			=	3;
				break;
			}
			break;
		}
		// sweep run & state check
		case	SWEEP_RUN_SWP_SEQ:
		{
			// m_ctl->prm.usr_mode		=	TQR_DISCHARGE_SEQ_WORK;
			// m_ctl->prm.csrc_sel		=	EXCI_SIG_CCMD;
			// p_schd->act_on_tmp		=	TRUE;
// sweep finished: exci_state(0x325B) rising edge into END_STAGE_ESPS
			// if ((m_swp->swp_exci_prev != END_STAGE_ESPS) && (p_sev->vel.idf.exci_state == END_STAGE_ESPS))
			if (p_sev->vel.idf.exci_state == END_STAGE_ESPS)
			{
				p_schd->act_on_tmp		=	FALSE;
				m_swp->swp_tmo_cnt		=	0;
				m_swp->swp_state		=	SWEEP_DONE_OFF_SWP_SEQ;
				m_swp->swp_sts			=	4;
				break;
			}
			if (++m_swp->swp_tmo_cnt > SWP_RUN_TIM)
			{
				m_swp->swp_sts			=	-3;
				swp_exit				=	TRUE;
				break;
			}
			break;
		}
		// sweep done
		case	SWEEP_DONE_OFF_SWP_SEQ:
		{
			p_schd->act_on_tmp		=	FALSE;
			if (p_schd->curr_state == OFF)
			{
				m_swp->swp_sts			=	0;
				swp_exit				=	TRUE;
			}
			if (++m_swp->swp_tmo_cnt > SWP_WAIT_OFF_TIM)
			{
				m_swp->swp_sts			=	-3;
				swp_exit				=	TRUE;
			}
			break;
		}
		default:
		{
			// swp_exit				=	TRUE;
			p_schd->act_on_tmp		=	FALSE;
            m_swp->swp_state		=	IDLE_SWP_SEQ;
            return TRUE;
			break;
		}
	}
// update exci_state(0x325B) edge detect memory for next cycle
	// m_swp->swp_exci_prev			=	p_sev->vel.idf.exci_state;
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// external abort check in all active states
	if (m_swp->swp_state != IDLE_SWP_SEQ)
	{
// alarm or uv warn active: stop request & give back to power state machine to servo off
		if ((p_sev->cur.pro.alm_flag == TRUE) || (p_sev->cur.pro.warn_code.bit.UV == TRUE))
		{
			m_swp->swp_sts			=	-2;
			swp_exit				=	TRUE;
		}
// host cancel request
		else if (m_swp->swp_req == 0)
		{
			m_swp->swp_sts			=	-4;
			swp_exit				=	TRUE;
		}
// host mode command change: give back control to host
		else if (p_sev->pos.apio.task_mode_out != m_swp->swp_task_out_bk)
		{
			m_swp->swp_sts			=	-5;
			swp_exit				=	TRUE;
		}
// servo off while sweeping
		else if ((m_swp->swp_state == SWEEP_RUN_SWP_SEQ) && (p_schd->curr_state == OFF))
		{
			m_swp->swp_sts			=	-5;
			swp_exit				=	TRUE;
		}
		else
		{;}
	}
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// exit & restore: recover backup mode & source, stop override act_on_tmp(transmission by cmd source branch),
// alarm/uv exit need not servo off by self, power safe state machine in ALM state will do it
	if (swp_exit == TRUE)
	{
        if(m_swp->swp_sts != 0)
        {
			p_schd->act_on_tmp		=	FALSE;

        }
		m_ctl->prm.csrc_sel		=	m_swp->swp_csrc_sel_bk;
		m_ctl->prm.usr_mode		=	m_swp->swp_usr_mode_bk;
// restore sweep affected object words: 0x206D/0x20A6~CE/0x213A/0x2140 (0x214F=csrc_sel already above)
		p_sev->cur.lpf.prm.mask_flag.all	=	m_swp->swp_lpf_mask_bk;
		for (i = 0; i < 6; i++)	p_sev->vel.trf.prm.prmf[i].fit_sel	=	m_swp->swp_trf_fit_sel_bk[i];
		m_ctl->prm.psrc_sel		=	m_swp->swp_psrc_sel_bk;
		m_ctl->prm.vsrc_sel		=	m_swp->swp_vsrc_sel_bk;
		m_swp->swp_state		=	IDLE_SWP_SEQ;
		m_swp->swp_req			=	0;
		m_swp->swp_tmo_cnt		=	0;
        p_sev->pos.seq.prm.cmd_src_sel = m_swp->cmd_src_bk;
		p_sev->dob.prm.iqr_gra  = m_swp->swp_curr_bias_bk;
		p_sev->dob.prm.mask_flag.all = m_swp->swp_dob_mask_bk.all;

	}
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    return	TRUE;
}
