#include "aux_jrate_offline.h"
#include "app_servo_object.h"
#include "app_servo_schedule.h"
#include "std_vfloat.h"
#include "std_filter.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

int16_t jrate_module_init(struct jrate_offline *m_jrate,void *m_obj,int16_t m_axis)
{
//variables declare----------------------------------------------------------------------
	int32_t sx,kx;
	int32_t sy,ky;
	int32_t ltemp;
	servo_object_t *p_obj = (servo_object_t *)m_obj;

//parameters-----------------------------------------------------------------------------
    //get default parameters
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:please add read controller parameters from external memory
		sev_param_read32(OBJ_MEM_201A_01_ADDR, (uint32_t *)&m_jrate->param.ramp_tf,  m_axis);
		sev_param_read32(OBJ_MEM_201A_02_ADDR, (uint32_t *)&m_jrate->param.delay,  m_axis);
		sev_param_read32(OBJ_MEM_201A_03_ADDR, (uint32_t *)&m_jrate->param.mjrate,  m_axis);

    }
    else
    {
		m_jrate->param.mjrate = 100;
		
		m_jrate->param.ramp_tf = 100;
		m_jrate->param.delay  = 1000;
    }

//calculate------------------------------------------------------------------------------
	m_jrate->param.ramp_delta = std_pcalrampdelta((m_jrate->param.ramp_tf),\
													(p_obj->vel.ctrl.param.TS * 100),\
													Q24(1));
	// kv ki set
	m_jrate->param.mkv = p_obj->vel.ctrl.param.kv;	//kv set from control loop
	m_jrate->param.mki = p_obj->vel.ctrl.param.ki;	//ki set from control loop

	//klpf calculate
	ltemp = p_obj->cur.lpf.param.tfd; //us
	m_jrate->param.mklpf = std_pcalklpf1gain((ltemp * 10),p_obj->vel.ctrl.param.TS,0x00);

	//1/J * 2^24--->mkj
	sx = 10;
	kx = std_pcalkxmulx(p_obj->cur.mot.Imax,p_obj->cur.mot.Kti,p_obj->vel.ctrl.param.TS, &sx);
    kx = std_pcalkxgain(kx, 6000000, 628318, &sx,-24);
	sy = 0;
	ky = std_pcalkxmulx(m_jrate->param.mjrate,p_obj->cur.mot.Nos,p_obj->cur.mot.Jm,&sy);
	m_jrate->param.mkj = std_pcalkxdivx(kx,sx,ky,sy,24);

	//TEST:mkk

	sx = 10;
	kx = std_pcalkxmulx(p_obj->cur.mot.Imax,p_obj->cur.mot.Kti,p_obj->vel.ctrl.param.TS, &sx);
	kx = std_pcalkxmulx(kx,1,60000, &sx);
	sy = 0;
	ky = std_pcalkxmulx(6283,p_obj->cur.mot.Nos,1,&sy);
	m_jrate->param.mkk = std_pcalkxdivx(kx,sx,ky,sy,24);

	
//zero clearing--------------------------------------------------------------------------
	m_jrate->mtrf       = 0;
	m_jrate->mvref      = 0;
	m_jrate->mvfb       = 0;
	m_jrate->mvfbwrk[0] = 0;
	m_jrate->mvfbwrk[1] = 0;
	m_jrate->mverr      = 0;
	m_jrate->mverrkp    = 0;
	m_jrate->mverrki    = 0;
	m_jrate->mvkiwrk[0] = 0;
	m_jrate->mvkiwrk[1] = 0;
	m_jrate->msum1      = 0;
	m_jrate->msum2      = 0;
	m_jrate->sum1       = 0;
	m_jrate->sum2       = 0;
	m_jrate->ramp_out   = 0;
	m_jrate->delay_cnt  = 0;
	m_jrate->spd_ref    = 0;


//function pointer initialization--------------------------------------------------------
	m_jrate->func.fp_jrate_module_init = jrate_module_init;
	m_jrate->func.fp_jrate_var_reset   = jrate_var_reset;
	m_jrate->func.fp_jrate_offline_cal = jrate_offline_cal;

	return SERVO_OK;
}

int16_t jrate_var_reset(struct jrate_offline *m_jrate)
{

//zero clearing--------------------------------------------------------------------------
	m_jrate->mtrf       = 0;
	m_jrate->mvref      = 0;
	m_jrate->mvfb       = 0;
	m_jrate->mvfbwrk[0] = 0;
	m_jrate->mvfbwrk[1] = 0;
	m_jrate->mverr      = 0;
	m_jrate->mverrkp    = 0;
	m_jrate->mverrki    = 0;
	m_jrate->mvkiwrk[0] = 0;
	m_jrate->mvkiwrk[1] = 0;
	m_jrate->msum1      = 0;
	m_jrate->msum2      = 0;
	m_jrate->sum1       = 0;
	m_jrate->sum2       = 0;
	m_jrate->j0         = 0;
	m_jrate->j1         = 0;
	m_jrate->j2         = 0;
	m_jrate->jrate      = 0;
	m_jrate->delay_cnt  = 0;

	m_jrate->sum3       = 0;
	m_jrate->sum4       = 0;



	return SERVO_OK;
}

static void jrate_modelcal(struct jrate_offline *m_jrate , int32_t m_vref)
{
	int32_t ltemp;
	//velocity calculate 
	m_jrate->mvfb = std_integral(m_jrate->mtrf, m_jrate->param.mkj,m_jrate->mvfbwrk);
	
	//erro
	m_jrate->mverr = m_vref - m_jrate->mvfb;
	
	//kp calculate
	m_jrate->mverrkp = std_mulgain(m_jrate->mverr,m_jrate->param.mkv);
	
	//ki
	m_jrate->mverrki = std_integral(m_jrate->mverr, m_jrate->param.mki,m_jrate->mvkiwrk);

	//trq output
	ltemp = m_jrate->mverrkp  + m_jrate->mverrki;

	//lpf
	m_jrate->mtrf = std_lowpass_filter1(ltemp,m_jrate->param.mklpf,m_jrate->mtrf);

}


static void jrate_sumtrq(struct jrate_offline *m_jrate , int32_t m_tref)
{

	if(m_jrate->jrate_start == JRATE_CW_START)
	{
		m_jrate->sum1  += m_tref;
		m_jrate->msum1 += m_jrate->mtrf;

		m_jrate->sum3 += m_tref;
	
		//125 * Q24
		if((QABS(m_jrate->sum1) > 0x7d000000) || \
			(QABS(m_jrate->msum1) > 0x7d000000))
		{
			m_jrate->sum1  = (m_jrate->sum1 >> 1);
			m_jrate->msum1 = (m_jrate->msum1 >> 1); 
		}
	}
	else if(m_jrate->jrate_start == JRATE_CCW_START)
	{
		m_jrate->sum2  += m_tref;
		m_jrate->msum2 += m_jrate->mtrf;

		m_jrate->sum4 += m_tref;
	
		//125 * Q24
		if((QABS(m_jrate->sum2) > 0x7d000000) || \
			(QABS(m_jrate->msum2) > 0x7d000000))
		{
			m_jrate->sum2  = (m_jrate->sum2 >> 1);
			m_jrate->msum2 = (m_jrate->msum2 >> 1); 
		}
	}

}

static void jrate_estimate(struct jrate_offline *m_jrate,int32_t m_vref)
{
	int32_t wk1;
	if(m_jrate->jrate_start == JRATE_SUM_END)
	{
		
		if(m_jrate->msum1 != 0)
		{
			m_jrate->j0 = ((int64_t)m_jrate->sum1*100)/ m_jrate->msum1;
		}
		if(m_jrate->msum2 != 0)
		{
			m_jrate->j2 = ((int64_t)m_jrate->sum2*100)/ m_jrate->msum2;
		}

	}

	if(m_jrate->jrate_start == JRATE_EX_END)
	{
		wk1 = (m_jrate->j0 + m_jrate->j2) >> 1;
		
		m_jrate->jrate = (wk1 - 100);

		m_jrate->j1 = ((m_jrate->sum3 - m_jrate->sum4) * 2)/m_vref;
		m_jrate->j1 = std_mulgain(m_jrate->j1, m_jrate->param.mkk);
		

	}

}

static void jrate_offline_status(struct jrate_offline *m_jrate ,void *m_task,void *m_obj,int32_t spd_ref)
{
	(void)m_jrate;
	servo_object_t *p_obj  = (servo_object_t *)m_obj;
	servo_task_t   *p_task = (servo_task_t   *)m_task;

	switch (p_obj->jrat.jrate_start) 
	{
		case JRATE_INITIAL:
			p_obj->jrat.spd_ref = 0;
			m_jrate->param.ramp_delta = std_pcalrampdelta((m_jrate->param.ramp_tf),\
															(p_obj->vel.ctrl.param.TS * 100),\
															Q24(1));
		break;
		case JRATE_CW_START:
			if(!p_obj->jrat.first_in)
			{
				p_obj->jrat.spd_ref = -p_task->jrate_ref;
				p_obj->jrat.first_in = 1;
			}
			
			if(p_obj->jrat.spd_ref == spd_ref)
			{
				//p_obj->jrat.jrate_start = JRATE_CW_STOP;
				//p_obj->jrat.delay_cnt++;
				//if(p_obj->jrat.delay_cnt > (p_obj->jrat.param.delay - 1000))
				{
					//if(p_obj->jrat.spd_ref > 0)
					//{
					//	p_obj->jrat.jrate_start = JRATE_CW_STOP;
					//	p_obj->jrat.delay_cnt = 0;
					//	p_obj->jrat.first_in  = 0;
					//	return;
					//}

					//p_obj->jrat.spd_ref = p_task->jrate_ref;
					p_obj->jrat.spd_ref = 0;
                    p_obj->jrat.first_in  = 0;
					p_obj->jrat.jrate_start = JRATE_CW_STOP;
					p_obj->jrat.delay_cnt = 0;
					
				}
			}
		break;

		case JRATE_CW_STOP:
			
			p_obj->jrat.spd_ref = 0;

			if(p_obj->jrat.spd_ref == spd_ref)
			{
				p_obj->jrat.delay_cnt++;
				if(p_obj->jrat.delay_cnt > p_obj->jrat.param.delay)
				{
					p_obj->jrat.jrate_start = JRATE_CCW_START;
					p_obj->jrat.delay_cnt = 0;
					m_jrate->param.ramp_delta = std_pcalrampdelta((m_jrate->param.ramp_tf),\
													(p_obj->vel.ctrl.param.TS *100),\
													Q24(1));
				}
			}
		
		break;

		case JRATE_CCW_START:
			if(!p_obj->jrat.first_in)
			{
				p_obj->jrat.spd_ref = p_task->jrate_ref;
				p_obj->jrat.first_in = 1;
			}
			
			if(p_obj->jrat.spd_ref == spd_ref)
			{
				//p_obj->jrat.jrate_start = JRATE_CW_STOP;
				//p_obj->jrat.delay_cnt++;
				//if(p_obj->jrat.delay_cnt > (p_obj->jrat.param.delay - 1000))
				{
					//if(p_obj->jrat.spd_ref > 0)
					//{
					//	p_obj->jrat.jrate_start = JRATE_CCW_STOP;
					//	p_obj->jrat.delay_cnt = 0;
					//	p_obj->jrat.first_in  = 0;
					//	return;
					//}

					//p_obj->jrat.spd_ref = (p_task->jrate_ref >> 1);
					p_obj->jrat.spd_ref = 0;
                    p_obj->jrat.first_in  = 0;
					p_obj->jrat.jrate_start = JRATE_CCW_STOP;
					p_obj->jrat.delay_cnt = 0;
					
				}
			}
		break;

		case JRATE_CCW_STOP:
			p_obj->jrat.spd_ref = 0;
			if(p_obj->jrat.spd_ref == spd_ref)
			{
				p_obj->jrat.jrate_start = JRATE_SUM_END;
			}
		break;

		case JRATE_SUM_END:
			p_obj->jrat.spd_ref = 0;
			if(p_obj->jrat.j2 != 0)
			{
				p_obj->jrat.jrate_start = JRATE_EX_END;
			}	
		break;
		case JRATE_EX_END:
		default:
			p_obj->jrat.spd_ref = 0;
            if(m_jrate->jrate != 0 && 
                p_obj->cur.mot.Jrat != m_jrate->jrate)
            {
                p_obj->cur.mot.Jrat = m_jrate->jrate;
            }

		break;
	}

}

int16_t jrate_offline_cal(struct jrate_offline *m_jrate,void *m_task,void *m_obj,int32_t *m_trq)
{

    int32_t spd_ref , spd_fb;
	servo_object_t *p_obj  = (servo_object_t *)m_obj;
	servo_task_t   *p_task = (servo_task_t   *)m_task;

	//Just ramp
    p_obj->jrat.ramp_out = std_ramp_filter(p_obj->jrat.spd_ref,p_obj->jrat.ramp_out,p_obj->jrat.param.ramp_delta);
	spd_ref = p_obj->jrat.ramp_out;

	//Get motor speed
    p_obj->cur.rsv.func.fp_enc_mechspd_feedback(&p_obj->cur.rsv,&spd_fb);

	//speed close
    p_obj->vel.ctrl.func.fp_vel_close_loop(&p_obj->vel.ctrl,&spd_ref,&spd_fb,NULL,m_trq);
	
	//Theoretical model calculation
	jrate_modelcal(m_jrate,p_obj->vel.ctrl.spd_ref);
	
	//torque sum-->Angular momentum
	jrate_sumtrq(m_jrate,p_obj->vel.ctrl.tqr);
	
	//J rate estimate
	jrate_estimate(m_jrate,p_task->jrate_ref);
	
	//estimate fsm
	jrate_offline_status(m_jrate,m_task,m_obj,spd_ref);


	return SERVO_OK;
}


