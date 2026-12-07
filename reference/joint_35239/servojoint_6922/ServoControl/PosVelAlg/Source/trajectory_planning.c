#include "trajectory_planning.h"
#include "std_float.h"
#include "math.h"
#include "app_servo_driver.h"
#include "std_vfloat.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

int16_t traj_trapezoidal_module_init(struct traj_trapezoidal *m_trape,int16_t m_axis)
{

//parameters-----------------------------------------------------------------------------
	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
	{

	}
	else
	{
		m_trape->param.Ts   = 0.0000625f;	//62.5us
		m_trape->param.Vmax = 2.0f;			//2r/s
		m_trape->param.Acc  = 0.5f;			//0.5r/s^2
		m_trape->param.Dec  = 0.5f;			//0.5r/s^2
	}

//variables------------------------------------------------------------------------------

	m_trape->var.finish = SERVO_TRUE;
	m_trape->var.update = SERVO_FALSE;
	
	m_trape->var.Ta = 0.0f;
	m_trape->var.Tv = 0.0f;
	m_trape->var.Td = 0.0f;
	m_trape->var.Tf = 0.0f;
	m_trape->var.T  = 0.0f;


	m_trape->var.Accr = 0.0f;
	m_trape->var.Decr = 0.0f;
	m_trape->var.Velr = 0.0f;

	m_trape->var.pos_acc = 0.0f;
	m_trape->var.pos_out = 0.0f;
	m_trape->var.vel_out = 0.0f;
	m_trape->var.trq_out = 0.0f;
//functions------------------------------------------------------------------------------

	m_trape->func.fp_traj_trapezoidal_module_init = traj_trapezoidal_module_init;
	m_trape->func.fp_traj_trapezoidal_var_reset   = traj_trapezoidal_var_reset;
	m_trape->func.fp_traj_trapezoidal_plan        = traj_trapezoidal_plan;
	m_trape->func.fp_traj_trapezoidal_calculate   = traj_trapezoidal_calculate;

	return SERVO_OK;
}


int16_t traj_trapezoidal_var_reset(struct traj_trapezoidal *m_trape)
{

//variables------------------------------------------------------------------------------

	m_trape->var.finish = SERVO_TRUE;
	m_trape->var.update = SERVO_FALSE;
	
	m_trape->var.Ta = 0.0f;
	m_trape->var.Tv = 0.0f;
	m_trape->var.Td = 0.0f;
	m_trape->var.Tf = 0.0f;
	m_trape->var.T  = 0.0f;


	m_trape->var.Accr = 0.0f;
	m_trape->var.Decr = 0.0f;
	m_trape->var.Velr = 0.0f;

	m_trape->var.pos_acc = 0.0f;
	m_trape->var.pos_out = 0.0f;
	m_trape->var.vel_out = 0.0f;
	m_trape->var.trq_out = 0.0f;

	return SERVO_OK;
}

int16_t traj_trapezoidal_plan(struct traj_trapezoidal *m_trape,
                                double *m_pos,double *m_posi,double *m_veli,\
                                double *m_vmax,double *m_acc,double *m_dec)
{
	double delta_pos;
	double stop_dist;
	double dxstop;
	double sign;
	double dxmin;
	double veli;
	double posi;

	//set parameters
	m_trape->param.Vmax = *m_vmax;
	m_trape->param.Acc  = *m_acc;
	m_trape->param.Dec  = *m_dec;

	//get initial 
	veli = *m_veli;
	posi = *m_posi;

	//get the distance to travel
	delta_pos = *m_pos - posi;//m_trape->var.pos_out;

	//DONE:add the Special case protection
	if(ABSF(delta_pos) < 0.0000001)
	{
        if (ABSF(veli) < 0000001)
        {
            //already stop
            m_trape->var.Ta = 0;
            m_trape->var.Tv = 0;
            m_trape->var.Td = 0;
            m_trape->var.Tf = 0;
            m_trape->var.pos_intial = posi;
            m_trape->var.vel_intial = 0;
            m_trape->var.pos_goal   = posi;
            m_trape->var.finish = SERVO_TRUE;
            return SERVO_OK;
        }
        else
        {
            //stop planning
            double stop_time = fabs(veli) / (*m_dec);
            double stop_dist = 0.5 * veli * stop_time; 

            m_trape->var.Ta = 0;
            m_trape->var.Tv = 0;
            m_trape->var.Td = stop_time;
            m_trape->var.Tf = stop_time;

            m_trape->var.Accr = 0;
            m_trape->var.Decr = -SIGNF(veli) * (*m_dec);
            m_trape->var.Velr = 0;

            m_trape->var.pos_intial = posi;
            m_trape->var.vel_intial = veli;
            m_trape->var.pos_goal   = posi + stop_dist; //actually stop position

            m_trape->var.T = 0;
            m_trape->var.finish = SERVO_FALSE;
            return SERVO_OK;
        }

	}


	//get the stop distance
	stop_dist = veli * veli / (2.0f * (*m_dec));

	//get the direction
	dxstop = SIGNF(veli) * stop_dist;
	sign = SIGNF((delta_pos - dxstop));

	m_trape->var.Accr = sign * m_trape->param.Acc;
	m_trape->var.Decr = -sign * m_trape->param.Dec;
	m_trape->var.Velr = sign * m_trape->param.Vmax;

	//double deceleration
	if((sign*veli) > (sign * m_trape->var.Velr))
	{
		m_trape->var.Accr = -sign * m_trape->param.Acc;
	}

	//get time
	m_trape->var.Ta = (m_trape->var.Velr - veli) / m_trape->var.Accr;
	m_trape->var.Td = -m_trape->var.Velr / m_trape->var.Decr;

	dxmin = 0.5f*m_trape->var.Ta*(m_trape->var.Velr + veli) +\
			0.5f*m_trape->var.Td*m_trape->var.Velr;

	if((sign*delta_pos) < (sign*dxmin))
	{

		float tmp = (m_trape->var.Decr * veli *veli +\
					2.0f *m_trape->var.Accr * m_trape->var.Decr * delta_pos)/\
					(m_trape->var.Decr - m_trape->var.Accr);
		//get the max vel
		m_trape->var.Velr = sign * std_sqrtf(MAXF(tmp ,0.0f));
		tmp = (m_trape->var.Velr - veli) / m_trape->var.Accr;
		m_trape->var.Ta   = MAXF(0.0f,tmp);
		tmp = -(m_trape->var.Velr) / m_trape->var.Decr;
		m_trape->var.Td   = MAXF(0.0f,tmp);
		m_trape->var.Tv   = 0;

	}
	else
	{
		m_trape->var.Tv = (delta_pos - dxmin) / m_trape->var.Velr;
	}
	
	m_trape->var.Tf = m_trape->var.Ta + m_trape->var.Tv + m_trape->var.Td;
	
	m_trape->var.pos_intial = posi;
	m_trape->var.vel_intial = veli;
	m_trape->var.pos_goal   = *m_pos;

	//acc position
	m_trape->var.pos_acc = posi + veli * m_trape->var.Ta + \
							0.5f * m_trape->var.Accr *m_trape->var.Ta* m_trape->var.Ta;
	//clear
	m_trape->var.T = 0;
	m_trape->var.finish = SERVO_FALSE;

	return SERVO_OK;
}


int16_t traj_trapezoidal_calculate(struct traj_trapezoidal *m_trape,\
                                            double *m_pos,double *m_vel,double *m_trq)
{
	m_trape->var.pos_last = m_trape->var.pos_out;
	if(m_trape->var.T < 0.0f)
	{
		m_trape->var.trq_out = 0.0f;
	}
	else if (m_trape->var.T < m_trape->var.Ta)
	{
		m_trape->var.pos_out = 	m_trape->var.pos_intial +\
								m_trape->var.vel_intial * m_trape->var.T +\
								0.5f*m_trape->var.Accr * m_trape->var.T* m_trape->var.T;

		m_trape->var.vel_out =  m_trape->var.vel_intial + m_trape->var.Accr * m_trape->var.T;

		m_trape->var.trq_out = m_trape->var.Accr;
	}
	else if (m_trape->var.T < (m_trape->var.Ta + m_trape->var.Tv))
	{
		m_trape->var.pos_out =  m_trape->var.pos_acc + \
								m_trape->var.Velr * (m_trape->var.T - m_trape->var.Ta);

		m_trape->var.vel_out = m_trape->var.Velr;

		m_trape->var.trq_out = 0;	
	}
	else if (m_trape->var.T < m_trape->var.Tf)
	{
		float td = m_trape->var.T - m_trape->var.Tf;
		m_trape->var.pos_out =  m_trape->var.pos_goal +\
								0.5f*m_trape->var.Decr * td* td;

		m_trape->var.vel_out = m_trape->var.Decr * td;

		m_trape->var.trq_out = m_trape->var.Decr;
	}
	else if (m_trape->var.T > m_trape->var.Tf)
	{
		m_trape->var.pos_out = m_trape->var.pos_goal;
		m_trape->var.vel_out = 0;
		m_trape->var.trq_out = 0;
		m_trape->var.finish  = SERVO_TRUE;
	}
	else
	{
		//TODO:error
	}


	*m_pos = m_trape->var.pos_out;
	*m_vel = m_trape->var.vel_out;
	*m_trq = m_trape->var.trq_out;




	return SERVO_OK;

}


int16_t traj_doubles_module_init(struct traj_dbs *m_dbs,int16_t m_axis)
{
//parameters-----------------------------------------------------------------------------
	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
	{

	}
	else
	{
		m_dbs->param.Ts   = 0.000125f;		//125us
		m_dbs->param.Vmax = 5.0f;			//5r/s	
		m_dbs->param.Amax = 10.0f;			//10r/s^2
		m_dbs->param.Jmax = 30.0f;			//30r/s^3
	}
	
//variables------------------------------------------------------------------------------
	m_dbs->var.P0 = 0.0f;
	m_dbs->var.P1 = 0.0f;
	m_dbs->var.V0 = 0.0f;
	m_dbs->var.V1 = 0.0f;
	m_dbs->var.Ta = 0.0f;
	m_dbs->var.Tv = 0.0f;
	m_dbs->var.Td = 0.0f;
	m_dbs->var.Tj1= 0.0f;
	m_dbs->var.Tj2= 0.0f;
	m_dbs->var.T  = 0.0f;

	m_dbs->var.alpha = 1.0f;
	m_dbs->var.Alima = 0;
	m_dbs->var.Alimd = 0;
	m_dbs->var.Vlim  = 0;

	m_dbs->var.jerk_out = 0;
	m_dbs->var.acc_out  = 0;
	m_dbs->var.vel_out  = 0;
	m_dbs->var.pos_out  = 0;
	m_dbs->var.pos_last = 0;
	m_dbs->var.pos_acc  = 0;
	m_dbs->var.pos_dec  = 0;


	m_dbs->var.finish = SERVO_TRUE;
	m_dbs->var.update = SERVO_FALSE;

//functions------------------------------------------------------------------------------
	m_dbs->func.fp_traj_doubles_module_init = traj_doubles_module_init;
	m_dbs->func.fp_traj_doubles_var_reset   = traj_doubles_var_reset;
	m_dbs->func.fp_traj_doubles_plan        = traj_doubles_plan;
	m_dbs->func.fp_traj_doubles_calculate   = traj_doubles_calculate;


	return SERVO_OK;

}
int16_t traj_doubles_var_reset(struct traj_dbs *m_dbs)
{

//variables------------------------------------------------------------------------------
	m_dbs->var.P0 = 0.0f;
	m_dbs->var.P1 = 0.0f;
	m_dbs->var.V0 = 0.0f;
	m_dbs->var.V1 = 0.0f;
	m_dbs->var.Ta = 0.0f;
	m_dbs->var.Tv = 0.0f;
	m_dbs->var.Td = 0.0f;
	m_dbs->var.Tj1= 0.0f;
	m_dbs->var.Tj2= 0.0f;
	m_dbs->var.T  = 0.0f;

	m_dbs->var.alpha = 1.0f;
	m_dbs->var.Alima = 0.0f;
	m_dbs->var.Alimd = 0.0f;
	m_dbs->var.Vlim  = 0.0f;

	m_dbs->var.jerk_out = 0.0f;
	m_dbs->var.acc_out  = 0.0f;
	m_dbs->var.vel_out  = 0.0f;
	m_dbs->var.pos_out  = 0.0f;
	m_dbs->var.pos_last = 0.0f;
	m_dbs->var.pos_acc  = 0.0f;
	m_dbs->var.pos_dec  = 0.0f;

	m_dbs->var.finish = SERVO_TRUE;
	m_dbs->var.update = SERVO_FALSE;

	return SERVO_OK;
}

int16_t traj_doubles_plan(struct traj_dbs *m_dbs,\
                                        double *m_pos0,double *m_pos1,double *m_vel0,double *m_vel1,\
                                        double *m_vmax,double *m_amax,double *m_jmax)
{
	//make sure that p1 > p0(need to handle)

	double ftmp,ftmp1;
	m_dbs->var.sign = SIGNF(((*m_pos1) - (*m_pos0)));

	//set initial parameters
	m_dbs->var.P0 = m_dbs->var.sign * (*m_pos0);
	m_dbs->var.P1 = m_dbs->var.sign * (*m_pos1);
	m_dbs->var.V0 = m_dbs->var.sign * (*m_vel0);
	m_dbs->var.V1 = m_dbs->var.sign * (*m_vel1);
	
	// m_dbs->param.Vmax = (m_dbs->var.sign+1) *0.5f *(*m_vmax) - (m_dbs->var.sign-1) *0.5f *(*m_vmax);				
	// m_dbs->param.Amax = (m_dbs->var.sign+1) *0.5f *(*m_amax) - (m_dbs->var.sign-1) *0.5f *(*m_amax);		
	// m_dbs->param.Jmax = (m_dbs->var.sign+1) *0.5f *(*m_jmax) - (m_dbs->var.sign-1) *0.5f *(*m_jmax);
	
	//set curve parameters
	m_dbs->param.Vmax = (*m_vmax);		
	m_dbs->param.Amax = (*m_amax);		
	m_dbs->param.Jmax = (*m_jmax);

	ftmp = (m_dbs->param.Vmax - m_dbs->var.V0) * m_dbs->param.Jmax;
	ftmp1 = SQUAREF((m_dbs->param.Amax));
	if(ftmp < ftmp1)
	{
		//amax is not reached 
		ftmp = (m_dbs->param.Vmax - m_dbs->var.V0)/m_dbs->param.Jmax;
		m_dbs->var.Tj1 = std_sqrtf(ftmp);
		
		m_dbs->var.Ta  = 2.0f * m_dbs->var.Tj1;
	}
	else
	{
		//amax is reached 
		m_dbs->var.Tj1 = m_dbs->param.Amax /m_dbs->param.Jmax;
		m_dbs->var.Ta  = m_dbs->var.Tj1 + (m_dbs->param.Vmax - m_dbs->var.V0)/m_dbs->param.Amax;
	}
	
	ftmp = (m_dbs->param.Vmax - m_dbs->var.V1) * m_dbs->param.Jmax;
	//ftmp1 = SQUAREF((m_dbs->param.Amax));
	if(ftmp < ftmp1)
	{
		//amin is not reached 
		ftmp = (m_dbs->param.Vmax - m_dbs->var.V1)/m_dbs->param.Jmax;
		m_dbs->var.Tj2 = std_sqrtf(ftmp);

		m_dbs->var.Td  = 2.0f * m_dbs->var.Tj2;
	}
	else
	{
		//amin is reached
		m_dbs->var.Tj2 = m_dbs->param.Amax /m_dbs->param.Jmax;
		m_dbs->var.Td  = m_dbs->var.Tj2 + (m_dbs->param.Vmax - m_dbs->var.V1)/m_dbs->param.Amax;

	}

	//get Tv
	m_dbs->var.Tv = (m_dbs->var.P1 - m_dbs->var.P0)/m_dbs->param.Vmax -\
					m_dbs->var.Ta * 0.5f *(1+m_dbs->var.V0 / m_dbs->param.Vmax) -\
					m_dbs->var.Td * 0.5f *(1+m_dbs->var.V1 / m_dbs->param.Vmax);
	if(m_dbs->var.Tv > 0)
	{
		//Vmax reached
		;//m_dbs->var.Tf = m_dbs->var.Ta + m_dbs->var.Td + m_dbs->var.Tv;
	}
	else
	{
		//Vmax not reached

iteration:

		m_dbs->var.Tv = 0.0f;

		m_dbs->var.Tj1 = m_dbs->param.Amax /m_dbs->param.Jmax;
		m_dbs->var.Tj2 = m_dbs->var.Tj1;

		// ftmp = SQUAREF(m_dbs->var.Tj1) * 0.25f +\
		//  	   0.5f*((SQUAREF(m_dbs->var.V0) + SQUAREF(m_dbs->var.V1))/SQUAREF(m_dbs->param.Amax))+\
		// 	   (m_dbs->var.P1 - m_dbs->var.P0) / m_dbs->param.Amax -\
		// 	   0.5f*(m_dbs->var.V1 + m_dbs->var.V0)/(m_dbs->param.Amax * m_dbs->param.Jmax);

		//The equation can not be simplified, there is a loss of accuracy resulting in calculation errors
		//DEBUG:SIGN*(P0+P1) ---->P1-P0
		ftmp = SQUAREF(m_dbs->param.Amax) * SQUAREF(m_dbs->param.Amax) / SQUAREF(m_dbs->param.Jmax) + \
				2.0f*(SQUAREF(m_dbs->var.V0) + SQUAREF(m_dbs->var.V1)) + \
				m_dbs->param.Amax*(4.0f * (m_dbs->var.P1 - m_dbs->var.P0) - \
				2.0f*m_dbs->param.Amax *(m_dbs->var.V0 + m_dbs->var.V1) /m_dbs->param.Jmax );

		ftmp1 = std_sqrtf((ftmp)) /m_dbs->param.Amax * 0.5f;

		m_dbs->var.Ta = 0.5f * m_dbs->var.Tj1 - m_dbs->var.V0 /m_dbs->param.Amax + ftmp1;
		m_dbs->var.Td = 0.5f * m_dbs->var.Tj2 - m_dbs->var.V1 /m_dbs->param.Amax + ftmp1;

		//MISC_LOG_DEBUG("Ta = %g,Td = %g\r\n",m_dbs->var.Ta,m_dbs->var.Td);
		if((m_dbs->var.Ta < 0 )||(m_dbs->var.Td < 0) )
		{
			ftmp = (m_dbs->var.P1 - m_dbs->var.P0) / (m_dbs->var.V1 + m_dbs->var.V0);
			ftmp1 = SQUAREF(ftmp) + (m_dbs->var.V1 - m_dbs->var.V0) / m_dbs->param.Jmax;
			if(ftmp1 < 0)
				ftmp1 = 0;
			ftmp1 = std_sqrtf(ftmp1);
			if(m_dbs->var.Ta < 0)
			{
				m_dbs->var.Ta = 0.0f;
				m_dbs->var.Tj1 = 0.0f;
				m_dbs->var.Tj2 = ftmp - ftmp1;
				m_dbs->var.Td = 2.0f*ftmp;
			}
			else
			{
				m_dbs->var.Td = 0.0f;
				m_dbs->var.Tj2 = 0.0f;
				m_dbs->var.Tj1 = ftmp - ftmp1;
				m_dbs->var.Ta = 2.0f*ftmp;
			}
		}
		else
		{
			//MISC_LOG_DEBUG("get in iteration loop\r\n");
			ftmp = 2.0f*m_dbs->var.Tj1;

			if((m_dbs->var.Ta < ftmp) || (m_dbs->var.Td < ftmp))
			{
				m_dbs->var.alpha -= 0.0015;

				if(m_dbs->var.alpha <= 0)
					return SERVO_NG;
				
				m_dbs->param.Amax = m_dbs->var.alpha * m_dbs->param.Amax;
				//MISC_LOG_DEBUG("iteration\r\n");

				//iteration	
				goto iteration;
			}
			
		}
		
	}

	//get the total time
	m_dbs->var.Tf = m_dbs->var.Ta + m_dbs->var.Tv + m_dbs->var.Td;
	
	m_dbs->var.Alima = m_dbs->param.Jmax * m_dbs->var.Tj1;
	m_dbs->var.Alimd = -m_dbs->param.Jmax * m_dbs->var.Tj2;

	if(m_dbs->var.Tj1 == 0)
	{
		m_dbs->var.Vlim  = m_dbs->var.V1 - (m_dbs->var.Td - m_dbs->var.Tj2) * m_dbs->var.Alimd;
	}
	else
	{
		m_dbs->var.Vlim  = m_dbs->var.V0 + (m_dbs->var.Ta - m_dbs->var.Tj1) * m_dbs->var.Alima;
	}

	m_dbs->var.pos_acc = m_dbs->var.P0 + (m_dbs->var.Vlim + m_dbs->var.V0) * m_dbs->var.Ta * 0.5f;
	m_dbs->var.pos_dec = m_dbs->var.P1 - (m_dbs->var.Vlim + m_dbs->var.V1) * m_dbs->var.Td * 0.5f;

	//clear
	m_dbs->var.T = 0;
	m_dbs->var.finish = SERVO_FALSE;
	return SERVO_OK;
}



int16_t traj_doubles_calculate(struct traj_dbs *m_dbs,\
                                            double *m_pos,double *m_vel,double *m_trq,double *m_jerk)
{
	double ftmp;
	m_dbs->var.pos_last = m_dbs->var.pos_out;
	if(m_dbs->var.T < 0.0f)
	{
		m_dbs->var.acc_out = 0.0f;
	}
	else if ((m_dbs->var.T >=0.0f) && (m_dbs->var.T <= m_dbs->var.Tj1))
	{
		//[0,Tj1]
		m_dbs->var.pos_out = m_dbs->var.P0 +\
							 m_dbs->var.V0 *m_dbs->var.T +
							 m_dbs->param.Jmax * CUBEF(m_dbs->var.T) / 6.0f;
		m_dbs->var.vel_out = m_dbs->var.V0 + m_dbs->param.Jmax * SQUAREF(m_dbs->var.T) * 0.5;
		m_dbs->var.acc_out = m_dbs->param.Jmax * m_dbs->var.T;
		m_dbs->var.jerk_out= m_dbs->param.Jmax;

	}
	else if ((m_dbs->var.T <= (m_dbs->var.Ta - m_dbs->var.Tj1)))
	{
		//[Tj1,Ta - Tj1]
		ftmp = 3.0f*SQUAREF(m_dbs->var.T) - 3.0f * m_dbs->var.Tj1 * m_dbs->var.T + SQUAREF(m_dbs->var.Tj1);
		m_dbs->var.pos_out = m_dbs->var.P0 +\
							 m_dbs->var.V0 *m_dbs->var.T +
							 m_dbs->var.Alima *  ftmp/ 6.0f;
		m_dbs->var.vel_out = m_dbs->var.V0 + m_dbs->var.Alima * (m_dbs->var.T - 0.5f*m_dbs->var.Tj1);
		m_dbs->var.acc_out = m_dbs->var.Alima;
		m_dbs->var.jerk_out= 0;		

	}
	else if ((m_dbs->var.T <= m_dbs->var.Ta))
	{
		//[Ta - Tj1 , Ta]
		ftmp = (m_dbs->var.Ta - m_dbs->var.T);
		m_dbs->var.pos_out = m_dbs->var.pos_acc -\
							 m_dbs->var.Vlim *ftmp +\
							 ((double)m_dbs->param.Jmax *  (double)CUBEF(ftmp))/ (double)6.0f;
		m_dbs->var.vel_out = m_dbs->var.Vlim - m_dbs->param.Jmax * SQUAREF(ftmp) * 0.5f;
		m_dbs->var.acc_out = m_dbs->param.Jmax * ftmp;
		m_dbs->var.jerk_out= -m_dbs->param.Jmax;	

	}
	else if ((m_dbs->var.T <= (double)((double)m_dbs->var.Tf - (double)m_dbs->var.Td)))
	{
		//[Ta , Ta + Tv]
		ftmp = (m_dbs->var.T - m_dbs->var.Ta);
		m_dbs->var.pos_out = m_dbs->var.pos_acc +\
							 m_dbs->var.Vlim *ftmp;

		m_dbs->var.vel_out = m_dbs->var.Vlim;
		m_dbs->var.acc_out = 0;
		m_dbs->var.jerk_out= 0;	
	}
	else if ((m_dbs->var.T <= (m_dbs->var.Tf + m_dbs->var.Tj2 - m_dbs->var.Td)))
	{
		//[Tf - Td , Tf + Tj2 - Td]
		ftmp = (m_dbs->var.T + (m_dbs->var.Td - m_dbs->var.Tf));

		m_dbs->var.pos_out = m_dbs->var.pos_dec +\
							 m_dbs->var.Vlim *ftmp - \
							 ((double)m_dbs->param.Jmax * CUBEF(ftmp)) /6.0f;

		m_dbs->var.vel_out = m_dbs->var.Vlim - m_dbs->param.Jmax * SQUAREF(ftmp) *0.5f;
		m_dbs->var.acc_out = -m_dbs->param.Jmax *ftmp;
		m_dbs->var.jerk_out= -m_dbs->param.Jmax;		
	}
	else if ((m_dbs->var.T <= (m_dbs->var.Tf - m_dbs->var.Tj2)))
	{
		//[ Tf + Tj2 - Td,T-Tj2]
		ftmp = (m_dbs->var.T + m_dbs->var.Td - m_dbs->var.Tf);
		m_dbs->var.pos_out = m_dbs->var.pos_dec +\
							 m_dbs->var.Vlim *ftmp + \
							 m_dbs->var.Alimd * (3.0f*SQUAREF(ftmp) - 3.0f * m_dbs->var.Tj2 * ftmp + \
							 SQUAREF(m_dbs->var.Tj2)) /6.0f;
		m_dbs->var.vel_out = m_dbs->var.Vlim + m_dbs->var.Alimd * (ftmp - 0.5f*m_dbs->var.Tj2);
		m_dbs->var.acc_out = m_dbs->var.Alimd;
		m_dbs->var.jerk_out= 0;		
	}
	else if ((m_dbs->var.T <= m_dbs->var.Tf))
	{
		//[ Tf - Tj2,Tf]
		ftmp = (m_dbs->var.Tf - m_dbs->var.T);
		m_dbs->var.pos_out = m_dbs->var.P1 -\
							 m_dbs->var.V1 *ftmp - \
							 m_dbs->param.Jmax * CUBEF(ftmp) / 6.0f;
		m_dbs->var.vel_out = m_dbs->var.V1 + m_dbs->param.Jmax *SQUAREF(ftmp) * 0.5f;
		m_dbs->var.acc_out = -m_dbs->param.Jmax * ftmp;
		m_dbs->var.jerk_out= m_dbs->param.Jmax;	

	}
	else if (m_dbs->var.T > (m_dbs->var.Tf))
	{
		//[Tf]
		m_dbs->var.pos_out = m_dbs->var.P1;
		m_dbs->var.vel_out = m_dbs->var.V1;
		m_dbs->var.acc_out = 0;
		m_dbs->var.jerk_out= 0;		

		m_dbs->var.finish  = SERVO_TRUE;
	}	
	else
	{
		//TODO:error
	}
	
	m_dbs->var.pos_out  = m_dbs->var.sign* m_dbs->var.pos_out;
	m_dbs->var.vel_out  = m_dbs->var.sign* m_dbs->var.vel_out;
	m_dbs->var.acc_out  = m_dbs->var.sign* m_dbs->var.acc_out;
	m_dbs->var.jerk_out = m_dbs->var.sign* m_dbs->var.jerk_out;
	m_dbs->var.pos_delta = m_dbs->var.pos_out - m_dbs->var.pos_last;

	*m_pos  = m_dbs->var.pos_out;
	*m_vel  = m_dbs->var.vel_out;
	*m_trq  = m_dbs->var.acc_out;
	*m_jerk = m_dbs->var.jerk_out;

	return SERVO_OK;

}



int16_t traj_module_init(struct traj_plan *m_traj,void *m_obj,int16_t m_axis)
{
	servo_object_t *p_obj = (servo_object_t *)m_obj;
	int32_t sx = 0;
	int32_t kx = 0;
	int32_t sy = 0;
	int32_t ky = 0;
//parameters-----------------------------------------------------------------------------
	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
	{
		sev_param_read16(OBJ_MEM_2018_01_ADDR, (uint16_t *)&m_traj->param.unit,  m_axis);
		sev_param_read16(OBJ_MEM_2018_02_ADDR, (uint16_t *)&m_traj->param.mode,  m_axis);
	}
	else
	{
		
		m_traj->param.Vmax = 2.0f;			//2r/s
		m_traj->param.Acc  = 0.5f;			//0.5r/s^2
		m_traj->param.Dec  = 0.5f;			//0.5r/s^2
		m_traj->param.Jmax = 1.0f;			//1r/s^3

		m_traj->param.Kspd_coff = 100;
		m_traj->param.Ktrq_coff = 100;
		
		m_traj->param.unit = 0x0000; //pulse
		m_traj->param.mode = TRAJ_MODE_DOUBLES;
	}

	//get param from bottom module
	m_traj->param.Ts   = (double)p_obj->vel.ctrl.param.TS / 10000000.0f;	//62.5us
	m_traj->param.p_ctrl_num = p_obj->cur.rsv.param.line_num_pctl;


	m_traj->param.Kspd = std_scalkxgain(960, m_traj->param.Kspd_coff, (p_obj->cur.mot.Nos * 100),&sx,24);

	sx = 0;
	kx = std_pcalkxmulx(105414357,p_obj->cur.mot.Jm,1,&sx);
	sy = 10;
	ky = std_pcalkxmulx(p_obj->cur.mot.Imax * 100000,p_obj->cur.mot.Kti,m_traj->param.p_ctrl_num, &sy);
	m_traj->param.Kt = std_pcalkxdivx(kx, sx, ky, sy, 24);

	//sub module
	traj_trapezoidal_module_init(&m_traj->trape, m_axis);
	traj_doubles_module_init(&m_traj->doubles, m_axis);


	//var
	m_traj->var.pos_curr = 0;
	m_traj->var.pos_stop = 0;
	m_traj->var.vel_curr = 0;
	m_traj->var.vel_stop = 0;
	m_traj->var.pos_acc  = 0;
	m_traj->var.trq_curr = 0;
	m_traj->var.jerk_curr = 0;
	m_traj->var.pos_start = 0;
	m_traj->var.vel_start = 0;


	//function pointer set
	m_traj->func.module_init = traj_module_init;
	m_traj->func.var_reset   = traj_var_reset;
	m_traj->func.plan        = traj_plan;
	m_traj->func.calculate   = traj_calculate;

	return SERVO_OK;
}


int16_t traj_var_reset(struct traj_plan *m_traj)
{
	
	//sub module
	m_traj->trape.func.fp_traj_trapezoidal_var_reset(&m_traj->trape);
	m_traj->doubles.func.fp_traj_doubles_var_reset(&m_traj->doubles);

	//var
	m_traj->var.finish   = SERVO_TRUE;
	m_traj->var.pos_curr = 0;
	m_traj->var.pos_stop = 0;
	m_traj->var.vel_curr = 0;
	m_traj->var.vel_stop = 0;
	m_traj->var.pos_acc  = 0;

	return SERVO_OK;
}

int16_t traj_plan(struct traj_plan *m_traj,\
					double *m_pos0,double *m_pos1,\
					double *m_vel0,double *m_vel1,\
					double *m_vmax,double *m_amax,double *m_jmax)
{
	int16_t rtn = SERVO_OK;
	//pointer check
	if(m_traj == NULL || \
		m_pos0 == NULL || m_pos1 == NULL || \
		m_vel0 == NULL || m_vel1 == NULL || \
		m_vmax == NULL || m_amax == NULL || m_jmax == NULL)
	{
		
		return SERVO_NG;

	}
	
	//parameters value set
	if(((*m_vmax) == 0) || ((*m_amax) == 0) ||((*m_jmax) == 0))
	{
		return SERVO_NG;
	}

	//traj
	switch (m_traj->param.mode) 
	{
		case TRAJ_MODE_TARPEZPIDAL:
			rtn = m_traj->trape.func.fp_traj_trapezoidal_plan(&m_traj->trape,m_pos1,m_pos0,m_vel0,m_vmax,m_amax,m_jmax);

			m_traj->var.finish = m_traj->trape.var.finish;
		break;

		case TRAJ_MODE_DOUBLES:
			rtn = m_traj->doubles.func.fp_traj_doubles_plan(&m_traj->doubles,m_pos0,m_pos1,m_vel0,m_vel1,m_vmax,m_amax,m_jmax);
			m_traj->var.finish = m_traj->doubles.var.finish;
		break;
		
		default:
			return SERVO_FALSE;
		break;
	}

	return rtn;
}

int16_t traj_calculate(struct traj_plan *m_traj,int64_t *m_pos,int64_t *m_vel,int64_t *m_trq)
{

	double pos_traj = 0,vel_traj = 0,trq_tarj = 0,jerk_traj = 0;
	
	if(m_traj->var.finish == SERVO_FALSE)
	{
		switch (m_traj->param.mode) 
		{
			case TRAJ_MODE_TARPEZPIDAL:

				//set finish flag
				m_traj->var.finish = m_traj->trape.var.finish;

				if(!m_traj->trape.var.finish)
				{
					m_traj->trape.func.fp_traj_trapezoidal_calculate(&m_traj->trape,&pos_traj,&vel_traj,&trq_tarj);
					m_traj->trape.var.T += m_traj->param.Ts;	
				}
				else 
				{
					pos_traj = m_traj->trape.var.pos_out;
					vel_traj = m_traj->trape.var.vel_out;
					trq_tarj = m_traj->trape.var.trq_out;
				}
			
			break;

			case TRAJ_MODE_DOUBLES:

				//set finish flag
				m_traj->var.finish = m_traj->doubles.var.finish;

				if(!m_traj->doubles.var.finish)
				{
					m_traj->doubles.func.fp_traj_doubles_calculate(&m_traj->doubles,&pos_traj,&vel_traj,&trq_tarj,&jerk_traj);
					m_traj->doubles.var.T += m_traj->param.Ts;	
				}
				else 
				{
					pos_traj = m_traj->doubles.var.pos_out;
					vel_traj = m_traj->doubles.var.vel_out;
					trq_tarj = m_traj->doubles.var.acc_out;
					jerk_traj= m_traj->doubles.var.jerk_out;
				}
			


			break;
		
			default:
				return SERVO_FALSE;
			break;
		}

		//set 
		m_traj->var.pos_curr = pos_traj;
		m_traj->var.vel_curr = vel_traj;
		m_traj->var.trq_curr = trq_tarj;
		m_traj->var.jerk_curr = jerk_traj;
	}
	else 
	{
		pos_traj = m_traj->var.pos_curr;
		vel_traj = m_traj->var.vel_curr;
		trq_tarj = m_traj->var.trq_curr;
	}
	
	//unit transfer
	if(m_traj->param.unit & 0x000F)
	{
		*m_pos = (int64_t)(pos_traj * m_traj->param.p_ctrl_num);
		*m_vel = (int64_t)(std_mulgain(((int64_t)(vel_traj * m_traj->param.p_ctrl_num)) , m_traj->param.Kspd));
		*m_trq = (int64_t)(std_mulgain(((int64_t)(trq_tarj * m_traj->param.p_ctrl_num)) , m_traj->param.Kt));
	}
	else
	{
		*m_pos = (int64_t)(pos_traj);
		*m_vel = (int64_t)(std_mulgain(((int32_t)(vel_traj)) , m_traj->param.Kspd));
		*m_trq = (int64_t)(std_mulgain(((int32_t)(trq_tarj)) , m_traj->param.Kt));
	}

	
	return SERVO_OK;

}

