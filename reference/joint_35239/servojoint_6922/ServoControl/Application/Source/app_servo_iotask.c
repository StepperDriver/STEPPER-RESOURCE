#include "app_servo_iotask.h"
#include "misc_config.h"
#include "hal_interface.h"
#include "inter_memory_list.h"
#include "app_servo_object.h"
#include "app_servo_fsm.h"
#include "sev_fram_operate.h"
#include "app_servo_schedule.h"

int16_t app_io_module_init(app_io_config_t *m_io,int16_t m_axis)
{
	(void)m_axis;
//parameters---------------------------------------------------------------------------------------
	if(SERVO_PARAMS_EX_MEM_EN == SERVO_ENABLE)
    {
        //DONE:get parameters form spi flash
		sev_param_read32(OBJ_MEM_201D_01_ADDR, (uint32_t *)&m_io->param.plim_sw_ioi_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_02_ADDR, (uint32_t *)&m_io->param.nlim_sw_ioi_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_03_ADDR, (uint32_t *)&m_io->param.src_ioo_select,  m_axis);
		sev_param_read32(OBJ_MEM_201D_04_ADDR, (uint32_t *)&m_io->param.alarm_ioo_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_05_ADDR, (uint32_t *)&m_io->param.running_ioo_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_06_ADDR, (uint32_t *)&m_io->param.home_ioo_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_07_ADDR, (uint32_t *)&m_io->param.spd_reach_ioo_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_08_ADDR, (uint32_t *)&m_io->param.phase_find_ioo_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_09_ADDR, (uint32_t *)&m_io->param.srv_ready_ioo_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_0A_ADDR, (uint32_t *)&m_io->param.brake_hold_ioo_index,  m_axis);
		sev_param_read32(OBJ_MEM_201D_0B_ADDR, (uint32_t *)&m_io->param.spd_err_ulim,  m_axis);
		sev_param_read32(OBJ_MEM_201D_0C_ADDR, (uint32_t *)&m_io->param.spd_err_llim,  m_axis);
        sev_param_read32(OBJ_MEM_201D_0D_ADDR, (uint32_t *)&m_io->param.home_sw_ioi_index,  m_axis);

        sev_param_read32(OBJ_MEM_201D_0E_ADDR, (uint32_t *)&m_io->param.servo_sw_ioi_index,  m_axis);
        sev_param_read32(OBJ_MEM_201D_0F_ADDR, (uint32_t *)&m_io->param.clear_sw_ioi_index,  m_axis);
        sev_param_read32(OBJ_MEM_201D_10_ADDR, (uint32_t *)&m_io->param.param_sw_ioi_index,  m_axis);

        sev_param_read32(OBJ_MEM_201D_11_ADDR, (uint32_t *)&m_io->param.toggle_ioi_mask,  m_axis);
        sev_param_read32(OBJ_MEM_201D_12_ADDR, (uint32_t *)&m_io->param.toggle_ioo_mask,  m_axis);
    }
	else
    {
        //input
        m_io->param.toggle_ioi_mask     = 0x00;
		m_io->param.plim_sw_ioi_index   = 0x00;   //set idle
		m_io->param.nlim_sw_ioi_index   = 0x00;	  //set idle
        m_io->param.home_sw_ioi_index   = 0x00;   //set idle
        m_io->param.servo_sw_ioi_index  = 0x01;
        m_io->param.clear_sw_ioi_index  = 0x02;
        m_io->param.param_sw_ioi_index  = 0x00;
        
        //output
        m_io->param.toggle_ioo_mask     = 0x00;
        m_io->param.src_ioo_select      = 0xFF;   //all internal control source
        m_io->param.alarm_ioo_index     = 0x01;   //set idle
        m_io->param.running_ioo_index   = 0x00;   //set idle
        m_io->param.home_ioo_index      = 0x00;   //set idle
        m_io->param.spd_reach_ioo_index = 0x00;   //set idle
        m_io->param.phase_find_ioo_index= 0x00;   //set idle
        m_io->param.srv_ready_ioo_index = 0x02;   //set idle
        m_io->param.brake_hold_ioo_index= 0x00;   //set idle

        m_io->param.spd_err_ulim        = 102400;
        m_io->param.spd_err_llim        = 27648;
	}

//variables----------------------------------------------------------------------------------------

	m_io->var.io_input  = 0;
	m_io->var.io_output = 0;
	m_io->var.io_output_ex_tmp = 0;
    m_io->var.io_output_in_tmp = 0;

	m_io->var.plim_flag = SERVO_FALSE;
	m_io->var.nlim_flag = SERVO_FALSE;

    m_io->var.io_max    = DIGITAL_OUTPUT_NUM;


//functions----------------------------------------------------------------------------------------

	m_io->func.fp_module_init = app_io_module_init;
	m_io->func.fp_var_reset   = app_io_var_reset;
	m_io->func.fp_bk_task     = app_io_bk_task;

	return SERVO_OK;
}

int16_t app_io_var_reset(app_io_config_t *m_io)
{

	m_io->var.io_input  = 0;
	m_io->var.io_output = 0;
	m_io->var.io_output_ex_tmp = 0;
    m_io->var.io_output_in_tmp = 0;

	m_io->var.plim_flag = SERVO_FALSE;
	m_io->var.nlim_flag = SERVO_FALSE;

    m_io->var.io_max    = DIGITAL_OUTPUT_NUM;


	return SERVO_OK;
}

int16_t app_io_bk_task(app_io_config_t *m_io,void *m_obj,void *m_state,void *m_task,int16_t m_axis)
{

	int16_t rtn = SERVO_OK;
    uint32_t lltmp = 0;
	servo_object_t        *p_obj   = (servo_object_t *)m_obj;
	servo_state_machine_t *p_state = (servo_state_machine_t *)m_state;
    servo_task_t          *p_task  = (servo_task_t *)m_task;
	(void)p_state;
    

	//DONE:add function to get input I/O status
	rtn = p_obj->cur.drv.func.fp_io_get_input_value(&p_obj->cur.drv,&lltmp,m_axis);

    //reverse
    m_io->var.io_input = lltmp ^ m_io->param.toggle_ioi_mask;
    
    switch (p_obj->seq.param.cmd_src)
    {
        case APP_USER_CMD_SRC_PL:
        case APP_USER_CMD_SRC_AN:

            //io servo on----------------------------------------------------------------------------------
        	if(m_io->var.io_input & m_io->param.servo_sw_ioi_index)
        	{
                if((&p_state->idle_state) == p_state->fsm.current_state)
                {
                    p_state->control_word_temp.all = SERVO_CMD_SHUT_DOWN0;
                }
                else if(((&p_state->ready_state) == p_state->fsm.current_state) ||\
                        ((&p_state->switch_on_state) == p_state->fsm.current_state))
                {
                    p_state->control_word_temp.all = SERVO_CMD_SWITCH_ON1;
                }
                else 
                {
                    ;
                }
        	}
        	else 
        	{

                if((&p_state->operation_state) == p_state->fsm.current_state)
                {
                   p_state->control_word_temp.all = SERVO_CMD_DISABLE_VOLTAGE0; 
                }
		
        	}

            //io clear alarm------------------------------------------------------------------------------
            if(m_io->var.io_input & m_io->param.clear_sw_ioi_index)
        	{
                if(p_obj->cur.alm.alarm && ((&p_state->fault_state) == p_state->fsm.current_state))
                {
                   p_task->clr_alarm = SERVO_TRUE;
                }
                else 
                {
                   p_task->clr_alarm = SERVO_FALSE;
                }
        	}

            //io parameter alarm------------------------------------------------------------------------
            if(m_io->var.io_input & m_io->param.param_sw_ioi_index)
        	{
                p_obj->vel.ctrl.kv_sw_ex = SERVO_TRUE;
        	}
            else 
            {
                p_obj->vel.ctrl.kv_sw_ex = SERVO_FALSE;
            }

        break;

        default:
            
        break;    
    }


	
	//position limit sw flag set-------------------------------------------------------------------
    //pos
	if(m_io->var.io_input & m_io->param.plim_sw_ioi_index)
	{
		m_io->var.plim_flag = SERVO_TRUE;
	}
	else 
	{
		m_io->var.plim_flag = SERVO_FALSE;
	}
    
    //neg
	if(m_io->var.io_input & m_io->param.nlim_sw_ioi_index)
	{
		m_io->var.nlim_flag = SERVO_TRUE;
	}
	else 
	{
		m_io->var.nlim_flag = SERVO_FALSE;
	}
	//end position limit sw flag set---------------------------------------------------------------


	//set output-----------------------------------------------------------------------------------
    //TODO:add the internal output port logic

    //alarm output
    if(p_obj->cur.alm.alarm == SERVO_TRUE)
    {
        //set high
        m_io->var.io_output_in_tmp |= m_io->param.alarm_ioo_index;
    }
    else 
    {
        //set low
        m_io->var.io_output_in_tmp &= (~m_io->param.alarm_ioo_index);
    }

    //motor running state
    lltmp = QABS(p_obj->cur.alm.os_out);
    if(lltmp > m_io->param.spd_err_ulim)
    {
        m_io->var.io_output_in_tmp |= m_io->param.running_ioo_index;
    }
    else if (lltmp <= m_io->param.spd_err_llim) 
    {
        m_io->var.io_output_in_tmp &= (~m_io->param.running_ioo_index);
    }
    else 
    {
        ;
    }

    //homing state
    if(p_obj->seq.var.hm_flag == SERVO_TRUE)
    {
        m_io->var.io_output_in_tmp |= m_io->param.home_ioo_index;
    }
    else 
    {
        m_io->var.io_output_in_tmp &= (~m_io->param.home_ioo_index);
    }

    //speed reach
    if(((p_obj->seq.param.user_mode == APP_USER_CTRL_MODE_PP)  ||
       (p_obj->seq.param.user_mode == APP_USER_CTRL_MODE_PV)   ||
       (p_obj->seq.param.user_mode == APP_USER_CTRL_MODE_CSP)  ||
       (p_obj->seq.param.user_mode == APP_USER_CTRL_MODE_CSV)) &&
       (p_state->fsm.current_state == &p_state->operation_state))
    {
        lltmp = QABS(p_obj->vel.ctrl.spd_err);
        if(lltmp <= m_io->param.spd_err_llim)
        {
            m_io->var.io_output_in_tmp |= m_io->param.spd_reach_ioo_index;
        }
        else if (lltmp > m_io->param.spd_err_ulim) 
        {
            m_io->var.io_output_in_tmp &= (~m_io->param.spd_reach_ioo_index);
        }
        else 
        {
            ;
        }

    }
    else 
    {
        m_io->var.io_output_in_tmp &= (~m_io->param.spd_reach_ioo_index);
    }
    
    //phase find
    if(p_obj->fpj.flux_adj_flag == SERVO_TRUE)
    {
        m_io->var.io_output_in_tmp |= m_io->param.phase_find_ioo_index;
    }
    else 
    {
        m_io->var.io_output_in_tmp &= (~m_io->param.phase_find_ioo_index);
    }

    //servo ready
    if(p_state->servo_ready == SERVO_TRUE)
    {
        m_io->var.io_output_in_tmp |= m_io->param.srv_ready_ioo_index;
    }
    else 
    {
        m_io->var.io_output_in_tmp &= (~m_io->param.srv_ready_ioo_index);
    }

    //brake hold flag
    if(p_obj->cur.pwr.brake_hold_flag == SERVO_TRUE)
    {
        m_io->var.io_output_in_tmp |= m_io->param.brake_hold_ioo_index;
    }
    else 
    {
        m_io->var.io_output_in_tmp &= (~m_io->param.brake_hold_ioo_index);
    }

    //DONE:value from external control or from internal
	lltmp = (m_io->var.io_output_in_tmp & m_io->param.src_ioo_select) | (m_io->var.io_output_ex_tmp & ~m_io->param.src_ioo_select);
    m_io->var.io_output = lltmp ^ m_io->param.toggle_ioo_mask;

	rtn = p_obj->cur.drv.func.fp_io_set_output_value(&p_obj->cur.drv,&m_io->var.io_output,m_axis);

	return rtn;

}



