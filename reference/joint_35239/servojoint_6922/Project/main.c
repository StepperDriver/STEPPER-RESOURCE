#include "drv_adc.h"
#include "drv_pwm.h"
#include "drv_timer.h"
#include "inter_slave.h"
#include "hal_interface.h"
#include "app_servo_driver.h"
#include "board.h"


//Ethercat compensate---------------------------------
#define FIELDBUS_SYNC_CAP_MASK			(0x01)
#define FIELDBUS_SYNC_CAP_CHL			(0x00)
#define FIELDBUS_SYNC_DIFF_MAX			(8)
#define FIELDBUS_SYNC_COMPENSATE_MAX    (100)
volatile uint32_t EcatDynSyncRef = 0;
misc_inline void ethercat_dc_compensation(void);

//End Ethercat compensate-----------------------------

//global variables------------------------------------
extern hal_device_ptr_t   gdev_group;
extern app_servo_driver_t gservo_driver;
extern inter_save_param_t gsave;
extern hardware_check_t   ghardware_check;

//End global variables--------------------------------


int main(void)
{

	//initial and get all device
    hal_device_init(&gdev_group);

	//get the reference reload / 4
	EcatDynSyncRef = hal_pwm_get_reload(gdev_group.p_pwm) >> 2;
	
	//interactive slaves
	inter_slaves_init();

	//parameters saving
	inter_save_init(&gsave);

	//servo driver
	servo_driver_init(&gservo_driver);

	//open pwm driver and interrupt
    hal_predrive_enable(gdev_group.p_predrv, true);

	hal_timer_start(gdev_group.p_timer_1ms);
    
	//release the core1
	hal_sysctl_release(gdev_group.p_stsctrl,1);
    
	//gservo_driver.servo_object[0].cur.pwr.ex_brake_disc_flag = SERVO_TRUE;

	//must be called by user if MISC_DEFAULT_CLOSE_INTERRUPT == 1
	hal_sysctl_enable_interrupt(gdev_group.p_stsctrl);

    ghardware_check.func.fp_hardware_driver_init(&ghardware_check);

    while(1)
    {
		//servo background task
		gservo_driver.func.fp_servo_background(&gservo_driver);
		
    }

    return 0;
}

//the half of PWM Period --- current loop
void servo_task0(void)
{
	uint32_t status;
	hal_pin_write(gdev_group.p_led0,HAL_GPIO_HIGH_LEVEL);

	status = adc16_get_status_flags(ADC_IRQ_BASE);
	if ((status & ADC_TRIG_FLAG) != 0) {
		/* Clear status */
		adc16_clear_status_flags(ADC_IRQ_BASE, ADC_TRIG_FLAG);

		//servo task
		gservo_driver.func.fp_servo_sensor_process(&gservo_driver);
		gservo_driver.func.fp_servo_task_call_first(&gservo_driver);

#if 0
		//PDO process (debug and core)
		//for(uint16_t i = 0;i < MISC_ARRAY_NUM(ginter_slaves);i++)
		//{
		//	inter_slaves_pdo_process(&ginter_slaves[i],0x00);	
		//}
#endif

		for(int16_t i = (MISC_ARRAY_NUM(ginter_slaves) - 1);i >= 0;i--)
		{
			inter_slaves_pdo_process(&ginter_slaves[i],0x00);	
		}
        
	}


	hal_pin_write(gdev_group.p_led0,HAL_GPIO_LOW_LEVEL);

}
SDK_DECLARE_EXT_ISR_M(ADC_IRQn, servo_task0)


//PWM Period --- velocity and position loop
void servo_task1(void)
{

	uint32_t status;
	hal_pin_write(gdev_group.p_led1,HAL_GPIO_HIGH_LEVEL);


	status = pwmv2_get_cmp_irq_status(PWM_IRQ_BASE);
	if ((status & (1<<PWM_CMP_POSITION_UPDATE)) != 0) 
	{
		/* Clear status */
		pwmv2_clear_cmp_irq_status(PWM_IRQ_BASE,(1<<PWM_CMP_POSITION_UPDATE));

		gservo_driver.func.fp_servo_task_call_second(&gservo_driver);
	}

//---------------------------------------------------------------------------------------
	
	ethercat_dc_compensation();

//----------------------------------------------------------------------------------------

	hal_pin_write(gdev_group.p_led1,HAL_GPIO_LOW_LEVEL);
}
SDK_DECLARE_EXT_ISR_M(PWM_IRQn, servo_task1)


//1ms --- fsm and alarm
void servo_task2(void)
{
	//hal_pin_write(gdev_group.p_led2,HAL_GPIO_HIGH_LEVEL);


    if (hal_timer_check_status(gdev_group.p_timer_1ms) == SERVO_OK) 
	{
		/* Clear status */
        hal_timer_clear_status(gdev_group.p_timer_1ms);
        

		//servo alarm and power manage
		gservo_driver.func.fp_servo_alarm_power_manage(&gservo_driver);

		//state machine
		gservo_driver.func.fp_servo_message_process(&gservo_driver);

		//io task
		gservo_driver.func.fp_servo_io_task(&gservo_driver);

    }

	//hal_pin_write(gdev_group.p_led2,HAL_GPIO_LOW_LEVEL);
}
SDK_DECLARE_EXT_ISR_M(TIMER_IRQn, servo_task2)


misc_inline void ethercat_dc_compensation(void)
{

	//adjust the pwm period with capture
	//if the first capture channel sucessfully
	if(pwmv2_get_capture_posedge_irq_status(HPM_PWM1) & FIELDBUS_SYNC_CAP_MASK)
	{
		//get the capture value
		int32_t  Ecat_Observe = 0;
		uint32_t EcatCapture = pwmv2_get_capture_posedge_value(HPM_PWM1,FIELDBUS_SYNC_CAP_CHL);
		
		//calculate the error between pwm counter and ethercat sync0
		int32_t EcatTmp = (int32_t)EcatDynSyncRef - (int32_t)EcatCapture;
		
		//error inerval
		if (((EcatTmp <= FIELDBUS_SYNC_DIFF_MAX) && (EcatTmp >= -FIELDBUS_SYNC_DIFF_MAX)))
		{
			//slow and precision
			Ecat_Observe = EcatTmp >> 2;
		}
		else
		{
			//Fast compensation
			if(EcatTmp > FIELDBUS_SYNC_DIFF_MAX)
			{
				EcatTmp = FIELDBUS_SYNC_COMPENSATE_MAX;
			}
			else if(EcatTmp < -FIELDBUS_SYNC_DIFF_MAX)
			{
				EcatTmp = -FIELDBUS_SYNC_COMPENSATE_MAX;
			}
		
			Ecat_Observe = EcatTmp >> 2;
		}
		
		//set pwm period 16KHz with sync offset
		hal_pwm_set_frequency(gdev_group.p_pwm,16000,Ecat_Observe,15);

		//clear the first capture channel status
		pwmv2_clear_capture_posedge_irq_status(HPM_PWM1, FIELDBUS_SYNC_CAP_MASK);
	}
	else 
	{
		//recover the pwm period 16Khz
		hal_pwm_set_frequency(gdev_group.p_pwm,16000,0,15);
	}

}

#if 0
//alarm clock task
//void servo_alarm(void)
//{

//	//get the count
//	hal_timer_get_cnt(ginter_slave.alarm.p_timer, &ginter_slave.alarm.last_time_set);

//	hal_pin_write(gdev_group.p_led3,HAL_GPIO_HIGH_LEVEL);

//    if (gptmr_check_status(ALARM_IRQ_BASE, GPTMR_CH_RLD_STAT_MASK(ALARM_IRQ_CHANNEL))) {
//		/* Clear status */
//        gptmr_clear_status(ALARM_IRQ_BASE, GPTMR_CH_RLD_STAT_MASK(ALARM_IRQ_CHANNEL));
        

//		//alarm task
//		//app_alarm_dispatch(&ginter_slave.alarm);
		
//    }

//	hal_pin_write(gdev_group.p_led3,HAL_GPIO_LOW_LEVEL);
//}
//SDK_DECLARE_EXT_ISR_M(ALARM_IRQn, servo_alarm)

#endif
