//=========================================================================================================
// project		:	servo system task manage and scheduling
// File			:	SevTaskSched.C
// discription	:	use in servo system task scheduling
//	
//---------------------------------------------------------------------------------------------------------
// programmer	:	liu.g		
// date			:	2014/08/22
// copyright(C)	:	googoltech	(2013-2016)	
//=========================================================================================================
#include	"SevObjMang.h"
#include	"SevTaskSched.h"
										


//*********************************************************************************************************
//*                                    GROBAL VARIABLE PROTOTYPES
//*********************************************************************************************************
SERVO_DRV		gSevDrv;

//*********************************************************************************************************
//*                                             INITIALIZATION
//*
//* Description: This function is used to initialize the multiple axis servo system
//*              
//*
//* Arguments  : m_drv		is a pointer to servo system driver system
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16		KpiInitServoDriverSys(SERVO_DRV * m_drv)
{
	int16	i;

	for (i = 0; i < SERVO_AXIS_NUM; i++)
	{
		KpiInitServoObj(&m_drv->sev_obj[i], i);
		TpiInitServoModeSwitch(&m_drv->sev_chd[i]);
		TpiInitServoTask(&m_drv->sev_task[i], i);
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_drv->pfInitServoDriverSys			=	KpiInitServoDriverSys;
	m_drv->pfServoMessageProcess		=	KpiServoMessageProcess;

	m_drv->pfServoTaskCallOne			=	KpiServoTaskCallOne;
	m_drv->pfServoTaskCallTwo			=	KpiServoTaskCallTwo;

	m_drv->pfServoSensorSignalPro		=	KpiServoSensorSignalPro;
	m_drv->pfServoAlarmPowerManage		=	KpiServoAlarmPowerManage;

	m_drv->pfServoBackGroundTask		=	KpiServoBackGroundTask;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}


//*********************************************************************************************************
//*                                           SERVO MESSAGE PROCESS
//*
//* Description: This function is used to do message process in the multiple axis servo system
//*              
//*
//* Arguments  : m_drv		is a pointer to servo system driver system
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16		KpiServoMessageProcess(SERVO_DRV * m_drv)
{
	int16	i;

    for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
	{
		m_drv->sev_chd[i].pfServoModeSwitch(&m_drv->sev_chd[i], &m_drv->sev_task[i], &m_drv->sev_obj[i]);
	}
	return	TRUE;
}

//*********************************************************************************************************
//*                                           SERVO SYSTEM TASK CALL
//*
//* Description: This function is used to do acceleration control interrupt task call in the multiple axis 
//*				 servo system
//*              
//*
//* Arguments  : m_drv		is a pointer to servo system driver system
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16		KpiServoTaskCallOne(SERVO_DRV * m_drv)
{
	int16	i;
    for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
	{
		m_drv->sev_task[i].TaskLut[1][(int16)(m_drv->sev_chd[i].curr_id)](&m_drv->sev_task[i], &m_drv->sev_obj[i]);

		if (m_drv->sev_obj[i].cur.pwr.prm.mask_flag.bit.DBRA == 0)
		{
			m_drv->sev_obj[i].cur.pwr.pfDynBrakWorkIsr(&m_drv->sev_obj[i].cur.pwr, &m_drv->sev_obj[i], i);
		}
	}
	return	TRUE;
}

//*********************************************************************************************************
//*                                           SERVO SYSTEM TASK CALL
//*
//* Description: This function is used to do position and velocity control interrupt task call in the
//*				 multiple axis servo system
//*              
//*
//* Arguments  : m_drv		is a pointer to servo system driver system
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16		KpiServoTaskCallTwo(SERVO_DRV * m_drv)
{
	int16	i;
    for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
	{
		m_drv->sev_task[i].TaskLut[2][(int16)(m_drv->sev_chd[i].curr_id)](&m_drv->sev_task[i], &m_drv->sev_obj[i]);

        KpiCycDrvCmdUpdate(&m_drv->sev_obj[i].pos.seq, &m_drv->sev_obj[i], i);
	}
	return	TRUE;
}

//*********************************************************************************************************
//*                                           SERVO SYSTEM TASK CALL
//*
//* Description: This function is used to do servo system sensor signal process in the multiple axis servo 
//*              system
//*              
//*
//* Arguments  : m_drv		is a pointer to servo system driver system
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiServoSensorSignalPro(SERVO_DRV * m_drv)
{
	int16 i;

    for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
	{
		HalCurrFbGain(&m_drv->sev_obj[i].cur.adc, i);

        m_drv->sev_obj[i].cur.rsv.pulr_cnt++;
        if (m_drv->sev_obj[i].cur.rsv.pulr_cnt >= m_drv->sev_obj[i].cur.rsv.prm.mask_flag.bit.SCAN)
        {
            HalVoltFbGain(&m_drv->sev_obj[i].cur.adc, i);
            HalCalMechPosSpeed(&m_drv->sev_obj[i].cur.rsv, &m_drv->sev_obj[i].cur, &m_drv->sev_obj[i], i);
			
			HalPressFbGain(&m_drv->sev_obj[i].cur.adc, i);
			
            m_drv->sev_obj[i].cur.rsv.pulr_cnt  =   0;
        }
	}
	return	TRUE;
}

//*********************************************************************************************************
//*                                           SERVO SYSTEM TASK CALL
//*
//* Description: This function is used to do servo system sensor signal process in the multiple axis servo 
//*              system
//*              
//*
//* Arguments  : m_drv		is a pointer to servo system driver system
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiServoAlarmPowerManage(SERVO_DRV * m_drv)
{
	int16	i;
    for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
	{
		KpiDrvAlarmManage(&m_drv->sev_obj[i].cur.pro, &m_drv->sev_obj[i], i);

		AlmDrvOutOfCtl(&m_drv->sev_obj[i].cur.pro, m_drv, i);

		KpiDrvPowerManage(&m_drv->sev_obj[i].cur.pwr, &m_drv->sev_obj[i].cur.adc, &m_drv->sev_obj[i].cur.drv, i);
	}
	return	TRUE;
}

//*********************************************************************************************************
//*                                     SERVO SYSTEM BACK GROUND TASK CALL
//*
//* Description: This function is used to do servo system back ground task in the multiple axis servo 
//*              system
//*              
//*
//* Arguments  : m_drv		is a pointer to servo system driver system
//*
//* Returns    : -1/call Failure, else/success
//*********************************************************************************************************
int16	KpiServoBackGroundTask(SERVO_DRV * m_drv)
{
	int16	i;
    for (i = 0; i < EFFEC_SEV_AXIS_NUM; i++)
	{
		KpiSeqBackGroundRout(&m_drv->sev_obj[i].pos.seq, &m_drv->sev_obj[i], &m_drv->sev_chd[i]);
	}
	return	TRUE;
}

//*********************************************************************************************************
//*                                             INITIALIZATION
//*
//* Description: This function is used to initialize the global servo mode switch object
//*              
//*
//* Arguments  : m_serv		is a pointer to servo system manage object
//*
//* Returns    : -1/initialize Failure, else/success
//*********************************************************************************************************
int16	TpiInitServoModeSwitch(SERVO_SCHD * m_serv)
{
	m_serv->act_on						=	FALSE;
	m_serv->sec_on						=	TRUE;
	m_serv->sof_st_on					=	FALSE;
	m_serv->serv_ready					=	FALSE;

	m_serv->cmd_id						=	IDLE;
	m_serv->curr_id						=	IDLE;
	m_serv->curr_state					=	OFF;

	m_serv->idr_tmp						=	0;
	m_serv->iqr_tmp						=	0;

	m_serv->spdr_tmp					=	0;

	m_serv->udr_tmp						=	0;
	m_serv->uqr_tmp						=	0;
	m_serv->uar_tmp						=	0;
	m_serv->ubr_tmp						=	0;
	m_serv->ucr_tmp						=	0;

	m_serv->posr_tmp					=	0;
	m_serv->pos_adjr_tmp				=	0;

	m_serv->cmd_id_tmp					=	IDLE;
	m_serv->act_on_tmp					=	FALSE;

	m_serv->ref_upd_flag				=	FALSE;

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_serv->pfInitServoSwitch			=	TpiInitServoModeSwitch;
	m_serv->pfServoModeSwitch			=	(tpfThrVoidPt)TpiServoModeSwitch;

	return	TRUE;
}

//*********************************************************************************************************
//*                                          Servo system mode switch
//*
//* Description: This function is used to  manage the execution of a servo task. 
//*
//* Arguments  : m_serv     is a pointer to the servo manage object
//*				 m_task		is a pointer to the servo task object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : -1/switch failure, else/success       
//*******************************************************************************************************
int16 TpiServoModeSwitch(SERVO_SCHD * m_serv, SERVO_TASK * m_task, SERVO_OBJ * m_obj)
{
    int32       mot_spd;
    tTaskId     curr_id_tmp;

	m_serv->sof_st_on		=	m_obj->cur.pwr.soft_start_flag;
	m_serv->sec_on			=	(!m_obj->cur.pro.alm_flag) && (m_serv->cmd_id_tmp != IDLE);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_serv->cmd_id			=	m_serv->cmd_id_tmp;
	switch (m_serv->cmd_id)
	{
	case	MIPA:
		{
			m_task->pos_adj_ref		=	m_serv->pos_adjr_tmp;
			break;
		}	
    case    MPSA:
        {
            m_task->pos_ref			=	m_serv->posr_tmp;
            break;
        }
	case	COLD:
		{
			m_task->ua_ref			=	m_serv->uar_tmp;
			m_task->ub_ref			=	m_serv->ubr_tmp;
			m_task->uc_ref			=	m_serv->ucr_tmp;

			m_task->ud_ref			=	m_serv->udr_tmp;
			m_task->uq_ref			=	m_serv->uqr_tmp;
			break;
		}
	case	CCLD:
		{
			m_task->id_ref			=	m_serv->idr_tmp;
			m_task->iq_ref			=	m_serv->iqr_tmp;
			break;
		}
	case	VCLD:
		{
			m_task->spd_ref			=	m_serv->spdr_tmp;
			m_task->id_ref			=	0;

			break;
		}
	case	POSCLD:
		{
			m_task->pos_ref			=	m_serv->posr_tmp;
			m_task->spd_ref			=	m_serv->spdr_tmp;

			m_task->id_ref			=	0;

			break;
		}
    case    ATUNG:
        {
            m_task->pos_ref			=	m_serv->posr_tmp;

            m_task->id_ref			=	0;
            break;
        }
    case    PFITCLD:
        {
            m_task->pos_ref			=	m_serv->posr_tmp;
            m_task->spd_ref			=	m_serv->spdr_tmp;

            m_task->id_ref			=	0;
            break;
        }
    case    SLSCLD:
        {
            m_task->spd_ref			=	m_serv->spdr_tmp;
            break;
        }
    case    IMDRV:
        {
            m_task->spd_ref			=	m_serv->spdr_tmp;
            break;
        }
	default:
		{
			break;
		}
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// servo on & off logic include dynamic brake and outside brake
// security on situation
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// if servo driver has only alarm then direct into alarm state
switch	(m_obj->cur.pwr.safe_seq)
{
case	IDLE_PWR_ST:
	{
		m_serv->act_on					=	FALSE;
		m_obj->cur.pwr.out_brak_flag	=	FALSE;
//--------------------------------------------------------------------------------------------------------
		if (m_obj->cur.pwr.dyn_brak_flag == TRUE)
		{
			m_obj->cur.pwr.delay_cnt++;
			if (m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.dyn_brake_lag_tim)
			{
				m_obj->cur.pwr.dyn_brak_flag	=	FALSE;
				m_obj->cur.pwr.delay_cnt		=	0;

                if ((m_obj->cur.pwr.prm.mask_flag.bit.DBRA == 0) && (m_obj->cur.pwr.db_on_flag == FALSE) && (m_obj->cur.pwr.prm.mask_flag.bit.ALMDB == FALSE))
				{
					m_obj->cur.pwr.pfDynBrakPwmOutEnable(&m_obj->cur.pwr, &m_obj->cur.drv, ENABLE, m_obj->cur.prm.axis_sn);
				}
			}
		}
		else
		{
            if ((m_obj->cur.pwr.prm.mask_flag.bit.DBRA == 0) && (m_obj->cur.pwr.db_on_flag == FALSE) && (m_obj->cur.pwr.prm.mask_flag.bit.ALMDB == FALSE))
			{
				m_obj->cur.pwr.delay_cnt++;
				if (m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.dyn_brake_lag_tim)
				{
					m_obj->cur.pwr.delay_cnt		=	0;
					m_obj->cur.pwr.pfDynBrakPwmOutEnable(&m_obj->cur.pwr, &m_obj->cur.drv, ENABLE, m_obj->cur.prm.axis_sn);

				}
			}
		}
//--------------------------------------------------------------------------------------------------------
		if (m_serv->act_on_tmp == TRUE)
		{
			m_obj->cur.pwr.safe_seq			=	READY_PWR_ST;
			m_obj->cur.pwr.delay_cnt		=	0;
            m_obj->cur.pwr.dyn_brak_flag	=	FALSE;
		}
//--------------------------------------------------------------------------------------------------------
		if ((m_serv->sof_st_on == FALSE) || (m_serv->sec_on == FALSE))
		{
            m_obj->cur.pwr.safe_seq         =	ALM_PWR_ST;
            m_obj->cur.pwr.delay_cnt        =	0;
            m_obj->cur.pwr.dyn_brak_flag	=	TRUE;
		}

		break;
	}
case	READY_PWR_ST:
	{
//--------------------------------------------------------------------------------------------------------
		if (m_serv->act_on_tmp == TRUE)
		{
			if (m_obj->cur.pwr.dyn_brak_flag == FALSE)
			{
				m_obj->cur.pwr.delay_cnt++;
				if (m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.dyn_brak_wait_tim)
				{
					m_obj->cur.pwr.dyn_brak_flag	=	TRUE;

					if (m_obj->cur.pwr.prm.mask_flag.bit.DBRA == 0)
					{
						m_obj->cur.pwr.pfDynBrakPwmOutEnable(&m_obj->cur.pwr, &m_obj->cur.drv, DISABLE, m_obj->cur.prm.axis_sn);
					}
					m_obj->cur.pwr.delay_cnt		=	0;
				}
			}
			else
			{
				m_obj->cur.pwr.delay_cnt++;
				mot_spd		=	IQAbsCal(m_obj->cur.rsv.mot_spd);
				
				if ((m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.dyn_brak_hold_tim) && (mot_spd <= m_task->prm.spd_stop_lim))
				{
					m_serv->act_on					=	TRUE;
					m_obj->cur.pwr.safe_seq			=	ON_PWR_ST;

					m_obj->cur.pwr.delay_cnt		=	0;
				}
			}
		}
		else
		{		
			m_obj->cur.pwr.safe_seq			=	IDLE_PWR_ST;
			m_obj->cur.pwr.delay_cnt		=	0;
			m_serv->act_on					=	FALSE;
		}
//--------------------------------------------------------------------------------------------------------
		if ((m_serv->sof_st_on == FALSE) || (m_serv->sec_on == FALSE))
		{
            m_obj->cur.pwr.safe_seq         =	ALM_PWR_ST;
            m_obj->cur.pwr.delay_cnt        =	0;
            m_serv->act_on                  =	FALSE;
            m_obj->cur.pwr.dyn_brak_flag	=	TRUE;
		}

		break;
	}
case	ON_PWR_ST:
	{
		if (m_serv->act_on_tmp == TRUE)
		{
			if (m_obj->cur.pwr.out_brak_flag == FALSE)
			{
				m_obj->cur.pwr.delay_cnt++;
				if (m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.out_brak_delay_tim)
				{
					m_obj->cur.pwr.out_brak_flag	=	TRUE;
					m_obj->cur.pwr.delay_cnt		=	0;
				}
			}
		}
		else
		{
			m_obj->cur.pwr.safe_seq			=	OFF_PWR_ST;
			m_obj->cur.pwr.delay_cnt		=	0;
		}
//--------------------------------------------------------------------------------------------------------
		if ((m_serv->sof_st_on == FALSE) || (m_serv->sec_on == FALSE))
		{
			m_obj->cur.pwr.safe_seq		=	ALM_PWR_ST;
			m_obj->cur.pwr.delay_cnt	=	0;
			m_serv->act_on				=	FALSE;
		}
		break;
	}
case	OFF_PWR_ST:
	{
		if (m_serv->act_on_tmp == FALSE)
		{
			if (m_obj->cur.pwr.out_brak_flag == TRUE)
			{
				m_obj->cur.pwr.delay_cnt++;
				if (m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.out_brak_wait_tim)
				{
					m_obj->cur.pwr.out_brak_flag	=	FALSE;
					m_obj->cur.pwr.delay_cnt		=	0;
				}
			}
			else
			{
				m_obj->cur.pwr.delay_cnt++;

				if (m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.out_brake_hold_tim)
				{					
					m_serv->act_on					=	FALSE;
					m_obj->cur.pwr.safe_seq			=	IDLE_PWR_ST;
					m_obj->cur.pwr.delay_cnt		=	0;
				}
			}
		}
		else
		{
				m_obj->cur.pwr.delay_cnt		=	0;
				m_obj->cur.pwr.safe_seq			=	ON_PWR_ST;
		}
//--------------------------------------------------------------------------------------------------------
		if ((m_serv->sof_st_on == FALSE) || (m_serv->sec_on == FALSE))
		{
			m_obj->cur.pwr.safe_seq		=	ALM_PWR_ST;
			m_obj->cur.pwr.delay_cnt	=	0;
			m_serv->act_on				=	FALSE;
		}
		break;
	}
case	ALM_PWR_ST:
	{
		m_serv->act_on					=	FALSE;
		m_serv->act_on_tmp				=	FALSE;
//--------------------------------------------------------------------------------------------------------
        if (m_obj->cur.pwr.out_brak_flag == TRUE)
		{
			m_obj->cur.pwr.delay_cnt++;
			mot_spd		=	IQAbsCal(m_obj->cur.rsv.mot_spd);

			if ((m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.out_brake_lag_tim) || \
				(mot_spd < m_obj->cur.pwr.prm.out_brake_spd_lim))
			{
				m_obj->cur.pwr.out_brak_flag	=	FALSE;				
				m_obj->cur.pwr.delay_cnt		=	0;	
			}
		}
//--------------------------------------------------------------------------------------------------------
		else if (m_serv->sof_st_on && m_serv->sec_on)
		{
            if ((m_obj->cur.pwr.prm.mask_flag.bit.DBRA == 0) && (m_obj->cur.pwr.prm.mask_flag.bit.HARDDB == TRUE))
            {
                m_obj->cur.pwr.delay_cnt++;
                if (m_obj->cur.pwr.delay_cnt >= m_obj->cur.pwr.prm.db_soh_sw_tim)
                {
                    m_obj->cur.pwr.delay_cnt		=	0;
                    m_obj->cur.pwr.safe_seq			=	IDLE_PWR_ST;
                }
            }
            else
            {
                m_obj->cur.pwr.delay_cnt		=	0;
                m_obj->cur.pwr.safe_seq			=	IDLE_PWR_ST;
            }
		}
		else
        {
            if ((m_obj->cur.pwr.prm.mask_flag.bit.HARDDB != TRUE) || ((m_obj->cur.pwr.prm.mask_flag.bit.HARDDB == TRUE) && (m_serv->sof_st_on == TRUE) && (m_serv->sec_on != TRUE)))
            {
                if (m_obj->cur.pwr.dyn_brak_flag == TRUE)
                {
                    m_obj->cur.pwr.delay_cnt++;
                    if (m_obj->cur.pwr.delay_cnt > m_obj->cur.pwr.prm.dyn_brake_lag_tim)
                    {
                        m_obj->cur.pwr.dyn_brak_flag	=	FALSE;

                        if ((m_obj->cur.pwr.prm.mask_flag.bit.DBRA == 0) && (m_obj->cur.pwr.db_on_flag == FALSE))
                        {
                            m_obj->cur.pwr.pfDynBrakPwmOutEnable(&m_obj->cur.pwr, &m_obj->cur.drv, ENABLE, m_obj->cur.prm.axis_sn);
                        }

                        m_obj->cur.pwr.delay_cnt		=	0;
                    }
                }
            }
        }
//--------------------------------------------------------------------------------------------------------
        if ((m_obj->cur.pwr.prm.mask_flag.bit.DBRA == 0) && (m_obj->cur.pwr.db_on_flag == TRUE) \
                && (m_serv->sof_st_on == FALSE) && (m_obj->cur.pwr.prm.mask_flag.bit.HARDDB == TRUE))
        {
            m_obj->cur.pwr.pfDynBrakPwmOutEnable(&m_obj->cur.pwr, &m_obj->cur.drv, DISABLE, m_obj->cur.prm.axis_sn);
        }
//--------------------------------------------------------------------------------------------------------
		break;
	}
default:
	{
		m_obj->cur.pwr.safe_seq		=	IDLE_PWR_ST;
		break;
	}
}
// brake logic end
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_serv->serv_ready		=	m_serv->sof_st_on && m_serv->sec_on && m_serv->act_on;	
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

	switch	(m_serv->curr_state)
	{
	case	OFF:
		{
// Servo begin to On only when motor rotate speed lower than 30 RPM
			if ((m_serv->cmd_id != IDLE) && (m_serv->serv_ready == TRUE))
			{
				m_serv->curr_state	=	INIT;
			}

			break;
		}
	case	INIT:
		{
			if (m_serv->serv_ready == TRUE)
			{
				if (m_obj->cur.drv.ready_flag == TRUE)
				{
					m_task->TaskLut[0][(int16)(m_serv->cmd_id)](m_task, m_obj);					// target ID task variable initialization

					m_obj->cur.drv.pfEnableIgbtPwm(&m_obj->cur.drv, m_obj->cur.prm.axis_sn);	// enable pwm output

					m_serv->curr_id		=	m_serv->cmd_id;
					m_serv->curr_state	=	ON;
				}
				else
				{
					m_obj->cur.drv.pfEnableLowIgbtPwm(&m_obj->cur.drv, m_obj->cur.prm.axis_sn);
				}
			}
			else
			{
				m_obj->cur.drv.pfDisableIgbtPwm(&m_obj->cur.drv, m_obj->cur.prm.axis_sn);
				m_serv->curr_state	=	OFF;
			}

			break;
		}
	case	ON:
		{
			if (m_serv->serv_ready != TRUE || (m_serv->cmd_id != m_serv->curr_id))
			{
				m_obj->cur.drv.pfDisableIgbtPwm(&m_obj->cur.drv, m_obj->cur.prm.axis_sn);
				
                curr_id_tmp         =   m_serv->curr_id;
                m_serv->curr_id		=	IDLE;

                if ((curr_id_tmp != MIPA) && (curr_id_tmp != ZPCAP))
				{
                    m_task->TaskLut[0][(int16)(curr_id_tmp)](m_task, m_obj);
				}
                                   																	// current ID variable reset when stop
				m_serv->curr_state	=	OFF;
			}
			break;
		}
	default:	
		{
			m_serv->curr_state	=	OFF;
			m_serv->curr_id		=	IDLE;
			m_obj->cur.drv.pfDisableIgbtPwm(&m_obj->cur.drv, m_obj->cur.prm.axis_sn);			

			break;
		}
	}

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}

//*********************************************************************************************************
//*                                          Servo system task manage
//*
//* Description: This function is used to  initialize the servo task. 
//*
//* Arguments  : m_task     is a pointer to the servo task object
//*
//*
//* Returns    : -1/initialize failure, else/success       
//*******************************************************************************************************
int16	TpiInitServoTask(SERVO_TASK * m_task, int16 n_axis)							
{
	Uint16  utmp;
	Uint32	lutmp;
//----------------------------------------------------------------------------------------------------------	
	if (SEV_PRM_FROM_EX_MEM_EN == ENABLE)
	{
		SclFramInit_Read16(n_axis, SEV_TASK_PRM_VOL_MODE, &utmp);
		m_task->prm.vol_mode			=		(tOpenLoopMode)utmp;

		SclFramInit_Read32(n_axis, SEV_TASK_PRM_SPD_STOP_LIM, &lutmp);
		m_task->prm.spd_stop_lim		=		(int32)lutmp;
	}
	else
	{
		m_task->prm.vol_mode		=		UQ_FORCE_OUT;
		m_task->prm.spd_stop_lim	=		163 << 10;
	}

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_task->id_ref			=		0;
	m_task->iq_ref			=		0;

	m_task->ua_ref			=		0;
	m_task->ub_ref			=		0;
	m_task->uc_ref			=		0;

	m_task->ud_ref			=		0;
	m_task->uq_ref			=		0;

	m_task->spd_ref			=		0;

	m_task->pos_ref			=		0;
	m_task->pos_adj_ref		=		0;

	m_task->pwm_en_flag					=		FALSE;
	m_task->clr_sts						=		FALSE;
	m_task->idle_cnt					=		0;
    m_task->iqr_dob                     =       0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_task->pfInitServoTask				=	TpiInitServoTask;
	m_task->pfInitServoTaskVar			=	TpiInitServoTaskVar;

	m_task->TaskLut[0][IDLE_TASK_ID]	=	(tpfTwoVoidPt)TpiInitIdleRoutine;
	m_task->TaskLut[1][IDLE_TASK_ID]	=	(tpfTwoVoidPt)TpiIdleRoutine;
	m_task->TaskLut[2][IDLE_TASK_ID]	=	(tpfTwoVoidPt)TpiIdleRoutineIsr2;

	m_task->TaskLut[0][AOA_TASK_ID]		=	(tpfTwoVoidPt)TpiInitAdcOfstAdj;
	m_task->TaskLut[1][AOA_TASK_ID]		=	(tpfTwoVoidPt)TpiAdcOfstAdj;
	m_task->TaskLut[2][AOA_TASK_ID]		=	(tpfTwoVoidPt)TpiIdleRoutineIsr2;

	m_task->TaskLut[0][MIPA_TASK_ID]	=	(tpfTwoVoidPt)TpiInitMotorInitPosAdj;
	m_task->TaskLut[1][MIPA_TASK_ID]	=	(tpfTwoVoidPt)TpiMotorInitPosAdj;
	m_task->TaskLut[2][MIPA_TASK_ID]	=	(tpfTwoVoidPt)TpiIdleRoutineIsr2;

	m_task->TaskLut[0][MPSA_TASK_ID]	=	(tpfTwoVoidPt)TpiInitMotorParaSelfAcq;
	m_task->TaskLut[1][MPSA_TASK_ID]	=	(tpfTwoVoidPt)TpiMotorParaSelfAcq;
	m_task->TaskLut[2][MPSA_TASK_ID]	=	(tpfTwoVoidPt)TpiMotorParaSelfAcqIsr2;

	m_task->TaskLut[0][COLD_TASK_ID]	=	(tpfTwoVoidPt)TpiInitCurrOpenLoopDrv;
	m_task->TaskLut[1][COLD_TASK_ID]	=	(tpfTwoVoidPt)TpiCurrOpenLoopDrv;
	m_task->TaskLut[2][COLD_TASK_ID]	=	(tpfTwoVoidPt)TpiIdleRoutineIsr2;	

	m_task->TaskLut[0][CCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiInitCurrCloseLoopDrv;
	m_task->TaskLut[1][CCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiCurrCloseLoopDrv;
    m_task->TaskLut[2][CCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiCurrCloseLoopDrvIsr2;

	m_task->TaskLut[0][VCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiInitVelCloseLoopDrv;
	m_task->TaskLut[1][VCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiVelCloseLoopDrv;
	m_task->TaskLut[2][VCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiVelCloseLoopDrvIsr2;

	m_task->TaskLut[0][POSCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiInitPosCloseLoopDrv;
	m_task->TaskLut[1][POSCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiPosCloseLoopDrv;
	m_task->TaskLut[2][POSCLD_TASK_ID]	=	(tpfTwoVoidPt)TpiPosCloseLoopDrvIsr2;

    m_task->TaskLut[0][ATUNG_TASK_ID]	=	(tpfTwoVoidPt)TpiInitCtlPrmAutoTunning;
    m_task->TaskLut[1][ATUNG_TASK_ID]	=	(tpfTwoVoidPt)TpiCtlPrmAutoTunning;
    m_task->TaskLut[2][ATUNG_TASK_ID]	=	(tpfTwoVoidPt)TpiCtlPrmAutoTunningIsr2;

    m_task->TaskLut[0][ZPCAP_TASK_ID]	=	(tpfTwoVoidPt)TpiInitZeroPosCapture;
    m_task->TaskLut[1][ZPCAP_TASK_ID]	=	(tpfTwoVoidPt)TpiZeroPosCapture;
    m_task->TaskLut[2][ZPCAP_TASK_ID]	=	(tpfTwoVoidPt)TpiZeroPosCaptureIsr2;

    m_task->TaskLut[0][FRSID_TASK_ID]	=	(tpfTwoVoidPt)TpiInitFreRepSysIdentify;
    m_task->TaskLut[1][FRSID_TASK_ID]	=	(tpfTwoVoidPt)TpiFreRepSysIdentify;
    m_task->TaskLut[2][FRSID_TASK_ID]	=	(tpfTwoVoidPt)TpiFreRepSysIdentifyIsr2;

    m_task->TaskLut[0][PFITCLD_TASK_ID] =   (tpfTwoVoidPt)TpiInitPreFitCloseLoopDrv;
    m_task->TaskLut[1][PFITCLD_TASK_ID] =   (tpfTwoVoidPt)TpiPreFitCloseLoopDrv;
    m_task->TaskLut[2][PFITCLD_TASK_ID] =   (tpfTwoVoidPt)TpiPreFitCloseLoopDrvIsr2;

    m_task->TaskLut[0][SLSCLD_TASK_ID]  =   (tpfTwoVoidPt)TpiInitSensLessPmsmDrv;
    m_task->TaskLut[1][SLSCLD_TASK_ID]  =   (tpfTwoVoidPt)TpiSensLessPmsmDrv;
    m_task->TaskLut[2][SLSCLD_TASK_ID]  =   (tpfTwoVoidPt)TpiSensLessPmsmDrvIsr2;

    m_task->TaskLut[0][IMDRV_TASK_ID]   =   (tpfTwoVoidPt)TpiInitiAsynAcMotorDrv;
    m_task->TaskLut[1][IMDRV_TASK_ID]   =   (tpfTwoVoidPt)TpiAsynAcMotorDrv;
    m_task->TaskLut[2][IMDRV_TASK_ID]   =   (tpfTwoVoidPt)TpiAsynAcMotorDrvIsr2;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return	TRUE;
}	

//*********************************************************************************************************
//*                                    Initialize Servo system task variable
//*
//* Description: This function is used to  initialize the servo system task variable. 
//*
//* Arguments  : m_task     is a pointer to the servo task object
//*
//*
//* Returns    : -1/initialize failure, else/success       
//*******************************************************************************************************
int16	TpiInitServoTaskVar(SERVO_TASK * m_task)					
{
	m_task->id_ref			=		0;
	m_task->iq_ref			=		0;

	m_task->ua_ref			=		0;
	m_task->ub_ref			=		0;
	m_task->uc_ref			=		0;

	m_task->ud_ref			=		0;
	m_task->uq_ref			=		0;

	m_task->spd_ref			=		0;

	m_task->pos_ref			=		0;
	m_task->pos_adj_ref		=		0;

	m_task->pwm_en_flag					=		FALSE;

	m_task->clr_sts						=		FALSE;
    m_task->iqr_dob        =        0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	return TRUE;
}


//*********************************************************************************************************
//*                                 Servo system idle task Routine
//*
//* Description: This function is used to  manage the execution of a servo task. 
//*
//* Arguments  : m_task     is a pointer to the servo task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiIdleRoutine(SERVO_TASK * m_task, SERVO_OBJ * m_obj)							// idle task routine
{
	if ((m_obj->cur.pro.alm_flag == TRUE) && (m_task->clr_sts == TRUE))
	{
		m_obj->cur.pro.pfInitAlarmVar(&m_obj->cur.pro, m_obj->cur.prm.axis_sn);

        KpiInitSafeFuncVar(&m_obj->safe);

		m_task->clr_sts		=	FALSE;
	}
          
	m_task->idle_cnt++;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

}
void	TpiIdleRoutineIsr2(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// idle task routine task 2
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

}

void	TpiInitIdleRoutine(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// initialize idle task routine	
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_task->idle_cnt	=	0;
}


//*********************************************************************************************************
//*                                 Servo system AOA task Routine
//*
//* Description: This function is used to  manage the execution of a servo task. 
//*
//* Arguments  : m_task     is a pointer to the servo task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiAdcOfstAdj(SERVO_TASK * m_task, SERVO_OBJ * m_obj)							// AOA task routine
{	
	if (m_obj->cur.adc.curr_adj_flag	==	FALSE)
	{
		m_obj->cur.adc.pfCurrAdOfstAdj(&m_obj->cur.adc, m_obj->cur.prm.axis_sn);
	}

	if (m_obj->cur.adc.pre_adj_flag		==	FALSE)
	{
		m_obj->cur.adc.pfPressAdOfstAdj(&m_obj->cur.adc, m_obj->cur.prm.axis_sn);
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiInitAdcOfstAdj(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// initialize AOS task
{	
	m_obj->cur.adc.curr_adj_flag	=	FALSE;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//*********************************************************************************************************
//*                                 Servo system MIPA task Routine
//*
//* Description: This function is used to  motor initialize position adjust
//*
//* Arguments  : m_task     is a pointer to the servo task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiMotorInitPosAdj(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// MIPA task routine
{	
	m_obj->mfj.pfMotorFluxPosAdj(&m_obj->mfj, &m_task->pos_adj_ref, m_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

}
void	TpiInitMotorInitPosAdj(SERVO_TASK * m_task, SERVO_OBJ * m_obj)					// initialize MIPA task
{	
    m_obj->mfj.pfInitFluxPosAdjVar(&m_obj->mfj, m_obj);
	m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//********************************************************************************************************
//*                                 Servo system MPSA task Routine
//*
//* Description: This function is used to  motor phase sequence adjust
//*
//* Arguments  : m_task     is a pointer to the servo task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiMotorParaSelfAcq(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// MPSA task routine
{	
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_obj->mpd.pfModelParaDetect(&m_obj->mpd, m_obj);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiMotorParaSelfAcqIsr2(SERVO_TASK * m_task, SERVO_OBJ * m_obj)					// MPSA task routine 2
{
}

void	TpiInitMotorParaSelfAcq(SERVO_TASK * m_task, SERVO_OBJ * m_obj)					// initialize MPSA task routine
{	
	m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
	m_obj->vel.pfRstVelCtlObj(&m_obj->vel);
	m_obj->mpd.pfInitModelParaDetecVar(&m_obj->mpd);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//********************************************************************************************************
//*                                 Servo system COLD task Routine
//*
//* Description: This function is used to  motor open loop drive
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiCurrOpenLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// COLD task routine
{	
//////////////////////////////////////////////////////////////////////////////////////////////////////////
	int16	ia, ib, ic;
	int16	id, iq;
    int16	ua, ub, uc, uqr;
    int32   uqr_tmp;
//--------------------------------------------------------------------------------------------------------
	m_obj->cur.adc.pfGetCurrFb(&m_obj->cur.adc, &ia, &ib, &ic);

	m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &m_obj->cur.rsv.pos_elec, &ia, &ib, &ic, &id, &iq);

	m_obj->cur.ctl.id		=	id;
	m_obj->cur.ctl.iq		=	iq;
//--------------------------------------------------------------------------------------------------------

	if (m_task->prm.vol_mode == UABC_FORCE_OUT)
	{
		m_obj->cur.ovm.va		=	IQSatLimit(m_task->ua_ref, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
		m_obj->cur.ovm.vb		=	IQSatLimit(m_task->ub_ref, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);
		m_obj->cur.ovm.vc		=	IQSatLimit(m_task->uc_ref, m_obj->cur.ovm.prm.ov_ulim, m_obj->cur.ovm.prm.ov_llim);		
	}
	else
	{
        if (m_obj->cur.prm.cfg_opt.bit.UQRAMP == TRUE)
        {
            uqr_tmp                 =   (int32)(m_task->uq_ref) << 10;

            m_obj->cur.uqr_acc      =   IQRmpFilter(uqr_tmp, m_obj->cur.uqr_acc, m_obj->cur.prm.delt_uqr_rmp);

            uqr                     =   m_obj->cur.uqr_acc >> 10;
        }
        else
        {
            uqr                     =   m_task->uq_ref;
        }

        m_obj->cur.dqtr.pfMotorDqToAbc(&m_obj->cur.dqtr, &ua, &ub, &uc, &m_task->ud_ref, &uqr);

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

	m_obj->cur.ovm.pfSinPwm(&m_obj->cur.ovm);

	m_obj->cur.drv.pfSetIgbtPwmDuty(&m_obj->cur.drv, &m_obj->cur.ovm.da, &m_obj->cur.ovm.db, &m_obj->cur.ovm.dc, m_obj->cur.prm.axis_sn);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

}

void	TpiInitCurrOpenLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)					// initialize COLD task routine	
{	
    m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
}

//********************************************************************************************************
//*                                 Servo system CCLD task Routine
//*
//* Description: This function is used to  motor current close loop drive
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiCurrCloseLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// CCLD task routine
{
    int32   ltmp;
    int16   iqr_tmp;
//--------------------------------------------------------------------------------------------------------
    if (m_obj->pos.seq.prm.cfg_opt2.bit.CSPDLIM == TRUE)
    {
        if (m_obj->pos.seq.prm.cfg_opt2.bit.CSPDLIMEX == 0)
        {
            ltmp                        =   m_task->iq_ref + m_obj->pos.seq.iqc_cmp_spl;
        }
        else
        {
            if (m_task->iq_ref >= 0)
            {
                ltmp                    =   m_task->iq_ref - m_obj->vel.ctl.iqr_abs;
            }
            else
            {
                ltmp                    =   m_task->iq_ref + m_obj->vel.ctl.iqr_abs;
            }
        }

        iqr_tmp                     =   IQSatLimit(ltmp, 15000, -15000);
    }
    else
    {
        iqr_tmp                     =   m_task->iq_ref;
    }
//--------------------------------------------------------------------------------------------------------
    m_obj->cur.pfCurrCtlObj(&m_obj->cur, &m_task->id_ref, &iqr_tmp);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void	TpiCurrCloseLoopDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    int32   ltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_obj->pos.seq.prm.cfg_opt2.bit.CSPDLIM == TRUE)
    {
        if (m_obj->cur.rsv.mot_spd >= 0)
        {
            ltmp                    =   m_obj->pos.seq.prm.ccld_spd_ulim;
        }
        else
        {
            ltmp                    =   m_obj->pos.seq.prm.ccld_spd_llim;
        }

        KpiVelCloseLoopLim(&m_obj->vel.ctl, &m_obj->cur.rsv.mot_spd, &ltmp, &m_obj->pos.seq.iqc_cmp_spl);
    }
    else
    {
        m_obj->pos.seq.iqc_cmp_spl  =   0;
    }
}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void	TpiInitCurrCloseLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)					// initialize CCLD task routine
{	
	m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);

    m_obj->vel.pfRstVelCtlObj(&m_obj->vel);
    KpiRstPosCtlObj(&m_obj->pos, m_obj);
    m_obj->pos.seq.pfInitSeqCtlVar(&m_obj->pos.seq, m_obj, m_obj->cur.prm.axis_sn);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//********************************************************************************************************
//*                                 Servo system VCLD task Routine
//*
//* Description: This function is used to  motor Velocity close loop drive
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiVelCloseLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)						// VCLD task routine
{
//---------------------------------------------------------------------------------------------------------
	m_obj->cur.pfCurrCtlObj(&m_obj->cur, &m_task->id_ref, &m_task->iq_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiVelCloseLoopDrvIsr2(SERVO_TASK * m_task, SERVO_OBJ * m_obj)					// VCLD task routine 2
{
	int32	spd_ref, spd_fb;
	int32	tqr_pre, tqr_x, tqr;
	int32	iqr_fo;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	tqr_pre					=	0;

	m_obj->vel.vrf.pfVelRefFilt(&m_obj->vel.vrf,&m_task->spd_ref, &spd_ref);

	m_obj->cur.rsv.pfGetMechSpeedFb(&m_obj->cur.rsv, &spd_fb);

	m_obj->vel.ctl.pfVelCloseLoopCtrl(&m_obj->vel.ctl, &spd_ref, &spd_fb, &tqr_pre, &tqr_x);

	tqr		=	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);

	m_obj->vel.trf.pfTqrFilt(&m_obj->vel.trf, &tqr, &iqr_fo);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_task->iq_ref			=	IQSatLimit(iqr_fo, 15000, -15000);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiInitVelCloseLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)					// initialize VCLD task routine
{
	m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
	m_obj->vel.pfRstVelCtlObj(&m_obj->vel);

	m_obj->dob.pfInitDistObserverVar(&m_obj->dob);

    m_obj->vel.vrf.prm.mask_flag.bit.RMP		=	0;                                  // enable velocity command ramp

	m_task->iq_ref			=	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}



//********************************************************************************************************
//*                                 Servo system POSCLD task Routine
//*
//* Description: This function is used to  motor position close loop drive
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none      
//********************************************************************************************************
void	TpiPosCloseLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)
{
  	int32	ltmp;
    int64   lltmp;
    int16   iqr_tmp, idr_tmp;
    if ((m_obj->pos.seq.prm.sev_mode == TQR_DISCHG_SERVO) && ((m_obj->pos.seq.prm.csrc_sel == ANALOG_CCMD) \
        || (m_obj->pos.seq.prm.csrc_sel == LINK_NET_CCMD) || (m_obj->pos.seq.prm.csrc_sel == GANTY_NET_CCMD)) && (m_obj->pos.seq.prm.mask_flag.bit.HCCTL == TRUE))
	{

        if (m_obj->pos.seq.prm.csrc_sel == LINK_NET_CCMD)
        {
            SclGetCycCmdTqrRef(&m_obj->pos.seq.ccmd_in, m_obj->cur.prm.axis_sn);
            m_obj->pos.seq.ccmd_out		=	IQMpyGain30(m_obj->pos.seq.ccmd_in, m_obj->pos.seq.prm.kccmd_to_iqr);
        }
        else if (m_obj->pos.seq.prm.csrc_sel == GANTY_NET_CCMD)
        {
            SclGetCycCmdTqrRef(&m_obj->pos.seq.ccmd_in, m_obj->cur.prm.axis_sn);
            lltmp						=	(int64)(((int64)(m_obj->pos.seq.ccmd_in)*(int64)(15000)) >> 24);
            m_obj->pos.seq.ccmd_out		=	IQSatLimit(lltmp, 15000, -15000);
        }
        else
        {
            HalGetVoltageCmdSensorValue(&m_obj->pos.apio.vadc_in, m_obj->cur.prm.axis_sn);            
            ltmp                        =	IQmpy((m_obj->pos.apio.vadc_in - m_obj->pos.apio.prm.k_vadc_ofst), \
                                            m_obj->pos.apio.prm.k_vadc_to_cmd, 12);

            m_obj->pos.apio.vadc_out	=	IQSatLimit(ltmp, 32767, -32767);
            m_obj->pos.seq.ccmd_in      =	m_obj->pos.apio.vadc_out;
            m_obj->pos.seq.ccmd_out     =   m_obj->pos.seq.ccmd_in;	  	            
        }
                    
		ltmp						=	(m_obj->pos.seq.prm.ccmd_dir == POSITIVE_DIR_CCMD) ? m_obj->pos.seq.ccmd_out : -m_obj->pos.seq.ccmd_out;
			
		m_obj->pos.seq.iq_cmd		=	IQSatLimit(ltmp, 15000, -15000);	
        iqr_tmp                     =   m_obj->pos.seq.iq_cmd;
	}
	else
	{
        iqr_tmp                     =   m_task->iq_ref;
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_obj->pos.seq.prm.cfg_opt2.bit.CSPDLIM == TRUE) && (m_obj->pos.seq.prm.pov_mode == CURR_CTL_POSCLD))
    {
        if (m_obj->pos.seq.prm.cfg_opt2.bit.CSPDLIMEX == 0)
        {
            ltmp                        =   iqr_tmp + m_obj->pos.seq.iqc_cmp_spl;
        }
        else
        {
            if (iqr_tmp >= 0)
            {
                ltmp                    =   iqr_tmp - m_obj->vel.ctl.iqr_abs;
                ltmp                    =   IQSatLimit(ltmp, iqr_tmp, 0);
            }
            else
            {
                ltmp                    =   iqr_tmp + m_obj->vel.ctl.iqr_abs;
                ltmp                    =   IQSatLimit(ltmp, 0, iqr_tmp);
            }
        }

        iqr_tmp                     =   IQSatLimit(ltmp, 15000, -15000);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_obj->pos.seq.prm.cfg_opt2.bit.MOTHEATING != FALSE)
    {
        idr_tmp             =   m_task->id_ref - m_obj->pos.seq.idr_comp_rt;
    }
    else
    {
        idr_tmp             =   m_task->id_ref;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
     m_obj->cur.pfCurrCtlObj(&m_obj->cur, &idr_tmp, &iqr_tmp);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}	

void	TpiPosCloseLoopDrvIsr2(SERVO_TASK * m_task, SERVO_OBJ * m_obj)				// POSCLD task routine 2
{
	int32	spdr_ff, spdr, spd_ref, spd_fb;
	int32	tqr_pre, tqr_x, tqr;
    int32	pcmd_seq, pcmdx, pcmd_maf, pcmd_fit, dpfb, dpfdx, pcmd_ffd, dpfs;
    int32	iqr_tmp, iqr_fo, ltmp;
    int32   tqrm, tqrs;
    int16   iqr_nol;
    int64   enc_tmp, lltmp;
//--------------------------------------------------------------------------------------------------------
	m_obj->pos.seq.pfSeqServoCtlIsr(&m_obj->pos.seq, m_obj, m_task);

    switch (m_obj->pos.seq.prm.pov_mode)
    {
        case	CURR_CTL_POSCLD:
        {
            tqr         =	0;
            tqr_pre     =   0;
//-------------------------------------------------------------------------------------------------------
            if (m_obj->pos.seq.prm.cfg_opt2.bit.CSPDLIM == TRUE)
            {
                if (m_obj->cur.rsv.mot_spd >= 0)
                {
                    ltmp                    =   m_obj->pos.seq.prm.ccld_spd_ulim;
                }
                else
                {
                    ltmp                    =   m_obj->pos.seq.prm.ccld_spd_llim;
                }

                KpiVelCloseLoopLim(&m_obj->vel.ctl, &m_obj->cur.rsv.mot_spd, &ltmp, &m_obj->pos.seq.iqc_cmp_spl);
            }
            else
            {
                m_obj->pos.seq.iqc_cmp_spl  =   0;
            }
//-------------------------------------------------------------------------------------------------------
            break;
        }
        case    NOL_CTL_POSCLD:
        {
            pcmd_seq	=	m_obj->pos.seq.dpcmd;
 //-------------------------------------------------------------------------------------------------------
            if ((m_obj->pos.seq.prm.cfg_opt2.bit.ENCERRC == TRUE) && (m_obj->pos.seq.enc_err_cmp_msk_flag != TRUE))
            {
                if (m_obj->cur.rsv.sts_flag.bit.CLR_ENC_ACC != TRUE)
                {
                    enc_tmp                             =   m_obj->pos.seq.acc_mpfb_ec;
                    dpfb                                =   enc_tmp - m_obj->pos.seq.acc_mpfb_ec_lst;

                    m_obj->pos.seq.acc_mpfb_ec_lst      =   enc_tmp;
                }
                else
                {
                    dpfb    =   0;
                }
            }
            else
            {
                KpiGetDeltaPosFb(&m_obj->pos.ctl, &m_obj->cur, &dpfb);
            }
 //-------------------------------------------------------------------------------------------------------
            m_obj->pos.ffd.prm.mask_flag.bit.VCMD =	0;

            m_obj->pos.fit.pfPcmdFilt(&m_obj->pos.fit, &pcmd_seq, &pcmd_maf);

            m_obj->pos.fit.pfPcmdMafil(&m_obj->pos.fit, &pcmd_maf, &pcmd_fit);
//--------------------------------------------------------------------------------------------------------
            m_obj->pos.gear.pfElecGearRvscnv(&m_obj->pos.gear, &dpfb, &dpfdx);

            if (m_obj->pos.fit.prm.mask_flag.bit.FIR == TRUE)
            {
                pcmd_ffd            =   pcmd_fit;
            }
            else
            {
                pcmd_ffd            =   m_obj->pos.fit.sumx;
            }

            m_obj->pos.ffd.pfVelTqrFeedFwd(&m_obj->pos.ffd, &pcmd_ffd, &m_obj->pos.seq.vcmd_in, &spdr_ff, &tqr_pre);

            if (m_obj->vel.nlc.prm.mask_flag.bit.ANTV   !=  TRUE)
            {
                m_obj->vel.nlc.pfAntiVibraCompensate(&m_obj->vel.nlc, &m_task->iq_ref);
            }

            m_obj->vel.nlc.pfNolCloseLoopCtrl(&m_obj->vel.nlc, &pcmd_fit, &dpfdx, &spdr_ff, &tqr_pre, &tqr_x);

            m_obj->pos.ctl.acc_pos_ref      =   m_obj->pos.ctl.acc_pos_ref  +   pcmd_fit;
            m_obj->pos.ctl.acc_pos_fb       =   m_obj->pos.ctl.acc_pos_fb   +   dpfdx;

            m_obj->pos.ctl.err              =   ((int64)(((int64)(m_obj->vel.nlc.pos_err) * (int64)(m_obj->cur.rsv.prm.line_num_pctl)) + (8388608)) >> 24);                                                           // to keep only one position error variable to be watched no matter of adopt linear contrl of nonlinear control

            tqr		=	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);
            break;
        }
        case    GTY_CTL_POSCLD:
        {
            pcmd_seq	=	m_obj->pos.seq.dpcmd;

            if (m_obj->cur.rsv.sts_flag.bit.CLR_ENC_ACC != TRUE)
            {
                KpiGetMasterDeltaPosFeedback(&m_obj->pos.seq, m_obj, &dpfb);
            }
            else
            {
                dpfb    =   0;
            }

            if (m_obj->cur.rsv.sts_flag.bit.CLR_ENC_ACC != TRUE)
            {
                KpiGetSlaveDeltaPosFeedback(&m_obj->pos.seq, m_obj, &dpfs);
            }
            else
            {
                dpfs    =   0;
            }
//--------------------------------------------------------------------------------------------------------
            m_obj->pos.ffd.prm.mask_flag.bit.VCMD =	0;

            m_obj->pos.fit.pfPcmdFilt(&m_obj->pos.fit, &pcmd_seq, &pcmd_maf);

            m_obj->pos.fit.pfPcmdMafil(&m_obj->pos.fit, &pcmd_maf, &pcmd_fit);
//--------------------------------------------------------------------------------------------------------
            m_obj->pos.gear.pfPcmdElecGear(&m_obj->pos.gear, &pcmd_fit, &pcmdx);
//--------------------------------------------------------------------------------------------------------
            if (m_obj->pos.fit.prm.mask_flag.bit.FIR == TRUE)
            {
                pcmd_ffd            =   pcmd_fit;
            }
            else
            {
                pcmd_ffd            =   m_obj->pos.fit.sumx;
            }

            m_obj->pos.ffd.pfVelTqrFeedFwd(&m_obj->pos.ffd, &pcmd_ffd, &m_obj->pos.seq.vcmd_in, &spdr_ff, &tqr_pre);

            if (m_obj->pos.gtry.prm.mask_flag.bit.VELSEL != FALSE)
            {
                m_obj->pos.gtry.mst_spd                 =   m_obj->cur.rsv.mot_spd;
                m_obj->pos.gtry.slv_spd                 =   m_obj->cur.rsv.slv_mot_spd;

                if (m_obj->pos.gtry.prm.mask_flag.bit.ENDENC != FALSE)
                {
                    dpfs                =   dpfb;
                }
            }

            KpiGantryCloseLoopCtrl(&m_obj->pos.gtry, m_obj, &pcmdx, &dpfb, &dpfs, &spdr_ff, &tqr_pre, &tqrm, &tqrs);
///////////////////////////////////////////////////////////////////////////////////////////////////////////
            ltmp                =   IQSatLimit(m_obj->cur.adc.prm.vuv_ofst,3000,-3000);
            ltmp                =   ltmp << 10;
            tqrm                =   tqrm + ltmp;
            tqrs                =   tqrs - ltmp;
///////////////////////////////////////////////////////////////////////////////////////////////////////////    
            tqr		=	(int64)(((int64)(tqrm)*(int64)(15000)) >> 24);

            SclSetSlaveCycCmdTqrRef(&tqrs, m_obj->cur.prm.axis_sn);

            break;
        }
        default:
//--------------------------------------------------------------------------------------------------------
        {
            if (m_obj->pos.seq.prm.pov_mode == POS_CTL_POSCLD)
            {
                pcmd_seq	=	m_obj->pos.seq.dpcmd;
//--------------------------------------------------------------------------------------------------------
                if ((m_obj->pos.seq.prm.cfg_opt2.bit.ENCERRC == TRUE) && (m_obj->pos.seq.enc_err_cmp_msk_flag != TRUE))
                {
                    if (m_obj->cur.rsv.sts_flag.bit.CLR_ENC_ACC != TRUE)
                    {
                        enc_tmp                             =   m_obj->pos.seq.acc_mpfb_ec;
                        dpfb                                =   enc_tmp - m_obj->pos.seq.acc_mpfb_ec_lst;

                        m_obj->pos.seq.acc_mpfb_ec_lst      =   enc_tmp;
                    }
                    else
                    {
                        dpfb    =   0;
                    }
                }
                else
                {
                    KpiGetDeltaPosFb(&m_obj->pos.ctl, &m_obj->cur, &dpfb);
                }
//--------------------------------------------------------------------------------------------------------
                m_obj->pos.ffd.prm.mask_flag.bit.VCMD =	0;

                m_obj->pos.fit.pfPcmdFilt(&m_obj->pos.fit, &pcmd_seq, &pcmd_maf);

                m_obj->pos.fit.pfPcmdMafil(&m_obj->pos.fit, &pcmd_maf, &pcmd_fit);
//--------------------------------------------------------------------------------------------------------
                m_obj->pos.gear.pfPcmdElecGear(&m_obj->pos.gear, &pcmd_fit, &pcmdx);
//--------------------------------------------------------------------------------------------------------
                if (m_obj->pos.fit.prm.mask_flag.bit.FIR == TRUE)
                {
                    pcmd_ffd            =   pcmd_fit;
                }
                else
                {
                    pcmd_ffd            =   m_obj->pos.fit.sumx;
                }

                m_obj->pos.ffd.pfVelTqrFeedFwd(&m_obj->pos.ffd, &pcmd_ffd, &m_obj->pos.seq.vcmd_in, &spdr_ff, &tqr_pre);
//---------------------------------------------------------------------------------------------------------
                m_obj->pos.ctl.pfPosCloseLoopCtrl(&m_obj->pos.ctl, &pcmdx, &dpfb, &spdr_ff, &spdr);
				
				spd_ref					=	spdr;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            else if (m_obj->pos.seq.prm.pov_mode == PRE_CTL_POSCLD)
            {
                m_obj->prec.pre_cmd                 =   m_obj->pos.seq.pre_cmd_out;

                if (m_obj->prec.prm.mask_flag.bit.RMP == 0)
                {
                    m_obj->prec.pre_cmd_rmp         =   IQRmpFilter(m_obj->prec.pre_cmd, m_obj->prec.pre_cmd_rmp, m_obj->prec.prm.delt_rmp);
                }
                else
                {
                    m_obj->prec.pre_cmd_rmp         =   m_obj->prec.pre_cmd;
                }

                if (m_obj->prec.prm.mask_flag.bit.LPF == 0)
                {
                    m_obj->prec.pre_cmd_lpf         =   KENLpfilter1(m_obj->prec.pre_cmd_rmp, m_obj->prec.prm.klpf_pre_ref, m_obj->prec.pre_cmd_lpf);
                }
                else
                {
                    m_obj->prec.pre_cmd_lpf         =   m_obj->prec.pre_cmd_rmp;
                }

                KpiPreCloseLoopCtl(&m_obj->prec, &m_obj->prec.pre_cmd_lpf, &m_obj->cur.adc.pre_fb, &spdr);

                spd_ref                         =   (m_obj->pos.seq.prm.velr_dir ==  0) ? spdr : (-spdr);
                tqr_pre                         =   0;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            else
            {
                m_obj->pos.ffd.prm.mask_flag.bit.VCMD =	1;

            	m_obj->vel.vrf.pfVelRefFilt(&m_obj->vel.vrf, &m_obj->pos.seq.vcmd_in, &spdr);		
				
                m_obj->pos.ffd.pfVelTqrFeedFwd(&m_obj->pos.ffd, &pcmd_fit, &spdr, &spd_ref, &tqr_pre);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                if (m_obj->pos.seq.prm.cfg_opt3.bit.VCTLPLUSPRECTL != FALSE)
                {
                    switch (m_obj->pos.seq.pctl_cmp_state)
                    {
                        case    READY_SPCOCS:
                        {
                            m_obj->pos.seq.pctl_out              =   0;

                            if (m_obj->pos.seq.prm.cfg_opt3.bit.PRECTLEN != FALSE)
                            {
                                m_obj->pos.seq.pctl_cmp_state       =   INIT_SPCOCS;
                            }

                            break;
                        }
                        case    INIT_SPCOCS:
                        {
//-------------------------------------------------------------------------------------------------------
                            m_obj->pos.seq.pctl_out              =   0;

                            KpiInitPreLoopVar(&m_obj->prec, &m_obj->cur);
                            m_obj->pos.seq.pctl_cmp_state           =   PCTLOUT_SPCOCS;
//-------------------------------------------------------------------------------------------------------
                            break;
                        }
                        case    PCTLOUT_SPCOCS:
                        {
//-------------------------------------------------------------------------------------------------------
                            m_obj->prec.pre_cmd                 =   m_obj->pos.seq.prm.pre_cmd_set;

                            if (m_obj->prec.prm.mask_flag.bit.RMP == 0)
                            {
                                m_obj->prec.pre_cmd_rmp         =   IQRmpFilter(m_obj->prec.pre_cmd, m_obj->prec.pre_cmd_rmp, m_obj->prec.prm.delt_rmp);
                            }
                            else
                            {
                                m_obj->prec.pre_cmd_rmp         =   m_obj->prec.pre_cmd;
                            }

                            if (m_obj->prec.prm.mask_flag.bit.LPF == 0)
                            {
                                m_obj->prec.pre_cmd_lpf         =   KENLpfilter1(m_obj->prec.pre_cmd_rmp, m_obj->prec.prm.klpf_pre_ref, m_obj->prec.pre_cmd_lpf);
                            }
                            else
                            {
                                m_obj->prec.pre_cmd_lpf         =   m_obj->prec.pre_cmd_rmp;
                            }

                            KpiPreCloseLoopCtl(&m_obj->prec, &m_obj->prec.pre_cmd_lpf, &m_obj->cur.adc.pre_fb, &spdr);

                            m_obj->pos.seq.pctl_out             =   spdr;

                            if (m_obj->pos.seq.prm.cfg_opt3.bit.PRECTLEN != TRUE)
                            {
                                m_obj->pos.seq.pctl_cmp_state       =   CLEAR_SPCOCS;
                            }
//-------------------------------------------------------------------------------------------------------
                            break;
                        }
                        case    CLEAR_SPCOCS:
                        {
//-------------------------------------------------------------------------------------------------------
                            m_obj->pos.seq.pctl_out                 =   IQRmpFilter(0, m_obj->pos.seq.pctl_out, m_obj->pos.seq.prm.vpacc);


                            if (m_obj->pos.seq.pctl_out == 0)
                            {
                                m_obj->pos.seq.pctl_cmp_state       =   READY_SPCOCS;
                            }
//-------------------------------------------------------------------------------------------------------
                            break;
                        }
                        default:
                        {
                            m_obj->pos.seq.pctl_cmp_state           =   READY_SPCOCS;
                            break;
                        }
                    }

                    if (m_obj->pos.seq.prm.cfg_opt3.bit.PRECTLOUTDIR != FALSE)
                    {
                        spd_ref             =   spd_ref     -   m_obj->pos.seq.pctl_out;
                    }
                    else
                    {
                        spd_ref             =   spd_ref     +   m_obj->pos.seq.pctl_out;
                    }
                }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if (m_obj->vob.prm.mask_flag.bit.EN == TRUE)
            {
                KpiServoVelObserve(&m_obj->vob, &m_task->iq_ref, &m_obj->cur.rsv.dif_spd);
                if (m_obj->vob.prm.mask_flag.bit.SEL == 1)
                {
                    spd_fb          =   m_obj->vob.spd_est;
                }
                else if (m_obj->vob.prm.mask_flag.bit.OPENVCL == TRUE)
                {
                    spd_fb          =   0;
                }
                else
                {
                    spd_fb          =   m_obj->cur.rsv.mot_spd;
                }
            }
            else
            {
                spd_fb              =   m_obj->cur.rsv.mot_spd;
            }

            m_obj->vel.ctl.pfVelCloseLoopCtrl(&m_obj->vel.ctl, &spd_ref, &spd_fb, &tqr_pre, &tqr_x);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if ((m_obj->cur.prm.cfg_opt.bit.DACSLO == TRUE) && (m_obj->pos.seq.prm.pov_mode == VEL_CTL_POSCLD))
            {
                ltmp                =   IQSatLimit(m_obj->cur.adc.prm.vuv_ofst, 3000, -3000);
                ltmp                =   ltmp << 10;

                tqrs                =   tqr_x - ltmp;
                tqr_x               =   tqr_x + ltmp;

                SclSetSlaveCycCmdTqrRef(&tqrs, m_obj->cur.prm.axis_sn);
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            tqr		=	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);

            break;
        }
   }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	if (m_obj->cur.prm.mask_flag.bit.TQCP == FALSE)
	{
		iqr_tmp		=	tqr + (int32)(m_obj->pos.seq.iq_cmd);
	}
	else
	{
		iqr_tmp		=	tqr;
	}
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_obj->dob.prm.mask_flag.bit.DOBE == TRUE)
    {
        m_obj->dob.pfServoDistObserve(&m_obj->dob, &m_task->iqr_dob, &m_obj->cur.rsv.dif_spd, &m_obj->pos.ffd.spdr);
        iqr_tmp                 =   iqr_tmp - m_obj->dob.iq_td;
    }

    m_task->iqr_dob             =   IQSatLimit(iqr_tmp, 15000,-15000);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=    
    if (m_obj->dob.prm.mask_flag.bit.CFRE == TRUE)
	{
	  	ltmp								=	IQAbsCal(m_obj->pos.ffd.tqr >> 10);		
        if ((ltmp < 1) && (m_obj->dob.prm.mask_flag.bit.FIXFC == FALSE))
        {
            m_obj->dob.clbf_lpf_out         =   1;
        }
        else
        {
            ltmp								=	IQmpy(ltmp, m_obj->dob.prm.k_lpf_clbf, 15) + m_obj->dob.prm.clbf_rmp_step;
            m_obj->dob.clbf_lpf_out				=	IQSatLimit(ltmp, m_obj->dob.prm.clb_frc, 1);
        }
	}
	else
	{
        m_obj->dob.clbf_lpf_out				=	(m_obj->dob.prm.clbf_rmp_step > 0) ? m_obj->dob.prm.clbf_rmp_step : 1;
	}
	
	KpiServoFricAndGraForceComp(&m_obj->dob, &m_obj->pos.ffd.spdr, &iqr_nol);	
	
	if (m_obj->dob.prm.mask_flag.bit.NOLC == TRUE)
    {
    	iqr_tmp                     =   iqr_tmp + m_obj->dob.iqrg_cmp + m_obj->dob.clbf_rmp_out;
    }	
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_obj->pos.seq.prm.cfg_opt.bit.ILC == TRUE)
    {
        iqr_tmp                     =   iqr_tmp + m_obj->pos.seq.ilc_iqrc;
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_obj->cur.prm.mask_flag.bit.MCGC == TRUE)
    {
        ltmp                  =   (int64)(((int64)(tqr_pre)*(int64)(15000)) >> 24);

        m_obj->cur.iqr_tqc_est      =   ltmp + iqr_nol;

        if (m_obj->cur.prm.mask_flag.bit.LFTC == FALSE)
        {
            m_obj->cur.iqr_exp          =   m_obj->cur.iqr_tqc_est;
        }
        else
        {
            ltmp                        =   (m_task->iq_ref - m_obj->cur.iqr_exp);
            m_obj->cur.tqc_lpf_acc      =   m_obj->cur.tqc_lpf_acc + ltmp * (int32)(m_obj->cur.prm.k_lpf_mcgc);

            m_obj->cur.iqr_exp          =   (m_obj->cur.tqc_lpf_acc >> 15) + m_obj->cur.iqr_tqc_est;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
	m_obj->vel.trf.pfTqrFilt(&m_obj->vel.trf, &iqr_tmp, &iqr_fo);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_obj->pos.seq.iqr_abs_lim_flag ==  TRUE) && (m_obj->pos.seq.prm.cfg_opt.bit.ECQLIM == TRUE))
    {
        ltmp                            =   m_obj->pos.seq.prm.iqr_abs_lim;

        m_obj->pos.seq.iqr_lim_cnt++;
        if (m_obj->pos.seq.iqr_lim_cnt >= m_obj->pos.seq.prm.iqr_lim_delay_tim)
        {
            m_obj->pos.seq.iqr_abs_lim_flag     =   FALSE;
            m_obj->pos.seq.iqr_lim_cnt          =   0;
        }
    }
    else
    {
        ltmp                            =   15000;
    }

    m_task->iq_ref			=	IQSatLimit(iqr_fo,ltmp,-ltmp);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if ((m_obj->pos.seq.prm.cfg_opt2.bit.VIUFWKSAT == TRUE) && (m_obj->cur.prm.mask_flag.bit.FWK != TRUE) && \
            ((m_obj->pos.seq.prm.pov_mode == POS_CTL_POSCLD) || (m_obj->pos.seq.prm.pov_mode == VEL_CTL_POSCLD)))
    {
        // velocity loop integral variable relocation
        lltmp					=	(int64)(m_obj->cur.fwk.iqr_max_out) << 25;
        lltmp					=	lltmp / (int64)(15000);

        m_obj->vel.ctl.iu[1]	=	IQSatLimit(m_obj->vel.ctl.iu[1], lltmp, -lltmp);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiInitPosCloseLoopDrv(SERVO_TASK * m_task, SERVO_OBJ * m_obj)
{
  	int32	ltmp;

	m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
	m_obj->vel.pfRstVelCtlObj(&m_obj->vel);
	KpiRstPosCtlObj(&m_obj->pos, m_obj);
    m_obj->pos.seq.pfInitSeqCtlVar(&m_obj->pos.seq, m_obj, m_obj->cur.prm.axis_sn);
	m_obj->dob.pfInitDistObserverVar(&m_obj->dob);
    KpinitVelObserverVar(&m_obj->vob);

    KpiInitPreLoopVar(&m_obj->prec, &m_obj->cur);
    KpiInitMechHomeTqrLimit(&m_obj->mfj, m_obj);
//--------------------------------------------------------------------------------------------------------
    KpiInitIteratLearnCtlVar(&m_obj->ilc);

    KpiInitSysIdentifyVar(&m_obj->vel.idf, m_obj);
//--------------------------------------------------------------------------------------------------------
	m_obj->pos.seq.prm.sev_mode		=	STOP_VCTL_SERVO;
	m_task->iq_ref					=	0;
    m_task->iqr_dob                 =   0;
	
	ltmp	=	0;	
	SclSetSlaveCycCmdTqrRef(&ltmp, m_obj->cur.prm.axis_sn);   
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

}


//********************************************************************************************************
//*                                 Servo system auto-tunning task Routine
//*
//* Description: This function is used to do servo system auto-tunning prcedure
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none
//********************************************************************************************************
void	TpiCtlPrmAutoTunning(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    m_obj->cur.pfCurrCtlObj(&m_obj->cur, &m_task->id_ref, &m_task->iq_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiCtlPrmAutoTunningIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    if (m_obj->vel.atn.prm.cfg_flag.bit.AMODE == 0)
    {
        m_obj->vel.atn.pfNolPrmAutoTunning(&m_obj->vel.atn, m_obj, &m_task->pos_ref, &m_task->iq_ref);
    }
    else if (m_obj->vel.atn.prm.cfg_flag.bit.AMODE == 1)
    {
        if (m_obj->vel.atn.prm.cfg_flag.bit.JIDT == TRUE)
        {
            KpiVctlPrmAutoTunning(&m_obj->vel.atn, m_obj, &m_task->iq_ref);
        }
        else
        {
            if (m_obj->vel.atn.finish_flag == FALSE)
            {
                KpiVctlPrmAutoTunning(&m_obj->vel.atn, m_obj, &m_task->iq_ref);
            }
            else
            {
                KpiJmJrateIdentify(&m_obj->vel.atn, m_obj, &m_task->iq_ref);
            }
        }

    }
    else
    {
        KpiJmJrateIdentify(&m_obj->vel.atn, m_obj, &m_task->iq_ref);
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiInitCtlPrmAutoTunning(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
    m_obj->vel.pfRstVelCtlObj(&m_obj->vel);
    KpiRstPosCtlObj(&m_obj->pos, m_obj);

    m_obj->vel.atn.pfInitAutoTunningVar(&m_obj->vel.atn, m_obj);                            // can't put in RstPosCrlObj function

    m_obj->vel.vrf.prm.mask_flag.bit.RMP		=	0;
    m_task->iq_ref                              =	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}



//********************************************************************************************************
//*                              Servo system zero position capture task Routine
//*
//* Description: This function is used to do servo system zero position capture prcedure
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none
//********************************************************************************************************
void	TpiZeroPosCapture(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    m_obj->cur.pfCurrCtlObj(&m_obj->cur, &m_task->id_ref, &m_task->iq_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiZeroPosCaptureIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    int32	spd_ref, spd_fb;
    int32	tqr_pre, tqr_x, tqr;
    int32	iqr_fo;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    tqr_pre					=	0;

    KpiMechZeroPosCap(&m_obj->mfj, m_obj);

    m_obj->vel.vrf.pfVelRefFilt(&m_obj->vel.vrf,&m_obj->mfj.vel_cmd_out, &spd_ref);

    m_obj->cur.rsv.pfGetMechSpeedFb(&m_obj->cur.rsv, &spd_fb);

    m_obj->vel.ctl.pfVelCloseLoopCtrl(&m_obj->vel.ctl, &spd_ref, &spd_fb, &tqr_pre, &tqr_x);

    tqr		=	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);

    m_obj->vel.trf.pfTqrFilt(&m_obj->vel.trf, &tqr, &iqr_fo);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    m_task->iq_ref			=	IQSatLimit(iqr_fo, 15000, -15000);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void	TpiInitZeroPosCapture(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
    m_obj->vel.pfRstVelCtlObj(&m_obj->vel);

    KpiInitMechZeroPosCapVar(&m_obj->mfj);                
    HalEnableEncCapture(m_obj->cur.prm.axis_sn);

    m_obj->vel.vrf.prm.mask_flag.bit.RMP		=	0;
    m_task->iq_ref                              =	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//********************************************************************************************************
//*                       Servo system frequency response identification task Routine
//*
//* Description: This function is used to do servo system frequency response identification
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none
//********************************************************************************************************
void	TpiFreRepSysIdentify(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    m_obj->cur.pfCurrCtlObj(&m_obj->cur, &m_task->id_ref, &m_task->iq_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}



void	TpiFreRepSysIdentifyIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    KpiDoSysIdentifyIsr(&m_obj->vel.idf, m_obj, &m_task->id_ref, &m_task->iq_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


void	TpiInitFreRepSysIdentify(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    m_obj->cur.pfRstCurrCtlObj(&m_obj->cur);
    m_obj->vel.pfRstVelCtlObj(&m_obj->vel);

    KpiInitSysIdentifyVar(&m_obj->vel.idf, m_obj);

    m_obj->vel.vrf.prm.mask_flag.bit.RMP		=	0;
    m_task->iq_ref                              =	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}


//********************************************************************************************************
//*                       Servo system pre-fit control task Routine
//*
//* Description: This function is used to do servo system pre-fit control task
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none
//********************************************************************************************************
void    TpiPreFitCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    KpiCurrCtlObj(&m_obj->cur, &m_task->id_ref, &m_task->iq_ref);
}

void    TpiPreFitCloseLoopDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    int32	spdr_ff, spdr, spd_ref, spd_fb;
    int32	tqr_pre, tqr_x, tqr;
    int32	pcmd_seq, pcmdx, pcmd_maf, pcmd_fit, dpfb, pcmd_ffd;
    int32	iqr_tmp, iqr_fo;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    KpiPreFitSeqCtlIsr(&m_obj->prft, m_obj, m_task);

    switch (m_obj->prft.pvp_mode)
    {
        case	POS_CTL_PFITCLD:
        {
            pcmd_seq                 =  m_obj->pos.seq.dpcmd;
            KpiGetDeltaPosFb(&m_obj->pos.ctl, &m_obj->cur, &dpfb);
//--------------------------------------------------------------------------------------------------------
            m_obj->pos.ffd.prm.mask_flag.bit.VCMD =	0;

            KpiPcmdFilt(&m_obj->pos.fit, &pcmd_seq, &pcmd_maf);

            KpiPcmdMafil(&m_obj->pos.fit, &pcmd_maf, &pcmd_fit);
//--------------------------------------------------------------------------------------------------------
            KpiPcmdElecGear(&m_obj->pos.gear, &pcmd_fit, &pcmdx);
//--------------------------------------------------------------------------------------------------------
            if (m_obj->pos.fit.prm.mask_flag.bit.FIR == TRUE)
            {
                pcmd_ffd            =   pcmd_fit;
            }
            else
            {
                pcmd_ffd            =   m_obj->pos.fit.sumx;
            }

            KpiVelTqrFeedFwd(&m_obj->pos.ffd, &pcmd_ffd, &m_obj->pos.seq.vcmd_in, &spdr_ff, &tqr_pre);
//---------------------------------------------------------------------------------------------------------
            KpiPosCloseLoopCtrl(&m_obj->pos.ctl, &pcmdx, &dpfb, &spdr_ff, &spd_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            break;
        }
        case    VEL_CTL_PFITCLD:
        {
            m_obj->pos.ffd.prm.mask_flag.bit.VCMD =	1;

            KpiVelRefFilt(&m_obj->vel.vrf, &m_obj->pos.seq.vcmd_in, &spdr);

            KpiVelTqrFeedFwd(&m_obj->pos.ffd, &pcmd_fit, &spdr, &spd_ref, &tqr_pre);

            break;
        }
        case    PRE_CTL_PFITCLD:
        {
            m_obj->prec.pre_cmd             =   m_obj->prft.pre_cmd_in;
            if (m_obj->prec.prm.mask_flag.bit.RMP == 0)
            {
                m_obj->prec.pre_cmd_rmp         =   IQRmpFilter(m_obj->prec.pre_cmd, m_obj->prec.pre_cmd_rmp, m_obj->prec.prm.delt_rmp);
            }
            else
            {
                m_obj->prec.pre_cmd_rmp         =   m_obj->prec.pre_cmd;
            }

            if (m_obj->prec.prm.mask_flag.bit.LPF == 0)
            {
                m_obj->prec.pre_cmd_lpf         =   KENLpfilter1(m_obj->prec.pre_cmd_rmp, m_obj->prec.prm.klpf_pre_ref, m_obj->prec.pre_cmd_lpf);
            }
            else
            {
                m_obj->prec.pre_cmd_lpf         =   m_obj->prec.pre_cmd_rmp;
            }

            KpiPreCloseLoopCtl(&m_obj->prec, &m_obj->prec.pre_cmd_lpf, &m_obj->cur.adc.pre_fb, &spdr);

            spd_ref                         =   (m_obj->pos.seq.prm.velr_dir ==  0) ? spdr : (-spdr);
            tqr_pre                         =   0;

            break;
        }
        default:
        {
            m_obj->prft.pvp_mode            =   VEL_CTL_PFITCLD;
            spd_ref                         =   0;
            tqr_pre                         =   0;
            break;
        }
    }
 //=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    spd_fb                  =   m_obj->cur.rsv.mot_spd;

    KpiVelCloseLoopCtrl(&m_obj->vel.ctl, &spd_ref, &spd_fb, &tqr_pre, &tqr_x);
    tqr		=	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);

    iqr_tmp                 =   tqr;
    KpiTqrFilt(&m_obj->vel.trf, &iqr_tmp, &iqr_fo);
    m_task->iq_ref			=	IQSatLimit(iqr_fo,15000,-15000);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void    TpiInitPreFitCloseLoopDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    KpiRstCurrCtlObj(&m_obj->cur);
    KpiRstVelCtlObj(&m_obj->vel);
    KpiRstPosCtlObj(&m_obj->pos, m_obj);

    KpiInitPreLoopVar(&m_obj->prec, &m_obj->cur);
    KpiInitPreFitCtlVar(&m_obj->prft);
    KpiInitSeqCtlVar(&m_obj->pos.seq, m_obj, m_obj->cur.prm.axis_sn);

    m_task->iq_ref					=	0;
}


//********************************************************************************************************
//*                       sensorless pmsm control task Routine
//*
//* Description: This function is used to do sensorless control task
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none
//********************************************************************************************************
void    TpiSensLessPmsmDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    Uint16  phi_elec;
    int32   ltmp, ltmp2;
    int32   delt_elec;
    Uint32  lutmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    if (m_obj->pos.seq.seles_run_state == VCLD_RUN_SENLS)
    {
        if (m_obj->fob.vcld_sw_cnt < m_obj->fob.prm.pos_est_sw_tim)
        {
            m_obj->fob.vcld_sw_cnt++;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            ltmp                =   (Uint32)(m_obj->pos.seq.pos_elec_tmp) - (Uint32)(m_obj->fob.pos_elec_est);
            ltmp2               =   32768;

            if ((ltmp >= (-ltmp2)) && (ltmp <= ltmp2))
            {
                delt_elec       =   ltmp;
            }
            else if (ltmp > ltmp2)
            {
                delt_elec       =   ltmp - 65536;
            }
            else if (ltmp < (-ltmp2))
            {
                delt_elec       =   ltmp + 65536;
            }

            ltmp                =   (delt_elec * (int32)(m_obj->fob.prm.pos_est_sw_tim - m_obj->fob.vcld_sw_cnt)) / m_obj->fob.prm.pos_est_sw_tim;

            lutmp               =   (Uint32)(m_obj->fob.pos_elec_est) + ltmp;
            phi_elec            =   (lutmp & 0xffff);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        }
        else
        {
            phi_elec            =   m_obj->fob.pos_elec_est;
        }
    }
    else
    {
        phi_elec                                    =   m_obj->pos.seq.pos_elec_tmp;
        m_obj->fob.vcld_sw_cnt                      =   0;
    }

    m_obj->pos.seq.abs_pos_ofst                     =   phi_elec;
//=-=-=-=-=-=-=-=-=-=-=-=-=-==-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    KpiSenLesPmsmCurrCtlObj(&m_obj->cur, m_obj, &phi_elec, &m_task->id_ref, &m_task->iq_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void    TpiSensLessPmsmDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    int32   spd_fb, spd_ref, tqr_pre, tqr_x, tqr, iqr_fo;
    int64   lltmp;
    int32   ltmp;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    tqr_pre         =   0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    KpiSeqSensLessServoCtlIsr(&m_obj->pos.seq, m_obj, m_task);

    if (m_obj->pos.seq.seles_run_state == VCLD_RUN_SENLS)
    {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
        lltmp           =   ((int64)(m_obj->fob.spd_est) * (int64)(m_obj->pos.seq.cnt)) +\
                            ((int64)(m_obj->pos.seq.dpcmd_out) * ((int64)(m_obj->fob.prm.spd_est_sw_tim - m_obj->pos.seq.cnt)));
        lltmp           =   lltmp / (int64)(m_obj->fob.prm.spd_est_sw_tim);

        spd_fb          =   lltmp;

//      spd_fb          =   m_obj->fob.spd_est;
        spd_ref         =   m_obj->pos.seq.dpcmd_tmp;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
        ltmp                =   (int32)(m_obj->fob.prm.tqr_cp) << 10;
        if (spd_ref >= 0)
        {
            tqr_pre         =   ltmp;
        }
        else
        {
            tqr_pre         =   -ltmp;
        }
///////////////////////////////////////////////////////////////////////////////////////////////////////////
        KpiVelCloseLoopCtrl(&m_obj->vel.ctl, &spd_ref, &spd_fb, &tqr_pre, &tqr_x);
        tqr             =	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);

        KpiTqrFilt(&m_obj->vel.trf, &tqr, &iqr_fo);
        m_task->iq_ref			=	IQSatLimit(iqr_fo,15000,-15000);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    }
}


void    TpiInitSensLessPmsmDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    KpiRstCurrCtlObj(&m_obj->cur);
    KpiRstVelCtlObj(&m_obj->vel);
    KpiRstPosCtlObj(&m_obj->pos, m_obj);
    KpiInitRotorFluxEstVar(&m_obj->fob);

    KpiInitSeqCtlVar(&m_obj->pos.seq, m_obj, m_obj->cur.prm.axis_sn);

    m_task->iq_ref					=	0;
    m_task->id_ref					=	0;
}



//********************************************************************************************************
//*                       sensorless pmsm control task Routine
//*
//* Description: This function is used to do induction motors control task
//*
//* Arguments  : m_task     is a pointer to the servo system task manage object
//*				 m_obj		is a pointer to the servo object
//*
//*
//* Returns    : none
//********************************************************************************************************
void    TpiAsynAcMotorDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
//////////////////////////////////////////////////////////////////////////////////////////////////////////
    int16	ia, ib, ic;
    int16	id, iq;
    Uint16  da, db, dc;
    Uint16  phi_elec;
//-------------------------------------------------------------------------------------------------------
    switch(m_obj->cur.prm.im_ctl_mode)
    {
        case    VF_IM_ASYDCM:
        {
//--------------------------------------------------------------------------------------------------------
            m_obj->cur.adc.pfGetCurrFb(&m_obj->cur.adc, &ia, &ib, &ic);

            m_obj->cur.dqtr.pfMotorAbcToDq(&m_obj->cur.dqtr, &m_obj->pos.seq.pos_elec_tmp, &ia, &ib, &ic, &id, &iq);

            m_obj->cur.ctl.id		=	id;
            m_obj->cur.ctl.iq		=	iq;
//--------------------------------------------------------------------------------------------------------
            if (m_obj->cur.prm.mask_flag.bit.SVM == 0)
            {
                m_obj->cur.ovm.pfSpaceVectorPwm(&m_obj->cur.ovm, &m_obj->pos.seq.pos_elec_tmp, &m_task->ud_ref, &m_task->uq_ref);
            }
            else
//--------------------------------------------------------------------------------------------------------
            {
                KpiMotorDqToAbc(&m_obj->cur.dqtr, &m_obj->cur.ua, &m_obj->cur.ub, &m_obj->cur.uc, &m_task->ud_ref, &m_task->uq_ref);
                KpiVoltOverModulComp(&m_obj->cur.ovm, &m_obj->cur.ua, &m_obj->cur.ub, &m_obj->cur.uc);
                KpiSinPwm(&m_obj->cur.ovm);
            }
//--------------------------------------------------------------------------------------------------------
            if (m_obj->cur.prm.mask_flag.bit.DTCP == 0)
            {
                KpiDeadZoneDelayComp(&m_obj->cur.dtcp, &m_obj->cur.dqtr, &m_obj->cur.ovm, &m_obj->cur.ctl, &m_obj->cur.adc, &da, &db, &dc);
                m_obj->cur.drv.pfSetIgbtPwmDuty(&m_obj->cur.drv, &da, &db, &dc, m_obj->cur.prm.axis_sn);
            }
            else
            {
                m_obj->cur.drv.pfSetIgbtPwmDuty(&m_obj->cur.drv, &m_obj->cur.ovm.da, &m_obj->cur.ovm.db, &m_obj->cur.ovm.dc, m_obj->cur.prm.axis_sn);
            }
//--------------------------------------------------------------------------------------------------------
            break;
        }
        case    FVC_IM_ASYDCM:
        {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if (m_obj->pos.seq.seles_run_state == VCLD_RUN_SENLS)
            {
                phi_elec            =   m_obj->imfob.pos_elec_est;
            }
            else
            {
                phi_elec            =   m_obj->pos.seq.pos_elec_tmp;
            }

            m_obj->pos.seq.abs_pos_ofst                     =   phi_elec;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            KpiSenLesAsynMotCurrCtlObj(&m_obj->cur, m_obj, &phi_elec, &m_task->id_ref, &m_task->iq_ref);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            break;
        }
        case    SVC_IM_ASYDCM:
        {
            if (m_obj->pos.seq.abs_spd >= m_obj->pos.seq.prm.tqr_lim_sw_spd_ulim)
            {
                phi_elec                =   m_obj->imfob.pos_elec_est;
            }
            else
            {
                phi_elec                =   m_obj->pos.seq.pos_elec_tmp;
            }

            m_obj->pos.seq.abs_pos_ofst         =   phi_elec;

            KpiSenLesAsynMotCurrCtlObj(&m_obj->cur, m_obj, &phi_elec, &m_task->id_ref, &m_task->iq_ref);
            break;
        }
        default:
        {
            break;
        }
    }
}

void    TpiAsynAcMotorDrvIsr2(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
    int32   ltmp, ltmp2, velr_out, spd_ref, spd_fb;
    Uint32  ultmp;
    int16   volt_out, dvramp_cp, volt_cp;
    int32   vel_cp, delt_rmp, tqr_pre, tqr_x, tqr, iqr_fo;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    volt_out            =   0;
    vel_cp              =   0;
    dvramp_cp           =   0;
    volt_cp             =   0;
    tqr_pre					=	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    KpiSeqAsynMotCtlIsr(&m_obj->pos.seq, m_obj, m_task);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    switch(m_obj->cur.prm.im_ctl_mode)
    {
        case    VF_IM_ASYDCM:
        {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            ltmp                            =   (int32)(m_obj->cur.ctl.id) * (int32)(m_obj->cur.ctl.id) + \
                                                (int32)(m_obj->cur.ctl.iq) * (int32)(m_obj->cur.ctl.iq);
            ltmp2                           =	(16383 << 16);
            ultmp                           =	IQSatLimit(ltmp, ltmp2, 0);
            ltmp                            =	IQSqrtCal(ultmp);

            m_obj->cur.iact_vf              =   IQSatLimit(ltmp, 25000, 0);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            if (m_obj->cur.prm.cfg_opt.bit.VFFREC == TRUE)
            {
                KpiDoImVfFreComp(&m_obj->imcps, &m_obj->cur.iact_vf, &dvramp_cp, &vel_cp);

                ltmp                        =   ((int64)(dvramp_cp) * (int64)(m_obj->vel.vrf.prm.delt_rmp)) / (int64)(m_obj->imcps.prm.fo_ulim);
                ltmp2                       =   m_obj->vel.vrf.prm.delt_rmp - ltmp;
                delt_rmp                    =   IQSatLimit(ltmp2, m_obj->vel.vrf.prm.delt_rmp, 0);

                m_obj->pos.seq.vcmd_out     =   IQRmpFilter(m_obj->pos.seq.vcmd_in, m_obj->pos.seq.vcmd_out, delt_rmp);
            }
            else
            {
                m_obj->pos.seq.vcmd_out     =   m_obj->pos.seq.vcmd_in;
            }

            if (m_obj->cur.prm.cfg_opt.bit.VFVOLC == TRUE)
            {
                KpiDoImVfVoltComp(&m_obj->imcps, &m_obj->cur.iact_vf, &volt_cp);
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            KpiVelRefFilt(&m_obj->vel.vrf, &m_obj->pos.seq.vcmd_out, &m_obj->pos.seq.dpcmd_tmp);

            ltmp                            =   IQAbsCal(m_obj->pos.seq.dpcmd_tmp) - vel_cp;
            if (ltmp >= 0)
            {
                if (m_obj->pos.seq.dpcmd_tmp >= 0)
                {
                    velr_out                =   ltmp;
                }
                else
                {
                    velr_out                =   -ltmp;
                }
            }
            else
            {
                velr_out                    =   0;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            ltmp                            =   ((int64)(velr_out) * (int64)(m_obj->pos.seq.prm.kspd_to_dphie)) >> 24;
            m_obj->pos.seq.acc_dpcmd        =   m_obj->pos.seq.acc_dpcmd + ltmp;
            m_obj->pos.seq.pos_elec_tmp     =   ((Uint64)(m_obj->pos.seq.acc_dpcmd) >> 8) & 0x000ffff;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            ltmp                            =   ((int64)(velr_out) * (int64)(m_obj->pos.seq.prm.kspd_to_elec_hz)) >> 24;
            m_obj->cur.fre_out              =   IQAbsCal(ltmp);

            KpiFreToVoltTransImVf(&m_obj->cur, &m_obj->cur.fre_out, &volt_out);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            ltmp                            =    volt_out - volt_cp;
            if (ltmp < 0)
            {
                ltmp                        =   0;
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            m_task->uq_ref                  =   (velr_out > 0) ? ltmp : -ltmp;

            m_task->ud_ref                  =   0;

            break;
        }
        case    FVC_IM_ASYDCM:
        {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            KpiVelRefFilt(&m_obj->vel.vrf, &m_obj->pos.seq.vcmd_in, &m_obj->pos.seq.dpcmd_tmp);

            m_obj->pos.seq.abs_spd          =   IQAbsCal(m_obj->pos.seq.dpcmd_tmp);

            ltmp                            =   ((int64)(m_obj->pos.seq.dpcmd_tmp) * (int64)(m_obj->pos.seq.prm.kspd_to_dphie)) >> 24;
            m_obj->pos.seq.acc_dpcmd        =   m_obj->pos.seq.acc_dpcmd + ltmp;

            m_obj->pos.seq.pos_elec_tmp     =   ((Uint64)(m_obj->pos.seq.acc_dpcmd) >> 8) & 0x000ffff;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            switch (m_obj->pos.seq.seles_run_state)
            {
                case    INIT_FIXED_SENLS:
                {
                    m_task->iq_ref                      =	0;
                    m_task->id_ref                      =   m_obj->pos.apio.prm.mipa_curr_cmd;
                    m_obj->pos.seq.seles_run_state      =   OPEN_START_SENLS;

                    break;
                }
                case    OPEN_START_SENLS:
                {
                    m_task->iq_ref                      =	0;
                    m_task->id_ref                      =   m_obj->pos.apio.prm.mipa_curr_cmd;

                    if (m_obj->pos.seq.abs_spd >= m_obj->pos.seq.prm.tqr_lim_sw_spd_ulim)
                    {
                        m_obj->vel.ctl.iu[0]                =   0;
                        m_obj->vel.ctl.iu[1]                =   0;
                        m_obj->pos.seq.seles_run_state      =   VCLD_RUN_SENLS;
                    }

                    break;
                }
                case    VCLD_RUN_SENLS:
                {
                    spd_ref                 =   m_obj->pos.seq.dpcmd_tmp;
                    spd_fb                  =   m_obj->imfob.spd_est;
///////////////////////////////////////////////////////////////////////////////////////////////////////////
                    ltmp                    =   (int32)(m_obj->fob.prm.tqr_cp) << 10;
                    if (spd_ref >= 0)
                    {
                        tqr_pre         =   ltmp;
                    }
                    else
                    {
                        tqr_pre         =   -ltmp;
                    }
///////////////////////////////////////////////////////////////////////////////////////////////////////////
                    KpiVelCloseLoopCtrl(&m_obj->vel.ctl, &spd_ref, &spd_fb, &tqr_pre, &tqr_x);

                    tqr		=	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);

                    KpiTqrFilt(&m_obj->vel.trf, &tqr, &iqr_fo);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                    m_task->iq_ref			=	IQSatLimit(iqr_fo, 15000, -15000);
                    m_task->id_ref          =   m_obj->pos.seq.prm.flux_id_cmd;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                    if (m_obj->pos.seq.abs_spd <= m_obj->pos.seq.prm.tqr_lim_sw_spd_llim)
                    {
                        m_obj->pos.seq.pos_elec_tmp                 =   m_obj->imfob.pos_elec_est;
                        m_obj->pos.seq.acc_dpcmd                    =   (Uint32)(m_obj->pos.seq.pos_elec_tmp) << 8;
                        m_obj->pos.seq.seles_run_state              =   OPEN_START_SENLS;
                    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
                    break;
                }
                default:
                {
                    m_obj->pos.seq.seles_run_state  =   INIT_FIXED_SENLS;
                    break;
                }
            }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            break;
        }
        case    SVC_IM_ASYDCM:
        {
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            KpiVelRefFilt(&m_obj->vel.vrf, &m_obj->pos.seq.vcmd_in, &m_obj->pos.seq.dpcmd_tmp);

            m_obj->pos.seq.abs_spd          =   IQAbsCal(m_obj->pos.seq.dpcmd_tmp);

            ltmp                            =   ((int64)(m_obj->pos.seq.dpcmd_tmp) * (int64)(m_obj->pos.seq.prm.kspd_to_dphie)) >> 24;
            m_obj->pos.seq.acc_dpcmd        =   m_obj->pos.seq.acc_dpcmd + ltmp;

            m_obj->pos.seq.pos_elec_tmp     =   ((Uint64)(m_obj->pos.seq.acc_dpcmd) >> 8) & 0x000ffff;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            spd_ref             =   m_obj->pos.seq.dpcmd_tmp;

            if (m_obj->cur.prm.cfg_opt.bit.IMVFBSEL == TRUE)
            {              
                if (m_obj->pos.seq.abs_spd >= m_obj->pos.seq.prm.tqr_lim_sw_spd_ulim)
                {
                    spd_fb          =   m_obj->imfob.spd_est;
                }
                else
                {
                    spd_fb          =   spd_ref;
                }
            }
            else
            {
                spd_fb          =   m_obj->cur.rsv.mot_spd;
            }

            KpiVelCloseLoopCtrl(&m_obj->vel.ctl, &spd_ref, &spd_fb, &tqr_pre, &tqr_x);

            tqr		=	(int64)(((int64)(tqr_x)*(int64)(15000)) >> 24);

            KpiTqrFilt(&m_obj->vel.trf, &tqr, &iqr_fo);
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            m_task->iq_ref			=	IQSatLimit(iqr_fo, 15000, -15000);
            m_task->id_ref          =   m_obj->pos.seq.prm.flux_id_cmd;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
            break;
        }
        default:
        {
            break;
        }
    }
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}

void    TpiInitiAsynAcMotorDrv(SERVO_TASK *m_task, SERVO_OBJ * m_obj)
{
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    KpiRstCurrCtlObj(&m_obj->cur);
    KpiRstVelCtlObj(&m_obj->vel);
    KpiRstPosCtlObj(&m_obj->pos, m_obj);

    KpiInitImVfCurrPeakSupVar(&m_obj->imcps);
    KpiInitImRotorFluxEstVar(&m_obj->imfob);

    KpiInitSeqCtlVar(&m_obj->pos.seq, m_obj, m_obj->cur.prm.axis_sn);

    m_task->iq_ref					=	0;
    m_task->id_ref					=	0;
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
}





////////////////////////////////////////////// no more //////////////////////////////////////////////////
