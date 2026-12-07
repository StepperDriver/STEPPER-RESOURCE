#include "app_servo_driver.h"
#include "inter_slave.h"

app_servo_driver_t gservo_driver;
hardware_check_t   ghardware_check;

int16_t servo_hardware_init(hardware_info_t *m_info)
{
    //get info
    hal_fram_read(gdev_group.p_fram, 0x00,m_info->bytes,SERVO_AXIS_HARDWARE_PARAM_SIZE,FRAM_OPERATE_RANDOM);
    
    return SERVO_OK;
}

int16_t servo_driver_init(struct app_servo_driver *m_servo)
{
    //hardware check
    hardware_check_init(&ghardware_check);
    //subobject init
    for(int16_t i = 0;i < SERVO_AXIS_NUM;i++)
    {
        //servo control
        servo_object_module_init(&m_servo->servo_object[i],i);
        //servo state machine
        app_servo_state_init(&m_servo->servo_state[i]);
        //servo task schedule
        servo_task_init(&m_servo->servo_task[i],i);
    }

    //function
    m_servo->func.fp_servo_driver_init        = servo_driver_init;
    m_servo->func.fp_servo_message_process    = servo_message_process;
    m_servo->func.fp_servo_task_call_first    = servo_task_call_first;
    m_servo->func.fp_servo_task_call_second   = servo_task_call_second;
    m_servo->func.fp_servo_sensor_process     = servo_sensor_process;
	m_servo->func.fp_servo_alarm_power_manage = servo_alarm_power_manage;
	m_servo->func.fp_servo_io_task            = servo_io_task;
    m_servo->func.fp_servo_background         = servo_background;

    return SERVO_OK;
}

//highest
int16_t servo_task_call_first(struct app_servo_driver *m_servo)
{
    for (int16_t i = 0; i < SERVO_AXIS_NUM; i++)
    {
        
		//DONE:servo task first
        m_servo->servo_task[i].servo_task[1][(int16_t)m_servo->servo_state[i].current_app_id](&m_servo->servo_task[i],\
																								&m_servo->servo_object[i],\
																								&m_servo->servo_state[i]);
		//DONE:servo dynamic brake																						
		if(m_servo->servo_object[i].cur.db.db_on_flag && (0 == m_servo->servo_object[i].cur.pwr.param.mask_flag.bit.DBRA))
		{
			m_servo->servo_object[i].cur.db.func.fp_dynamic_brake_ctrl(&m_servo->servo_object[i].cur.db,&m_servo->servo_object[i],i);
		}

    }
    
    return SERVO_OK;
}

//second highest
int16_t servo_task_call_second(struct app_servo_driver *m_servo)
{

    for (int16_t i = 0; i < SERVO_AXIS_NUM; i++)
    {
		//DONE:servo task second
        m_servo->servo_task[i].servo_task[2][(int16_t)m_servo->servo_state[i].current_app_id](&m_servo->servo_task[i],\
																								&m_servo->servo_object[i],\
																								&m_servo->servo_state[i]);

    }

    return SERVO_OK;
}


int16_t servo_sensor_process(struct app_servo_driver *m_servo)
{
    for(int16_t i = 0; i < SERVO_AXIS_NUM ; i++)
    {
        //ADC motor current
        m_servo->servo_object[i].cur.adc.func.fp_curadc_calculate(&m_servo->servo_object[i].cur.adc,i);

        //volatge  encoder
        m_servo->servo_object[i].cur.rsv.down_cnt++;

        //down sampling
        if(m_servo->servo_object[i].cur.rsv.down_cnt >=\
            m_servo->servo_object[i].cur.rsv.param.maskflag.bit.SCAN)
        {
            //speed calculate
            m_servo->servo_object[i].cur.rsv.func.fp_enc_calculate(&m_servo->servo_object[i].cur.rsv,\
                                                               &m_servo->servo_object[i].cur,\
                                                               &m_servo->servo_object[i],
                                                               i);
            //adc voltage
            m_servo->servo_object[i].cur.adc.func.fp_voladc_calculate(&m_servo->servo_object[i].cur.adc,i);

            //adc temperature
            m_servo->servo_object[i].cur.adc.func.fp_tempadc_calculate(&m_servo->servo_object[i].cur.adc,i);

			//adc analog input
			m_servo->servo_object[i].cur.adc.func.fp_anaadc_calculate(&m_servo->servo_object[i].cur.adc,i);

            //adc pre
            m_servo->servo_object[i].cur.adc.func.fp_preadc_calculate(&m_servo->servo_object[i].cur.adc,i);

			m_servo->servo_object[i].cur.rsv.down_cnt = 0;
        }

		//convert feedback
		m_servo->servo_object[i].seq.func.fp_seqctrl_cvt(&m_servo->servo_object[i].seq,\
															&m_servo->servo_object[i],\
															&m_servo->servo_task[i],\
															&m_servo->servo_state[i]);

    }

    return SERVO_OK;
}


//1ms
int16_t servo_message_process(struct app_servo_driver *m_servo)
{

    for(int16_t i = 0;i < SERVO_AXIS_NUM;i++)
    {
        //DONE:servo states machine
		m_servo->servo_state[i].func.servo_state_machine(&m_servo->servo_state[i],\
															&m_servo->servo_task[i],\
															&m_servo->servo_object[i]);
        
    }

    return SERVO_OK;
}

//1ms
int16_t servo_alarm_power_manage(struct app_servo_driver *m_servo)
{

	//DONE:servo alarm manage
    for(int16_t i = 0;i < SERVO_AXIS_NUM;i++)
    {
        
		//alarm manage
        m_servo->servo_object[i].cur.alm.func.fp_alarm_manage(&m_servo->servo_object[i].cur.alm,\
                                                               m_servo,
                                                                i);
		
        //power manage
        m_servo->servo_object[i].cur.pwr.func.fp_power_manage(&m_servo->servo_object[i].cur.pwr,\
                                                              &m_servo->servo_object[i].cur.adc,
                                                              &m_servo->servo_object[i].cur.drv,
                                                              i);
    }

    return SERVO_OK;

}


int16_t servo_io_task(struct app_servo_driver *m_servo)
{

	//TODO:servo io task
    for(int16_t i = 0;i < SERVO_AXIS_NUM;i++)
    {
		//IO task
		m_servo->servo_object[i].io.func.fp_bk_task(&m_servo->servo_object[i].io,\
													&m_servo->servo_object[i],\
													&m_servo->servo_state[i],\
                                                    &m_servo->servo_task[i],\
													i);
	}
	
	return SERVO_OK;
}

//while
int16_t servo_background(struct app_servo_driver *m_servo)
{
	(void)m_servo;

	//DONE:SDO control and send curves data 
	for (uint16_t i = 0; i < SERVO_AXIS_NUM; i++) 
	{
		
#if 0
		for(uint16_t j = 0;j < MISC_ARRAY_NUM(ginter_slaves);j++)
		{
            inter_slaves_sdo_process(&ginter_slaves[j],i);
            inter_slaves_pdo_send(&ginter_slaves[j],i);
			
		}
#endif
        //debug & core slave sdo&pdo process
        for(int16_t j = (MISC_ARRAY_NUM(ginter_slaves) - 1);j >= 0;j--)
		{
            inter_slaves_sdo_process(&ginter_slaves[j],i);
			inter_slaves_pdo_send(&ginter_slaves[j],i);
		}
	}
    
	//save the servo parameters
	inter_save_task(&gsave);

#if  (MISC_HAL_FRAM_NON_BLOCKING_WRITE == 1)

	//the e2prom non-blocking write process 
	hal_fram_fsm_task(gdev_group.p_fram);

#endif

	//USB Hot swap
	if(!hal_usb_get_connect_status(gdev_group.p_usb))
	{
		//FIXME:add usb disconnect function
		if(ginter_slaves[0].tpdo_start)
		{
			ginter_slaves[0].tpdo_start = false;
		}
	}

	//fault 

	return SERVO_OK;
}

