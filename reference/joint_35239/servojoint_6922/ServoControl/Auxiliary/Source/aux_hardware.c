#include "aux_hardware.h"
#include "std_servolib.h"
#include "misc_config.h"
#include "inter_memory_list.h"
#include "app_servo_object.h"
#include "sev_fram_operate.h"

int32_t E_COM2_TABLE[SERVO_ERR_CMP_LEN] = {0};
int32_t E_COM3_TABLE[SERVO_ERR_CMP_LEN] = {0};

/**
 * @brief Global hardware profile registry
 * Add new hardware SKUs here without modifying the core control algorithms.
 */
static const hardware_profile_t s_hw_profiles[];
/*-------------------------[HARDWARE CONFIG FUNCTION DECLEAR]------------------------------*/

int16_t hardware_config_init(struct hardware_config *m_hc,int16_t m_axis)
{

	hal_encoder_config_t enc_cfg;
    hal_pulout_cfg_t     pul_cfg;
    hal_pulin_cfg_t      pulin_cfg;
    uint32_t ultmp;
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //DONE:get parameters from external memory
		sev_param_read16(OBJ_MEM_201E_01_ADDR, (uint16_t *)&m_hc->param.di_mode,  m_axis);

		sev_param_read16(OBJ_MEM_201E_02_ADDR, (uint16_t *)&m_hc->param.enc_type_1st,  m_axis);
		sev_param_read32(OBJ_MEM_201E_03_ADDR, (uint32_t *)&m_hc->param.bd_rate_1st,  m_axis);
		sev_param_read32(OBJ_MEM_201E_04_ADDR, (uint32_t *)&m_hc->param.mt_bits_1st,  m_axis);
		sev_param_read32(OBJ_MEM_201E_05_ADDR, (uint32_t *)&m_hc->param.st_bits_1st,  m_axis);

		sev_param_read16(OBJ_MEM_201E_06_ADDR, (uint16_t *)&m_hc->param.enc_type_2nd,  m_axis);
		sev_param_read32(OBJ_MEM_201E_07_ADDR, (uint32_t *)&m_hc->param.bd_rate_2nd,  m_axis);
		sev_param_read32(OBJ_MEM_201E_08_ADDR, (uint32_t *)&m_hc->param.mt_bits_2nd,  m_axis);
		sev_param_read32(OBJ_MEM_201E_09_ADDR, (uint32_t *)&m_hc->param.st_bits_2nd,  m_axis);

		sev_param_read16(OBJ_MEM_201E_0A_ADDR, (uint16_t *)&m_hc->param.brake_type,  m_axis);

		sev_param_read8(OBJ_MEM_201E_0B_ADDR, (uint8_t *)&m_hc->param.can_id,  m_axis);

		sev_param_read16(OBJ_MEM_201E_0C_ADDR, (uint16_t *)&m_hc->param.enc_type_3rd, m_axis);
		sev_param_read32(OBJ_MEM_201E_0D_ADDR, (uint32_t *)&m_hc->param.bd_rate_3rd,  m_axis);
		sev_param_read32(OBJ_MEM_201E_0E_ADDR, (uint32_t *)&m_hc->param.mt_bits_3rd,  m_axis);
		sev_param_read32(OBJ_MEM_201E_0F_ADDR, (uint32_t *)&m_hc->param.st_bits_3rd,  m_axis);

		sev_param_read8(OBJ_MEM_201E_10_ADDR, (uint8_t *)&m_hc->param.modbus_id,      m_axis);

        sev_param_read8(OBJ_MEM_201E_11_ADDR, (uint8_t *)&m_hc->param.pulout_src,     m_axis);
        sev_param_read16(OBJ_MEM_201E_12_ADDR, (uint16_t *)&m_hc->param.pulout_type, m_axis);
        sev_param_read32(OBJ_MEM_201E_13_ADDR, (uint32_t *)&m_hc->param.pulout_fre,  m_axis);
        sev_param_read32(OBJ_MEM_201E_14_ADDR, (uint32_t *)&m_hc->param.pulout_abz_res,  m_axis);

        sev_param_read16(OBJ_MEM_201E_15_ADDR, (uint16_t *)&m_hc->param.pulin_type, m_axis);
        sev_param_read32(OBJ_MEM_201E_16_ADDR, (uint32_t *)&m_hc->param.pulin_res,  m_axis);

    }
    else
    {
        m_hc->param.di_mode      = HAL_DI_MODE_DI;     
    
        //m_hc->param.enc_type_1st = HAL_ENC_TYPE_ABZ;
    	//m_hc->param.bd_rate_1st = 0;
    	//m_hc->param.mt_bits_1st = 0;
    	//m_hc->param.st_bits_1st = 20000;


        m_hc->param.enc_type_1st = HAL_ENC_TYPE_BISSC;
        //m_hc->param.enc_type_1st = HAL_ENC_TYPE_NONE;
    	
#if     (SERVO_JOINT_TYPE != 40)
        m_hc->param.bd_rate_1st = 1500000;
    	m_hc->param.mt_bits_1st = 0;
    	m_hc->param.st_bits_1st = 19;
#else
        m_hc->param.bd_rate_1st = 1300000;
    	m_hc->param.mt_bits_1st = 0;
    	m_hc->param.st_bits_1st = 20;

#endif



        m_hc->param.enc_type_2nd = HAL_ENC_TYPE_BISSC;
        //m_hc->param.enc_type_2nd = HAL_ENC_TYPE_NONE;
    	m_hc->param.bd_rate_2nd = 3000000;
    	m_hc->param.mt_bits_2nd = 12;
    	m_hc->param.st_bits_2nd = 19;

		m_hc->param.enc_type_3rd = HAL_ENC_TYPE_BISSC;
        //m_hc->param.enc_type_3rd = HAL_ENC_TYPE_NONE;
    	m_hc->param.bd_rate_3rd = 1500000;
    	m_hc->param.mt_bits_3rd = 0;
    	m_hc->param.st_bits_3rd = 19;

        m_hc->param.brake_type  = HAL_BRAKE_TYPE_NORMAL;

        m_hc->param.pulout_src     = 1;
        m_hc->param.pulout_type    = HAL_PULOUT_TYPE_NONE;
        m_hc->param.pulout_fre     = 250000U;
        m_hc->param.pulout_abz_res = 12000U;

        m_hc->param.pulin_type     = HAL_PULIN_TYPE_NONE;
        m_hc->param.pulin_res      = 3000U;

		m_hc->param.can_id      = 1;
		m_hc->param.modbus_id   = 1;

    }
    //IO-config

    switch (m_hc->param.di_mode) 
    {
        case HAL_DI_MODE_DI:
            //disable sto
            hal_pin_write(gdev_group.p_sto,HAL_STO_DISABLE_LEVEL);
            
        break;

        case HAL_DI_MODE_PD:
            //disable sto
            //hal_pin_write(gdev_group.p_sto,HAL_STO_DISABLE_LEVEL);

            //TODO:add config function
            //hal_di_config(gdev_group.p_di0,HAL_DI_MODE_PD);
            //hal_di_config(gdev_group.p_di1,HAL_DI_MODE_PD);

        break;

        case HAL_DI_MODE_STO:
        default:
            //enable sto
            hal_pin_write(gdev_group.p_sto,HAL_STO_ENABLE_LEVEL);

        break;
    
    }

    //encoder 1st -- hardware config
    if(m_hc->param.enc_type_1st != HAL_ENC_TYPE_NONE)
    {
    	enc_cfg.enc_type = m_hc->param.enc_type_1st;
        switch (enc_cfg.enc_type) 
        {
            case HAL_ENC_TYPE_ABZ:
                enc_cfg.ABZ.st_bits = m_hc->param.st_bits_1st;

            break;

            case HAL_ENC_TYPE_BISSC:
            	enc_cfg.BISSC.bd_rate = m_hc->param.bd_rate_1st;
            	enc_cfg.BISSC.mt_bits = m_hc->param.mt_bits_1st;
            	enc_cfg.BISSC.st_bits = m_hc->param.st_bits_1st;
            break;

            default:

            break;
        }

    	hal_encoder_config(gdev_group.p_enc_mot, &enc_cfg);
    }

    //encoder 2nd -- hardware config
    if(m_hc->param.enc_type_2nd != HAL_ENC_TYPE_NONE)
    {
    	enc_cfg.enc_type = m_hc->param.enc_type_2nd;

        switch (enc_cfg.enc_type) 
        {
            case HAL_ENC_TYPE_ABZ:

            break;

            case HAL_ENC_TYPE_BISSC:
            	enc_cfg.BISSC.bd_rate = m_hc->param.bd_rate_2nd;
            	enc_cfg.BISSC.mt_bits = m_hc->param.mt_bits_2nd;
            	enc_cfg.BISSC.st_bits = m_hc->param.st_bits_2nd;
            break;

            default:

            break;
        }

    	hal_encoder_config(gdev_group.p_enc_til, &enc_cfg);
    }

    //encoder 3rd -- hardware config
    if(m_hc->param.enc_type_3rd != HAL_ENC_TYPE_NONE)
    {
    	enc_cfg.enc_type = m_hc->param.enc_type_3rd;

        switch (enc_cfg.enc_type) 
        {
            case HAL_ENC_TYPE_ABZ:

            break;

            case HAL_ENC_TYPE_BISSC:
            	enc_cfg.BISSC.bd_rate = m_hc->param.bd_rate_3rd;
            	enc_cfg.BISSC.mt_bits = m_hc->param.mt_bits_3rd;
            	enc_cfg.BISSC.st_bits = m_hc->param.st_bits_3rd;
            break;

            default:

            break;
        }

    	hal_encoder_config(gdev_group.p_enc_cmp, &enc_cfg);
    }


    //brake logic config-------------------------------------------------------
    if(m_hc->param.brake_type != HAL_BRAKE_TYPE_RSVD)
    {
        switch (m_hc->param.brake_type) 
        {
            case HAL_BRAKE_TYPE_NORMAL:
                //DONE:add brake config
                hal_brake_config(gdev_group.p_brake, 50, 50, 0);
            break;
            case HAL_BRAKE_TYPE_REDUCE:
                //DONE:add brake config
                hal_brake_config(gdev_group.p_brake, 50, 15, 400);
            break;

            default:
                //DONE:add brake config
                hal_brake_config(gdev_group.p_brake, 50, 50, 0);
            break;
    
        }
    }
    //config pulse output-----------------------------------------------------

    if( m_hc->param.pulout_type != HAL_PULOUT_TYPE_NONE)
    {
        pul_cfg.type = m_hc->param.pulout_type;

        switch (pul_cfg.type) 
        {
            case HAL_PULOUT_TYPE_ABZ:
                pul_cfg.ABZ.fre = m_hc->param.pulout_fre;
                pul_cfg.ABZ.res_line =  m_hc->param.pulout_abz_res;
        
            break;

            default:

            break;
        }

        switch (m_hc->param.pulout_src) 
        {
            case 1:
                pul_cfg.src_sel = gdev_group.p_enc_mot;
            break;

            case 2:
                pul_cfg.src_sel = gdev_group.p_enc_til;
            break;

            default:

            break;
    
        }

        //hal_pulout_config(gdev_group.p_pulout1,&pul_cfg);
    }
    //end of config pulse output-----------------------------------------------
    

    //config pulse input-----------------------------------------------------
    if( m_hc->param.pulin_type != HAL_PULIN_TYPE_NONE)
    {
        pulin_cfg.type = m_hc->param.pulin_type;
        pulin_cfg.res_line = m_hc->param.pulin_res;

        //hal_pulin_config(gdev_group.p_pulin1, &pulin_cfg);

    }

    //function
    m_hc->func.fp_hardware_config_init = hardware_config_init;

    return SERVO_OK;
}


/*--------------------------[CURRENT ADC FUNCTION DECLEAR]----------------------------------*/

int16_t curadc_calculate(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
//Variables------------------------------------------------------------------------------
    int32_t ltemp;

    //TODO:Hardware abstraction layer to get adc value
	hal_adc_read(gdev_group.p_adc_u, HAL_ADC_U_CUR_CHANNEL, &m_adc->ia_in);
	hal_adc_read(gdev_group.p_adc_v, HAL_ADC_V_CUR_CHANNEL, &m_adc->ib_in);


//Calculate------------------------------------------------------------------------------
    if(m_adc->param.phase_sel == AB_PHS)
    {
        ltemp     = QMPY((m_adc->ia_in - m_adc->param.ia_ofst),m_adc->param.kia,12);
        m_adc->ia = QSATLMT(ltemp,32767,-32767);

        ltemp     = QMPY((m_adc->ib_in - m_adc->param.ib_ofst),m_adc->param.kib,12);
        m_adc->ib = QSATLMT(ltemp,32767,-32767);

        ltemp     = -m_adc->ia - m_adc->ib;
        m_adc->ic = QSATLMT(ltemp,32767,-32767);

    }
    else if (m_adc->param.phase_sel == AC_PHS)
    {
        ltemp     = QMPY((m_adc->ia_in - m_adc->param.ia_ofst),m_adc->param.kia,12);
        m_adc->ia = QSATLMT(ltemp,32767,-32767);

        ltemp     = QMPY((m_adc->ic_in - m_adc->param.ic_ofst),m_adc->param.kic,12);
        m_adc->ic = QSATLMT(ltemp,32767,-32767);

        ltemp     = -m_adc->ia - m_adc->ic;
        m_adc->ib = QSATLMT(ltemp,32767,-32767);  
    }
    else
    {
        ltemp     = QMPY((m_adc->ib_in - m_adc->param.ib_ofst),m_adc->param.kib,12);
        m_adc->ib = QSATLMT(ltemp,32767,-32767);

        ltemp     = QMPY((m_adc->ic_in - m_adc->param.ic_ofst),m_adc->param.kic,12);
        m_adc->ic = QSATLMT(ltemp,32767,-32767);

        ltemp     = -m_adc->ib - m_adc->ic;
        m_adc->ia = QSATLMT(ltemp,32767,-32767); 

    }
    
    return SERVO_OK;

}


int16_t curadc_adjust(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
    //TODO:Hardware abstraction layer to get adc value
	hal_adc_read(gdev_group.p_adc_u, HAL_ADC_U_CUR_CHANNEL, &m_adc->ia_in);
	hal_adc_read(gdev_group.p_adc_v, HAL_ADC_V_CUR_CHANNEL, &m_adc->ib_in);

    m_adc->ia_sum = m_adc->ia_sum + m_adc->ia_in;
    m_adc->ib_sum = m_adc->ib_sum + m_adc->ib_in;
    m_adc->ic_sum = m_adc->ic_sum + m_adc->ic_in;

    if((++(m_adc->curr_adj_cnt)) >= 1024)
    {

        m_adc->param.ia_ofst =  (int32_t)(m_adc->ia_sum >> 10);
        m_adc->param.ib_ofst =  (int32_t)(m_adc->ib_sum >> 10);
        m_adc->param.ic_ofst =  (int32_t)(m_adc->ic_sum >> 10);

        //TODO:Hardware abstraction layer to update adc offset value 
        m_adc->curr_adj_flg    = SERVO_TRUE;
        m_adc->curr_adj_cnt    = 0;

        m_adc->ia_sum          = 0;
        m_adc->ib_sum          = 0;
        m_adc->ic_sum          = 0;

        //write fram
		sev_param_write32(OBJ_MEM_2001_08_ADDR,(uint32_t*)&m_adc->param.ia_ofst, m_axis);
		sev_param_write32(OBJ_MEM_2001_09_ADDR,(uint32_t*)&m_adc->param.ib_ofst, m_axis);
		sev_param_write32(OBJ_MEM_2001_0A_ADDR,(uint32_t*)&m_adc->param.ic_ofst, m_axis);
    }

    return SERVO_OK;

}


int16_t curadc_feedback(struct adc_measure *m_adc ,\
                        int16_t *m_ia , int16_t *m_ib,int16_t *m_ic)
{

    *m_ia = m_adc->ia;
    *m_ib = m_adc->ib;
    *m_ic = m_adc->ic;

    return SERVO_OK;

}



int16_t voladc_calculate(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
//variable-------------------------------------------------------------------------------
    //TODO:Hardware abstraction layer to get adc value
	hal_adc_read(gdev_group.p_adc_x, HAL_ADC_VBUS_CHANNEL, &m_adc->vdc_in);

//calcualte------------------------------------------------------------------------------
    m_adc->vdc = QMPY((m_adc->vdc_in - m_adc->param.vdc_ofst),m_adc->param.kvdc,14);

	
    return SERVO_OK;
}


int16_t voladc_adjust(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
    //TODO:Hardware abstraction layer to update adc offset value 
	hal_adc_read(gdev_group.p_adc_x, HAL_ADC_VBUS_CHANNEL, &m_adc->vdc_in);

    m_adc->vdc_sum = m_adc->vdc_sum + m_adc->vdc_in;

    if((++(m_adc->vol_adj_cnt)) >= 1024)
    {

        m_adc->param.vdc_ofst =  (int32_t)(m_adc->vdc_sum >> 10);

        m_adc->vol_adj_flg    = SERVO_TRUE;
        m_adc->vol_adj_cnt    = 0;

        m_adc->vdc_sum        = 0;

    }

    return SERVO_OK;

}


int16_t voladc_feedback(struct adc_measure *m_adc ,\
                                    int16_t *m_vdc , int16_t *m_vuv,int16_t *m_vvw)
{

    
    if(NULL != m_vdc)
    {
        *m_vdc = m_adc->vdc;
    }

    if(NULL != m_vuv)
    {
        *m_vuv = m_adc->v_uv;
    }
    
    if(NULL != m_vvw)
    {
        *m_vvw = m_adc->v_vw;
    }
    

    return SERVO_OK;
}

uint16_t M_NTC_TABLE[] = {62870,60852,57827,53656,48390,42322,35926,29713,24083,19253,15275,12086,9574,7613,6089,4903,3977};

int16_t tempadc_calculate(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
//variable-------------------------------------------------------------------------------
    //DONE:Hardware abstraction layer to get adc value
	//m_adc->mos_temp_in = 0;
    hal_adc_read(gdev_group.p_adc_x, HAL_ADC_TEMP_CHANNEL, &m_adc->mos_temp_in);


//calcualte------------------------------------------------------------------------------

    //get mos temp
    if(m_adc->mos_temp_in <= M_NTC_TABLE[16])
    {
        m_adc->mos_temp = 12000;
    }
    else if (m_adc->mos_temp_in >= M_NTC_TABLE[0]) 
    {
        m_adc->mos_temp = -4000;
    }
    else 
    {
        for(uint8_t i = 0;i < MISC_ARRAY_NUM(M_NTC_TABLE);i++)
        {
            if(m_adc->mos_temp_in <= M_NTC_TABLE[i] && m_adc->mos_temp_in >= M_NTC_TABLE[i+1])
            {
               //calculate temp
               m_adc->mos_temp =(i - 4) * 1000 + (M_NTC_TABLE[i] - m_adc->mos_temp_in)* 1000/(M_NTC_TABLE[i] - M_NTC_TABLE[i+1]);
               break; 
            }
        }
    }

	hal_ctemp_read(gdev_group.p_ctemp,&m_adc->chip_temp);

    return SERVO_OK;
}

int16_t tempadc_adjust(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
    //DONE:Hardware abstraction layer to update adc offset value 
	//m_adc->mos_temp_in = 0;
    hal_adc_read(gdev_group.p_adc_x, HAL_ADC_TEMP_CHANNEL, &m_adc->mos_temp_in);

    m_adc->mos_temp_sum = m_adc->mos_temp_sum + m_adc->mos_temp_in;

    if((++(m_adc->temp_adj_cnt)) >= 1024)
    {

        m_adc->param.mos_ofst =  (int32_t)(m_adc->mos_temp_sum >> 10);

        m_adc->temp_adj_flg    = SERVO_TRUE;
        m_adc->temp_adj_cnt    = 0;

        m_adc->mos_temp_sum        = 0;

    }

    return SERVO_OK;

}

int16_t tempadc_feedback(struct adc_measure *m_adc , int16_t *m_mos)
{

    *m_mos = m_adc->mos_temp;

    return SERVO_OK;
}

int16_t anaadc_calculate(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
	hal_adc_read(gdev_group.p_adc_x, HAL_ADC_AIN1_CHANNEL, &m_adc->ana_in);
	
	m_adc->ana_value = QMPY((m_adc->ana_in - m_adc->param.ana_offset),m_adc->param.kana,14);

	return SERVO_OK;
}

int16_t anaadc_adjust(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
    //TODO:Hardware abstraction layer to update adc offset value 
	hal_adc_read(gdev_group.p_adc_x, HAL_ADC_AIN1_CHANNEL, &m_adc->ana_in);

    m_adc->ana_sum = m_adc->ana_sum + m_adc->ana_in;

    if((++(m_adc->ana_adj_cnt)) >= 1024)
    {

        m_adc->param.ana_offset =  (int32_t)(m_adc->ana_sum >> 10);

        m_adc->ana_adj_flg    = SERVO_TRUE;
        m_adc->ana_adj_cnt    = 0;

        m_adc->ana_sum        = 0;

        //write fram
        sev_param_write32(OBJ_MEM_2001_0E_ADDR,(uint32_t*)&m_adc->param.ana_offset, m_axis);
    }

    return SERVO_OK;

}

int16_t anaadc_feedback(struct adc_measure *m_adc , int16_t *m_ana)
{

   *m_ana = m_adc->ana_value;

    return SERVO_OK;
}


int16_t preadc_calculate(struct adc_measure *m_adc , int16_t m_axis)
{
	(void)m_axis;
    int32_t ltmp;
    //DONE:Hardware abstraction layer
	hal_adc_read(gdev_group.p_adc_x, HAL_ADC_PRE_CHANNEL, &m_adc->pre_in);

    //DONE:K
    ltmp = QMPY((m_adc->pre_in - m_adc->param.pre_ofst), m_adc->param.kpre, 0);

    //DONE:LPF
    m_adc->pre_val = std_lowpass_filter1(ltmp,m_adc->param.kpre_lpf,m_adc->pre_val);
    
    return SERVO_OK;
}

int16_t preadc_adjust(struct adc_measure *m_adc , int16_t m_axis)
{

	(void)m_axis;
    //TODO:Hardware abstraction layer to update adc offset value 
	hal_adc_read(gdev_group.p_adc_x, HAL_ADC_PRE_CHANNEL, &m_adc->pre_in);

    m_adc->pre_sum = m_adc->pre_sum + m_adc->pre_in;

    if((++(m_adc->pre_adj_cnt)) >= 1024)
    {

        m_adc->param.pre_ofst =  (int32_t)(m_adc->pre_sum >> 10);

        m_adc->pre_adj_flg    = SERVO_TRUE;
        m_adc->pre_adj_cnt    = 0;

        m_adc->pre_sum        = 0;

        //write fram
        sev_param_write32(OBJ_MEM_2001_16_ADDR,(uint32_t*)&m_adc->param.pre_ofst, m_axis);

    }
    
    return SERVO_OK;

}

int16_t preadc_feedback(struct adc_measure *m_adc , int32_t *m_pre)
{

    *m_pre = m_adc->pre_val;
    
    return SERVO_OK;
}


int16_t adc_measure_module_init(struct adc_measure *m_adc,hardware_check_t *m_hard,void*m_mot , int16_t m_axis)
{
	(void)m_axis;
    //TODO:programe the function
    motor_params_t *p_mot = (motor_params_t *)m_mot;
    int64_t lltmp = 0;
    int64_t numerator;
    int64_t denominator;
//parameters-----------------------------------------------------------------------------
    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //DONE:get parameters from external memory
		sev_param_read16(OBJ_MEM_2001_01_ADDR,(uint16_t*)&m_adc->param.phase_sel,m_axis);
		sev_param_read32(OBJ_MEM_2001_02_ADDR,(uint32_t*)&m_adc->param.kia, m_axis);
		sev_param_read32(OBJ_MEM_2001_03_ADDR,(uint32_t*)&m_adc->param.kib, m_axis);
		sev_param_read32(OBJ_MEM_2001_04_ADDR,(uint32_t*)&m_adc->param.kic, m_axis);
		sev_param_read16(OBJ_MEM_2001_05_ADDR,(uint16_t*)&m_adc->param.kia_adj,m_axis);
		sev_param_read16(OBJ_MEM_2001_06_ADDR,(uint16_t*)&m_adc->param.kib_adj,m_axis);
		sev_param_read16(OBJ_MEM_2001_07_ADDR,(uint16_t*)&m_adc->param.kic_adj,m_axis);
		sev_param_read32(OBJ_MEM_2001_08_ADDR,(uint32_t*)&m_adc->param.ia_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_09_ADDR,(uint32_t*)&m_adc->param.ib_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_0A_ADDR,(uint32_t*)&m_adc->param.ic_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_0B_ADDR,(uint32_t*)&m_adc->param.kvdc, m_axis);
		sev_param_read32(OBJ_MEM_2001_0C_ADDR,(uint32_t*)&m_adc->param.vdc_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_0D_ADDR,(uint32_t*)&m_adc->param.kana, m_axis);
		sev_param_read32(OBJ_MEM_2001_0E_ADDR,(uint32_t*)&m_adc->param.ana_offset, m_axis);
		sev_param_read32(OBJ_MEM_2001_0F_ADDR,(uint32_t*)&m_adc->param.kmos, m_axis);
		sev_param_read32(OBJ_MEM_2001_10_ADDR,(uint32_t*)&m_adc->param.mos_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_11_ADDR,(uint32_t*)&m_adc->param.kv_uv, m_axis);
		sev_param_read32(OBJ_MEM_2001_12_ADDR,(uint32_t*)&m_adc->param.vuv_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_13_ADDR,(uint32_t*)&m_adc->param.kv_vw, m_axis);
		sev_param_read32(OBJ_MEM_2001_14_ADDR,(uint32_t*)&m_adc->param.vvw_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_15_ADDR,(uint32_t*)&m_adc->param.kpre, m_axis);
		sev_param_read32(OBJ_MEM_2001_16_ADDR,(uint32_t*)&m_adc->param.pre_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2001_17_ADDR,(uint32_t*)&m_adc->param.kpre_lpf, m_axis);
		
	}
    else
    {
        m_adc->param.phase_sel = AB_PHS;
        
        m_adc->param.ia_ofst = 32886;
        m_adc->param.ib_ofst = 32839;
        m_adc->param.ic_ofst = 0;
/////////////////////////////////////////////////////////////////////////////////////////
//              0.008(ohm)       125^3
//		IW = (-----------   * ----------- * 2^15) * IS  = Ksinc * IS	
//	            0.32 (volt)       2^21
//--------------------------------------------------------------------------------------
//		Iabc = (15000 / (Imax/10)) * IS = (150000/Imax) * (1/Ksinc) * IW
//              Kabc = 	(150000/Imax) * (1/Ksinc) = (1610612.736 / Imax) / 2^13
//              Kabc = 12884902/(Imax * R[mohm])	  
/////////////////////////////////////////////////////////////////////////////////////////
		//FIXME:
#if     (SERVO_JOINT_TYPE == 11)//66mv/A
        
        m_adc->param.kia       = 8370;
        m_adc->param.kib       = 8370;
        m_adc->param.kic       = 8370;

#elif     (SERVO_JOINT_TYPE == 14)//66mv/A
        
        m_adc->param.kia       = 3939;
        m_adc->param.kib       = 3939;
        m_adc->param.kic       = 3939;

#elif   (SERVO_JOINT_TYPE == 17)//66mv/A
        
        //m_adc->param.kia       = 3446;
        //m_adc->param.kib       = 3446;
        //m_adc->param.kic       = 3446;
        //26.4
        m_adc->param.kia         = 8617;
        m_adc->param.kib         = 8617;
        m_adc->param.kic         = 8617;

#elif   (SERVO_JOINT_TYPE == 20)//66mv/A
        //m_adc->param.kia       = 2694;
        //m_adc->param.kib       = 2694;
        //m_adc->param.kic       = 2694;
										//26.4mv/A
        m_adc->param.kia       = 4688;
        m_adc->param.kib       = 4688;
        m_adc->param.kic       = 4688;

#elif   (SERVO_JOINT_TYPE == 25)//20mv/A
        m_adc->param.kia       = 2959;
        m_adc->param.kib       = 2959;
        m_adc->param.kic       = 2959;
#elif   (SERVO_JOINT_TYPE == 32)//9.9mv/A

        m_adc->param.kia       = 4602;
        m_adc->param.kib       = 4602;
        m_adc->param.kic       = 4602;

#elif   (SERVO_JOINT_TYPE == 40)//9.9mv/A
        m_adc->param.kia       = -3453;
        m_adc->param.kib       = -3453;
        m_adc->param.kic       = -3453;
#else                                   //66mv/A
        m_adc->param.kia       = 4688;
        m_adc->param.kib       = 4688;
        m_adc->param.kic       = 4688;  
#endif
        m_adc->param.kia_adj   = 4096;
        m_adc->param.kib_adj   = 4096;
        m_adc->param.kic_adj   = 4096;

        m_adc->param.kvdc      = 250;
        m_adc->param.kv_uv     = 0;
        m_adc->param.kv_vw     = 0;

        m_adc->param.vdc_ofst  = 0;
        m_adc->param.vuv_ofst  = 0;
        m_adc->param.vvw_ofst  = 0;

		m_adc->param.kana       = 5000;//Q14(1) 32767--->10000
		m_adc->param.ana_offset = 32767;

        m_adc->param.kpre       = 563;
        m_adc->param.pre_ofst   = 32768;
        m_adc->param.kpre_lpf   = Q24(0.7);
    }
//current sampling factor
    if(m_hard->err_code == 0)
    {
        lltmp = (int64_t)m_adc->param.kia_adj * m_hard->kia_pre;
        numerator   = lltmp * 150LL;
        denominator = (int64_t)p_mot->Imax << 12; 
        m_adc->param.kia = (int32_t)((numerator + (denominator >> 1)) / denominator); 

        lltmp = (int64_t)m_adc->param.kib_adj * m_hard->kia_pre;
        numerator   = lltmp * 150LL;
        m_adc->param.kib = (int32_t)((numerator + (denominator >> 1)) / denominator); 

        lltmp = (int64_t)m_adc->param.kic_adj * m_hard->kia_pre;
        numerator   = lltmp * 150LL;
        m_adc->param.kic = (int32_t)((numerator + (denominator >> 1)) / denominator); 
    }
//variables------------------------------------------------------------------------------
    m_adc->ia_in = 0;
    m_adc->ib_in = 0;
    m_adc->ic_in = 0;

    m_adc->ia    = 0;
    m_adc->ib    = 0;
    m_adc->ic    = 0;

    m_adc->ia_sum = 0;
    m_adc->ib_sum = 0;
    m_adc->ic_sum = 0;

    m_adc->curr_adj_cnt = 0;
    m_adc->curr_adj_flg = SERVO_FALSE;

    m_adc->vdc  = 0;
    m_adc->v_uv = 0;
    m_adc->v_vw = 0;

    m_adc->vdc_in  = 0;
    m_adc->v_uv_in = 0;
    m_adc->v_vw_in = 0;   

    m_adc->vdc_sum = 0;
    m_adc->vuv_sum = 0;
    m_adc->vvw_sum = 0;

    m_adc->vol_adj_cnt = 0;
    m_adc->vol_adj_flg = SERVO_FALSE;

    m_adc->mos_temp = 0;
	m_adc->chip_temp = 0;
    m_adc->mos_temp_in = 0;
    m_adc->mos_temp_sum = 0;
    m_adc->temp_adj_cnt = 0;
    m_adc->temp_adj_flg = SERVO_FALSE;

	m_adc->ana_value = 0;
	m_adc->ana_sum = 0;
	m_adc->ana_in  = 0;
	m_adc->ana_adj_cnt = 0;
	m_adc->ana_adj_flg = SERVO_FALSE;

    m_adc->pre_in  = 0;
    m_adc->pre_val = 0;
    m_adc->pre_sum = 0;
    m_adc->pre_adj_cnt = 0;
    m_adc->pre_adj_flg = SERVO_FALSE;

    m_adc->adc_adj_flg = SERVO_FALSE;


//function-------------------------------------------------------------------------------
//adc module
    m_adc->func.fp_adc_measure_module_init = adc_measure_module_init;
    m_adc->func.fp_adc_measure_var_init    = adc_measure_var_init;

//current part 
    m_adc->func.fp_curadc_adjust           = curadc_adjust;
    m_adc->func.fp_curadc_calculate        = curadc_calculate;
    m_adc->func.fp_curadc_feedback         = curadc_feedback;

//voltage part 
    m_adc->func.fp_voladc_adjust           = voladc_adjust;
    m_adc->func.fp_voladc_calculate        = voladc_calculate;
    m_adc->func.fp_voladc_feedback         = voladc_feedback;

//temperature
    m_adc->func.fp_tempadc_adjust          = tempadc_adjust;
    m_adc->func.fp_tempadc_calculate       = tempadc_calculate;
    m_adc->func.fp_tempadc_feedback        = tempadc_feedback;

//analog input
	m_adc->func.fp_anaadc_adjust           = anaadc_adjust;
	m_adc->func.fp_anaadc_calculate        = anaadc_calculate;
	m_adc->func.fp_anaadc_feedback         = anaadc_feedback;

//pressure input
    m_adc->func.fp_preadc_adjust           = preadc_adjust;
    m_adc->func.fp_preadc_calculate        = preadc_calculate;
    m_adc->func.fp_preadc_feedback         = preadc_feedback;


    return SERVO_OK;
}
int16_t adc_measure_var_init(struct adc_measure *m_adc)
{

    //TODO:programe the function
//variables------------------------------------------------------------------------------
    m_adc->ia_in = 0;
    m_adc->ib_in = 0;
    m_adc->ic_in = 0;

    m_adc->ia    = 0;
    m_adc->ib    = 0;
    m_adc->ic    = 0;

    m_adc->ia_sum = 0;
    m_adc->ib_sum = 0;
    m_adc->ic_sum = 0;

    m_adc->curr_adj_cnt = 0;
    m_adc->curr_adj_flg = SERVO_FALSE;

    m_adc->vdc  = 0;
    m_adc->v_uv = 0;
    m_adc->v_vw = 0;

    m_adc->vdc_in  = 0;
    m_adc->v_uv_in = 0;
    m_adc->v_vw_in = 0;   

    m_adc->vdc_sum = 0;
    m_adc->vuv_sum = 0;
    m_adc->vvw_sum = 0;

    m_adc->vol_adj_cnt = 0;
    m_adc->vol_adj_flg = SERVO_FALSE;
	
	m_adc->chip_temp = 0;
    m_adc->mos_temp = 0;
    m_adc->mos_temp_in = 0;
    m_adc->mos_temp_sum = 0;
    m_adc->temp_adj_cnt = 0;
    m_adc->temp_adj_flg = SERVO_FALSE;

	m_adc->ana_value = 0;
	m_adc->ana_sum = 0;
	m_adc->ana_in  = 0;
	m_adc->ana_adj_cnt = 0;
	m_adc->ana_adj_flg = SERVO_FALSE;

    m_adc->pre_in  = 0;
    m_adc->pre_val = 0;
    m_adc->pre_sum = 0;
    m_adc->pre_adj_cnt = 0;
    m_adc->pre_adj_flg = SERVO_FALSE;

    m_adc->adc_adj_flg = SERVO_FALSE;


    return SERVO_OK;
}

static void enc_init_abs_position(struct resv_enc*m_resv,servo_object_t	*p_obj)
{
    if(m_resv->abs_first_in == 0)
	{
		int32_t cur_single_pos = 0;  // Unified current single-turn position
		int32_t cur_multi_pos = 0;   // Unified current multi-turn position
		int32_t pos_temp = 0;
		int32_t pos_mul_temp = 0;

		// ================= Fetch Base Data from Main Motor Encoder =================
		// Fetch main motor encoder single-turn position (base for all modes)
		hal_encoder_get_single_pos(gdev_group.p_enc_mot, (uint32_t*)&pos_temp);

		m_resv->pos_lst = pos_temp;
		m_resv->acc_enc_fb = m_resv->pos_lst;
		
		// Fetch main motor encoder multi-turn value (read universally as backup regardless of mode)
		hal_encoder_get_multi_pos(gdev_group.p_enc_mot, (uint32_t*)&pos_mul_temp);
		m_resv->pos_mul = pos_mul_temp; // NOTE: Ensure pos_mul is added to the struct

		// ================= Stage 1: Get Actual Single/Multi-turn Positions =================
		if(0 == m_resv->param.maskflag.bit.SENC)
		{
			// --- Multi-Encoder Mode ---
			int32_t pos2_temp = 0;
			hal_encoder_get_multi_pos(gdev_group.p_enc_til, (uint32_t*)&pos2_temp);
			m_resv->pos2_mul = pos2_temp;
			cur_multi_pos = pos2_temp;

			hal_encoder_get_single_pos(gdev_group.p_enc_til, (uint32_t*)&pos2_temp);
			m_resv->pos2_lst = pos2_temp;
			
			// Process third encoder (merge with second to increase overall resolution, e.g., dual 19-bit -> 20-bit)
			if(0 == m_resv->param.maskflag.bit.TENC)
			{
				int32_t pos3_temp = 0;
				hal_encoder_get_single_pos(gdev_group.p_enc_cmp, (uint32_t*)&pos3_temp);
				m_resv->pos3_lst = pos3_temp;

				// 1. Calculate deviation of third channel relative to second (handle cross-turn wrap-around)
				int32_t diff = m_resv->pos3_lst - m_resv->pos2_lst;
				int32_t half_trd = m_resv->param.line_num_trd >> 1;

				diff = (diff + half_trd) % m_resv->param.line_num_trd;
				if(diff < 0) diff += m_resv->param.line_num_trd;
				diff -= half_trd;

				// 2. Get the corrected third channel position with deviation eliminated
				int32_t corrected_pos3 = m_resv->pos2_lst + diff; 

				// 3. [Core Logic] Add the two encoder positions to get the doubled-resolution single-turn position
				cur_single_pos = m_resv->pos2_lst + corrected_pos3; 
			}
			else 
			{
				m_resv->pos3_lst = 0;
				// If third channel is not enabled, do not increase resolution; use second channel directly
				cur_single_pos = m_resv->pos2_lst;
			}
		}
		else
		{
			// --- Single Encoder Mode ---
			cur_single_pos = m_resv->pos_lst;  // Directly use the main motor single-turn position fetched at the top
			cur_multi_pos  = m_resv->pos_mul;  // Use the main motor multi-turn position just fetched
		}

		// ================= Stage 2: Merge into Linear Total Absolute Position =================
		// (This completely resolves previous carry/borrow rollover bugs)
		int64_t total_cur = 0;    // Total current physical pulses
		int64_t total_hm = 0;     // Total physical pulses at Home zero-point
		int64_t total_range = 0;  // Total valid stroke of the system (modulo period)

		if(1 == m_resv->param.maskflag.bit.MUL)
		{
			// --- No Multi-turn Mode (Single-turn only) ---
			total_cur = cur_single_pos;
			total_hm = p_obj->seq.param.hm_enc_sig;
			total_range = p_obj->cur.rsv.param.line_num_pctl;
		}
		else 
		{
			// --- Multi-turn Mode ---
			// Add directly. If TENC compensation above results in a negative cur_single_pos,
			// this linear combination will automatically "borrow" from multi-turn, closing the math loop perfectly.
			total_cur = (int64_t)cur_multi_pos * p_obj->cur.rsv.param.line_num_pctl + cur_single_pos;
			total_hm = (int64_t)p_obj->seq.param.hm_enc_mul * p_obj->cur.rsv.param.line_num_pctl + p_obj->seq.param.hm_enc_sig;
			total_range = (int64_t)p_obj->cur.rsv.param.multi_num_pctl * p_obj->cur.rsv.param.line_num_pctl;
		}

		// Calculate the initial linear error from current position to Home point
		int64_t diff = total_cur - total_hm;

		// ================= Stage 3: Calculate Home Offset (ROUT Compensation) =================
		if(0 == m_resv->param.maskflag.bit.ROUT)
		{
			// Absolute position mode (does not take shortest path, outputs difference directly)
			p_obj->cur.rsv.acc_enc_fb4 = diff;
		}
		else
		{
			// Relative / Shortest path compensation 
			// Logic: If error exceeds half the total stroke, moving "in reverse" is shorter
			int64_t half_range = total_range / 2;

			if (diff > half_range)
			{
				// Positive deviation too large, change to nearest negative distance
				diff -= total_range;
			}
			else if (diff < -half_range)
			{
				// Negative deviation too large, change to nearest positive distance
				diff += total_range;
			}

			p_obj->cur.rsv.acc_enc_fb4 = diff;
		}
		
		m_resv->abs_first_in = m_resv->abs_first_in + 1;
	}

}

/*------------------------[ENCODER MEASUREMENT SECTION]--------------------------------*/
int16_t enc_calculate(struct resv_enc*m_resv,\
                                    void *m_curr,void *m_obj,int16_t m_axis)
{
	(void)m_axis;
	(void)m_curr;
	servo_object_t	*p_obj   = (servo_object_t *)m_obj;
//declare the temporary variables--------------------------------------------------------
    uint32_t pos_temp;
    uint32_t pos2_temp;
	uint32_t pos3_temp;
    int32_t ltemp,ltmp,ltmp1;
    int64_t lltemp;
    hal_enc_status_t m_status1 = {0};
    hal_enc_status_t m_status2 = {0};

    //int32_t pulse_comp;
    //uint32_t pulse_ang;
//get the encoder information------------------------------------------------------------
    //TODO:get the abs encoder states
    //TODO:get the abs encoder position
	
	pos_temp = 0;
    
//logic handler and calculate the motor speed and position-------------------------------

    enc_init_abs_position(m_resv,p_obj);
#if 0
	//first in
	if(m_resv->abs_first_in == 0)
	{
		//get position from encoder
		hal_encoder_get_single_pos(gdev_group.p_enc_mot, &pos_temp);
		//set initial status
		m_resv->pos_lst = pos_temp;
		m_resv->acc_enc_fb = m_resv->pos_lst;

		if(0 == m_resv->param.maskflag.bit.SENC)
		{

			hal_encoder_get_multi_pos(gdev_group.p_enc_til,&pos2_temp);
			m_resv->pos2_mul = pos2_temp;

			hal_encoder_get_single_pos(gdev_group.p_enc_til, &pos2_temp);
			m_resv->pos2_lst = pos2_temp;
			
			//the third encoder handle
			if(0 == m_resv->param.maskflag.bit.TENC)
			{
				hal_encoder_get_single_pos(gdev_group.p_enc_cmp, &pos2_temp);
				m_resv->pos3_lst = pos2_temp;

                ltemp = m_resv->pos3_lst - m_resv->pos2_lst;
                ltmp  = m_resv->param.line_num_trd >> 1;

                ltemp = (ltemp + ltmp) % m_resv->param.line_num_trd;
                if(ltemp < 0) ltemp += m_resv->param.line_num_trd;
                ltemp -= ltmp;

                ltemp = m_resv->pos2_lst + ltemp;
			}
			else 
			{
				m_resv->pos3_lst = 0;
                ltemp            = 0;
			}

            if(1 == m_resv->param.maskflag.bit.MUL)
            {
                //lltemp = (int64_t)m_resv->pos2_lst + (int64_t)m_resv->pos3_lst;
                
                //special handle for encoder alignment
                ltemp = m_resv->pos2_lst + ltemp;
                lltemp =  (m_resv->param.line_num_pctl + ltemp) % m_resv->param.line_num_pctl;

            }
            else 
            {
                ltemp = m_resv->pos2_lst + ltemp;
                lltemp = (int64_t)m_resv->pos2_mul * (int64_t)m_resv->param.line_num_pctl + (int64_t)((ltemp + m_resv->param.line_num_pctl) % m_resv->param.line_num_pctl);
                //lltemp = (int64_t)m_resv->pos2_mul * (int64_t)m_resv->param.line_num_pctl + (int64_t)m_resv->pos2_lst + (int64_t)ltmp1;
            }
              
			if(0 == m_resv->param.maskflag.bit.ROUT)
			{

                if(1 == m_resv->param.maskflag.bit.MUL)
                {
                    lltemp = lltemp - (int64_t)p_obj->seq.param.hm_enc_sig;
                }
                else 
                {
                    lltemp = lltemp - ((int64_t)p_obj->seq.param.hm_enc_mul * (int64_t)p_obj->cur.rsv.param.line_num_pctl + (int64_t)p_obj->seq.param.hm_enc_sig);
                }
				
				p_obj->cur.rsv.acc_enc_fb4 = lltemp;
			}
			else
			{
				//FIXME:There have a bug
				ltmp1 = p_obj->cur.rsv.pos2_mul - p_obj->seq.param.hm_enc_mul;
				ltmp  = p_obj->cur.rsv.param.multi_num_pctl >> 1;

				ltmp = (ltmp1 > ltmp) ? (ltmp1-p_obj->cur.rsv.param.multi_num_pctl) :\
					  ((ltmp1 < -ltmp)?(ltmp1 + p_obj->cur.rsv.param.multi_num_pctl):(ltmp1)); 

				lltemp = p_obj->cur.rsv.param.line_num_pctl * ltmp;
	
				//single-
				ltmp1 = p_obj->cur.rsv.pos2 - p_obj->seq.param.hm_enc_sig;
				ltmp  = p_obj->cur.rsv.param.line_num_pctl >> 1;

				ltmp = (ltmp1 > ltmp) ? (ltmp1-p_obj->cur.rsv.param.line_num_pctl) :\
						((ltmp1 < -ltmp)?(ltmp1 + p_obj->cur.rsv.param.line_num_pctl):(ltmp1)); 

				lltemp = lltemp + ltmp;

				p_obj->cur.rsv.acc_enc_fb4 =  lltemp;
			}
		
		}

		m_resv->abs_first_in  = m_resv->abs_first_in + 1;
	}
#endif
    //get encoder sts z capture
    hal_encoder_get_status(gdev_group.p_enc_mot, &m_status1);

    //first encoder handler---------------------
    if(((m_resv->param.maskflag.bit.FEST == SERVO_FALSE) && (p_obj->cur.alm.self_check_flag == SERVO_TRUE)) &&\
      ((m_status1.sts.bits.ERR == SERVO_TRUE) || (m_status1.sts.bits.ALM == SERVO_TRUE)))
    {
        ltmp = (m_resv->param.phase_seq == 0) ? (m_resv->dpulr) : (-m_resv->dpulr);
        lltemp = m_resv->pos_in + ltmp;
        m_resv->pos_in = (lltemp >= m_resv->param.line_num)?(lltemp - m_resv->param.line_num):\
                        ((lltemp < 0)?(lltemp + m_resv->param.line_num):lltemp);
        
        if(m_resv->enc_flag.bits.FAULT == SERVO_FALSE)
        {
            m_resv->erro_cnt++;
            if(m_resv->erro_cnt >= m_resv->param.error_cnt_lim)
            {
                m_resv->enc_flag.bits.FAULT = SERVO_TRUE;
                m_resv->erro_cnt = 0;
            }
        }

    }
    else if(m_resv->param.type == ENCODER_ABS)
    {
		//get position from encoder
		hal_encoder_get_single_pos(gdev_group.p_enc_mot, &pos_temp);
		m_resv->pos_in = (int32_t)pos_temp;

    }
    else if(m_resv->param.type == ENCODER_INC)
    {
        m_resv->erro_cnt = 0;

        hal_encoder_get_single_pos(gdev_group.p_enc_mot, &pos_temp);
        m_resv->pos_in = pos_temp;

    }
    else
    {
        m_resv->erro_cnt = 0;
        m_resv->pos_in = pos_temp;
    }

	//the third encoder handle compensation 
	if(0 == m_resv->param.maskflag.bit.TENC)
    {
		
		//get position from encoder multi-pos
		m_resv->pos3_mul = 0;

		//get position from encoder sigle-pos
		hal_encoder_get_single_pos(gdev_group.p_enc_cmp, &pos2_temp);
        
        //get status
        //hal_encoder_get_status(gdev_group.p_enc_til, &m_status2);
 
        //set the org
        m_resv->pos3_org = pos2_temp;

        //encoder compensation function
        if(0 == m_resv->param.maskflag.bit.PCOM3)
        {
            ltemp = m_resv->pos3_org / m_resv->param.pcom3_intv;
            if(ltemp < m_resv->param.pcom3_num - 1)
            {

                ltmp = ltemp *  m_resv->param.pcom3_intv;
                
                ltmp1 = m_resv->param.pcom3_intv + m_resv->param.pcom3_table[ltemp+1] - m_resv->param.pcom3_table[ltemp];
                ltmp1 = (((int64_t)pos2_temp - (int64_t)ltmp) * (int64_t)ltmp1) / (int64_t)m_resv->param.pcom3_intv;
                
                pos2_temp = ltmp + m_resv->param.pcom3_table[ltemp] + ltmp1;

            }
            else 
            {
                pos2_temp += m_resv->param.pcom3_table[m_resv->param.pcom3_num - 1];
            }
        }
        //for watch compensation
        m_resv->pos3_com  = pos2_temp - m_resv->pos3_org;
        
        //config the direction
        m_resv->pos3_cnt = (m_resv->param.maskflag.bit.SDIR3 == 0)?(pos2_temp):\
                           (m_resv->param.line_num_trd - pos2_temp - 1);

        m_resv->pos3 = m_resv->pos3_cnt;

        lltemp = m_resv->pos3_cnt - m_resv->pos3_lst;
        ltemp  = m_resv->param.line_num_trd >> 1;

        lltemp = (lltemp > ltemp) ? (lltemp-m_resv->param.line_num_trd) :\
             ((lltemp < -ltemp)?(lltemp + m_resv->param.line_num_trd):(lltemp)); 

        m_resv->pos3_delta  = lltemp;   
        m_resv->pos3_lst    = m_resv->pos3_cnt;
        m_resv->acc_enc_fb3 = m_resv->acc_enc_fb3 + m_resv->pos3_delta;

    }
	else
    {
		m_resv->pos3_delta  = 0;
        m_resv->acc_enc_fb3 = 0;
    }


    //second encoder handler
    if(0 == m_resv->param.maskflag.bit.SENC)
    {
		
		//get position from encoder multi-pos
		hal_encoder_get_multi_pos(gdev_group.p_enc_til, &pos2_temp);
		m_resv->pos2_mul = pos2_temp;

		//get position from encoder sigle-pos
		hal_encoder_get_single_pos(gdev_group.p_enc_til, &pos2_temp);

        //set the org
        m_resv->pos2_org = pos2_temp;

        //encoder compensation function
		if(((0 == m_resv->param.maskflag.bit.PCOM2) && (0 == m_resv->param.maskflag.bit.PCOM3)) || \
		   ((0 == m_resv->param.maskflag.bit.PCOM2) && (1 == m_resv->param.maskflag.bit.TENC)))
        {
			ltemp = m_resv->pos2_org / m_resv->param.pcom2_intv;

            if(ltemp < m_resv->param.pcom2_num - 1)
            {

                ltmp = ltemp *  m_resv->param.pcom2_intv;
                
                ltmp1 = m_resv->param.pcom2_intv + m_resv->param.pcom2_table[ltemp+1] - m_resv->param.pcom2_table[ltemp];
                ltmp1 = (((int64_t)pos2_temp - (int64_t)ltmp) * (int64_t)ltmp1) / (int64_t)m_resv->param.pcom2_intv;
                
                pos2_temp = ltmp + m_resv->param.pcom2_table[ltemp] + ltmp1;

            }
            else 
            {
                pos2_temp += m_resv->param.pcom2_table[m_resv->param.pcom2_num - 1];
            }

			//for watch compensation
			m_resv->pos2_com  = pos2_temp - m_resv->pos2_org;
        }
		else if ((0 == m_resv->param.maskflag.bit.PCOM2) && (1 == m_resv->param.maskflag.bit.PCOM3)) 
		{
			ltemp = (m_resv->pos2_org + m_resv->pos3_org) / m_resv->param.pcom2_intv;

            if(ltemp < m_resv->param.pcom2_num - 1)
            {

                ltmp = ltemp *  m_resv->param.pcom2_intv;
                
                ltmp1 = m_resv->param.pcom2_intv + m_resv->param.pcom2_table[ltemp+1] - m_resv->param.pcom2_table[ltemp];
                ltmp1 = (((int64_t)(m_resv->pos2_org + m_resv->pos3_org) - (int64_t)ltmp) * (int64_t)ltmp1) / (int64_t)m_resv->param.pcom2_intv;
                
                pos3_temp = ltmp + m_resv->param.pcom2_table[ltemp] + ltmp1;

				m_resv->pos2_com  = (pos3_temp - m_resv->pos2_org - m_resv->pos3_org);
            }
            else 
            {
                m_resv->pos2_com = (m_resv->param.pcom2_table[m_resv->param.pcom2_num - 1]);
            }

			pos2_temp += (m_resv->pos2_com);
		}
		else 
		{
			m_resv->pos2_com  = 0;
		}

        
        //config the direction
        m_resv->pos2_cnt = (m_resv->param.maskflag.bit.SDIR == 0)?(pos2_temp):\
                           (m_resv->param.line_num_sec - pos2_temp - 1);

        m_resv->pos2 = m_resv->pos2_cnt;

        lltemp = m_resv->pos2_cnt - m_resv->pos2_lst;
        ltemp  = m_resv->param.line_num_sec >> 1;

        lltemp = (lltemp > ltemp) ? (lltemp-m_resv->param.line_num_sec) :\
             ((lltemp < -ltemp)?(lltemp + m_resv->param.line_num_sec):(lltemp)); 

        m_resv->pos2_delta  = lltemp;   
        m_resv->pos2_lst    = m_resv->pos2_cnt;
        m_resv->acc_enc_fb4 = m_resv->acc_enc_fb4 + m_resv->pos2_delta;

		//add the third encoder
		if(0 == m_resv->param.maskflag.bit.TENC)
		{
			m_resv->acc_enc_fb4 += m_resv->pos3_delta;
			m_resv->acc_enc_fb2 = m_resv->acc_enc_fb4;
		}
		else 
		{
			m_resv->acc_enc_fb2 =	m_resv->acc_enc_fb4;
		}

		//calculate the second encoder speed
	    //Moving average filtering
	    ltemp = m_resv->acc_pos2 + m_resv->pos2_delta - m_resv->pos2_dbuf[m_resv->cnt2];
	    m_resv->pos2_dbuf[m_resv->cnt2++] = m_resv->pos2_delta;
	    m_resv->cnt2 = (m_resv->cnt2 < m_resv->param.acc_num) ? (m_resv->cnt2): (0);

		m_resv->acc_pos2 = QSATLMT(ltemp,0x3fffffff,-0x3fffffff); 
		lltemp = QMPY64(m_resv->acc_pos2 , m_resv->param.kspd2 , 0);
		m_resv->dif_spd2 = QSATLMT(lltemp,0x2000000,-0x2000000);

		
    }
    else
    {
		if(0 == m_resv->param.maskflag.bit.TENC)
		{
			m_resv->acc_enc_fb2 = m_resv->acc_enc_fb3;
		}
		else 
		{
			m_resv->acc_enc_fb2 = m_resv->acc_enc_fb;
		}
    }

	//get motor d axis phase position
    ltemp = m_resv->pos_in - m_resv->param.pos_ofst;
    if(ltemp < 0) {ltemp = ltemp + m_resv->param.line_num;}	//D-axis
    m_resv->pos = (m_resv->param.phase_seq == 0) ?(ltemp):(m_resv->param.line_num - ltemp - 1);

    //get motor position delta in sampling period
    lltemp = m_resv->pos_in - m_resv->pos_lst;
    ltemp  = m_resv->param.line_num >> 1;

    lltemp = (lltemp > ltemp) ? (lltemp-m_resv->param.line_num) :\
             ((lltemp < -ltemp)?(lltemp + m_resv->param.line_num):(lltemp));

    lltemp = QSATLMT(lltemp,ltemp,-ltemp);
    m_resv->pos_delta = (m_resv->param.phase_seq == 0)?(lltemp):(-lltemp);
    m_resv->pos_lst = m_resv->pos_in;
    m_resv->acc_enc_fb = m_resv->acc_enc_fb + m_resv->pos_delta;
    
    //get the motor d axis electric angle
    lltemp = QMPY64(m_resv->pos , m_resv->param.kpos_to_ephi , 15);

    //d axis electric phase compensation
    //DONE:add electrical phase compensation
    if(m_resv->param.maskflag.bit.PHC == SERVO_FALSE)
    {
        ltemp = QMPY64(m_resv->mot_spd, m_resv->param.kphc, 15);
        ltmp  = QSATLMT(ltemp, 32767,-32767);
        lltemp = lltemp + ltmp;
    }

    m_resv->elec_pos = (uint16_t)lltemp;
    
    //Z phase capture
    if(m_resv->enc_flag.bits.ZCAP_EN == SERVO_TRUE)
    {
        //first 
        if(m_resv->param.maskflag.bit.ZSEL == SERVO_FALSE)
        {
            if(m_status1.sts.bits.ZCAP == SERVO_TRUE)
            {
                m_resv->enc_flag.bits.ZCAP_STS = SERVO_TRUE;
                m_resv->acc_enc_cap            = m_resv->acc_enc_fb2;
                p_obj->seq.home.var.home_index_pos_ref = p_obj->pos.ctrl.pos_ref_acc;
                m_resv->enc_flag.bits.ZCAP_EN  = SERVO_FALSE;
            }

        }
        else //second
        {
            if(m_status2.sts.bits.ZCAP == SERVO_TRUE)
            {
                m_resv->enc_flag.bits.ZCAP_STS = SERVO_TRUE;
                m_resv->acc_enc_cap            = m_resv->acc_enc_fb2;
                p_obj->seq.home.var.home_index_pos_ref = p_obj->pos.ctrl.pos_ref_acc;
                m_resv->enc_flag.bits.ZCAP_EN  = SERVO_FALSE;
            }
        }
    }


    //Moving average filtering
    ltemp = m_resv->acc_pos + m_resv->pos_delta - m_resv->pos_dbuf[m_resv->cnt];
    m_resv->pos_dbuf[m_resv->cnt++] = m_resv->pos_delta;
    m_resv->cnt = (m_resv->cnt < m_resv->param.acc_num) ? (m_resv->cnt): (0);

    //get motor speed  
    m_resv->acc_pos = QSATLMT(ltemp,0x3fffffff,-0x3fffffff); 
    lltemp = QMPY64(m_resv->acc_pos , m_resv->param.kspd , 5);
    m_resv->dif_spd = QSATLMT(lltemp,0x2000000,-0x2000000);
    m_resv->mot_spd = std_lowpass_filter1(m_resv->dif_spd,m_resv->param.klpf_spd_fb,m_resv->mot_spd);

    //encoder status clear----------------------------------------------------------------------------
    if(m_status1.sts.bits.ZCAP == 1)
    {
        hal_encoder_clear_status(gdev_group.p_enc_mot,&m_status1);
    }

    if(m_status2.sts.bits.ZCAP == 1)
    {
        hal_encoder_clear_status(gdev_group.p_enc_til,&m_status2);
    }
    
    //save the delta position
    if(m_status1.sts.bits.ERR != SERVO_TRUE && m_status1.sts.bits.ALM != SERVO_TRUE)
    {
        m_resv->dpulr = m_resv->pos_delta;
    }

    return SERVO_OK;
}



int16_t enc_enable_z_capture(struct resv_enc*m_resv)
{
    hal_enc_status_t m_status = {0};

    m_resv->enc_flag.bits.ZCAP_STS = SERVO_FALSE;
    m_resv->enc_flag.bits.ZCAP_EN  = SERVO_TRUE;
    
    //clear z capture
    m_status.sts.bits.ZCAP = 1;
    if(m_resv->param.maskflag.bit.ZSEL == 0)
    {
        hal_encoder_clear_status(gdev_group.p_enc_mot, &m_status);
    } 
    else 
    {
        hal_encoder_clear_status(gdev_group.p_enc_til, &m_status);
    }

    return SERVO_OK;
}

int16_t enc_get_capture_flag(struct resv_enc *m_resv,uint8_t *flag)
{
    *flag = m_resv->enc_flag.bits.ZCAP_STS;
    return SERVO_OK;
}
  
int16_t enc_get_capture_pos(struct resv_enc *m_resv,int64_t *m_pos)
{

    *m_pos =m_resv->acc_enc_cap;

    return SERVO_OK;
}

                            
int16_t enc_mechspd_feedback(struct resv_enc*m_resv,int32_t *m_spd)
{

    *m_spd = m_resv->mot_spd;

    return SERVO_OK;
}
int16_t enc_mechpos_feedback(struct resv_enc*m_resv,int32_t *m_pos)
{

    *m_pos = m_resv->acc_enc_fb;

    return SERVO_OK;
}

int16_t enc_mechdpos_feedback(struct resv_enc*m_resv,int32_t *m_pos)
{
    
  
	*m_pos = m_resv->pos_delta;

    
    return SERVO_OK;
}

int16_t enc_elecpos_feedback(struct resv_enc*m_resv,uint16_t *m_pos)
{

    *m_pos = m_resv->elec_pos;

    return SERVO_OK;
}

int16_t enc_module_init(struct resv_enc*m_resv,\
                                    motor_params_t *m_mot,int16_t m_axis)
{
	(void)m_axis;
//declare temporary variables------------------------------------------------------------
    int64_t lltemp;
    int32_t ltemp;
	int32_t len = 0;
	uint32_t read_len;
	uint32_t addr = 0;
	uint32_t flash_addr = 0;

//parameters-----------------------------------------------------------------------------

    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //DONE:get parameters from external memory
		sev_param_read32(OBJ_MEM_2002_01_ADDR,(uint32_t*)&m_resv->param.maskflag.all, m_axis);
		sev_param_read16(OBJ_MEM_2002_02_ADDR,(uint16_t *)&m_resv->param.type, m_axis);
		sev_param_read16(OBJ_MEM_2002_03_ADDR,(uint16_t *)&m_resv->param.phase_seq, m_axis);
		sev_param_read32(OBJ_MEM_2002_04_ADDR,(uint32_t*)&m_resv->param.acc_num, m_axis);
		sev_param_read32(OBJ_MEM_2002_05_ADDR,(uint32_t*)&m_resv->param.lpf_fre, m_axis);
		sev_param_read32(OBJ_MEM_2002_06_ADDR,(uint32_t*)&m_resv->param.klpf_spd_fb, m_axis);
		sev_param_read32(OBJ_MEM_2002_07_ADDR,(uint32_t*)&m_resv->param.pos_ofst, m_axis);
		sev_param_read32(OBJ_MEM_2002_08_ADDR,(uint32_t*)&m_resv->param.line_num, m_axis);
		sev_param_read32(OBJ_MEM_2002_09_ADDR,(uint32_t*)&m_resv->param.line_num_sec, m_axis);
		sev_param_read32(OBJ_MEM_2002_0A_ADDR,(uint32_t*)&m_resv->param.line_num_pctl, m_axis);
		sev_param_read32(OBJ_MEM_2002_0B_ADDR,(uint32_t*)&m_resv->param.kpos_to_ephi, m_axis);
		sev_param_read32(OBJ_MEM_2002_0C_ADDR,(uint32_t*)&m_resv->param.kspd, m_axis);
		sev_param_read32(OBJ_MEM_2002_0D_ADDR,(uint32_t*)&m_resv->param.kspd2, m_axis);
		sev_param_read32(OBJ_MEM_2002_0E_ADDR,(uint32_t*)&m_resv->param.pcom2_intv, m_axis);
		sev_param_read32(OBJ_MEM_2002_0F_ADDR,(uint32_t*)&m_resv->param.pcom2_num, m_axis);
		sev_param_read32(OBJ_MEM_2002_10_ADDR,(uint32_t*)&m_resv->param.pcom3_intv, m_axis);
		sev_param_read32(OBJ_MEM_2002_11_ADDR,(uint32_t*)&m_resv->param.pcom3_num, m_axis);
		sev_param_read32(OBJ_MEM_2002_12_ADDR,(uint32_t*)&m_resv->param.line_num_trd, m_axis);
        sev_param_read16(OBJ_MEM_2002_13_ADDR,(uint16_t*)&m_resv->param.error_cnt_lim, m_axis);
        sev_param_read32(OBJ_MEM_2002_14_ADDR,(uint32_t*)&m_resv->param.mul0, m_axis);
        sev_param_read32(OBJ_MEM_2002_15_ADDR,(uint32_t*)&m_resv->param.mul1, m_axis);
        sev_param_read32(OBJ_MEM_2002_16_ADDR,(uint32_t*)&m_resv->param.mul2, m_axis);


		if(1 == m_resv->param.maskflag.bit.SENC)
		{
			m_resv->param.maskflag.bit.PCOM2 = 1;
		}
		if(0 == m_resv->param.maskflag.bit.PCOM2)
		{
			ltemp = m_resv->param.pcom2_num << 2;
			addr  = (uint32_t)&E_COM2_TABLE[0];
			flash_addr = FIRST_AXIS_ENC_ERR_TABLE_ADDR;
			while(len < ltemp)
			{
				read_len = QMIN(256, (ltemp-len));
				hal_fram_read(gdev_group.p_fram,flash_addr, ((uint8_t*)addr),(read_len),0);

				len        += read_len;
				addr       += read_len;
				flash_addr += read_len;
			}
		}

		if(1 == m_resv->param.maskflag.bit.TENC)
		{
			m_resv->param.maskflag.bit.PCOM3 = 1;
		}

		if(0 == m_resv->param.maskflag.bit.PCOM3)
		{
            len   = 0;
			ltemp = m_resv->param.pcom3_num << 2;
			addr  = (uint32_t)&E_COM3_TABLE[0];
			flash_addr = FIRST_AXIS_ENC2_ERR_TABLE_ADDR;
			while(len < ltemp)
			{
				read_len = QMIN(256, (ltemp-len));
				hal_fram_read(gdev_group.p_fram,flash_addr, ((uint8_t*)addr),(read_len),0);

				len        += read_len;
				addr       += read_len;
				flash_addr += read_len;
			}
		}

	}
    else
    {
        m_resv->param.type     = ENCODER_ABS;
        m_resv->param.acc_num  = 4;
#if     (SERVO_JOINT_TYPE != 40)
        m_resv->param.line_num = 524288;
#else
        m_resv->param.line_num = 1048576;
#endif
        m_resv->param.line_num_pctl = 524288;
		m_resv->param.multi_num_pctl = 4096;
        m_resv->param.line_num_sec = 524288;
        m_resv->param.pos_ofst = 0xdaff2;
        m_resv->param.phase_seq = 0;
        m_resv->param.maskflag.all = 0;
        m_resv->param.maskflag.bit.SCAN = 1;        //32k-->32K
		m_resv->param.maskflag.bit.SENC = 0;        //close second encoder
        m_resv->param.maskflag.bit.TENC = 0;        //close third encoder
		m_resv->param.maskflag.bit.SDIR = 0;
		m_resv->param.maskflag.bit.ROUT = 0;
        m_resv->param.maskflag.bit.PCOM2 = 1;
		m_resv->param.maskflag.bit.PCOM3 = 1;
        m_resv->param.maskflag.bit.ZSEL  = 0;   //main encoder
        m_resv->param.maskflag.bit.FEST  = 1; 
        m_resv->param.maskflag.bit.PHC   = 0;
        m_resv->param.maskflag.bit.MUL   = 1;
		m_resv->param.lpf_fre     = 5596;//559.6.1Hz
        m_resv->param.klpf_spd_fb = Q24(0.099);
        m_resv->param.pcom2_num    = 72;
        m_resv->param.pcom2_intv   = 7282;
		m_resv->param.pcom3_num    = 72;
        m_resv->param.pcom3_intv   = 7282;
		m_resv->param.line_num_trd = 524288;

        m_resv->param.error_cnt_lim = 16;
    }

	//set pctrl_line num
	if((0 == m_resv->param.maskflag.bit.SENC) && (0 == m_resv->param.maskflag.bit.TENC))
	{
		m_resv->param.line_num_pctl = m_resv->param.line_num_trd + m_resv->param.line_num_sec;
        m_resv->param.multi_num_pctl = 1 << m_resv->param.mul1;
	}
	else if(0 == m_resv->param.maskflag.bit.SENC)
	{
		m_resv->param.line_num_pctl = m_resv->param.line_num_sec;
        m_resv->param.multi_num_pctl = 1 << m_resv->param.mul1;
	}
	else if(0 == m_resv->param.maskflag.bit.TENC)
	{
		m_resv->param.line_num_pctl = m_resv->param.line_num_trd;
        m_resv->param.multi_num_pctl = 1 << m_resv->param.mul2;
	}
	else 
	{
		m_resv->param.line_num_pctl = m_resv->param.line_num;
        m_resv->param.multi_num_pctl = 1 << m_resv->param.mul0;
	}
    
    //calculate
	m_resv->param.klpf_spd_fb = std_pcalklpf1gain(m_resv->param.lpf_fre,(m_mot->TS*m_resv->param.maskflag.bit.SCAN),0xF00);
/*-------------------------------------------------------------------------------------*/
/*           (2*pi)/line_num      60    2^14                                           */
/*  Kspd = ------------------- *------*------   Q15                                    */
/*           acc_num * Ts        2*pi   NOS                                            */
/*-------------------------------------------------------------------------------------*/
    lltemp = QDIV64(60000000000,m_mot->Nos,15);
    ltemp  = m_resv->param.acc_num * m_mot->TS*m_resv->param.maskflag.bit.SCAN;
    lltemp = lltemp / ltemp;
    lltemp = QDIV64(lltemp,m_resv->param.line_num,14);
    m_resv->param.kspd = QSATLMT(lltemp,0x7fffffff,0);

//--------------------------------------------------------------------------------------------------------
//								    mot_spd		Nos		
//				phc				= 	------- * ------ * 65536 * PPN * Ts		
//                                  16777216	60
//--------------------------------------------------------------------------------------------------------
//										Nos * Tse * PPN
//				kphc			=	--------------------- * 2^15
//					    1			  15360 * 1000000000
//--------------------------------------------------------------------------------------------------------
	lltemp						=		((int64_t)(m_mot->Nos) * (int64_t)(m_mot->TS)) << 15;			// phc = (((spd/16777216) * Nos)/60)*65536*PPN*Ts)
	lltemp						=		lltemp * (int64_t)(m_mot->PPN);
	lltemp						=		lltemp / (int64_t)(15360000000000);
	m_resv->param.kphc			=		QSATLMT(lltemp, 0x7fffffff, 0);	


/*------------------------------------------------------------------*/
/*                  1                                               */
/*  Ksp2 = -------------------   Q15                                */
/*           acc_num * Ts                                           */
/*------------------------------------------------------------------*/
    lltemp = (int64_t)1000000000;
    ltemp  = m_resv->param.acc_num * m_mot->TS*m_resv->param.maskflag.bit.SCAN;
    lltemp = lltemp / ltemp;
    m_resv->param.kspd2 = QSATLMT(lltemp,0x7fffffff,0);
/*-------------------------------------------------------------------------------------*/
/*                   65536 * PPN                                                     */
/*  Kpos->rad = -------------------   Q15                                              */
/*                    line_num                                                         */
/*-------------------------------------------------------------------------------------*/
    lltemp = QDIV64(m_mot->PPN , m_resv->param.line_num ,(16+15));
    m_resv->param.kpos_to_ephi = lltemp;

	//set compensation table pointer
	m_resv->param.pcom2_table = E_COM2_TABLE;
	m_resv->param.pcom3_table = E_COM3_TABLE;

//variables------------------------------------------------------------------------------
	m_resv->abs_first_in = 0;
    m_resv->acc_pos         = 0;
    m_resv->acc_enc_fb      = 0;
    m_resv->acc_enc_fb2     = 0;
	m_resv->acc_enc_fb4     = 0;
    m_resv->erro_cnt        = 0;
    m_resv->pos2            = 0;
	m_resv->acc_pos2        = 0;
	m_resv->cnt2            = 0;
    m_resv->pos2_com        = 0;
    m_resv->pos2_org        = 0;
    m_resv->pos             = 0;
    m_resv->pos2_cnt        = 0;
    m_resv->pos2_delta      = 0;
    m_resv->pos2_lst        = 0;
    m_resv->pos_delta       = 0;
    m_resv->pos_delta       = 0;
    m_resv->pos_in          = 0;
    m_resv->pos_mul         = 0;
    m_resv->pos_lst         = 0;
    m_resv->cnt             = 0;
    m_resv->dif_spd         = 0;
    m_resv->mot_spd         = 0;
    m_resv->elec_pos        = 0;
    m_resv->down_cnt        = 0;
	m_resv->pos3_com        = 0;
    m_resv->pos3_org        = 0;
    m_resv->pos3            = 0;
    m_resv->pos3_cnt        = 0;
    m_resv->pos3_delta      = 0;
    m_resv->pos3_lst        = 0;
	m_resv->pos3_mul        = 0;
	m_resv->acc_enc_fb3     = 0;
    m_resv->acc_enc_cap     = 0;
    m_resv->enc_flag.all    = 0;

    for (int16_t i = 0; i < SERVO_RESV_ACC_NUM; i++) 
	{ 
		m_resv->pos_dbuf[i] = 0; 
		m_resv->pos2_dbuf[i] = 0; 
	}

	//TEST:observer


//function-------------------------------------------------------------------------------
    m_resv->func.fp_enc_calculate         = enc_calculate;
    m_resv->func.fp_enc_elecpos_feedback  = enc_elecpos_feedback;
    m_resv->func.fp_enc_mechpos_feedback  = enc_mechpos_feedback;
    m_resv->func.fp_enc_mechdpos_feedback = enc_mechdpos_feedback;
    m_resv->func.fp_enc_mechspd_feedback  = enc_mechspd_feedback;
    m_resv->func.fp_enc_module_init       = enc_module_init;
    m_resv->func.fp_enc_var_init          = enc_var_init;
    m_resv->func.fp_enc_enable_z_capture  = enc_enable_z_capture;
    m_resv->func.fp_enc_get_capture_flag  = enc_get_capture_flag;
    m_resv->func.fp_enc_get_capture_pos   = enc_get_capture_pos;

    return SERVO_OK;
}

int16_t enc_var_init(struct resv_enc*m_resv)
{


//variables------------------------------------------------------------------------------
    m_resv->acc_pos         = 0;
    m_resv->acc_enc_fb      = 0;
    m_resv->acc_enc_fb2     = 0;
	m_resv->acc_enc_fb4     = 0;
	m_resv->abs_first_in    = 0;
    m_resv->erro_cnt        = 0;
    m_resv->pos2            = 0;
    m_resv->pos2_com        = 0;
    m_resv->pos2_org        = 0;
    m_resv->pos             = 0;
    m_resv->pos2_cnt        = 0;
    m_resv->pos2_delta      = 0;
    m_resv->pos2_lst        = 0;
    m_resv->pos_delta       = 0;
    m_resv->pos_delta       = 0;
    m_resv->pos_in          = 0;
    m_resv->pos_mul         = 0;
    m_resv->pos_lst         = 0;
    m_resv->cnt             = 0;
    m_resv->dif_spd         = 0;
    m_resv->mot_spd         = 0;
    m_resv->elec_pos        = 0;
    m_resv->down_cnt        = 0;
	m_resv->pos3_com        = 0;
    m_resv->pos3_org        = 0;
    m_resv->pos3            = 0;
    m_resv->pos3_cnt        = 0;
    m_resv->pos3_delta      = 0;
    m_resv->pos3_lst        = 0;
	m_resv->pos3_mul        = 0;
	m_resv->acc_enc_fb3     = 0;
    m_resv->acc_enc_cap     = 0;
    m_resv->enc_flag.all    = 0;

    for (int16_t i = 0; i < SERVO_RESV_ACC_NUM; i++) { m_resv->pos_dbuf[i] = 0; }

    return SERVO_OK;
}




/*-----------------------------[DRIVER OUTPUT SECTION]---------------------------------*/
//pwm module operation functions declare-------------------------------------------------
int16_t drv_pwm_enable(struct driver_output *m_drv,int16_t m_axis)
{
	int16_t rtn;

    //set 50% duty
    drv_pwm_set_halfduty(m_drv,m_axis);
    //enable pwm output
	rtn = hal_pwm_open(gdev_group.p_pwm);
	//set force disable
	//rtn = hal_pwm_force(gdev_group.p_pwm,HAL_PWM_FORCE_OUTPUT_0, false);
	//hal_predrive_enable(gdev_group.p_predrv, true);

	m_drv->pwm_ready = SERVO_TRUE;

    return rtn;
}

int16_t drv_pwm_disable(struct driver_output *m_drv,int16_t m_axis)
{
	(void)m_axis;
	int16_t rtn;
	

	//pre-drive
	//hal_predrive_enable(gdev_group.p_predrv, false);
	//close pwm
	rtn = hal_pwm_close(gdev_group.p_pwm);
	//rtn = hal_pwm_force(gdev_group.p_pwm,HAL_PWM_FORCE_OUTPUT_0, true);

    m_drv->pwm_ready = SERVO_FALSE;

    return rtn;
}

int16_t drv_pwm_set_halfduty(struct driver_output *m_drv,int16_t m_axis)
{
	(void)m_axis;
	return hal_pwm_set_duty(gdev_group.p_pwm,(m_drv->pwm_cnt >> 1),\
							(m_drv->pwm_cnt >> 1),(m_drv->pwm_cnt >> 1));

}	

int16_t drv_pwm_enable_dynamic_brake(struct driver_output *m_drv,int32_t m_intial,int16_t m_axis)
{

	(void)m_axis;
	int16_t rtn = SERVO_OK;
	uint32_t duty;

	m_intial = QSATLMT(m_intial, 100, 0);

	duty = ((int64_t)(100-m_intial) * (int64_t)m_drv->pwm_cnt) / 100;
	
	//all force 0
	rtn = hal_pwm_force(gdev_group.p_pwm,HAL_PWM_FORCE_OUTPUT_0,1);
	
	//set low side pwm m_intial%
	rtn = hal_pwm_set_duty(gdev_group.p_pwm,duty,duty,duty);

	
	//enable low side output
	rtn = hal_pwm_force_side(gdev_group.p_pwm, HAL_PWM_LOW_SIDE,HAL_PWM_FORCE_OUTPUT_0,0);


	return rtn;
}

int16_t drv_pwm_disable_dynamic_brake(struct driver_output *m_drv,int16_t m_axis)
{

	(void)m_axis;
	(void)m_drv;
	int16_t rtn = SERVO_OK;

	//rtn = hal_pwm_set_duty(gdev_group.p_pwm,(m_drv->pwm_cnt >> 1),\
		//					(m_drv->pwm_cnt >> 1),(m_drv->pwm_cnt >> 1));

	//rtn = hal_pwm_force_side(gdev_group.p_pwm, HAL_PWM_LOW_SIDE,HAL_PWM_FORCE_OUTPUT_0,1);

	//close the pwm

	//pre-drive
	//hal_predrive_enable(gdev_group.p_predrv, false);
	//close pwm
	rtn = hal_pwm_close(gdev_group.p_pwm);

	return rtn;

}

int16_t drv_pwm_set_duty(struct driver_output *m_drv,\
                                    uint32_t *m_da, uint32_t *m_db,uint32_t *m_dc,\
                                    int16_t m_axis)
{
	(void)m_drv;
	(void)m_axis;
	return hal_pwm_set_duty(gdev_group.p_pwm,(*m_da), (*m_db), (*m_dc));
}

//GPIO module operation function decalre-------------------------------------------------

int16_t fan_on(struct driver_output *m_drv,int16_t m_axis)
{
	(void)m_drv;
	(void)m_axis;

    return SERVO_OK;
}
int16_t fan_off(struct driver_output *m_drv,int16_t m_axis)
{

	(void)m_drv;
	(void)m_axis;

    return SERVO_OK;
}

int16_t relay_on(struct driver_output *m_drv,int16_t m_axis)
{

	(void)m_drv;
	(void)m_axis;
    return SERVO_OK;

}

int16_t relay_off(struct driver_output *m_drv,int16_t m_axis)
{


	(void)m_drv;
	(void)m_axis;
    return SERVO_OK;
}

int16_t brake_disc_excitation(struct driver_output *m_drv,int16_t m_axis)
{
	(void)m_drv;
	(void)m_axis;
    //set 100% precent
	return hal_brake_activate(gdev_group.p_brake);

    return SERVO_OK;

}
int16_t brake_disc_hold(struct driver_output *m_drv,int16_t m_axis)
{
	(void)m_drv;
	(void)m_axis;
    //set 30% present
	return hal_brake_activate(gdev_group.p_brake);

    return SERVO_OK;
}
int16_t brake_disc_off(struct driver_output *m_drv,int16_t m_axis)
{
	(void)m_drv;
	(void)m_axis;
    //set 0% present
	return hal_brake_deactivate(gdev_group.p_brake);

    return SERVO_OK;
}

//IO input
int16_t io_get_input_value(struct driver_output *m_drv,uint32_t *m_reg,int16_t m_axis)
{
	(void)m_drv;
	(void)m_axis;
	uint32_t tmp = 0;
	bool status = false;
	//first io
	if(hal_pin_read(gdev_group.p_di0, &status) != SERVO_OK)
	{
		return SERVO_NG;
	}
    tmp = (status)?(tmp | 0x00000001):(tmp & 0xFFFFFFFE);
	
	//second io
	if(hal_pin_read(gdev_group.p_di1, &status) != SERVO_OK)
	{
		return SERVO_NG;
	}
    tmp = (status)?(tmp | 0x00000002):(tmp & 0xFFFFFFFD);
	
 //   //third io
	//if(hal_pin_read(gdev_group.p_di2, &status) != SERVO_OK)
	//{
	//	return SERVO_NG;
	//}
 //   tmp = (status)?(tmp | 0x00000004):(tmp & 0xFFFFFFFB);

 //   //fourth io 
	//if(hal_pin_read(gdev_group.p_di3, &status) != SERVO_OK)
	//{
	//	return SERVO_NG;
	//}
 //   tmp = (status)?(tmp | 0x00000008):(tmp & 0xFFFFFFF7);

	//set value
	*m_reg = tmp;

	return SERVO_OK;
}

int16_t io_set_output_value(struct driver_output *m_drv,uint32_t *m_reg,int16_t m_axis)
{
	(void)m_drv;
	(void)m_axis;
	uint32_t tmp = *m_reg;
	bool status = false;
	
	//first io
	status = ((tmp & 0x0001) >> 0);
	if(hal_pin_write(gdev_group.p_do0,status) != SERVO_OK)
	{
		return SERVO_NG;
	}
	
	//second io
	status = ((tmp & 0x0002) >> 1);
	if(hal_pin_write(gdev_group.p_do1,status) != SERVO_OK)
	{
		return SERVO_NG;
	}

 //   //third
	//status = ((tmp & 0x0004) >> 2);
	//if(hal_pin_write(gdev_group.p_do2,status) != SERVO_OK)
	//{
	//	return SERVO_NG;
	//}

 //   //fourth
 //   status = ((tmp & 0x0008) >> 3);
	//if(hal_pin_write(gdev_group.p_do3,status) != SERVO_OK)
	//{
	//	return SERVO_NG;
	//}

	return SERVO_OK;
}

//driver module
int16_t drv_init(struct driver_output *m_drv,int16_t m_axis)
{
	(void)m_axis;
   //DONE:programe the function
//parameters-----------------------------------------------------------------------------

    if(SERVO_ENABLE == SERVO_PARAMS_EX_MEM_EN)
    {
        //TODO:get parameters from external memory
    }
    else
    {

        m_drv->param.pwm_dt   = 10;       //2.4us
        m_drv->param.pwm_fre  = 16;       //16kHz
        m_drv->param.pwm_mode = 0;        //up down mode
        m_drv->param.mask.all = 0x0;      //all enable
        m_drv->param.mask.bit.BS = SERVO_TRUE;  //shield igbt bootstrap
    
    }

    //DONE:call abstraction layer function
//sub module initializatoin--------------------------------------------------------------


//variable-------------------------------------------------------------------------------
	m_drv->pwm_clk    = hal_pwm_get_frequency(gdev_group.p_pwm) / 1000000;
    m_drv->pwm_cnt    = hal_pwm_get_reload(gdev_group.p_pwm);
    m_drv->pwm_dt_cnt = hal_pwm_get_death_count(gdev_group.p_pwm);

    //m_drv->pwm_clk    = 400;
    //m_drv->pwm_cnt    = 12500;
    //m_drv->pwm_dt_cnt = 240;

//function-------------------------------------------------------------------------------
    m_drv->func.fp_drv_init             = drv_init;

    m_drv->func.fp_drv_pwm_disable      = drv_pwm_disable;
    m_drv->func.fp_drv_pwm_enable       = drv_pwm_enable;
	m_drv->func.fp_drv_pwm_enable_db	= drv_pwm_enable_dynamic_brake;
	m_drv->func.fp_drv_pwm_disable_db	= drv_pwm_disable_dynamic_brake;
    m_drv->func.fp_drv_pwm_set_duty     = drv_pwm_set_duty;
    m_drv->func.fp_drv_pwm_set_halfduty = drv_pwm_set_halfduty;

    m_drv->func.fp_fan_on               = fan_on;
    m_drv->func.fp_fan_off              = fan_off;

    m_drv->func.fp_relay_on             = relay_on;
    m_drv->func.fp_relay_off            = relay_off;

    m_drv->func.fp_brake_disc_excitation = brake_disc_excitation;
    m_drv->func.fp_brake_disc_hold       = brake_disc_hold;
    m_drv->func.fp_brake_disc_off        = brake_disc_off;
	
	m_drv->func.fp_io_get_input_value    = io_get_input_value;
	m_drv->func.fp_io_set_output_value   = io_set_output_value;

	return SERVO_OK;

}



int16_t hardware_check_init(struct hardware_check *m_hard)
{
    int64_t numerator = 0;
    int64_t denominator = 0;
    //get info from fram
    hal_fram_read(gdev_group.p_fram, 0x00,m_hard->info.bytes,SERVO_AXIS_HARDWARE_PARAM_SIZE,FRAM_OPERATE_RANDOM);

    for (uint32_t i = 0; s_hw_profiles[i].product_code_mask != 0; i++) 
    {
        if ((m_hard->info.code.revision_number & s_hw_profiles[i].product_code_mask) == s_hw_profiles[i].pcode.all) 
        {
            m_hard->profile = &s_hw_profiles[i];
            break;
        }
    }
    
    if (m_hard->profile == NULL) 
    {
        m_hard->err_code = ERR_CODE_NULL;
        goto exit;
    }

    if(m_hard->profile->pcode.all == 0xFFFFFFFF)
    {
        m_hard->err_code = ERR_CODE_NULL;
        goto exit;
    }

    switch (m_hard->profile->pcode.bits.samp_type) 
    {
        case SAMP_SIGMA_DELTA:
        case SAMP_SHUNT_OPAMP:
            numerator   = (int64_t)m_hard->profile->adc_vref_mV * 1000LL * 1000000LL;
            denominator = (int64_t)m_hard->profile->adc_resolution * m_hard->profile->opamp_gain_x1000 * m_hard->profile->shunt_resistor_uOhm;
            break;
            
        case SAMP_HALL:
        //default:

            // I(A) = V_adc(mV) / [ Sens(uV/A) / 1000 ]
            // I(mA) = I(A) * 1000 = V_adc(mV) * 1000000 / Sens(uV/A)
            // V_adc(mV) = V_ref(mV) / ADC_Res
            numerator   = (int64_t)m_hard->profile->adc_vref_mV * 1000000LL;
            denominator = (int64_t)m_hard->profile->adc_resolution * m_hard->profile->hall_sensitivity_uV_A;
            break;
            
        default:
            m_hard->err_code = ERR_CODE_MISC;
            m_hard->kia_pre  = 0;
            goto exit;
    }
    
    if (denominator == 0) {m_hard->err_code = ERR_CODE_MISC;goto exit;}
    
    //get pre kia
    numerator = numerator << 12; 
    m_hard->kia_pre = (uint32_t)((numerator + (denominator >> 1)) / denominator);
    
    //set errcode
    m_hard->err_code = 0;

exit:
//function
    m_hard->func.fp_hardware_check_init  = hardware_check_init;
    m_hard->func.fp_hardware_check       = hardware_check;
    m_hard->func.fp_hardware_oc          = hardware_oc;
    m_hard->func.fp_hardware_oc_clear    = hardware_oc_clear;
    m_hard->func.fp_hardware_pl          = hardware_pl;
    m_hard->func.fp_hardware_driver_init = hardware_set_driver;

    return SERVO_OK;
}


int16_t hardware_check(struct hardware_check *m_hard,void *m_mot)
{
    int16_t rtn = SERVO_OK;
    motor_params_t *p_mot = (motor_params_t *)m_mot;
    if(m_hard->err_code != 0)
    {
        rtn = SERVO_NG;
    }

    if(((uint32_t)p_mot->Imax * 100) > m_hard->profile->max_current_mA)
    {
        rtn = SERVO_NG;
    }

    return rtn;
}

bool hardware_oc(struct hardware_check *m_hard)
{
    return (m_hard->profile->hardware_oc == 1) ? true : false;
}

bool hardware_oc_clear(struct hardware_check *m_hard)
{
    return (m_hard->profile->hardware_oc_clear == 1) ? true : false;
}


bool hardware_pl(struct hardware_check *m_hard)
{
    return (m_hard->profile->hardware_pl == 1) ? true : false;
}

int16_t hardware_set_driver(struct hardware_check *m_hard)
{
    uint16_t pre_data;
    if((m_hard->profile->driver_hs != 0) && (m_hard->profile->driver_ls != 0))
    {
        pre_data = m_hard->profile->driver_hs;
        hal_predrive_write_reg(gdev_group.p_predrv, 0x03, &pre_data);
        pre_data = m_hard->profile->driver_ls;
        hal_predrive_write_reg(gdev_group.p_predrv, 0x04, &pre_data);

        //hal_predrive_read_reg(gdev_group.p_predrv, 0x03, &pre_data);
        //hal_predrive_read_reg(gdev_group.p_predrv, 0x04, &pre_data);
        //hal_predrive_read_reg(gdev_group.p_predrv, 0x03, &pre_data);
        //hal_predrive_read_reg(gdev_group.p_predrv, 0x04, &pre_data);
        //hal_predrive_read_reg(gdev_group.p_predrv, 0x03, &pre_data);
        //hal_predrive_read_reg(gdev_group.p_predrv, 0x04, &pre_data);
    }
    return SERVO_OK;
}



static const hardware_profile_t s_hw_profiles[] = {
    {
        // Hardware 1: 9A, 24V, Hall Sensor (Product Code: 0xFFFFFFFF)
        .product_code_mask    = 0xFFFFFFFF,
        .pcode                = {.all = 0xFFFFFFFF}, 
        .rated_current_mA     = 3000, 
        .max_current_mA       = 9000, 
        .adc_vref_mV          = 3300,
        .adc_resolution       = 65536,  // 16-bit ADC
        .shunt_resistor_uOhm  = 0,      // Not applicable
        .opamp_gain_x1000     = 0,      // Not applicable
        .hall_sensitivity_uV_A= 66000,   // 66000 uV/A
        .hardware_oc          = 0,
        .hardware_oc_clear    = 0,
        .hardware_pl          = 0,

    },
    {
        // Hardware 2: 9A, 48V, Hall Sensor (Product Code: 0X02090002)
        .product_code_mask    = 0xFFFFFFFF,
        .pcode                = {.all = 0X02090002}, 
        .rated_current_mA     = 3000, 
        .max_current_mA       = 9000, 
        .adc_vref_mV          = 3300,
        .adc_resolution       = 65536,  // 16-bit ADC
        .shunt_resistor_uOhm  = 0,      // Not applicable
        .opamp_gain_x1000     = 0,      // Not applicable
        .hall_sensitivity_uV_A= 66000,  // 66000 uV/A
        .hardware_oc          = 1,
        .hardware_oc_clear    = 1,
        .hardware_pl          = 1,
        .driver_hs            = 0x0000,
        .driver_ls            = 0x0000,
    },
    {
        // Hardware 2: 15A, 48V, Hall Sensor (Product Code: 0x020F0002)
        .product_code_mask    = 0xFFFFFFFF,
        .pcode                = {.all = 0x020F0002}, 
        .rated_current_mA     = 5000, 
        .max_current_mA       = 15000, 
        .adc_vref_mV          = 3300,
        .adc_resolution       = 65536,  // 16-bit ADC
        .shunt_resistor_uOhm  = 0,      // Not applicable
        .opamp_gain_x1000     = 0,      // Not applicable
        .hall_sensitivity_uV_A= 66000,  // 66000 uV/A
        .hardware_oc          = 0,
        .hardware_oc_clear    = 0,
        .hardware_pl          = 0,
        .driver_hs            = 0x0330,
        .driver_ls            = 0x0700,
    },
    {
        // Hardware 2: 40A, 48V, Hall Sensor (Product Code: 0x02280002)
        .product_code_mask    = 0xFFFFFFFF,
        .pcode                = {.all = 0x02280002}, 
        .rated_current_mA     = 20000, 
        .max_current_mA       = 40000, 
        .adc_vref_mV          = 3300,
        .adc_resolution       = 65536,  // 16-bit ADC
        .shunt_resistor_uOhm  = 0,      // Not applicable
        .opamp_gain_x1000     = 0,      // Not applicable
        .hall_sensitivity_uV_A= 26400,  // 26400 uV/A
        .hardware_oc          = 0,
        .hardware_oc_clear    = 0,
        .hardware_pl          = 0,
        .driver_hs            = 0x03DF,
        .driver_ls            = 0x07FF,
    },
    {
        // Hardware 2: 100A, 48V, Hall Sensor (Product Code: 0x02640002)
        .product_code_mask    = 0xFFFFFFFF,
        .pcode                = {.all = 0x02640002}, 
        .rated_current_mA     = 50000, 
        .max_current_mA       = 100000, 
        .adc_vref_mV          = 3300,
        .adc_resolution       = 65536,  // 16-bit ADC
        .shunt_resistor_uOhm  = 0,      // Not applicable
        .opamp_gain_x1000     = 0,      // Not applicable
        .hall_sensitivity_uV_A= 9900,   // 9900 uV/A
        .hardware_oc          = 1,
        .hardware_oc_clear    = 0,
        .hardware_pl          = 0,
        .driver_hs            = 0x03FF,
        .driver_ls            = 0x07FF,
    },
    {
        // Hardware 2: 50A, 24V, Hall Sensor (Product End Code)
        .product_code_mask    = 0x00000000,
    }
};
