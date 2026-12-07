#include "aux_alarm_management.h"
#include "std_servolib.h"
#include "app_servo_driver.h"
#include "std_vfloat.h"
#include "inter_memory_list.h"
#include "sev_fram_operate.h"

extern hardware_check_t   ghardware_check;

//over load current and so on
int16_t alarm_over_load(struct  aux_alarm *m_alarm,adc_measure_t *m_adc)
{
    int32_t ltemp,ltempa , ltempb;
    int64_t lltemp , lltemp1;

    //get the current from adc module
    ltempa = QMPY(m_adc->ia,m_alarm->param.k_pu_to_real,13);   //Q5
    ltempb = QMPY(m_adc->ib,m_alarm->param.k_pu_to_real,13);   //Q5
    
    //calculate 0.5*(a^2 + b^2 + c^2)-->Irms^2 * 3/2

	//a^2+b^2+c^2 = 3/2*Ipeak^2
	//sqrt(2) is used to convert peak current to RMS
	//peak/sqrt(2) = Irms
    lltemp = ltempa * ltempa + ltempb * ltempb + ltempa * ltempb; //Q10
    ltemp  = QSATLMT(lltemp,0x7fffffff,0);
    lltemp1 = ((int64_t)ltemp << 24);

    //low pass filter for over current
    lltemp = (lltemp1 - m_alarm->oc_out_sum) >> 24;
    lltemp = (int64_t)(lltemp * (int64_t)m_alarm->param.kf_oc);
    m_alarm->oc_out_sum = m_alarm->oc_out_sum + lltemp;
    m_alarm->oc_out = m_alarm->oc_out_sum >> 24;                //Q10

    //low pass filter for over load
    lltemp = (lltemp1 - m_alarm->ol_out_sum) >> 24;
    lltemp = (int64_t)(lltemp * (int64_t)m_alarm->param.kf_ol);
    m_alarm->ol_out_sum = m_alarm->ol_out_sum + lltemp;
    m_alarm->ol_out = m_alarm->ol_out_sum >> 24;                //Q10

    if(m_alarm->param.mask_flag.bit.OL != SERVO_TRUE)
    {
        //over current 
        if(m_alarm->oc_out >= m_alarm->param.oc_ulim)
        {
            m_alarm->alarm_flag.bit.OC = SERVO_TRUE;
        }
        //over load 
        if(m_alarm->ol_out >= m_alarm->param.ol_ulim)
        {
            m_alarm->alarm_flag.bit.OL = SERVO_TRUE;
        }
    }

    return SERVO_OK;
}

//over speed
int16_t alarm_over_speed(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis)
{
	app_servo_driver_t *p_servo = (struct app_servo_driver *)m_servo;
	servo_object_t *m_pobj = &p_servo->servo_object[m_axis];
	
	//filter
	m_alarm->os_out = std_lowpass_filter1(m_pobj->cur.rsv.mot_spd,m_alarm->param.kf_os, m_alarm->os_out);
	
	if((m_alarm->param.mask_flag.bit.OS == SERVO_FALSE) &&\
	   ((m_alarm->os_out > m_alarm->param.os_ulim) || (m_alarm->os_out < m_alarm->param.os_llim)))
	{
		m_alarm->alarm_flag.bit.OS = SERVO_TRUE;
	}

	return SERVO_OK;
}

//out control
int16_t alarm_out_control(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis)
{

	uint32_t ltmp;
	//get the servo object
	app_servo_driver_t *p_servo = (struct app_servo_driver *)m_servo;
	servo_object_t *m_pobj = &p_servo->servo_object[m_axis];
	
	//TODO:add protect code

	if(SERVO_FALSE == m_alarm->alarm_flag.bit.PF &&\
		SERVO_FALSE == m_alarm->param.mask_flag.bit.PF)
	{
		//check servo mode and servo status
		if(((p_servo->servo_state[m_axis].status_word.all & SERVO_STATUS_SERVO_MASK) == SERVO_STATUS_SERVO_OP) &&\
			(((m_pobj->seq.param.ctrl_mode == SERVO_CTRL_POS) && (p_servo->servo_state[m_axis].cmd_app_id == SERVO_MAX_TASK_NUM)) ||\
				p_servo->servo_state[m_axis].cmd_app_id == SERVO_PCLD_TASK_ID))
		{
			ltmp = QABS( m_pobj->pos.ctrl.perro);
			if(ltmp >= m_alarm->param.perr_win)
			{
				m_alarm->perr_count++;
				if(m_alarm->perr_count >= m_alarm->param.perr_win_time)
				{
					m_alarm->perr_count = 0;
					m_alarm->alarm_flag.bit.PF = SERVO_TRUE;
				}
			}
			else 
			{
				m_alarm->perr_count = 0;
			}	
		}
	}

	return SERVO_OK;
}

//vbus protect
int16_t alarm_vdc(struct  aux_alarm *m_alarm,adc_measure_t *m_adc,\
                                void *m_power , int16_t m_axis)
{
	(void)m_power;
	(void)m_axis;
    //lpf
    m_alarm->vdc_out = std_lowpass_filter1(m_adc->vdc,m_alarm->param.kf_vdc,\
                                            m_alarm->vdc_out);
    
    m_alarm->vdc_out = QSATLMT(m_alarm->vdc_out , 32767,-32767);

    //vdc
    if(m_alarm->vdc_out > m_alarm->param.vdc_ulim &&\
	  (SERVO_FALSE == m_alarm->param.mask_flag.bit.OV)&&\
      (SERVO_FALSE == m_alarm->alarm_flag.bit.OV))
    {
        m_alarm->alarm_flag.bit.OV = SERVO_TRUE;
    }
    else if (m_alarm->vdc_out < m_alarm->param.vdc_llim && \
            (SERVO_FALSE == m_alarm->alarm_flag.bit.UV) && \
            (SERVO_TRUE  == m_alarm->self_check_flag)   && \
            (SERVO_FALSE == m_alarm->param.mask_flag.bit.UV))
    {
        m_alarm->uv_delay_cnt++;
        if(m_alarm->uv_delay_cnt >= m_alarm->param.uv_delay_time)
        {
            m_alarm->alarm_flag.bit.UV = SERVO_TRUE;
            m_alarm->uv_delay_cnt = 0;
        }
        
    }
    else if (m_alarm->vdc_out > (m_alarm->param.vdc_llim + 50) && \
            (SERVO_TRUE == m_alarm->alarm_flag.bit.UV) && \
            (SERVO_TRUE == m_alarm->param.mask_flag.bit.UV))
    {
        m_alarm->alarm_flag.bit.UV = SERVO_FALSE;
		m_alarm->uv_delay_cnt = 0;
    }
    //else if (m_alarm->vdc_out > (m_alarm->param.vdc_llim + 50))
    //{
    //    m_alarm->alarm_flag.bit.UV = SERVO_FALSE;
    //}
    else
    {
        ;
    }

    //brake
    if(SERVO_TRUE == m_alarm->param.brake_switch)
    {
        //TODO:add brake resistor open and close logic
    }
    
    return SERVO_OK;

}

int16_t alarm_temp(struct  aux_alarm *m_alarm,adc_measure_t *m_adc,\
                                void*m_drive , int16_t m_axis)
{

    (void)m_drive;
	(void)m_axis;

    m_alarm->mos_out = std_lowpass_filter1(m_adc->mos_temp,m_alarm->param.kf_mos,\
                                            m_alarm->mos_out);
	
	m_alarm->ctemp_out = std_lowpass_filter1(m_adc->chip_temp,m_alarm->param.kf_mos,\
                                            m_alarm->ctemp_out);
    
    if((SERVO_FALSE == m_alarm->param.mask_flag.bit.OT) && (SERVO_FALSE == m_alarm->alarm_flag.bit.OT))
    {
        if((m_alarm->mos_out >= m_alarm->param.mos_temp_lim) || ((m_alarm->ctemp_out * 100) > m_alarm->param.mos_temp_lim))
        {
            m_alarm->alarm_flag.bit.OT = SERVO_TRUE;
        }
        //else
        //{
        //    m_alarm->alarm_flag.bit.OT = SERVO_FALSE;
        //}
    }

    return SERVO_OK;
}

int16_t alarm_comm(struct  aux_alarm *m_alarm,int16_t m_axis)
{
	(void)m_axis;
	if((SERVO_FALSE == m_alarm->param.mask_flag.bit.BUS) && (m_alarm->alarm_flag.bit.BUS == SERVO_FALSE))
	{
		if(hal_core_fault_happened(gdev_group.p_core))
		{
			m_alarm->alarm_flag.bit.BUS = SERVO_TRUE;
		}
	}

    return SERVO_OK;
}

int16_t alarm_encoder(struct  aux_alarm *m_alarm,void *m_obj,int16_t m_axis)
{
	(void)m_axis;
	//hardware_config_t *p_hc = (hardware_config_t *)m_hc;
    servo_object_t *p_obj = ( servo_object_t *)m_obj;
	hal_enc_status_t m_status1 = {0};
	hal_enc_status_t m_status2 = {0};
	hal_enc_status_t m_status3 = {0};
	if((SERVO_FALSE == m_alarm->param.mask_flag.bit.EL) && (SERVO_FALSE ==  m_alarm->alarm_flag.bit.EL))
	{
		//first
		if(p_obj->cur.hc.param.enc_type_1st != HAL_ENC_TYPE_NONE)
		{
			hal_encoder_get_status(gdev_group.p_enc_mot,&m_status1);
            
		}

		//second
		if(p_obj->cur.hc.param.enc_type_2nd != HAL_ENC_TYPE_NONE)
		{
	        hal_encoder_get_status(gdev_group.p_enc_til,&m_status2);
		}

		//third
		if(p_obj->cur.hc.param.enc_type_3rd != HAL_ENC_TYPE_NONE)
		{
			hal_encoder_get_status(gdev_group.p_enc_cmp,&m_status3);
		}

		//all
		m_alarm->enc_stat = m_status1.sts.bits.ERR | (m_status2.sts.bits.ERR << 1) | (m_status3.sts.bits.ERR << 2);

		if(((m_status1.sts.bits.ERR != 0) && (p_obj->cur.rsv.param.maskflag.bit.FEST == SERVO_TRUE)) ||\
           m_status2.sts.bits.ERR != 0 ||\
           m_status3.sts.bits.ERR != 0)
		{
			m_alarm->alarm_flag.bit.EL = SERVO_TRUE;
		}

        if(p_obj->cur.rsv.enc_flag.bits.FAULT == SERVO_TRUE)
        {
            p_obj->cur.rsv.enc_flag.bits.FAULT = SERVO_FALSE;
            m_alarm->alarm_flag.bit.EL = SERVO_TRUE;
        }


        
	}

    return SERVO_OK;
}

int16_t alarm_pulse_input(struct aux_alarm *m_alarm, int16_t m_axis)
{
    (void)m_axis;

    uint8_t m_status = 0;

    if((SERVO_FALSE == m_alarm->param.mask_flag.bit.PUL) && (m_alarm->alarm_flag.bit.PUL == SERVO_FALSE))
    {
        //hal_pulin_get_status(gdev_group.p_pulin1, &m_status);

        if(m_status == SERVO_TRUE)
        {
            m_alarm->alarm_flag.bit.PUL = SERVO_TRUE;
        }

    }

    return SERVO_OK;
}

int16_t alarm_sto(struct  aux_alarm *m_alarm,int16_t m_axis)
{
	(void)m_axis;
    bool status = true;
	if((SERVO_FALSE == m_alarm->param.mask_flag.bit.STO) && (m_alarm->alarm_flag.bit.STO == SERVO_FALSE))
	{
        hal_pin_read(gdev_group.p_di0, &status);
        if(status == HAL_STO_VAILD_LEVEL)
        {
            m_alarm->alarm_flag.bit.STO = SERVO_TRUE;
        }
    }

    return SERVO_OK;
}


int16_t alarm_hardware_oc(struct aux_alarm *m_alarm, int16_t m_axis)
{
    (void)m_axis;

    bool m_status = 0;

    if((SERVO_FALSE == m_alarm->param.mask_flag.bit.SC) && (m_alarm->alarm_flag.bit.SC == SERVO_FALSE))
    {
        hal_pin_read(gdev_group.p_hdoc, &m_status);

        if(m_status == SERVO_TRUE)
        {
            m_alarm->alarm_flag.bit.SC = SERVO_TRUE;
        }

    }

    return SERVO_OK;
}

int16_t alarm_led(struct aux_alarm *m_alarm, int16_t m_axis)
{
	(void)m_axis;
    static uint8_t ecode = 0;
    static uint8_t led_bits = 0;
    static uint8_t delay = SERVO_LED_TOGGLE_DELAY;
    static uint16_t update_cnt = SERVO_LED_CODE_UPDATE_DELAY;
    
	//update error code

    if(SERVO_TRUE == m_alarm->alarm)
    {
		if(update_cnt++ > SERVO_LED_CODE_UPDATE_DELAY)
		{

			while (((m_alarm->alarm_flag.all & (1 << led_bits)) >> led_bits) != 1) 
			{
				led_bits++;
				if(led_bits >= 32)
				{
                    led_bits = 0;
					return SERVO_OK;
				}
			}
			
			ecode =  (led_bits + 1)*2;
			update_cnt = 0;
            led_bits++;
		}

        if(ecode)
        {
            delay--;
            if(!delay)
            {
                ecode--;
                hal_pin_toggle(gdev_group.p_led2);
                delay = SERVO_LED_TOGGLE_DELAY;
            }
        }
        else 
        {
            //finish
            hal_pin_write(gdev_group.p_led2,1);
            delay = SERVO_LED_TOGGLE_DELAY;
        }
    }
    else 
    {
        hal_pin_write(gdev_group.p_led2,1);
        delay = SERVO_LED_TOGGLE_DELAY; 
        update_cnt = SERVO_LED_CODE_UPDATE_DELAY;
    }

    return SERVO_OK;
}

//module function
int16_t alarm_module_init(struct  aux_alarm *m_alarm,motor_params_t*m_mot,\
                                        int16_t m_axis)
{
	(void)m_axis;
    int32_t ltemp;
    int64_t lltemp , lltemp1;

//parameters
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:please add read controller parameters from external memory
		sev_param_read32(OBJ_MEM_2003_01_ADDR, (uint32_t *)&m_alarm->param.mask_flag.all, m_axis);
		sev_param_read16(OBJ_MEM_2003_02_ADDR, (uint16_t *)&m_alarm->param.tf_oc, m_axis);
		sev_param_read16(OBJ_MEM_2003_03_ADDR, (uint16_t *)&m_alarm->param.tf_ol, m_axis);
		sev_param_read32(OBJ_MEM_2003_04_ADDR, (uint32_t *)&m_alarm->param.kf_oc, m_axis);
		sev_param_read32(OBJ_MEM_2003_05_ADDR, (uint32_t *)&m_alarm->param.kf_ol, m_axis);
		sev_param_read16(OBJ_MEM_2003_06_ADDR, (uint16_t *)&m_alarm->param.kg_oc, m_axis);
		sev_param_read16(OBJ_MEM_2003_07_ADDR, (uint16_t *)&m_alarm->param.kg_ol, m_axis);
		sev_param_read16(OBJ_MEM_2003_08_ADDR, (uint16_t *)&m_alarm->param.Ts, m_axis);
		sev_param_read32(OBJ_MEM_2003_09_ADDR, (uint32_t *)&m_alarm->param.oc_ulim, m_axis);
		sev_param_read32(OBJ_MEM_2003_0A_ADDR, (uint32_t *)&m_alarm->param.ol_ulim, m_axis);
		sev_param_read32(OBJ_MEM_2003_0B_ADDR, (uint32_t *)&m_alarm->param.kf_vdc, m_axis);
		sev_param_read16(OBJ_MEM_2003_0C_ADDR, (uint16_t *)&m_alarm->param.vdc_ulim, m_axis);
		sev_param_read16(OBJ_MEM_2003_0D_ADDR, (uint16_t *)&m_alarm->param.vdc_llim, m_axis);
		sev_param_read16(OBJ_MEM_2003_0E_ADDR, (uint16_t *)&m_alarm->param.uv_delay_time, m_axis);
		sev_param_read32(OBJ_MEM_2003_0F_ADDR, (uint32_t *)&m_alarm->param.kf_os, m_axis);
		sev_param_read32(OBJ_MEM_2003_10_ADDR, (uint32_t *)&m_alarm->param.os_ulim, m_axis);
		sev_param_read32(OBJ_MEM_2003_11_ADDR, (uint32_t *)&m_alarm->param.os_llim, m_axis);
		sev_param_read16(OBJ_MEM_2003_12_ADDR, (uint16_t *)&m_alarm->param.self_check_time, m_axis);
		sev_param_read32(OBJ_MEM_2003_13_ADDR, (uint32_t *)&m_alarm->param.perr_win, m_axis);
		sev_param_read16(OBJ_MEM_2003_14_ADDR, (uint16_t *)&m_alarm->param.perr_win_time, m_axis);
		sev_param_read32(OBJ_MEM_2003_15_ADDR, (uint32_t *)&m_alarm->param.kf_mos,  m_axis);
		sev_param_read16(OBJ_MEM_2003_16_ADDR, (uint16_t *)&m_alarm->param.mos_temp_lim,  m_axis);
    }
    else
    {
        m_alarm->param.mask_flag.all = 0;
        //TEST
        m_alarm->param.mask_flag.bit.EL = 1;
        //m_alarm->param.mask_flag.bit.OT = 1;
        //m_alarm->param.mask_flag.bit.PUL = 1;

        //ts
        m_alarm->param.Ts = 1000;               //1ms
        //FIXME:OC OL
        m_alarm->param.tf_oc = 300;             //3s
        m_alarm->param.tf_ol = 6000;            //60s
		
		//TEST:
        m_alarm->param.kg_oc = Q13(2);          //200% Irat
        m_alarm->param.kg_ol = Q13(1.1);        //110% Irat

        //FIXME:
        m_alarm->param.kf_vdc   = Q24(0.25);      //lpf k
        m_alarm->param.vdc_ulim = 580;
        m_alarm->param.vdc_llim = 380;
        m_alarm->param.uv_delay_time   = 50;        //50ms

		//Over speed
		m_alarm->param.kf_os = Q24(0.25);
        
        //mosfet temperature
        m_alarm->param.kf_mos   = Q24(0.25);      //lpf k
        m_alarm->param.mos_temp_lim = 12000;

        m_alarm->param.self_check_time = 2000;      //2s
        

		//follow erro
		m_alarm->param.perr_win      = 262144;//pulse
		m_alarm->param.perr_win_time = 10; //ms


    }
    //calculate parameters
    //gain of get current
    lltemp = ((int64_t)m_mot->Imax << 18);
    lltemp = lltemp / (int64_t)150000;
    m_alarm->param.k_pu_to_real = QSATLMT(lltemp,32767,0);//Q18

    //gain lpf for oc
    lltemp = (int64_t)m_alarm->param.tf_oc * (int64_t)10000 + m_alarm->param.Ts;
    lltemp1 = (int64_t)m_alarm->param.Ts << 24;
    lltemp  = lltemp1 / lltemp;
    m_alarm->param.kf_oc = QSATLMT(lltemp , 0xFFFFFF,0);

    //gain lpf for ol
    lltemp = (int64_t)m_alarm->param.tf_ol * (int64_t)10000 + m_alarm->param.Ts;
    lltemp1 = (int64_t)m_alarm->param.Ts << 24;
    lltemp  = lltemp1 / lltemp;
    m_alarm->param.kf_ol = QSATLMT(lltemp , 0xFFFFFF,0);

    //limitation for current
	//3/2--->ia^2 + ib^2 + ic^2 = 3/2 * i_rate^2
    ltemp  = (m_mot->Irat << 5) / 10;        //Q5
    lltemp = ((int64_t)ltemp * (int64_t)m_alarm->param.kg_oc) >> 13;
    lltemp = ((int64_t)3*(lltemp * lltemp)) >> 1;   //Q10 3 * Q5 * Q5 >> 1
    m_alarm->param.oc_ulim = QSATLMT(lltemp , 0x7fffffff,0);

    lltemp = ((int64_t)ltemp * (int64_t)m_alarm->param.kg_ol) >> 13;
    lltemp = ((int64_t)3*(lltemp * lltemp)) >> 1;   //Q10 3 * Q5 * Q5 >> 1
    m_alarm->param.ol_ulim = QSATLMT(lltemp , 0x7fffffff,0);

	//over speed limatation
	lltemp = ((int64_t)(m_mot->Srat * m_mot->Sct) << 24) / m_mot->Nos;
	lltemp = lltemp / 100;
	m_alarm->param.os_ulim = QSATLMT(lltemp,0x7fffffff, 0);
	m_alarm->param.os_llim = -m_alarm->param.os_ulim;


//variables
    m_alarm->alarm_flag.all = 0;
    m_alarm->alarm          = SERVO_FALSE;
        
    m_alarm->self_check_flag = 0;
    m_alarm->self_check_cnt  = 0;

    m_alarm->oc_out = 0;
    m_alarm->ol_out = 0;
    m_alarm->oc_out_sum = 0;
    m_alarm->ol_out_sum = 0;
    
    m_alarm->vdc_out = 0;
    m_alarm->brake_flag = SERVO_FALSE;
    m_alarm->uv_delay_cnt = 0;
    
    m_alarm->mos_out = 0;

	m_alarm->perr_count = 0;
    m_alarm->alm_cnt    = SERVO_ERR_CODE_UPDATE_DELAY;


//functions
    m_alarm->func.fp_alarm_module_init = alarm_module_init;
    m_alarm->func.fp_alarm_var_init    = alarm_var_init;
    m_alarm->func.fp_alarm_manage      = alarm_manage;

    m_alarm->func.fp_alarm_over_load   = alarm_over_load;
	m_alarm->func.fp_alarm_over_speed  = alarm_over_speed;
	m_alarm->func.fp_alarm_out_control = alarm_out_control;
    m_alarm->func.fp_alarm_vdc         = alarm_vdc;
    m_alarm->func.fp_alarm_temp        = alarm_temp;
	m_alarm->func.fp_alarm_comm        = alarm_comm;
    m_alarm->func.fp_alarm_encoder     = alarm_encoder;
    m_alarm->func.fp_alarm_sto         = alarm_sto;
    m_alarm->func.fp_alarm_led         = alarm_led;
    m_alarm->func.fp_alarm_pulse_input = alarm_pulse_input;
    m_alarm->func.fp_hardware_oc       = alarm_hardware_oc;

    return SERVO_OK;

}


int16_t alarm_var_init(struct  aux_alarm *m_alarm,int16_t m_axis)
{
	(void)m_axis;

    if(SERVO_TRUE == m_alarm->alarm_flag.bit.OC)
    {
        m_alarm->oc_out = 0;
        m_alarm->oc_out_sum = 0;
    }

    if(SERVO_TRUE == m_alarm->alarm_flag.bit.OL)
    {
        m_alarm->ol_out = 0;
        m_alarm->ol_out_sum = 0;
    }

    if(SERVO_TRUE == m_alarm->alarm_flag.bit.OT)
    {
        m_alarm->mos_out = 0;
    }


    if(SERVO_TRUE == m_alarm->alarm_flag.bit.PF)
    {
        m_alarm->perr_count     = 0;
    }

    if((SERVO_TRUE == m_alarm->alarm_flag.bit.SC) &&\
     ghardware_check.func.fp_hardware_oc_clear(&ghardware_check))
    {

        hal_pin_write(gdev_group.p_hdocc, 0);
        hal_pin_write(gdev_group.p_hdocc, 0);
        hal_pin_write(gdev_group.p_hdocc, 0);
        hal_pin_write(gdev_group.p_hdocc, 0);
        hal_pin_write(gdev_group.p_hdocc, 0);

        hal_pin_write(gdev_group.p_hdocc, 1);
    }
	
    m_alarm->alarm_flag.all = 0;
    m_alarm->alarm          = SERVO_FALSE;
    m_alarm->alm_cnt        = SERVO_ERR_CODE_UPDATE_DELAY;


    return SERVO_OK;
}

static int16_t update_error_code(struct  aux_alarm *m_alarm)
{
	static uint8_t bits = 0;

	//update error code
	if(SERVO_TRUE == m_alarm->alarm)
	{
		if(m_alarm->alm_cnt++ > SERVO_ERR_CODE_UPDATE_DELAY)
		{

			while (((m_alarm->alarm_flag.all & (1 << bits)) >> bits) != 1) 
			{
				bits++;
				if(bits >= 32)
				{
                    bits = 0;
					return SERVO_OK;
				}
			}
			
			m_alarm->erro_code = 0xFF00 + bits + 1;
			m_alarm->alm_cnt = 0;
            bits++;
		}
	}
	else 
	{
		bits               = 0;
		m_alarm->alm_cnt   = SERVO_ERR_CODE_UPDATE_DELAY;
        m_alarm->erro_code = 0;
	}

	return SERVO_OK;
}


int16_t alarm_manage(struct  aux_alarm *m_alarm,void * m_servo,int16_t m_axis)
{
	
    //get the servo object
    
	app_servo_driver_t *p_servo = (struct app_servo_driver *)m_servo;
	servo_object_t *m_pobj = &p_servo->servo_object[m_axis];

    //self check
    if(SERVO_FALSE == m_alarm->self_check_flag)
    {
        m_alarm->self_check_cnt++;
        if(m_alarm->self_check_cnt >= m_alarm->param.self_check_time)
        {
            //hardware check
            if(ghardware_check.err_code == 0)
            {
                if(ghardware_check.func.fp_hardware_check(&ghardware_check,&p_servo->servo_object[m_axis].cur.mot) == SERVO_OK)
                {
                    m_alarm->self_check_flag = SERVO_TRUE;
                }
            }
            else 
            {
                m_alarm->self_check_flag = SERVO_TRUE;
            }
        }
    }

    //sto
    if(m_pobj->cur.hc.param.di_mode == HAL_DI_MODE_STO)
    {
        m_alarm->func.fp_alarm_sto(m_alarm,m_axis);
    }
    //over load
    m_alarm->func.fp_alarm_over_load(m_alarm,&m_pobj->cur.adc);
    
    ////voltage
    m_alarm->func.fp_alarm_vdc(m_alarm,&m_pobj->cur.adc,NULL,m_axis);

	//over speed
	m_alarm->func.fp_alarm_over_speed(m_alarm,m_servo,m_axis);

	//out control
	m_alarm->func.fp_alarm_out_control(m_alarm,m_servo,m_axis);
    
	// mos temperature
    m_alarm->func.fp_alarm_temp(m_alarm,&m_pobj->cur.adc,&m_pobj->cur.drv,m_axis);

	//communcation error
	m_alarm->func.fp_alarm_comm(m_alarm,m_axis);

    //encoder error
    m_alarm->func.fp_alarm_encoder(m_alarm,m_pobj,m_axis);

    //pulse input error
    if(ghardware_check.func.fp_hardware_pl(&ghardware_check))
    {
        m_alarm->func.fp_alarm_pulse_input(m_alarm,m_axis);
    }

    //hardware oc
    if(ghardware_check.func.fp_hardware_oc(&ghardware_check))
    {
    	m_alarm->func.fp_hardware_oc(m_alarm,m_axis);
    }

    if(m_alarm->alarm_flag.all != 0)
    {
        m_alarm->alarm = SERVO_TRUE;
    }

	//update error code
	update_error_code(m_alarm);
    
    //alarm led
    m_alarm->func.fp_alarm_led(m_alarm,m_axis);


    return SERVO_OK;
}



int16_t dynamic_brake_open(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis)
{

	servo_object_t *p_obj = (servo_object_t *)m_obj;
	
	switch (m_db->param.db_mode) 
	{
		case DYNAMIC_BRAKE_CURR_CLOSE:
			//initial 80%
			p_obj->cur.drv.func.fp_drv_pwm_enable_db(&p_obj->cur.drv,80,m_axis);
		break;
		case DYNAMIC_BRAKE_FAST_STOP:
			p_obj->cur.drv.func.fp_drv_pwm_enable_db(&p_obj->cur.drv,100,m_axis);	
		break;
		case DYNAMIC_BRAKE_LINEAR_ADJ:
		case DYNAMIC_BRAKE_FREE_STOP:
		default:
			//intial 0%
			p_obj->cur.drv.func.fp_drv_pwm_enable_db(&p_obj->cur.drv,0,m_axis);
		break;
	
	}

	return SERVO_OK;
}


int16_t dynamic_brake_close(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis)
{

	(void)m_db;
	servo_object_t *p_obj = (servo_object_t *)m_obj;

	p_obj->cur.drv.func.fp_drv_pwm_disable_db(&p_obj->cur.drv,m_axis);


	return SERVO_OK;
}


int16_t dynamic_brake_init(struct aux_dynamic_brake * m_db,motor_params_t *m_mot,int16_t m_axis)
{
	
	(void)m_axis;
	int32_t ltemp1,ltemp2;
	int64_t lltemp;
//parameters
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:please add read controller parameters from external memory
		sev_param_read16(OBJ_MEM_2005_01_ADDR, (uint16_t *)&m_db->param.db_mode, m_axis);
		sev_param_read16(OBJ_MEM_2005_02_ADDR, (uint16_t *)&m_db->param.db_cur_lim, m_axis);
		sev_param_read16(OBJ_MEM_2005_03_ADDR, (uint16_t *)&m_db->param.fnc, m_axis);
		sev_param_read32(OBJ_MEM_2005_04_ADDR, (uint32_t *)&m_db->param.tic, m_axis);
		sev_param_read16(OBJ_MEM_2005_05_ADDR, (uint16_t *)&m_db->param.kpc, m_axis);
		sev_param_read16(OBJ_MEM_2005_06_ADDR, (uint16_t *)&m_db->param.kic, m_axis);
		sev_param_read16(OBJ_MEM_2005_07_ADDR, (uint16_t *)&m_db->param.co_ulim, m_axis);
		sev_param_read16(OBJ_MEM_2005_08_ADDR, (uint16_t *)&m_db->param.co_llim, m_axis);
		sev_param_read32(OBJ_MEM_2005_09_ADDR, (uint32_t *)&m_db->param.ci_ulim, m_axis);
		sev_param_read32(OBJ_MEM_2005_0A_ADDR, (uint32_t *)&m_db->param.ci_llim, m_axis);
		sev_param_read32(OBJ_MEM_2005_0B_ADDR, (uint32_t *)&m_db->param.stop_spd_lim, m_axis);

    }
    else
    {

		m_db->param.db_mode			= DYNAMIC_BRAKE_LINEAR_ADJ;
		m_db->param.db_cur_lim		= 3000;	//15000 --->Imax
		m_db->param.stop_spd_lim	= 1677;	//Q24   --->NOS
		m_db->param.fnc				= 400;	//Hz
		m_db->param.tic				= 1000;	//Us
		m_db->param.co_ulim			= 16384;
		m_db->param.co_llim			= -16384;
		m_db->param.ci_ulim			= (1 << 30);	//Q30
		m_db->param.ci_llim			= -(1 << 30);	//Q30

    }    

    ltemp1  = (int32_t)m_mot->Ldm * (int32_t)m_mot->Imax; 
    ltemp2  = QMPY(m_db->param.fnc , Q13(1.79907),9);
    lltemp  = ((int64_t)(ltemp1) *(int64_t)(ltemp2)) >> 13;
    lltemp  = lltemp / m_mot->Vmax;
    
    m_db->param.kpc = QSATLMT(lltemp,32767,0);
    if(m_db->param.tic != 0)
    {
        ltemp1  = ((int32_t)m_db->param.kpc * (int32_t)m_mot->TS) / 1000; 
        ltemp1  = (ltemp1 << 4) / m_db->param.tic;
        m_db->param.kic = QSATLMT(ltemp1,32767,0);
    }
    else
    {
        m_db->param.kic = 0;
    }

//variables------------------------------------------------------------------------------

	m_db->db_on_flag = SERVO_FALSE;
	m_db->udb        = 0;
	m_db->idb        = 0;
	m_db->idb_ref    = m_db->param.db_cur_lim;
	m_db->idb_s      = 0;
	m_db->idbi_s.l   = 0;

//functions------------------------------------------------------------------------------

	m_db->func.fp_dynamic_brake_open  = dynamic_brake_open;
	m_db->func.fp_dynamic_brake_close = dynamic_brake_close;
	m_db->func.fp_dynamic_brake_init  = dynamic_brake_init;
	m_db->func.fp_dynamic_brake_ctrl  = dynamic_brake_ctrl;

	return SERVO_OK;
}


int16_t dynamic_brake_ctrl(struct aux_dynamic_brake * m_db,void *m_obj,int16_t m_axis)
{

	int16_t erro,ua,ub,uc;
	int32_t ltmpa , ltmpb , ltmp,mot_spd;
	uint32_t ultmp,da,db,dc; 
	int64_t lltmp;
	servo_object_t *p_obj = (servo_object_t *)m_obj;

	switch (m_db->param.db_mode) 
	{
		case DYNAMIC_BRAKE_LINEAR_ADJ:
			
			//abs
			mot_spd = QABS(p_obj->cur.rsv.mot_spd);

			//get speed duty
			ultmp = (((int64_t)p_obj->cur.drv.pwm_cnt * (int64_t)mot_spd) >> 24);

			//limitation
			ultmp = QSATLMT(ultmp,(p_obj->cur.drv.pwm_cnt-(p_obj->cur.drv.pwm_cnt >> 6)),0);
	
			da = (p_obj->cur.adc.ia < 0)?(ultmp):(p_obj->cur.drv.pwm_cnt);
			db = (p_obj->cur.adc.ib < 0)?(ultmp):(p_obj->cur.drv.pwm_cnt);
			dc = (p_obj->cur.adc.ic < 0)?(ultmp):(p_obj->cur.drv.pwm_cnt);

		break;
		case DYNAMIC_BRAKE_CURR_CLOSE:

			ltmpa = p_obj->cur.adc.ia;
			ltmpb = p_obj->cur.adc.ib;

			//0.5 * (a^2 + b^2 + c^2)
			lltmp = (ltmpa * ltmpa) + (ltmpb * ltmpb) + (ltmpa * ltmpb);
			ultmp = QSATLMT(lltmp,0x3FFF0000,0);
			m_db->idb = Qsqrtu32(ultmp);
	
			/*Error Calculate*/
			ltmp =  m_db->idb  - m_db->idb_ref;
			erro = QSATLMT(ltmp,32767, -32767);

			/*Kp Calculate*/
			ltmp = QMPY(m_db->param.kpc, ltmp, 9);
			m_db->idb_s = QSATLMT(ltmp,32767, -32767);

			/*Ki Calculate*/
		    ltmp = m_db->idbi_s.l + QMPY(m_db->param.kic,(8*erro),0);//Q30
		    m_db->idbi_s.l  = QSATLMT(ltmp,m_db->param.ci_ulim,m_db->param.ci_llim);

		    /*PI regulator output for volatge Q14*/
		    ltmp = m_db->idb_s + m_db->idbi_s.s[1];     //Q14
		    m_db->udb = QSATLMT(ltmp,m_db->param.co_ulim,m_db->param.co_llim);

			ua = (p_obj->cur.adc.ia < 0)?(m_db->udb):(m_db->param.co_ulim);
			ub = (p_obj->cur.adc.ib < 0)?(m_db->udb):(m_db->param.co_ulim);
			uc = (p_obj->cur.adc.ic < 0)?(m_db->udb):(m_db->param.co_ulim);

			//round off
			ltmp = ((int32_t)(ua) * (int32_t)(p_obj->cur.drv.pwm_cnt)) >> 14;
			da   = QSATLMT(ltmp, (int32_t)p_obj->cur.drv.pwm_cnt, 0);

			ltmp = ((int32_t)(ub) * (int32_t)(p_obj->cur.drv.pwm_cnt)) >> 14;
			db   = QSATLMT(ltmp, (int32_t)p_obj->cur.drv.pwm_cnt, 0);

			ltmp = ((int32_t)(uc) * (int32_t)(p_obj->cur.drv.pwm_cnt)) >> 14;
			dc   = QSATLMT(ltmp, (int32_t)p_obj->cur.drv.pwm_cnt, 0);


		break;
		case DYNAMIC_BRAKE_FAST_STOP:
			da = 0;
			db = 0;
			dc = 0;
		break;
		case DYNAMIC_BRAKE_FREE_STOP:
		default:
			da = p_obj->cur.drv.pwm_cnt;
			db = p_obj->cur.drv.pwm_cnt;
			dc = p_obj->cur.drv.pwm_cnt;
		break;	
	}

	//set duty
	p_obj->cur.drv.func.fp_drv_pwm_set_duty(&p_obj->cur.drv,&da,&db,&dc,m_axis);

	return SERVO_OK;

}


int16_t power_manage_init(struct aux_power_management * m_pwr,motor_params_t *m_mot,int16_t m_axis)
{
	(void)m_axis;
	(void)m_mot;
//parameters
    if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:please add read controller parameters from external memory
		sev_param_read16(OBJ_MEM_2004_01_ADDR, (uint16_t *)&m_pwr->param.mask_flag.all, m_axis);
		sev_param_read32(OBJ_MEM_2004_02_ADDR, (uint32_t *)&m_pwr->param.kf_vbus,  m_axis);
		sev_param_read16(OBJ_MEM_2004_03_ADDR, (uint16_t *)&m_pwr->param.dv_lim, m_axis);
		sev_param_read16(OBJ_MEM_2004_04_ADDR, (uint16_t *)&m_pwr->param.vbus_detec_time, m_axis);
		sev_param_read16(OBJ_MEM_2004_05_ADDR, (uint16_t *)&m_pwr->param.soft_on_thd, m_axis);
		sev_param_read16(OBJ_MEM_2004_06_ADDR, (uint16_t *)&m_pwr->param.soft_off_thd, m_axis);
		sev_param_read16(OBJ_MEM_2004_07_ADDR, (uint16_t *)&m_pwr->param.brake_disc_delay, m_axis);

    }
    else
    {
        m_pwr->param.kf_vbus = Q24(0.25);
        m_pwr->param.dv_lim  = 50;				//5v

        m_pwr->param.soft_on_thd = 120;			//12v
        m_pwr->param.soft_off_thd = 60;			//6v     

        m_pwr->param.brake_disc_delay = 100;    //100ms
        
        m_pwr->param.mask_flag.all       = 0;
        m_pwr->param.mask_flag.bit.RELAY = 1;
		m_pwr->param.mask_flag.bit.EBRA  = 0;
		m_pwr->param.mask_flag.bit.DBRA  = 0;
		

    }    


//variables------------------------------------------------------------------------------
    //m_pwr->safe_state = POWER_IDLE_STATE;
    m_pwr->soft_start_flag = SERVO_FALSE;
    m_pwr->vbus = 0;
    m_pwr->vbus_last = 0;

    m_pwr->brake_disc_cnt = 0;
    m_pwr->in_brake_disc_flag = SERVO_FALSE;
    m_pwr->ex_brake_disc_flag = SERVO_FALSE;
    m_pwr->brake_hold_flag = SERVO_FALSE;
    

//functions
    m_pwr->func.fp_power_manage_init = power_manage_init;
    m_pwr->func.fp_power_manage      = power_manage;

    return SERVO_OK;
}


int16_t power_manage(struct aux_power_management * m_pwr ,\
                                    adc_measure_t *m_adc,
                                    driver_output_t *m_drive,int16_t m_axis)
{   
    int32_t ltmp;
    m_pwr->vbus = std_lowpass_filter1(m_adc->vdc,m_pwr->param.kf_vbus,m_pwr->vbus);

    m_pwr->vbus_detec_cnt++;
    if(m_pwr->vbus_detec_cnt >= m_pwr->param.vbus_detec_time)
    {
        ltmp = m_pwr->vbus - m_pwr->vbus_last;
        ltmp = QABS(ltmp);
        m_pwr->vbus_last = m_pwr->vbus;
        m_pwr->vbus_detec_cnt = 0;
    }
    else
    {
        ltmp = 20000;
    }

    if(m_pwr->vbus > m_pwr->param.soft_on_thd && ltmp < m_pwr->param.dv_lim)
    {
        m_pwr->soft_start_flag = SERVO_TRUE;
    }
    else if (m_pwr->vbus < m_pwr->param.soft_off_thd)
    {
        m_pwr->soft_start_flag = SERVO_FALSE;
    }
    else
    {
        ;
    }
    
    //relay
    if(SERVO_FALSE == m_pwr->param.mask_flag.bit.RELAY)
    {
        if(SERVO_TRUE == m_pwr->soft_start_flag)
        {
            m_drive->func.fp_relay_on(m_drive,m_axis);
        }
        else
        {
            m_drive->func.fp_relay_off(m_drive,m_axis);
        }  
    }

    //brake disc enable
    if(SERVO_FALSE == m_pwr->param.mask_flag.bit.EBRA)
    {
        if(SERVO_FALSE == m_pwr->in_brake_disc_flag &&\
           SERVO_FALSE == m_pwr->ex_brake_disc_flag)
        {
            m_drive->func.fp_brake_disc_off(m_drive,m_axis);
            m_pwr->brake_hold_flag = SERVO_FALSE;
        }
        else if(SERVO_FALSE == m_pwr->brake_hold_flag)
        {
            m_pwr->brake_disc_cnt++;
            if(m_pwr->brake_disc_cnt >= m_pwr->param.brake_disc_delay)
            {
				m_drive->func.fp_brake_disc_excitation(m_drive,m_axis);
                m_pwr->brake_hold_flag = SERVO_TRUE;
            }
        }
        else if (SERVO_TRUE == m_pwr->brake_hold_flag)
        {
            m_pwr->brake_disc_cnt = 0;
            m_drive->func.fp_brake_disc_hold(m_drive,m_axis);
        }
        else
        {
            ;
        }

    }

    return SERVO_OK;
}

