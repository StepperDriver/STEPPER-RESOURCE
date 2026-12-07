#include "cur_control_kernel.h"
#include "std_servolib.h"
#include "std_float.h"
#include "misc_log.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"
//*************************************************************************************************
//*                                   CURRENT CONTROL MODULE INITIALIZATION
//*
//* Description: This function is used to initialize  current control loop module in servo system
//*              
//*
//* Arguments  : m_ctrl		is a pointer to servo system current control object
//*              m_mot      is a pointer to servo system motor object
//*              m_curr
//*              m_axis     axis number              
//*
//* Returns    : SERVO_NG/initialize Failure, else/success
//*************************************************************************************************
int16_t curctl_module_init(struct cur_ctrl *m_ctrl ,\
                                        motor_params_t *m_mot ,void *m_curr,\
                                        int16_t m_axis)
{
	//FIXME:if used
	(void)m_curr;
	(void)m_axis;
//declare varibles-----------------------------------------------------------------------
    int32_t ltemp1,ltemp2,ltemp3;
    int64_t lltemp;

//initialize the parameters for pi regulator---------------------------------------------

//DONE: initializes the controller varibles

    //get default parameters
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:please add read controller parameters from external memory
		sev_param_read16(OBJ_MEM_2007_01_ADDR, (uint16_t *)&m_ctrl->param.delay_cop, m_axis);
		sev_param_read32(OBJ_MEM_2007_02_ADDR, (uint32_t *)&m_ctrl->param.factor,m_axis);
		sev_param_read32(OBJ_MEM_2007_03_ADDR, (uint32_t *)&m_ctrl->param.Ti_d,m_axis);
		sev_param_read32(OBJ_MEM_2007_04_ADDR, (uint32_t *)&m_ctrl->param.Ti_q,m_axis);
		sev_param_read16(OBJ_MEM_2007_05_ADDR, (uint16_t *)&m_ctrl->param.fbw_d, m_axis);
		sev_param_read16(OBJ_MEM_2007_06_ADDR, (uint16_t *)&m_ctrl->param.fbw_q, m_axis);
		sev_param_read16(OBJ_MEM_2007_07_ADDR, (uint16_t *)&m_ctrl->param.kp_d, m_axis);
		sev_param_read16(OBJ_MEM_2007_08_ADDR, (uint16_t *)&m_ctrl->param.kp_q, m_axis);
		sev_param_read16(OBJ_MEM_2007_09_ADDR, (uint16_t *)&m_ctrl->param.ki_d, m_axis);
		sev_param_read16(OBJ_MEM_2007_0A_ADDR, (uint16_t *)&m_ctrl->param.ki_q, m_axis);
		sev_param_read32(OBJ_MEM_2007_0B_ADDR, (uint32_t *)&m_ctrl->param.ulim_ki_d,m_axis);
		sev_param_read32(OBJ_MEM_2007_0C_ADDR, (uint32_t *)&m_ctrl->param.llim_ki_d,m_axis);
		sev_param_read32(OBJ_MEM_2007_0D_ADDR, (uint32_t *)&m_ctrl->param.ulim_ki_q,m_axis);
		sev_param_read32(OBJ_MEM_2007_0E_ADDR, (uint32_t *)&m_ctrl->param.llim_ki_q,m_axis);
		sev_param_read16(OBJ_MEM_2007_0F_ADDR, (uint16_t *)&m_ctrl->param.ulim_do, m_axis);
		sev_param_read16(OBJ_MEM_2007_10_ADDR, (uint16_t *)&m_ctrl->param.llim_do, m_axis);
		sev_param_read16(OBJ_MEM_2007_11_ADDR, (uint16_t *)&m_ctrl->param.ulim_qo, m_axis);
		sev_param_read16(OBJ_MEM_2007_12_ADDR, (uint16_t *)&m_ctrl->param.llim_qo, m_axis);
    }
    else
    {
        m_ctrl->param.delay_cop = 0;
        m_ctrl->param.fbw_d = 400;     //400Hz
        m_ctrl->param.fbw_q = 400;     //400Hz

        m_ctrl->param.Ti_d  = 800;     //800us
        m_ctrl->param.Ti_q  = 800;     //800us

//limitation for pi controller-----------------------------------------------------------
	    m_ctrl->param.ulim_ki_d = 1073741823; //Q30-1
	    m_ctrl->param.llim_ki_d = -1073741824;//-Q30
	    m_ctrl->param.ulim_ki_q = 1073741823;
	    m_ctrl->param.llim_ki_q = -1073741824;

	    m_ctrl->param.ulim_do = 32767;        //Q15-1
	    m_ctrl->param.llim_do = -32768;       //-Q15
	    m_ctrl->param.ulim_qo = 32767;
	    m_ctrl->param.llim_qo = -32768;

    }

    //for current delay loop comptation
    if(m_ctrl->param.delay_cop)
    {
//for d axis-----------------------------------------------------------------------------
        ltemp1 = ((int64_t)m_ctrl->param.fbw_d * (int64_t)m_mot->TS *(int64_t)16777216)/1000000000;

        ltemp2 = std_sin(ltemp1);//Q15
        ltemp3 = (int32_t)ltemp2 * ltemp2 + (int32_t)Q15(1) * Q15(1);//Q30
        ltemp3 = (int32_t)std_sqrtf((ltemp3 * 1.0f));//Q15
        ltemp3 = ltemp3 - ltemp2;//Q15
        ltemp3 = (int32_t)QMPY64(ltemp1, ltemp3, 20);//Q15

        m_ctrl->param.factor = ((int64_t)ltemp3 * (int64_t)4857)/m_mot->TS;

/*  (pu factor :1.79907 = 16384 / 15000 * 2 * pi * 2^18 / 1000000)    */

        ltemp1  = (int32_t)m_mot->Ldm * (int32_t)m_mot->Imax; 
        ltemp2  = QMPY(m_ctrl->param.factor , Q13(1.79907),9);
        lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
        lltemp  = lltemp / m_mot->Vmax;
    
        m_ctrl->param.kp_d = QSATLMT(lltemp,32767,0);
        if(m_ctrl->param.Ti_d != 0)
        {
            ltemp1  = ((int32_t)m_ctrl->param.kp_d * (int32_t)m_mot->TS) / 1000; 
            ltemp1  = (ltemp1 << 4) / m_ctrl->param.Ti_d;
            m_ctrl->param.ki_d = QSATLMT(ltemp1,32767,0);
        }
        else
        {
            m_ctrl->param.ki_d = 0;
        }


//for q axis-----------------------------------------------------------------------------
        ltemp1 = ((int64_t)m_ctrl->param.fbw_q * (int64_t)m_mot->TS *(int64_t)16777216)/1000000000;

        ltemp2 = std_sin(ltemp1);//Q15
        ltemp3 = (int32_t)ltemp2 * ltemp2 + (int32_t)Q15(1) * Q15(1);//Q30
        ltemp3 = (int32_t)std_sqrtf((ltemp3 * 1.0f));//Q15
        ltemp3 = ltemp3 - ltemp2;//Q15
        ltemp3 = (int32_t)QMPY64(ltemp1, ltemp3, 20);//Q15

        m_ctrl->param.factor = ((int64_t)ltemp3 * (int64_t)4857)/m_mot->TS;

        ltemp1  = (int32_t)m_mot->Lqm * (int32_t)m_mot->Imax; 
        ltemp2  = QMPY(m_ctrl->param.factor , Q13(1.79907),9);
        lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
        lltemp  = lltemp / m_mot->Vmax;

        m_ctrl->param.kp_q = QSATLMT(lltemp,32767,0);

        if(m_ctrl->param.Ti_q != 0)
        {
            ltemp1  = ((int32_t)m_ctrl->param.kp_q * (int32_t)m_mot->TS) / 1000; 
            ltemp1  = (ltemp1 << 4) / m_ctrl->param.Ti_q;
            m_ctrl->param.ki_q = QSATLMT(ltemp1,32767,0);
        }
        else
        {
            m_ctrl->param.ki_q = 0;
        }
    }
    else 
    {
        /*  (pu factor :1.79907 = 16384 / 15000 * 2 * pi * 2^18 / 1000000)    */
//for d axis-----------------------------------------------------------------------------
        ltemp1  = (int32_t)m_mot->Ldm * (int32_t)m_mot->Imax; 
        ltemp2  = QMPY(m_ctrl->param.fbw_d , Q13(1.79907),9);
        lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
        lltemp  = lltemp / m_mot->Vmax;
    
        m_ctrl->param.kp_d = QSATLMT(lltemp,32767,0);
        if(m_ctrl->param.Ti_d != 0)
        {
            ltemp1  = ((int32_t)m_ctrl->param.kp_d * (int32_t)m_mot->TS) / 1000; 
            ltemp1  = (ltemp1 << 4) / m_ctrl->param.Ti_d;
            m_ctrl->param.ki_d = QSATLMT(ltemp1,32767,0);
        }
        else
        {
            m_ctrl->param.ki_d = 0;
        }


//for q axis-----------------------------------------------------------------------------
        ltemp1  = (int32_t)m_mot->Lqm * (int32_t)m_mot->Imax; 
        ltemp2  = QMPY(m_ctrl->param.fbw_q , Q13(1.79907),9);
        lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
        lltemp  = lltemp / m_mot->Vmax;

        m_ctrl->param.kp_q = QSATLMT(lltemp,32767,0);

        if(m_ctrl->param.Ti_q != 0)
        {
            ltemp1  = ((int32_t)m_ctrl->param.kp_q * (int32_t)m_mot->TS) / 1000; 
            ltemp1  = (ltemp1 << 4) / m_ctrl->param.Ti_q;
            m_ctrl->param.ki_q = QSATLMT(ltemp1,32767,0);
        }
        else
        {
            m_ctrl->param.ki_q = 0;
        }
    }



//initialzes varibles--------------------------------------------------------------------
    m_ctrl->id_fed    = 0;
    m_ctrl->iq_fed    = 0;
    m_ctrl->id_ref    = 0;
    m_ctrl->iq_ref    = 0;
    m_ctrl->d_intgl.l = 0;
    m_ctrl->q_intgl.l = 0;
    m_ctrl->d_kpout   = 0;
    m_ctrl->q_kpout   = 0;
    m_ctrl->ud        = 0;
    m_ctrl->uq        = 0;

//function pointer initialization--------------------------------------------------------
    m_ctrl->func.fp_curctl_module_init = curctl_module_init;
    m_ctrl->func.fp_curctl_vars_init   = curctl_vars_init;
    m_ctrl->func.fp_curctl_close_loop  = curctl_close_loop;


    return SERVO_OK;
}

//*************************************************************************************************
//*                                   CURRENT CONTROL VAR INITIALIZATION
//*
//* Description: This function is used to initialize  current control loop module in servo system
//*              
//*
//* Arguments  : m_ctrl		is a pointer to servo system current control object        
//*
//* Returns    : SERVO_NG/initialize Failure, else/success
//*************************************************************************************************
int16_t curctl_vars_init(struct cur_ctrl *m_ctrl)
{

//initialzes varibles--------------------------------------------------------------------
    m_ctrl->id_fed    = 0;
    m_ctrl->iq_fed    = 0;
    m_ctrl->id_ref    = 0;
    m_ctrl->iq_ref    = 0;
    m_ctrl->d_intgl.l = 0;
    m_ctrl->q_intgl.l = 0;
    m_ctrl->d_kpout   = 0;
    m_ctrl->q_kpout   = 0;
    m_ctrl->ud        = 0;
    m_ctrl->uq        = 0;
    
//limitation for pi controller-----------------------------------------------------------
    m_ctrl->param.ulim_ki_d = 2147483647; //Q31-1 32767 * Q16
    m_ctrl->param.llim_ki_d = -2147483648;//-Q31

    m_ctrl->param.ulim_ki_q = 2147483647;
    m_ctrl->param.llim_ki_q = -2147483648;

    m_ctrl->param.ulim_do = 32767;        //Q15-1
    m_ctrl->param.llim_do = -32768;       //-Q15

    m_ctrl->param.ulim_qo = 32767;
    m_ctrl->param.llim_qo = -32768;

    return SERVO_OK;
}

//*************************************************************************************************
//*                                   CURRENT CONTROL MODULE INITIALIZATION
//*
//* Description: This function is used to initialize  current control loop module in servo system
//*              
//*
//* Arguments  : m_ctrl		is a pointer to servo system current control object
//*              m_id       is a pointer to d axis current feedback
//*              m_iq       is a pointer to q axis current feedback
//*              m_idr      is a pointer to d axis current reference
//*              m_iqr      is a pointer to q axis current reference    
//*              m_udc      is a pointer to d axis voltage decoupling
//*              m_uqc      is a pointer to q axis voltage decoupling    
//*              m_ud       is a pointer to d axis voltage output
//*              m_uq       is a pointer to q axis voltage output         
//*
//* Returns    : SERVO_NG/initialize Failure, else/success
//*************************************************************************************************
int16_t curctl_close_loop(struct cur_ctrl *m_ctrl ,\
                            int16_t *m_id , int16_t *m_iq ,\
                            int16_t *m_idr, int16_t *m_iqr,\
                            int16_t *m_udc, int16_t *m_uqc,\
                            int16_t *m_ud , int16_t *m_uq)
{
//temp var declare-----------------------------------------------------------------------
    int32_t ltemp;
    int64_t lltemp;
    int32_t id_err , iq_err;
//set value -----------------------------------------------------------------------------

    m_ctrl->id_ref = *m_idr;
    m_ctrl->id_fed = *m_id;

    m_ctrl->iq_ref = *m_iqr;
    m_ctrl->iq_fed = *m_iq;

//d axis PI controller calculate---------------------------------------------------------

    /*Id error*/
    ltemp = m_ctrl->id_ref - m_ctrl->id_fed;   //15000 --> Imax
    id_err = QSATLMT(ltemp , 32767, -32767);   //limit  2*Imax

    /*Kp Calculate*/
    ltemp = QMPY(m_ctrl->param.kp_d,id_err,9);
    m_ctrl->d_kpout = QSATLMT(ltemp,32767,-32767); //Ud 16384-->Vmax Q14

    /*Ki limit value calculate*/
    //DONE:add code for anti-windup (Q30)
    lltemp = ((int64_t)m_ctrl->param.ulim_do -(int64_t) m_ctrl->d_kpout);
    ltemp  = QSATLMT(lltemp,m_ctrl->param.ulim_do,0);
    ltemp  = ltemp * (1 << 16); // Q30
    m_ctrl->param.ulim_ki_d =  QMAX(ltemp , 0);

    lltemp =((int64_t)m_ctrl->param.llim_do - (int64_t)m_ctrl->d_kpout);
    ltemp = QSATLMT(lltemp,0,m_ctrl->param.llim_do);
    ltemp = ltemp * (1 << 16); // Q30
    m_ctrl->param.llim_ki_d =  QMIN(ltemp , 0);


    /*Ki Calculate*/
    ltemp = m_ctrl->d_intgl.l + QMPY(m_ctrl->param.ki_d,(8*id_err),0);//Q30
    m_ctrl->d_intgl.l = QSATLMT(ltemp,m_ctrl->param.ulim_ki_d,m_ctrl->param.llim_ki_d);

    /*d axis PI regulator output for d axis volatge Q14*/
    ltemp = m_ctrl->d_kpout + m_ctrl->d_intgl.s[1];     //Q14
    m_ctrl->ud = QSATLMT(ltemp,m_ctrl->param.ulim_do,m_ctrl->param.llim_do);

//end for d axis pi control--------------------------------------------------------------

//q axis PI controller calculate---------------------------------------------------------

    /*Iq error*/
    ltemp = m_ctrl->iq_ref - m_ctrl->iq_fed;   //15000 --> Imax
    iq_err = QSATLMT(ltemp , 32767, -32767);   //limit  2*Imax

    /*Kp Calculate*/
    ltemp = QMPY(m_ctrl->param.kp_q,iq_err,9);
    m_ctrl->q_kpout = QSATLMT(ltemp,32767,-32767); //Uq 16384-->Vmax Q14

    /*Ki limit value calculate*/
    
    //DONE:add code for anti-windup (Q30)
    lltemp = ((int64_t)m_ctrl->param.ulim_qo -(int64_t) m_ctrl->q_kpout);
    ltemp  = QSATLMT(lltemp,m_ctrl->param.ulim_qo,0);
    ltemp  = ltemp * (1 << 16); // Q30
    m_ctrl->param.ulim_ki_q =  QMAX(ltemp , 0);

    lltemp =((int64_t)m_ctrl->param.llim_qo - (int64_t)m_ctrl->q_kpout);
    ltemp = QSATLMT(lltemp,0,m_ctrl->param.llim_qo);
    ltemp = ltemp * (1 << 16); // Q30
    m_ctrl->param.llim_ki_q =  QMIN(ltemp , 0);

    /*Ki Calculate*/
    ltemp = m_ctrl->q_intgl.l + QMPY(m_ctrl->param.ki_q,(8*iq_err),0);//Q30
    m_ctrl->q_intgl.l = QSATLMT(ltemp,m_ctrl->param.ulim_ki_q,m_ctrl->param.llim_ki_q);

    /*qaxis PI regulator output for d axis volatge Q14*/
    ltemp = m_ctrl->q_kpout + m_ctrl->q_intgl.s[1];     //Q14
    m_ctrl->uq = QSATLMT(ltemp,m_ctrl->param.ulim_qo,m_ctrl->param.llim_qo);

//end for q axis pi control--------------------------------------------------------------

//decoupling for d-q axis vlotage equation and output
    ltemp = m_ctrl->ud + (*m_udc);
    *m_ud = QSATLMT(ltemp , m_ctrl->param.ulim_do,m_ctrl->param.llim_do);

    ltemp = m_ctrl->uq + (*m_uqc);
    *m_uq = QSATLMT(ltemp , m_ctrl->param.ulim_qo,m_ctrl->param.llim_qo);

    return SERVO_OK;
}


/*------------------[REFERENCE FRAME TRANSFORM FUNCITON DECALRE]-----------------------*/

int16_t dq_trans_module_init(struct dq_trans *m_trans , int16_t m_axis)
{
	
	//FIXME:if used
	(void)m_axis;
//set default value for coefficient------------------------------------------------------
	if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
	{
		m_trans->param.Kc = 5461; //Q13(2/3) 
	}
	else 
	{
		m_trans->param.Kc = 5461; //Q13(2/3) 
	}

//zero clearing--------------------------------------------------------------------------
    m_trans->mech_phase = 0;
    m_trans->elec_phase = 0;
    

    m_trans->sin_phase  = std_sin(0);
    m_trans->cos_phase  = std_cos(0);

    m_trans->sin_phase2 = std_sin(MATH_2PI_3);//2*pi/3
    m_trans->cos_phase2 = std_cos(MATH_2PI_3);

    m_trans->sin_phase4 = std_sin(MATH_4PI_3);//4*pi/3
    m_trans->cos_phase4 = std_cos(MATH_4PI_3);  

//function pointer initialization--------------------------------------------------------

    m_trans->func.fp_dq_trans_module_init = dq_trans_module_init;
    m_trans->func.fp_uvw_trans_dq         = uvw_trans_dq;
    m_trans->func.fp_dq_trans_uvw         = dq_trans_uvw;
    m_trans->func.fp_uvw_trans_alpbeta    = uvw_trans_alpbeta;
    m_trans->func.fp_alpbeta_trans_uvw    = alpbeta_trans_uvw;
    m_trans->func.fp_alpbeta_trans_dq     = alpbeta_trans_dq;
    m_trans->func.fp_dq_trans_alpbeta     = dq_trans_alpbeta;


    return SERVO_OK;
}


int16_t uvw_trans_dq(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_d , int16_t *m_q)
{
//temp var declare-----------------------------------------------------------------------
    int32_t ltemp , ltemp1;
    //FIXME:If used please delete the following code
    (void)m_w;

//set varible----------------------------------------------------------------------------
    m_trans->elec_phase = * m_phase;
    
//sin(phase) cos(phase)------------------------------------------------------------------
    m_trans->sin_phase  = std_sin(m_trans->elec_phase);
    m_trans->cos_phase  = std_cos(m_trans->elec_phase);

//sin(phase + 2*pi/3) cos(phase+ 2*pi/3--------------------------------------------------
    m_trans->sin_phase2 = std_sin(m_trans->elec_phase+MATH_2PI_3);
    m_trans->cos_phase2 = std_cos(m_trans->elec_phase+MATH_2PI_3);

//sin(phase + 4*pi/3) cos(phase+ 4*pi/3--------------------------------------------------
    m_trans->sin_phase4 = std_sin(m_trans->elec_phase+MATH_4PI_3);
    m_trans->cos_phase4 = std_cos(m_trans->elec_phase+MATH_4PI_3); 

//calculate d axis-----------------------------------------------------------------------
    ltemp = m_trans->cos_phase - m_trans->cos_phase2;
    ltemp = QMPY(ltemp , (*m_u) , 15);

    ltemp1 = m_trans->cos_phase4 - m_trans->cos_phase2;
    ltemp1 = QMPY(ltemp1 , (*m_v) , 15);

    ltemp = ltemp + ltemp1;

    *m_d = QMPY(m_trans->param.Kc , ltemp , 13);
//calculate q axis-----------------------------------------------------------------------
    ltemp = m_trans->sin_phase2 - m_trans->sin_phase;
    ltemp = QMPY(ltemp , (*m_u) , 15);

    ltemp1 = m_trans->sin_phase2 - m_trans->sin_phase4;
    ltemp1 = QMPY(ltemp1 , (*m_v) , 15);

    ltemp = ltemp + ltemp1;

    *m_q = QMPY(m_trans->param.Kc , ltemp , 13);

    return SERVO_OK;
}


int16_t dq_trans_uvw(struct dq_trans *m_trans , uint16_t * m_phase ,\
                            int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                            int16_t *m_d , int16_t *m_q)
{
//temp var declare-----------------------------------------------------------------------
    int32_t ltemp , ltemp1;

//set varible----------------------------------------------------------------------------
    m_trans->elec_phase = * m_phase;
    
//sin(phase) cos(phase)------------------------------------------------------------------
    m_trans->sin_phase  = std_sin(m_trans->elec_phase);
    m_trans->cos_phase  = std_cos(m_trans->elec_phase);

//sin(phase + 2*pi/3) cos(phase+ 2*pi/3--------------------------------------------------
    // m_trans->sin_phase2 = std_sin(m_trans->elec_phase+MATH_2PI_3);
    // m_trans->cos_phase2 = std_cos(m_trans->elec_phase+MATH_2PI_3);

//sin(phase + 4*pi/3) cos(phase+ 4*pi/3--------------------------------------------------
    m_trans->sin_phase4 = std_sin(m_trans->elec_phase+MATH_4PI_3);
    m_trans->cos_phase4 = std_cos(m_trans->elec_phase+MATH_4PI_3); 

//u axis---------------------------------------------------------------------------------

    ltemp   = QMPY(m_trans->cos_phase , (*m_d),15);
    ltemp1  = QMPY(m_trans->sin_phase , (*m_q),15);
    *m_u     = ltemp - ltemp1;

//v axis---------------------------------------------------------------------------------

    ltemp   = QMPY(m_trans->cos_phase4 , (*m_d),15);
    ltemp1  = QMPY(m_trans->sin_phase4 , (*m_q),15);
    *m_v     = ltemp - ltemp1;

//w axis---------------------------------------------------------------------------------

    // ltemp   = QMPY(m_trans->cos_phase2 , (*m_d),15);
    // ltemp1  = QMPY(m_trans->sin_phase2 , (*m_q),15);
    *m_w     = -(*m_u) - (*m_v);    

    return SERVO_OK;
}



int16_t uvw_trans_alpbeta(struct dq_trans *m_trans ,\
                                int16_t *m_u , int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_alpha , int16_t *m_beta)
{
	//FIXME:if used
	(void)m_trans;
	(void)m_w;
//temp var declare-----------------------------------------------------------------------
    int32_t ltemp , ltemp1;

//alpha axis-----------------------------------------------------------------------------
    *m_alpha = *m_u;

//beta axis------------------------------------------------------------------------------
    ltemp  = QMPY(MATH_SQRT3_3,(*m_u),13);
    ltemp1 = QMPY(MATH_SQRT3_3,(*m_v),12);

    *m_beta = ltemp + ltemp1;


    return SERVO_OK;
}


int16_t alpbeta_trans_uvw(struct dq_trans *m_trans ,\
                                int16_t *m_u ,int16_t *m_v , int16_t *m_w ,\
                                int16_t *m_alpha , int16_t *m_beta)
{
	(void)m_trans;
//temp var declare-----------------------------------------------------------------------
    int32_t ltemp;

//u axis---------------------------------------------------------------------------------
    *m_u = *m_alpha;

//v axis---------------------------------------------------------------------------------
    ltemp = QMPY((*m_beta),MATH_SQRT3,13) - (*m_alpha);
    *m_v  = (ltemp >> 1);

//w axis---------------------------------------------------------------------------------
    *m_w     = -(*m_u) - (*m_v);    

    return SERVO_OK;
}


int16_t alpbeta_trans_dq(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_alpha ,int16_t *m_beta ,\
                                int16_t *m_d , int16_t *m_q)
{

//temp var declare-----------------------------------------------------------------------
    int32_t ltemp , ltemp1;

//set varible----------------------------------------------------------------------------
    m_trans->elec_phase = * m_phase;
    
//sin(phase) cos(phase)------------------------------------------------------------------
    m_trans->sin_phase  = std_sin(m_trans->elec_phase);
    m_trans->cos_phase  = std_cos(m_trans->elec_phase);

//calculate d axis-----------------------------------------------------------------------
    ltemp   = QMPY(m_trans->cos_phase , (*m_alpha),15);
    ltemp1  = QMPY(m_trans->sin_phase , (*m_beta) ,15);

    *m_d    = ltemp + ltemp1;

//calculate q axis-----------------------------------------------------------------------
    ltemp   = QMPY(m_trans->sin_phase , (*m_alpha),15);
    ltemp1  = QMPY(m_trans->cos_phase , (*m_beta) ,15);

    *m_q     =  ltemp1 - ltemp;

    return SERVO_OK;
}


int16_t dq_trans_alpbeta(struct dq_trans *m_trans , uint16_t * m_phase ,\
                                int16_t *m_alpha ,int16_t *m_beta ,\
                                int16_t *m_d , int16_t *m_q)
{
//temp var declare-----------------------------------------------------------------------
    int32_t ltemp , ltemp1;

//set varible----------------------------------------------------------------------------
    m_trans->elec_phase = * m_phase;
    
//sin(phase) cos(phase)------------------------------------------------------------------
    m_trans->sin_phase  = std_sin(m_trans->elec_phase);
    m_trans->cos_phase  = std_cos(m_trans->elec_phase);

//calculate alpha axis-------------------------------------------------------------------
    ltemp   = QMPY(m_trans->cos_phase , (*m_d),15);
    ltemp1  = QMPY(m_trans->sin_phase , (*m_q),15);

    *m_alpha    = ltemp - ltemp1;

//calculate beta axis--------------------------------------------------------------------
    ltemp   = QMPY(m_trans->sin_phase , (*m_d),15);
    ltemp1  = QMPY(m_trans->cos_phase , (*m_q),15);

    *m_beta     =  ltemp1 + ltemp;

    return SERVO_OK;
}


/*--------------[VOLTAGE NON-INTERFERENCE COMPENsator FUNCITON DECALRE]-----------------*/

int16_t decoup_voltage_comp_init(struct dcp_cop *m_dcop , int16_t m_axis)
{

	//int16_t rtn = SERVO_FALSE;
//set mask flag--------------------------------------------------------------------------
    if (SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:get mask flag from external memory
		sev_param_read16(OBJ_MEM_200A_01_ADDR, (uint16_t *)&m_dcop->param.mask_flag.all,  m_axis);
		sev_param_read16(OBJ_MEM_200A_02_ADDR, (uint16_t *)&m_dcop->param.Tfil,  m_axis);

    }
    else
    {
        //all default
        m_dcop->param.mask_flag.all         = 0xFF;
		m_dcop->param.mask_flag.bit.EQU_SEL = 0;
        m_dcop->param.Tfil                  = 0x40;
    }


//set variable---------------------------------------------------------------------------
    m_dcop->v_flux = 0;
    m_dcop->vd_r   = 0;
    m_dcop->vq_r   = 0;
    m_dcop->vd_we  = 0;
    m_dcop->vq_we  = 0;

    m_dcop->id_fil.l = 0;
    m_dcop->iq_fil.l = 0;
    m_dcop->id_pre   = 0;
    m_dcop->iq_pre   = 0;

//set function pointer-------------------------------------------------------------------
    m_dcop->func.fp_decoup_voltage_comp_init = decoup_voltage_comp_init;
    m_dcop->func.fp_decoup_voltage_var_init  = decoup_voltage_var_init;
    m_dcop->func.fp_decoup_voltage_comp      = decoup_voltage_comp;
    
    return SERVO_OK;
}

int16_t decoup_voltage_var_init(struct dcp_cop *m_dcop)
{

//set variable zero----------------------------------------------------------------------
    m_dcop->v_flux = 0;
    m_dcop->vd_r   = 0;
    m_dcop->vq_r   = 0;
    m_dcop->vd_we  = 0;
    m_dcop->vq_we  = 0;

    m_dcop->id_fil.l = 0;
    m_dcop->iq_fil.l = 0;
    m_dcop->id_pre   = 0;
    m_dcop->iq_pre   = 0;

    return SERVO_OK;

}

int16_t decoup_voltage_comp(struct dcp_cop *m_dcop ,motor_params_t* m_mot ,\
                                        cur_ctrl_t *m_curctl ,resv_enc_t *m_resv ,\
                                        int16_t *m_udc ,int16_t *m_uqc)
{

//temp var declare-----------------------------------------------------------------------
    int16_t m_id ,m_iq;
    int32_t ltemp , ltemp1;
    int32_t ltemp2 , ltemp3;

//current selection----------------------------------------------------------------------
    
    if(0 == m_dcop->param.mask_flag.bit.CUR_SEL)
    {
        m_id = m_curctl->id_fed;
        m_iq = m_curctl->iq_fed;
    }
    else
    {
        m_id = m_curctl->id_ref;
        m_iq = m_curctl->iq_ref;
    }

    //DONE:motor speed maybe need to multiply by pairs of poles
////calculate d axis voltage --------------------------------------------------------------
//    m_dcop->vd_r = QMPY(m_mot->Rc , m_id , 15);                 //R*Id
    
//    ltemp = QMPY(m_mot->LQc,m_resv->mot_spd , 20);              //We * Lq * Iq
//    m_dcop->vd_we = QMPY(ltemp , m_iq , 20) * m_mot->PPN;

//    ltemp = m_dcop->vd_r - m_dcop->vd_we;                   

////calcualte q axis voltage --------------------------------------------------------------
//    m_dcop->vq_r = QMPY(m_mot->Rc , m_iq , 15);                 //R * Iq

//    ltemp1 = QMPY(m_mot->LDc,m_resv->mot_spd , 20);             //We * Ld * Id
//    m_dcop->vq_we = QMPY(ltemp1 , m_id , 20)* m_mot->PPN;

//    m_dcop->v_flux = QMPY(m_resv->mot_spd , m_mot->PHIc , 15) * m_mot->PPN;  //We *flux 

//    ltemp1 = m_dcop->vq_r + m_dcop->vq_we + m_dcop->v_flux; 

//calculate d axis voltage --------------------------------------------------------------
    m_dcop->vd_r = QMPY(m_mot->Rc , m_id , 15);                 //R*Id
    
    ltemp = QMPY(m_mot->LQc,m_resv->mot_spd , 20);              //We * Lq * Iq
    m_dcop->vd_we = QMPY(ltemp , m_iq , 20) * m_mot->PPN;

    ltemp = m_dcop->vd_r - m_dcop->vd_we;                   

//calcualte q axis voltage --------------------------------------------------------------
    m_dcop->vq_r = QMPY(m_mot->Rc , m_iq , 15);                 //R * Iq

    ltemp1 = QMPY(m_mot->LDc,m_resv->mot_spd , 20);             //We * Ld * Id
    m_dcop->vq_we = QMPY(ltemp1 , m_id , 20)* m_mot->PPN;

    m_dcop->v_flux = QMPY(m_resv->mot_spd , m_mot->PHIc , 15);  //Wr *flux 

    ltemp1 = m_dcop->vq_r + m_dcop->vq_we + m_dcop->v_flux; 
//the voltage equation section-----------------------------------------------------------
    if(0 == m_dcop->param.mask_flag.bit.EQU_SEL)
    {
        //DONE:complete voltage compensation
        //D current filter
        ltemp2 = m_curctl->id_ref - m_dcop->id_fil.s[1];
        ltemp2 = QSATLMT(ltemp2,32767,-32768);
        ltemp3 = (ltemp2 * m_dcop->param.Tfil) << 2;    //Q16
        m_dcop->id_fil.l = ltemp3 + m_dcop->id_fil.l;

        //Q current filter
        ltemp2 = m_curctl->iq_ref - m_dcop->iq_fil.s[1];
        ltemp2 = QSATLMT(ltemp2,32767,-32768);
        ltemp3 = (ltemp2 * m_dcop->param.Tfil) << 2;    //Q16
        m_dcop->iq_fil.l = ltemp3 + m_dcop->iq_fil.l;

        //Di /Dt * Ld calculate
        ltemp2 = m_dcop->id_fil.s[1]  - m_dcop->id_pre;
        m_dcop->id_pre = m_dcop->id_fil.s[1];
        ltemp3 = QMPY(ltemp2 , m_mot->LDt , 9);
        m_dcop->vd_l = ltemp3;
        *m_udc = QSATLMT((ltemp + ltemp3) , 32767,-32768);


        //Di /Dt * Lq calculate
        ltemp2 = m_dcop->iq_fil.s[1]  - m_dcop->iq_pre;
        m_dcop->iq_pre = m_dcop->iq_fil.s[1];
        ltemp3 = QMPY(ltemp2 , m_mot->LQt , 9);
        m_dcop->vq_l = ltemp3;
        *m_uqc = QSATLMT((ltemp1 + ltemp3) , 32767,-32768);
    }
    else
    {
        //do not complete the equation
        *m_udc = QSATLMT(ltemp , 32767,-32768);
        *m_uqc = QSATLMT(ltemp1 , 32767,-32768);
    }

    return SERVO_OK;
}


/*----------------------[SPACE VECTORY PULES WIDTH MODULATION]--------------------------*/

int16_t svpwm_module_init(struct svpwm *m_svpwm,motor_params_t *m_mot,\
                            driver_output_t* m_drv, int16_t m_axis)
{

//set mask flag and parameters-----------------------------------------------------------
    if (SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:get mask flag from external memory
		sev_param_read16(OBJ_MEM_2009_01_ADDR, (uint16_t *)&m_svpwm->param.mask_flag.all,  m_axis);
		sev_param_read16(OBJ_MEM_2009_02_ADDR, (uint16_t *)&m_svpwm->param.vol_ulim,  m_axis);
		sev_param_read16(OBJ_MEM_2009_03_ADDR, (uint16_t *)&m_svpwm->param.vol_llim,  m_axis);

    }
    else
    {

        m_svpwm->param.mask_flag.all          = 0xFF;     //CSVPWM
		m_svpwm->param.mask_flag.bit.CNT_TYPE = 0;
        m_svpwm->param.vol_ulim               = 18907;    //1.154*Q14
        m_svpwm->param.vol_llim               = -18907;   //-1.154*Q14
    }

    //get driver information
    m_svpwm->param.svpwm_clk            = m_drv->pwm_clk;
    m_svpwm->param.svpwm_cnt            = m_drv->pwm_cnt;
    m_svpwm->param.svpwm_fre            = m_drv->param.pwm_fre;
    m_svpwm->param.svpwm_cnt_half       = m_drv->pwm_cnt >> 1;
    m_svpwm->param.dead_time            = m_drv->pwm_dt_cnt;

    //calculate wave coefficient
    m_svpwm->param.ksvpwm = QMPY(MATH_SQRT3,m_mot->Vmax,3);     //Q10

    //DONE:the low limitation is related to dead time
    // m_svpwm->param.svpwm_llim = ((m_svpwm->param.dead_time *\
    //                               m_svpwm->param.svpwm_clk) >> 1)/10;
    // m_svpwm->param.svpwm_ulim = m_svpwm->param.svpwm_cnt - m_svpwm->param.svpwm_llim;

    m_svpwm->param.svpwm_llim    = m_svpwm->param.dead_time;
    m_svpwm->param.svpwm_ulim    = m_svpwm->param.svpwm_cnt - m_svpwm->param.svpwm_llim;
    
//initialzes varibles--------------------------------------------------------------------
    m_svpwm->sec_num = 0;
    m_svpwm->ta      = m_svpwm->param.svpwm_cnt_half;
    m_svpwm->tb      = m_svpwm->param.svpwm_cnt_half;
    m_svpwm->tc      = m_svpwm->param.svpwm_cnt_half;

//initialzes function pointer------------------------------------------------------------
    m_svpwm->func.fp_svpwm_module_init = svpwm_module_init;
    m_svpwm->func.fp_svpwm_var_init    = svpwm_var_init;
    m_svpwm->func.fp_svpwm             = svpwm;
  
    return SERVO_OK;
}


int16_t svpwm_var_init(struct svpwm *m_svpwm)
{
//initialzes varibles--------------------------------------------------------------------
    m_svpwm->sec_num = 0;
    m_svpwm->ta      = m_svpwm->param.svpwm_cnt_half;
    m_svpwm->tb      = m_svpwm->param.svpwm_cnt_half;
    m_svpwm->tc      = m_svpwm->param.svpwm_cnt_half;

    return SERVO_OK;
}

/*----------------------------svpwm voltage over modulation----------------------------*/
static void svpwm_modulation(int32_t *m_T1 , int32_t *m_T2)
{
    int32_t P1 = *m_T1;
    int32_t P2 = *m_T2;

    int32_t Psum = P1 + P2;
	
	//first
    P1 = 16384 * P1 / Psum;
    P2 = 16384 * P2 / Psum;
	
	//second
    if(Psum > 18907) //T1+T2 > 1.154
    {
        int32_t PsumDelta = Psum - 18907;
        if(P1 > P2)
        {
            if(P2 < PsumDelta)
            {
                P2 = 0;
                P1 = 16384;
            }
            else
            {
                P2 -= PsumDelta;
                P1 += PsumDelta;
            }
        }
        else
        {
            if(P1 < PsumDelta)
            {
                P1 = 0;
                P2 = 16384;
            }
            else
            {
                P1 -= PsumDelta;
                P2 += PsumDelta;
            }
        }
    }

    *m_T1 = P1;
    *m_T2 = P2;

}

#define SVPWM_MODE (0)

int16_t svpwm(struct svpwm *m_svpwm,dq_trans_t *m_trans,int16_t*m_vbus,\
                            int16_t *m_ud , int16_t *m_uq)
{

//variables declare----------------------------------------------------------------------
    int16_t u_alpha , u_beta , ud , uq , u_bus;
    // int16_t sin_phase, cos_phase;
    int32_t ltemp , ltemp1;

    int32_t U1 , U2 , U3 , P1 , P2;
    uint32_t PHA , PHB , PHC;
    uint16_t A, B , C , N;

//calculate alpha beta axis voltage------------------------------------------------------

    //voltage modulation limitation

    //FIXME:maybe need to change location
    ud = QSATLMT((*m_ud),m_svpwm->param.vol_ulim,m_svpwm->param.vol_llim);
    uq = QSATLMT((*m_uq),m_svpwm->param.vol_ulim,m_svpwm->param.vol_llim);

    ltemp   = QMPY(m_trans->cos_phase , ud , 15);
    ltemp1  = QMPY(m_trans->sin_phase , uq , 15);
    u_alpha = ltemp - ltemp1;

    ltemp   = QMPY(m_trans->sin_phase , ud , 15);
    ltemp1  = QMPY(m_trans->cos_phase , uq , 15);
    u_beta  = ltemp1 + ltemp;

	m_svpwm->v_alpha = u_alpha;
	m_svpwm->v_beta  = u_beta;
	
    u_bus  = *m_vbus;
//calculate U1 U2 U3 [Q14] and sector number---------------------------------------------
    //MATH_SQRT3 Q13
    U1 =  u_beta;        
    U2 =  QMPY(MATH_SQRT3,u_alpha,14) - (u_beta >> 1);
    U3 = -QMPY(MATH_SQRT3,u_alpha,14) - (u_beta >> 1);
    
    A = (U1 > 0) ? 1 : 0; 
    B = (U2 > 0) ? 1 : 0; 
    C = (U3 > 0) ? 1 : 0; 
    
    N = ((C << 2) | (B << 1) | A);

//calculate wave coefficient-------------------------------------------------------------
    if(0 == u_bus)
    {
        ltemp = 1;
    }
    else
    {
		//DONE:Vbus unit 0.1V
        ltemp = m_svpwm->param.ksvpwm *10/ u_bus;
    }

//the vector that appear firstly called P1
//the vector that appear secondly called P2

#if (SVPWM_MODE == 0)
//calculate duty ------------------------------------------------------------------------
   switch(N)
    {
        case 3:
        {
            
            P1 = QMPY(ltemp , U2 , 10);     //Q14
            P2 = QMPY(ltemp , U1 , 10);
            
            //voltage over modulation
            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->param.mask_flag.bit.PWM_TYPE)
            {
                //three phase
                PHA = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);

            }
            else
            {
                //three phase
                PHA = m_svpwm->param.svpwm_cnt;
                PHB = QMPY((16384 - P1) , m_svpwm->param.svpwm_cnt , 14);
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt, 14);
            }

            m_svpwm->sec_num = 1;
            break;
        }
        case 1:
        {
            
            P1 = QMPY(ltemp , (U3 + U1) , 10);//Q14
            P2 = QMPY(ltemp , (U2 + U1) , 10);
            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->param.mask_flag.bit.PWM_TYPE)
            {
                //three phase
                PHA = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
 
            }
            else
            {
                //three phase
                PHA = QMPY((16384 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHB = m_svpwm->param.svpwm_cnt;
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
            }

            m_svpwm->sec_num = 2;
            break;
        }
        case 5:
        {

            P1 = QMPY(ltemp , U1 , 10);//Q14
            P2 = QMPY(ltemp , U3 , 10);

            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->param.mask_flag.bit.PWM_TYPE)
            {
                //three phase
                PHA = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);

            }
            else
            {
                //three phase
                PHA =QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHB = m_svpwm->param.svpwm_cnt;
                PHC =  QMPY((16384 - P1) , m_svpwm->param.svpwm_cnt , 14);
            }

            m_svpwm->sec_num = 3;
            break;
        }
        case 4:
        {

            P1 = QMPY(ltemp , (-U1) , 10);
            P2 = QMPY(ltemp , (U3 + U1) , 10);
 
            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->param.mask_flag.bit.PWM_TYPE)
            {
                //three phase
                PHA = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);


            }
            else
            {
                //three phase
                PHA =QMPY((16384 - P1- P2) , m_svpwm->param.svpwm_cnt , 14);
                PHB = QMPY((16384 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHC = m_svpwm->param.svpwm_cnt;
            }

            m_svpwm->sec_num = 4;
            break;
        }
        case 6:
        {

            P1 = QMPY(ltemp , U3 , 10);
            P2 = QMPY(ltemp , U2 , 10);

            if(P1+P2 >16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->param.mask_flag.bit.PWM_TYPE)
            {
                //three phase
                PHA = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);


            }
            else
            {
                //three phase
                PHA = QMPY((16384 - P1) , m_svpwm->param.svpwm_cnt , 14);
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHC = m_svpwm->param.svpwm_cnt;
            }

            m_svpwm->sec_num = 5;
            break;
        }
        case 2:
        {

            P1 = QMPY(ltemp , (U2+U1) , 10);
            P2 = QMPY(ltemp , (-U1) , 10);

            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->param.mask_flag.bit.PWM_TYPE)
            {
                //three phase
                PHA = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);


            }
            else
            {
                //three phase
                PHA = m_svpwm->param.svpwm_cnt;
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHC = QMPY((16384 - P2) , m_svpwm->param.svpwm_cnt , 14);
            }

            m_svpwm->sec_num = 6;
            break;
        }
        default:
            PHA = m_svpwm->param.svpwm_cnt_half;
            PHB = m_svpwm->param.svpwm_cnt_half;
            PHC = m_svpwm->param.svpwm_cnt_half;
            break;
    }

    //DONE:The count value is related to the PWM wave mode

     if(1 == m_svpwm->param.mask_flag.bit.CNT_TYPE)
     {

         m_svpwm->ta = QSATLMT(PHA,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
         m_svpwm->tb = QSATLMT(PHB,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
         m_svpwm->tc = QSATLMT(PHC,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);

         m_svpwm->ta = m_svpwm->param.svpwm_cnt - m_svpwm->ta;
         m_svpwm->tb = m_svpwm->param.svpwm_cnt - m_svpwm->tb;
         m_svpwm->tc = m_svpwm->param.svpwm_cnt - m_svpwm->tc;

     }
     else
    {
		
        m_svpwm->ta = QSATLMT(PHA,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
        m_svpwm->tb = QSATLMT(PHB,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
        m_svpwm->tc = QSATLMT(PHC,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);

    }

#elif (SVPWM_MODE == 1)
//calculate duty ------------------------------------------------------------------------
   switch(N)
    {
        case 3:
        {
            
            //P1 = QMPY(ltemp , U2 , 10);     //Q14
            //P2 = QMPY(ltemp , U1 , 10);

			P1 = QMPY(ltemp , U1 , 10);
			P2 = QMPY(ltemp , U2 , 10);
            
            //voltage over modulation
            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->mask_flag.bit.PWM_TYPE)
            {
                //three phase
                //PHA = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHB = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);

                PHA = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
            }
            else
            {
                //three phase
                PHA = m_svpwm->param.svpwm_cnt;
                PHB = QMPY((16384 - P1) , m_svpwm->param.svpwm_cnt , 14);
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt, 14);
            }

            m_svpwm->sec_num = 1;
            break;
        }
        case 1:
        {
            
            P1 = QMPY(ltemp , (U2 + U1) , 10);//Q14
            P2 = QMPY(ltemp , (U3 + U1) , 10);
            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->mask_flag.bit.PWM_TYPE)
            {
                //three phase
                //PHA = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHB = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
 
                PHA = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
            }
            else
            {
                //three phase
                PHA = QMPY((16384 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHB = m_svpwm->param.svpwm_cnt;
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
            }

            m_svpwm->sec_num = 2;
            break;
        }
        case 5:
        {

            //P1 = QMPY(ltemp , U1 , 10);//Q14
            //P2 = QMPY(ltemp , U3 , 10);

            P1 = QMPY(ltemp , U3 , 10);//Q14
            P2 = QMPY(ltemp , U1 , 10);

            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->mask_flag.bit.PWM_TYPE)
            {
                //three phase
                //PHA = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHB = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHC = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);

                PHA = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
            }
            else
            {
                //three phase
                PHA =QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHB = m_svpwm->param.svpwm_cnt;
                PHC =  QMPY((16384 - P1) , m_svpwm->param.svpwm_cnt , 14);
            }

            m_svpwm->sec_num = 3;
            break;
        }
        case 4:
        {

            //P1 = QMPY(ltemp , (U3 + U1) , 10);
            //P2 = QMPY(ltemp , (-U1) , 10);
			P1 = QMPY(ltemp , (U3 + U1) , 10);
            P2 = QMPY(ltemp , (-U1) , 10);		 
            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->mask_flag.bit.PWM_TYPE)
            {
                //three phase
                //PHA = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHB = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHC = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);

                PHA = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);

            }
            else
            {
                //three phase
                PHA =QMPY((16384 - P1- P2) , m_svpwm->param.svpwm_cnt , 14);
                PHB = QMPY((16384 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHC = m_svpwm->param.svpwm_cnt;
            }

            m_svpwm->sec_num = 4;
            break;
        }
        case 6:
        {

            P1 = QMPY(ltemp , U2 , 10);
            P2 = QMPY(ltemp , U3 , 10);

            if(P1+P2 >16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->mask_flag.bit.PWM_TYPE)
            {
                //three phase
                //PHA = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHC = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);

				PHA = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
            }
            else
            {
                //three phase
                PHA = QMPY((16384 - P1) , m_svpwm->param.svpwm_cnt , 14);
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHC = m_svpwm->param.svpwm_cnt;
            }

            m_svpwm->sec_num = 5;
            break;
        }
        case 2:
        {

            P1 = QMPY(ltemp , (-U1) , 10);
            P2 = QMPY(ltemp , (U2+U1) , 10);

            if(P1+P2 > 16384)
                svpwm_modulation(&P1 , &P2);

            if(1 == m_svpwm->mask_flag.bit.PWM_TYPE)
            {
                //three phase
                //PHA = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                //PHC = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);


                PHA = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHB = QMPY((16384 + P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
                PHC = QMPY((16384 - P1 + P2) , m_svpwm->param.svpwm_cnt_half , 14);
            }
            else
            {
                //three phase
                PHA = m_svpwm->param.svpwm_cnt;
                PHB = QMPY((16384 - P1 - P2) , m_svpwm->param.svpwm_cnt , 14);
                PHC = QMPY((16384 - P2) , m_svpwm->param.svpwm_cnt , 14);
            }

            m_svpwm->sec_num = 6;
            break;
        }
        default:
            PHA = m_svpwm->param.svpwm_cnt_half;
            PHB = m_svpwm->param.svpwm_cnt_half;
            PHC = m_svpwm->param.svpwm_cnt_half;
            break;
    }

    //DONE:The count value is related to the PWM wave mode

     if(1 == m_svpwm->mask_flag.bit.CNT_TYPE)
     {

         m_svpwm->ta = QSATLMT(PHA,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
         m_svpwm->tb = QSATLMT(PHB,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
         m_svpwm->tc = QSATLMT(PHC,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);

         m_svpwm->ta = m_svpwm->param.svpwm_cnt - m_svpwm->ta;
         m_svpwm->tb = m_svpwm->param.svpwm_cnt - m_svpwm->tb;
         m_svpwm->tc = m_svpwm->param.svpwm_cnt - m_svpwm->tc;

     }
     else
    {
		
        m_svpwm->ta = QSATLMT(PHA,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
        m_svpwm->tb = QSATLMT(PHB,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);
        m_svpwm->tc = QSATLMT(PHC,m_svpwm->param.svpwm_ulim,m_svpwm->param.svpwm_llim);

    }

#endif

    return SERVO_OK;

}


/*-------------------------[DEAD-TIME VOLTAGE COMPENSATION]----------------------------*/
//TEST:need test the dead zone
int16_t dead_zone_module_init(struct dead_zone_cmp *m_dead,\
                                            svpwm_t *m_svpwm , int16_t m_axis)
{
//set mask flag and parameters-----------------------------------------------------------
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //TODO:get mask flag from external memory
		sev_param_read16(OBJ_MEM_200B_01_ADDR, (uint16_t *)&m_dead->param.i_sw,  m_axis);
		sev_param_read16(OBJ_MEM_200B_02_ADDR, (uint16_t *)&m_dead->param.i_sp,  m_axis);
    }
    else
    {
        m_dead->param.i_sw = 10;	//2%
        m_dead->param.i_sp = 10;   //10%
    }
    
//calculate coefficient------------------------------------------------------------------
    //-------------------------------------------------------------------------------
    //             i_sw      
    // od_lvl  = --------- * 15000
    //             100         
    //-------------------------------------------------------------------------------
    m_dead->param.od_lvl = 150 * m_dead->param.i_sw;

    //-------------------------------------------------------------------------------
    //                 1              2^8*2^13       139810
    // slope  = --------------- * -------------- = -----------
    //             i_sp/1000           15000          i_sp
    //-------------------------------------------------------------------------------
    if(0 == m_dead->param.i_sp)
    {
        m_dead->param.slope  = 0;
    }
    else
    {
        m_dead->param.slope  = 139810 / m_dead->param.i_sp;
    }
    
    //-------------------------------------------------------------------------------
    //                   dead time(us)      1         clock(MHz)
    // compensation  = --------------- * ----- * ------------------
    //                   1/pwm_clk(MHz)     2        pwm_clk(MHz)
    //-------------------------------------------------------------------------------
    m_dead->param.comp   = m_svpwm->param.svpwm_llim >> 1;
    //m_dead->param.comp   = m_svpwm->param.svpwm_llim;

    m_dead->param.dt_ulim = m_svpwm->param.svpwm_cnt;
    m_dead->param.dt_llim = 0;


//set function---------------------------------------------------------------------------
    m_dead->func.fp_dead_zone_module_init = dead_zone_module_init;
    m_dead->func.fp_dead_zone_comp        = dead_zone_comp;
    return SERVO_OK;
}
        
int16_t dead_zone_comp(struct dead_zone_cmp *m_dead,\
                                    dq_trans_t *m_tran ,svpwm_t *m_svpwm,\
                                    cur_ctrl_t*m_ctrl, adc_measure_t *m_adc,\
                                    uint32_t *m_da,uint32_t *m_db,uint32_t *m_dc)
{
//variables declare----------------------------------------------------------------------
    int16_t ltemp;
    uint32_t lltemp,lltemp1,lltemp2;
    int16_t iu , iv , iw;

//calculate iuvw reference---------------------------------------------------------------

    iu = QMPY(m_ctrl->id_ref,m_tran->cos_phase,15) -\
         QMPY(m_ctrl->iq_ref,m_tran->sin_phase,15);

    iv = QMPY(m_ctrl->id_ref,m_tran->cos_phase4,15) -\
         QMPY(m_ctrl->iq_ref,m_tran->sin_phase4,15);

    iw = -iu - iv;
//select current-------------------------------------------------------------------------

    if(QABS(iu) > QABS(m_dead->param.od_lvl))
    {
        iu = m_adc->ia;
    }

    if(QABS(iv) > QABS(m_dead->param.od_lvl))
    {
        iv = m_adc->ib;
    }

    if(QABS(iw) > QABS(m_dead->param.od_lvl))
    {
        iw = -m_adc->ia - m_adc->ib;
    }

//select compensation mode---------------------------------------------------------------
    if(m_dead->param.slope == 0)
    {
//rectangle------------------------------------------------------------------------------
        ltemp = QSATLMT(iu , 1 , -1);
        m_dead->dcu = m_dead->param.comp * ltemp;

        ltemp = QSATLMT(iv , 1 , -1);
        m_dead->dcv = m_dead->param.comp * ltemp;

        ltemp = QSATLMT(iw , 1 , -1);
        m_dead->dcw = m_dead->param.comp * ltemp;

    }
    else
    {
//trapezoid------------------------------------------------------------------------------
        ltemp = QMPY(iu,m_dead->param.slope , 8);
        ltemp = QSATLMT(ltemp,8192,-8192);
        m_dead->dcu = QMPY(ltemp,m_dead->param.comp,13);

        ltemp = QMPY(iv,m_dead->param.slope , 8);
        ltemp = QSATLMT(ltemp,8192,-8192);
        m_dead->dcv = QMPY(ltemp,m_dead->param.comp,13);

        ltemp = QMPY(iw,m_dead->param.slope , 8);
        ltemp = QSATLMT(ltemp,8192,-8192);
        m_dead->dcw = QMPY(ltemp,m_dead->param.comp,13);
        
    }

//svpwm duty-----------------------------------------------------------------------------
    //lltemp  = m_svpwm->ta;
    //lltemp1 = m_svpwm->tb;
    //lltemp2 = m_svpwm->tc;

//if duty != 0 and duty != 100%----------------------------------------------------------
    //FIXME:the sign maybe is wrong + / -
    //if((lltemp != m_svpwm->param.svpwm_llim) && (lltemp != m_svpwm->param.svpwm_ulim))
    {
        lltemp = m_svpwm->ta + m_dead->dcu;
        lltemp = QSATLMT(lltemp , m_dead->param.dt_ulim,m_dead->param.dt_llim);
    }
       
    //if((lltemp1 != m_svpwm->param.svpwm_llim) && (lltemp1 != m_svpwm->param.svpwm_ulim))
    {
        lltemp1 = m_svpwm->tb + m_dead->dcv;
        lltemp1 = QSATLMT(lltemp1 , m_dead->param.dt_ulim,m_dead->param.dt_llim);
    } 

   //if((lltemp2 != m_svpwm->param.svpwm_llim) && (lltemp2 != m_svpwm->param.svpwm_ulim))
    {
        lltemp2 = m_svpwm->tc + m_dead->dcw;
        lltemp2 = QSATLMT(lltemp2 , m_dead->param.dt_ulim,m_dead->param.dt_llim);
    }

//output---------------------------------------------------------------------------------
    *m_da = lltemp;
    *m_db = lltemp1;
    *m_dc = lltemp2;

    return SERVO_OK;

}


/*-----------------------[CURRENT REFERENCE LOW PASS FILTER]---------------------------*/
int16_t dqr_filter_module_init(struct idqr_filter *m_filter ,\
                                            motor_params_t *m_mot , int16_t m_axis)
{
	(void)m_axis;
//variables------------------------------------------------------------------------------
    int32_t ltemp;
//set mask flag and parameters-----------------------------------------------------------

    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:get mask flag from external memory
		sev_param_read16(OBJ_MEM_2006_01_ADDR, (uint16_t *)&m_filter->param.maskflag.all, m_axis);
		sev_param_read16(OBJ_MEM_2006_02_ADDR, (uint16_t *)&m_filter->param.tfd, m_axis);
		sev_param_read16(OBJ_MEM_2006_03_ADDR, (uint16_t *)&m_filter->param.tfq, m_axis);
		sev_param_read16(OBJ_MEM_2006_04_ADDR, (uint16_t *)&m_filter->param.kfd, m_axis);
		sev_param_read16(OBJ_MEM_2006_05_ADDR, (uint16_t *)&m_filter->param.kfq, m_axis);
    }
    else
    {
		//FIXME
        m_filter->param.maskflag.all = 0x00;
        m_filter->param.tfd          = 200;
        m_filter->param.tfq          = 200;
    }

//calculate coefficient------------------------------------------------------------------
    ltemp = ((int32_t)m_filter->param.tfd * 1000)+ (int32_t)m_mot->TS;  //TS+TF [ns] 
    m_filter->param.kfd = QDIV(m_mot->TS,ltemp,14);

    ltemp = ((int32_t)m_filter->param.tfq * 1000)+ (int32_t)m_mot->TS;  //TS+TF [ns] 
    m_filter->param.kfq = QDIV(m_mot->TS,ltemp,14);

//set variable---------------------------------------------------------------------------

    m_filter->dout.l = 0;
    m_filter->qout.l = 0;

//set functions--------------------------------------------------------------------------

    m_filter->func.fp_dqr_filter_module_init = dqr_filter_module_init;
    m_filter->func.fp_dqr_filter_var_init    = dqr_filter_var_init;
    m_filter->func.fp_dqr_filter             = dqr_filter;

    return SERVO_OK;
}

int16_t dqr_filter_var_init(struct idqr_filter *m_filter)
{

//set variable---------------------------------------------------------------------------

    m_filter->dout.l = 0;
    m_filter->qout.l = 0;

    return SERVO_OK;
}

int16_t dqr_filter(struct idqr_filter *m_filter,\
                                int16_t *m_din , int16_t *m_qin,\
                                int16_t *m_dout , int16_t *m_qout)
{
//variables------------------------------------------------------------------------------
    int32_t ltemp;

//calculate------------------------------------------------------------------------------
	m_filter->id_in = *m_din;
	m_filter->iq_in = *m_qin;

    if(0 == m_filter->param.maskflag.bit.DLPF)
    {
        ltemp = m_filter->id_in - m_filter->dout.s[1];
        ltemp = QMPY(m_filter->param.kfd,(4*ltemp),0);  
        m_filter->dout.l = m_filter->dout.l + ltemp;

		m_filter->id_out = m_filter->dout.s[1];
    }
    else
    {
        m_filter->id_out = m_filter->id_in;
    }
    
    if(0 == m_filter->param.maskflag.bit.QLPF)
    {
        ltemp = m_filter->iq_in - m_filter->qout.s[1];
        ltemp = QMPY(m_filter->param.kfq,(4*ltemp),0);  
        m_filter->qout.l = m_filter->qout.l + ltemp;
		
        m_filter->iq_out = m_filter->qout.s[1];
    }
    else
    {
        m_filter->iq_out = m_filter->iq_in;
    }

	*m_dout = m_filter->id_out;
	*m_qout = m_filter->iq_out;

    return SERVO_OK;
}


/*----------------------------[FIELD WEAKENING CONTROL]--------------------------------*/
//new
int16_t fw_cmp_module_init(struct fw_cmp *m_fwk,motor_params_t *m_mot,int16_t m_axis)
{
    (void)m_axis;
    int32_t kx,sx,ltemp;
    
    if (SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    { 
		sev_param_read16(OBJ_MEM_2008_01_ADDR, (uint16_t *)&m_fwk->param.kv,  m_axis);
		sev_param_read16(OBJ_MEM_2008_02_ADDR, (uint16_t *)&m_fwk->param.tv,  m_axis);
		sev_param_read16(OBJ_MEM_2008_03_ADDR, (uint16_t *)&m_fwk->param.fwo_ulim,  m_axis);
		sev_param_read16(OBJ_MEM_2008_04_ADDR, (uint16_t *)&m_fwk->param.fwo_llim,  m_axis);
		sev_param_read32(OBJ_MEM_2008_05_ADDR, (uint32_t *)&m_fwk->param.fwi_ulim,  m_axis);
		sev_param_read32(OBJ_MEM_2008_06_ADDR, (uint32_t *)&m_fwk->param.fwi_llim,  m_axis);
		sev_param_read16(OBJ_MEM_2008_07_ADDR, (uint16_t *)&m_fwk->param.v_sat,  m_axis);
		sev_param_read16(OBJ_MEM_2008_08_ADDR, (uint16_t *)&m_fwk->param.v_fac,  m_axis);
		sev_param_read16(OBJ_MEM_2008_09_ADDR, (uint16_t *)&m_fwk->param.klpf,  m_axis);
		sev_param_read16(OBJ_MEM_2008_0A_ADDR, (uint16_t *)&m_fwk->param.kl_iqr,  m_axis);

    }
    else 
    {
        m_fwk->param.kv = 15;  
        m_fwk->param.tv = 30; 

        m_fwk->param.v_sat = 15565;//vmax * 0.95 --> 16384 * 0.95
        
        m_fwk->param.fwo_ulim = 0; 
        m_fwk->param.klpf  = 0x2000;
        m_fwk->param.kl_iqr = 0x2000;

		m_fwk->param.fwi_ulim = 0x3FFFFFFF;
		m_fwk->param.fwi_llim = -0x3FFFFFFF;
    }

//calculate parameters for field-weaken
    //DONE:calculate kp before
    kx = std_scalkxgain((int32_t)m_mot->Vmax, 15000, 16384,&sx,0);
    kx = std_pcalkxgain(kx, m_fwk->param.kv , m_mot->Nos  ,&sx,0);
    kx = std_pcalkxgain(kx, m_fwk->param.tv , m_mot->Ldm  ,&sx,0);
    kx = std_pcalkxgain(kx, 15000           , m_mot->PPN  ,&sx,0);
    kx = std_pcalkxgain(kx, 60              , m_mot->Imax ,&sx,24);

    m_fwk->param.kpb = kx;

    //DONE:calculate ki before
    kx = std_scalkxgain((int32_t)m_mot->Vmax, 15000, 16384,&sx,0);
    kx = std_pcalkxgain(kx, m_fwk->param.kv , m_mot->Nos  ,&sx,0);
    kx = std_pcalkxgain(kx, m_mot->TS       , m_mot->Ldm  ,&sx,0);
    kx = std_pcalkxgain(kx, 15              , m_mot->PPN  ,&sx,0);
    kx = std_pcalkxgain(kx, 60              , m_mot->Imax ,&sx,0);
    kx = std_pcalkxgain(kx, 1048576         , 16777216    ,&sx,24);//Q24 ->Q20

     m_fwk->param.kib = kx;

    //DONE:calaulate the limitation of id
    ltemp = ((int64_t)m_mot->PHIm * 1432394)/((int64_t)m_mot->Ldm * (int64_t)m_mot->Imax);
    ltemp = QSATLMT(ltemp, 15000, 0);
	m_fwk->param.fwo_llim = -ltemp; 

    m_fwk->param.v_fac = Q27(1) / QMPY(m_mot->Vmax, MATH_SQRT3,0); //Q14

//set variables as zerro

    m_fwk->kp      = 0;
    m_fwk->ki      = 0;
    m_fwk->verr    = 0;
    m_fwk->kpout   = 0;
    m_fwk->kiout.l = 0;
    m_fwk->ud.l    = 0;
    m_fwk->uq.l    = 0;
    m_fwk->v_root  = 0;
    m_fwk->iqr_max = 15000;          //Set the initial value Imax
    m_fwk->iqc_tmp.l = (15000 << 16);//Set the initial value Imax
    m_fwk->iqr_max_out = 15000;      //Set the initial value Imax

//set function pointer
    
    m_fwk->func.fp_fw_cmp_module_init = fw_cmp_module_init;
    m_fwk->func.fp_fw_cmp_var_reset   = fw_cmp_var_reset;
    m_fwk->func.fp_fw_cmp_control     = fw_cmp_control;


    return SERVO_OK;
}


int16_t fw_cmp_var_reset(struct fw_cmp *m_fwk)
{

    //set variables as zerro
    m_fwk->kp      = 0;
    m_fwk->ki      = 0;
    m_fwk->verr    = 0;
    m_fwk->kpout   = 0;
    m_fwk->kiout.l = 0;
    m_fwk->ud.l    = 0;
    m_fwk->uq.l    = 0;
    m_fwk->v_root  = 0;
    m_fwk->iqr_max = 15000;          //Set the initial value Imax
    m_fwk->iqc_tmp.l = (15000 << 16);//Set the initial value Imax
    m_fwk->iqr_max_out = 15000;      //Set the initial value Imax
    
    return SERVO_OK;
}


int16_t fw_cmp_control(struct fw_cmp *m_fwk,int32_t *m_spd,int16_t*m_vbus,\
                                        int16_t *m_ud,int16_t *m_uq,int16_t *m_idr,int16_t *m_iqr)
{
    int32_t ltemp,ud_fil,uq_fil;
    int32_t SpdInv;

	//d-axis voltage filter
	ltemp = *m_ud - m_fwk->ud.s[1];
	ltemp = QMPY(m_fwk->param.klpf,(ltemp * 2),0);  
	m_fwk->ud.l =  m_fwk->ud.l + ltemp;
	ud_fil = m_fwk->ud.s[1];
	
	//q-axis voltage filter
	ltemp = *m_uq - m_fwk->uq.s[1];
	ltemp = QMPY(m_fwk->param.klpf,(ltemp * 2),0);  
	m_fwk->uq.l =  m_fwk->uq.l + ltemp;
	uq_fil = m_fwk->uq.s[1];

    //DONE:calculate the parameters of vmax
    m_fwk->v_max = QMPY(((*m_vbus) * m_fwk->param.v_sat / 10),m_fwk->param.v_fac,14);
    
    //speed --> 2^24 convert to 15000 38400000->15000 * 256
    ltemp = QABS(*m_spd);
    ltemp = QSATLMT(std_mulhigh32(ltemp,38400000),15000, 1000);
    SpdInv = 16777216 / ltemp;			/* SpdInv = 1/¦Ø */

    m_fwk->kp = std_mulgain32(SpdInv,m_fwk->param.kpb); //Q24
    m_fwk->ki = std_mulgain32(SpdInv,m_fwk->param.kib); //Q20

    //umax^2 - ud^2
    ltemp = m_fwk->v_max * m_fwk->v_max - ud_fil * ud_fil;
    ltemp = QSATLMT(ltemp,0x7FFFFFF, 0);

    //sqrt(umax^2 - ud^2)
    m_fwk->v_root = (int16_t)std_sqrtf((float)(ltemp * 1.0f));

    //delta_q = (Uq_max - uq)
    m_fwk->verr = m_fwk->v_root - uq_fil;

    //PI control for voltage loop 
    m_fwk->kpout = QMPY(m_fwk->verr,m_fwk->kp,24);         //15000
    ltemp = m_fwk->kiout.l + QMPY(m_fwk->ki,m_fwk->verr,4);//Q16 * 15000
    m_fwk->kiout.l = QSATLMT(ltemp,m_fwk->param.fwi_ulim,m_fwk->param.fwi_llim);
    
    //get id reference
    ltemp = m_fwk->kpout + m_fwk->kiout.s[1];
    m_fwk->idc = QSATLMT(ltemp,m_fwk->param.fwo_ulim, m_fwk->param.fwo_llim);
    
    //integral set zerro
    m_fwk->kiout.l = (m_fwk->idc >= 0) ? 0 : m_fwk->kiout.l;

    *m_idr = m_fwk->idc;

    //DONE:calculate the iq max limtation 15000^2
    ltemp = (int32_t)0xD693A40 - m_fwk->idc * m_fwk->idc;

    //get iq max
    m_fwk->iqr_max = (int16_t)std_sqrtf((float)(ltemp*1.0f));
    //lpf
    ltemp = m_fwk->iqr_max - m_fwk->iqc_tmp.s[1];
    ltemp = QMPY(m_fwk->param.kl_iqr,(ltemp * 2),0);  
    m_fwk->iqc_tmp.l =  m_fwk->iqc_tmp.l + ltemp;
    //out
    m_fwk->iqr_max_out = m_fwk->iqc_tmp.s[1];
    *m_iqr = m_fwk->iqr_max_out;

    return SERVO_OK;
}



int16_t cur_obs_module_init(struct cur_obs *m_obs,cur_ctrl_t *m_ctrl,\
                                    motor_params_t *m_mot,int16_t m_axis)
{
    (void)m_axis;
    uint16_t Vmax,Ls,Imax,Kp,Rs;
    uint32_t Ts;
    int32_t kx,sx,kx2,sx2,kx3,sx3,kx4,sx4;
    //TODO:calculate the observer parameters
    Vmax = m_mot->Vmax;
    Ls   = m_mot->Lqm;
    Rs   = m_mot->Rm;
    Imax = m_mot->Imax;
    Ts   = m_mot->TS;
    Kp   = m_ctrl->param.fbw_q;
    
    //DONE:calculate Ts/Ls = (Ts*10^-9 * 10^5 / LS * Umax / 16384 * 15000 * 10/Imax) *2^7
    kx = std_scalkxgain(Ts, 15,Imax,&sx, 0);
    kx = std_pcalkxgain(kx, Vmax, 16384,&sx, 0);
    kx = std_pcalkxgain(kx, 128, Ls,&sx, -24);
    m_obs->param.TsPerL = kx;

    //DONE:calculate  (1 - R*Ts/L - exp( -2*pi*Kpi)	 
    //R*Ts/L
    kx = std_scalkxgain(256, Rs, Ls, &sx, 0);
    kx = std_pcalkxgain(kx, Ts, 10000000, &sx, 0);

    //1
    kx2 = std_scalkxgain(256,1, 1, &sx2,0);
    
    //1 - R*L/Ts
    kx2 = std_pcalkxsubx(kx2,sx2, kx, sx, &sx2);
    
    //exp( -2*pi*Ts*w ) Taylor's fourth-order expansion
    //x: 2*pi*Ts*w
    kx = std_scalkxgain(62831853, Kp, 10000000 ,&sx, 0);
    kx = std_pcalkxgain(kx,Ts, 1000000000, &sx, 0);
    kx3 = kx;
    sx3 = sx;

    //1
    kx4 = std_scalkxgain(1, 1, 1, &sx4, 0);

    //1-x
    kx4 = std_pcalkxsubx(kx4,sx4, kx, sx,&sx4);

    //x^2/2
    sx += sx;
    kx = std_pcalkxgain(kx,kx,2,&sx,0);

    // 1 - x + x^2/2!
    kx4 = std_pcalkxaddx(kx4,sx4, kx, sx,&sx4);

    // x^3/3!
    sx += sx3;
    kx = std_pcalkxgain(kx,kx3,3,&sx,0);

    //1 - x + x^2/2! - x^3/3!
    kx4 = std_pcalkxsubx(kx4,sx4, kx, sx,&sx4);

    // x^4/4!
    sx += sx3;
    kx = std_pcalkxgain(kx,kx3,4,&sx,0);

    //1 - x + x^2/2! - x^3/3! + x^4/4!
    kx4 = std_pcalkxaddx(kx4,sx4, kx, sx,&sx4);
    
    //exp( -2*pi*Ts*w ) * 2^8
    kx4 = std_pcalkxgain(kx4, 256, 1, &sx4, 0);
    
    //1 - R*Ts/L - exp( -2*pi*Ts*w )
    kx2 = std_pcalkxsubx(kx2,sx2,kx4,sx4,&sx2);
    m_obs->param.Gobs = std_pcalkxgain(kx2,1,1,&sx2,-24);

    //DONE: 1 - R*Ts/L
    //R*Ts/L
    kx = std_scalkxgain(256, Rs, Ls, &sx, 0);
    kx = std_pcalkxgain(kx, Ts, 10000000, &sx, 0);

    //1
    kx2 = std_scalkxgain(256, 1, 1, &sx2,0);

    //1 - R*Ts/L
    kx2 = std_pcalkxsubx(kx2, sx2, kx, sx,&sx2);
    m_obs->param.RLTs = std_pcalkxgain(kx2, 1,1, &sx2,-24);

    //DONE: LPF :Ts/(Tf+Ts)
    //Tf = TS/Pi
    kx = std_scalkxgain(Ts, 1000000,3141593,&sx, -24);
    m_obs->param.FilObsGain = std_pcalkxgain(Ts, 16384, kx+Ts,&sx,-24);


    m_obs->param.Gain = 2;


    //limitation
    if(m_obs->param.TsPerL == 0 ||\
       m_obs->param.Gobs   == 0 ||\
       m_obs->param.RLTs   == 0)
    {
        m_obs->param.TsPerL = 0;
        m_obs->param.Gobs   = 0;
        m_obs->param.RLTs   = 0;
    }

    //variables
    m_obs->id_in       = 0;
    m_obs->id_obs      = 0;
    m_obs->idobs_fre   = 0;
    m_obs->idobs_hpf.l = 0;
    m_obs->idobs_lpf.l = 0;
    m_obs->id_out      = 0;

    m_obs->iq_in       = 0;
    m_obs->iq_obs      = 0;
    m_obs->iqobs_fre   = 0;
    m_obs->iqobs_hpf.l = 0;
    m_obs->iqobs_lpf.l = 0;
    m_obs->iq_out      = 0;

    //func
    m_obs->func.fp_cur_obs_module_init = cur_obs_module_init;
    m_obs->func.fp_cur_obs_var_reset   = cur_obs_var_reset;
    m_obs->func.fp_cur_observer        = cur_observer;

    return SERVO_OK;
}

int16_t cur_obs_var_reset(struct cur_obs *m_obs)
{
    m_obs->id_in       = 0;
    m_obs->id_obs      = 0;
    m_obs->idobs_fre   = 0;
    m_obs->idobs_hpf.l = 0;
    m_obs->idobs_lpf.l = 0;
    m_obs->id_out      = 0;

    m_obs->iq_in       = 0;
    m_obs->iq_obs      = 0;
    m_obs->iqobs_fre   = 0;
    m_obs->iqobs_hpf.l = 0;
    m_obs->iqobs_lpf.l = 0;
    m_obs->iq_out      = 0;

    return SERVO_OK; 
}


int16_t cur_observer(struct cur_obs *m_obs,int16_t*m_ud,int16_t*m_uq,\
                                            int16_t*m_id,int16_t*m_iq)
{
    
    int16_t iq_in,id_in,ud_in,uq_in;
    uint8_t over_flag = 0;
    int16_t ltmp,ltmp1;
    int32_t lltmp;

    ud_in = *m_ud;
    uq_in = *m_uq;
    id_in = *m_id;
    iq_in = *m_iq;

    m_obs->id_in = *m_id;
    m_obs->iq_in = *m_iq;
    
    //over flow
    if(QABS(iq_in) > 14250)
    {
        over_flag = 1;
    }

    //d observer
    ltmp  = QMPY(m_obs->param.TsPerL, ud_in, 8);
    ltmp1 = id_in - m_obs->id_obs;
    ltmp1 = QMPY(ltmp1, m_obs->param.Gobs, 8);
    ltmp  = ltmp + ltmp1;
    ltmp1 = QMPY(m_obs->id_obs, m_obs->param.RLTs, 8);
    m_obs->id_obs = QSATLMT(ltmp + ltmp1, 32676, -32767);
    
    //lpf
    ltmp  = id_in - m_obs->id_obs;
    ltmp  = ltmp - m_obs->idobs_lpf.s[1];
    lltmp = QMPY(ltmp * 4,m_obs->param.FilObsGain, 0);
    m_obs->idobs_lpf.l = lltmp + m_obs->idobs_lpf.l;
    
    //hpf
    ltmp  = m_obs->idobs_lpf.s[1] - m_obs->idobs_hpf.s[1];
    lltmp = QMPY(ltmp * 4,m_obs->param.FilObsGain, 0);
    m_obs->idobs_hpf.l = lltmp + m_obs->idobs_hpf.l;

    //calculate
    m_obs->idobs_fre = (m_obs->idobs_lpf.s[1] - m_obs->idobs_hpf.s[1]) * m_obs->param.Gain;
    m_obs->idobs_fre = (over_flag != 0)?0:m_obs->idobs_fre;
    m_obs->id_out    = id_in - m_obs->idobs_fre;
    //

    //q observer
    ltmp  = QMPY(m_obs->param.TsPerL, uq_in, 8);
    ltmp1 = iq_in - m_obs->iq_obs;
    ltmp1 = QMPY(ltmp1, m_obs->param.Gobs, 8);
    ltmp  = ltmp + ltmp1;
    ltmp1 = QMPY(m_obs->iq_obs, m_obs->param.RLTs, 8);
    m_obs->iq_obs = QSATLMT(ltmp + ltmp1, 32676, -32767);
    
    //lpf
    ltmp  = iq_in - m_obs->iq_obs;
    ltmp  = ltmp - m_obs->iqobs_lpf.s[1];
    lltmp = QMPY(ltmp * 4,m_obs->param.FilObsGain, 0);
    m_obs->iqobs_lpf.l = lltmp + m_obs->iqobs_lpf.l;
    
    //hpf
    ltmp  = m_obs->iqobs_lpf.s[1] - m_obs->iqobs_hpf.s[1];
    lltmp = QMPY(ltmp * 4,m_obs->param.FilObsGain, 0);
    m_obs->iqobs_hpf.l = lltmp + m_obs->iqobs_hpf.l;

    //calculate
    m_obs->iqobs_fre = (m_obs->iqobs_lpf.s[1] - m_obs->iqobs_hpf.s[1]) * m_obs->param.Gain;
    m_obs->iqobs_fre = (over_flag != 0)?0:m_obs->iqobs_fre;
    m_obs->iq_out    = iq_in - m_obs->iqobs_fre;

    *m_id            = m_obs->id_out;
    *m_iq            = m_obs->iq_out;

    return SERVO_OK; 
}



