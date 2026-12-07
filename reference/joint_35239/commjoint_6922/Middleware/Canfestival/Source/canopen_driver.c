#include "hpm_gptmr_drv.h"
#include "hpm_mcan_drv.h"
#include "board.h"
#include "timer.h"
#include "hpm_canopen_slave.h"
#include "hpm_gpio_drv.h"
#include "hpm_pwmv2_drv.h"
#include "hpm_pwmv2_regs.h"
//init peripheral function

//timer
#define CANOPEN_GPTMR               HPM_GPTMR4
#define CANOPEN_GPTMR_CH            0
#define CANOPEN_GPTMR_IRQ           IRQn_GPTMR4
#define CANOPEN_GPTMR_CLOCK         clock_gptmr4


//#define CANOPEN_TEST_GPTMR               HPM_GPTMR1
//#define CANOPEN_TEST_GPTMR_CH            0
//#define CANOPEN_TEST_GPTMR_IRQ           IRQn_GPTMR1
//#define CANOPEN_TEST_GPTMR_CLOCK         clock_gptmr1


//mcan
#define CANOPEN_MCAN                HPM_MCAN0
#define CANOPEN_MCAN_IRQ           IRQn_MCAN0
#define CANOPEN_MCAN_CLOCK         clock_can0

static TIMEVAL last_time_set = 0;
static volatile mcan_rx_message_t s_can_rx_buf;

static void canopen_mcan_init(void);
static void canopen_mcanpin_init(void);
static void canopen_timer_init(void);

void setTimer(TIMEVAL value)
{
    uint32_t capture = 0;

    capture = CANOPEN_GPTMR->CHANNEL[CANOPEN_GPTMR_CH].CNT;					
    gptmr_channel_config_update_reload(CANOPEN_GPTMR,CANOPEN_GPTMR_CH,(capture+ value));
}


TIMEVAL getElapsedTime(void)
{
    uint32_t capture = 0;
    capture = CANOPEN_GPTMR->CHANNEL[CANOPEN_GPTMR_CH].CNT;	
    
    capture -= last_time_set;

    return capture;

}


//timer interrupt declear
void canopen_timer_isr(void)
{
    if (gptmr_check_status(CANOPEN_GPTMR, GPTMR_CH_RLD_STAT_MASK(CANOPEN_GPTMR_CH))) {

        gptmr_clear_status(CANOPEN_GPTMR, GPTMR_CH_RLD_STAT_MASK(CANOPEN_GPTMR_CH));
        
        //canopen timer handler
        last_time_set = CANOPEN_GPTMR->CHANNEL[CANOPEN_GPTMR_CH].CNT;	

        TimeDispatch();
  
    }
}
SDK_DECLARE_EXT_ISR_M(CANOPEN_GPTMR_IRQ, canopen_timer_isr);



void canopen_can_isr(void)
{
    MCAN_Type *base = CANOPEN_MCAN;
    Message msg;
    uint32_t flags = mcan_get_interrupt_flags(base);
    /* New message is available in RXFIFO0 */
    if ((flags & MCAN_INT_RXFIFO0_NEW_MSG) != 0) {

        mcan_read_rxfifo(base, 0, (mcan_rx_message_t *) &s_can_rx_buf);

        msg.cob_id = s_can_rx_buf.std_id;
        msg.rtr    = s_can_rx_buf.rtr;
        msg.len    = s_can_rx_buf.dlc;
        memcpy((uint8_t *)&msg.data,(uint8_t *)&s_can_rx_buf.data_8,s_can_rx_buf.dlc);

        canDispatch(&hpm_canopen_slave_Data,&msg);
    }
    /* New message is available in RXFIFO1 */
    if ((flags & MCAN_INT_RXFIFO1_NEW_MSG) != 0U) {
        mcan_read_rxfifo(base, 1, (mcan_rx_message_t *) &s_can_rx_buf);
        //has_new_rcv_msg = true;
        //rxfifo1_event_occurred = true;
    }
    /* New message is available in RXBUF */
    if ((flags & MCAN_INT_MSG_STORE_TO_RXBUF) != 0U) {
        //has_new_rcv_msg = true;
        /* NOTE: Below code is for demonstration purpose, the performance is not optimized
         *       Users should optimize the performance according to real use case.
         */
        for (uint32_t buf_index = 0; buf_index < MCAN_RXBUF_SIZE_CAN_DEFAULT; buf_index++) {
            if (mcan_is_rxbuf_data_available(base, buf_index)) {
                mcan_read_rxbuf(base, buf_index, (mcan_rx_message_t *) &s_can_rx_buf);
                mcan_clear_rxbuf_data_available_flag(base, buf_index);
            }
        }
    }
    ///* New TX Event occurred */
    //if ((flags & MCAN_INT_TX_EVT_FIFO_NEW_ENTRY) != 0) {
    //    mcan_read_tx_evt_fifo(CANOPEN_MCAN, (mcan_tx_event_fifo_elem_t *) &s_can_tx_evt);
    //    tx_event_occurred = true;
    //}
    ///* Transmit completed */
    //if ((flags & MCAN_EVENT_TRANSMIT) != 0U) {
    //    has_sent_out = true;
    //}
    ///* Error happened */
    //if ((flags & MCAN_EVENT_ERROR) != 0) {
    //    has_error = true;
    //}

    //if ((flags & MCAN_INT_TIMEOUT_OCCURRED) != 0) {
    //    timeout_event_occurred = true;
    //}
    mcan_clear_interrupt_flags(CANOPEN_MCAN, flags);
}
SDK_DECLARE_EXT_ISR_M(CANOPEN_MCAN_IRQ, canopen_can_isr);


uint8_t canSend(CAN_PORT notused, Message *TxMessage)
{
    (void)notused;
    hpm_stat_t status;
    //JUST for test
    mcan_tx_frame_t tx_buf;
    memset(&tx_buf, 0, sizeof(tx_buf));
    tx_buf.dlc = TxMessage->len;
    tx_buf.std_id = TxMessage->cob_id;
    memcpy(&tx_buf.data_8, (uint8_t *) &TxMessage->data, TxMessage->len);
    
    //need use nonblocking
    status = mcan_transmit_blocking(CANOPEN_MCAN, &tx_buf);
    if (status != status_success) {
        //printf("CAN sent message failed, error_code:%d\n", status);
        return 0;
    }
    //printf("Sent echo message back\n");
    return 1;
}


//static void canopen_timer_test_init(void);
void Canopen_init(void)
{
	//timer init
	canopen_timer_init();

	//caninit
	canopen_mcan_init();

	//canopen_timer_test_init();
}

static void canopen_mcan_init(void)
{

    uint32_t can_src_clk_freq = 0;
    //init pin
    canopen_mcanpin_init();
  
    //init clock
    /* Set the CAN0 peripheral clock to 80MHz */
    clock_add_to_group(CANOPEN_MCAN_CLOCK, 0);
    clock_set_source_divider(CANOPEN_MCAN_CLOCK, clk_src_pll1_clk0, 10);
    can_src_clk_freq = clock_get_frequency(CANOPEN_MCAN_CLOCK);

  
    MCAN_Type *base = CANOPEN_MCAN;
    mcan_config_t can_config;
    mcan_get_default_config(base, &can_config);
    can_config.baudrate = 1000000; /* 1Mbps */
    can_config.mode = mcan_mode_normal;
    
    hpm_stat_t status = mcan_init(base, &can_config, can_src_clk_freq);
    if (status != status_success) {
        printf("CAN initialization failed, error code: %d\n", status);
        return;
    }

    mcan_enable_interrupts(base, MCAN_EVENT_RECEIVE);
    intc_m_enable_irq_with_priority(CANOPEN_MCAN_IRQ, 2);
    
    //while (!has_new_rcv_msg) {
    //}
    //has_new_rcv_msg = false;
    //show_received_can_message((const mcan_rx_message_t *) &s_can_rx_buf);



}

static void canopen_mcanpin_init(void)
{
  //mcan4

	HPM_IOC->PAD[IOC_PAD_PZ00].FUNC_CTL = IOC_PZ00_FUNC_CTL_MCAN4_TXD;
	HPM_BIOC->PAD[IOC_PAD_PZ00].FUNC_CTL = BIOC_PZ00_FUNC_CTL_SOC_PZ_00;
	HPM_IOC->PAD[IOC_PAD_PZ01].FUNC_CTL = IOC_PZ01_FUNC_CTL_MCAN4_RXD;
	HPM_BIOC->PAD[IOC_PAD_PZ01].FUNC_CTL = BIOC_PZ01_FUNC_CTL_SOC_PZ_01;
	HPM_IOC->PAD[IOC_PAD_PZ02].FUNC_CTL = IOC_PZ02_FUNC_CTL_MCAN4_STBY;
	HPM_BIOC->PAD[IOC_PAD_PZ02].FUNC_CTL = BIOC_PZ02_FUNC_CTL_SOC_PZ_02;


    HPM_IOC->PAD[IOC_PAD_PB01].FUNC_CTL = IOC_PB01_FUNC_CTL_MCAN0_RXD;

    HPM_IOC->PAD[IOC_PAD_PB00].FUNC_CTL = IOC_PB00_FUNC_CTL_MCAN0_TXD;

    HPM_IOC->PAD[IOC_PAD_PB02].FUNC_CTL = IOC_PB02_FUNC_CTL_MCAN0_STBY;

	//测试，这里点一个LED灯代表收到SYNC的报文
    uint32_t pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1) | IOC_PAD_PAD_CTL_HYS_SET(1);
    HPM_IOC->PAD[IOC_PAD_PB24].FUNC_CTL = IOC_PB24_FUNC_CTL_GPIO_B_24;
    HPM_IOC->PAD[IOC_PAD_PB24].PAD_CTL = pad_ctl;

	gpio_set_pin_output_with_initial(HPM_GPIO0, GPIO_DO_GPIOB,24,1);

}

static void canopen_timer_init(void)
{
    
    gptmr_channel_config_t config;

    gptmr_channel_get_default_config(CANOPEN_GPTMR, &config);

    /* Configure the TIMER clock to 1MHz */
    clock_set_source_divider(CANOPEN_GPTMR_CLOCK, clk_src_osc24m, 24U);

    config.reload = TIMEVAL_MAX;
    gptmr_channel_config(CANOPEN_GPTMR, CANOPEN_GPTMR_CH, &config, false);
    gptmr_start_counter(CANOPEN_GPTMR, CANOPEN_GPTMR_CH);

    gptmr_enable_irq(CANOPEN_GPTMR, GPTMR_CH_RLD_IRQ_MASK(CANOPEN_GPTMR_CH));
    intc_m_enable_irq_with_priority(CANOPEN_GPTMR_IRQ, 2);

}



//接收到同步报文的处理，这里应该需要进行中断同步操作
//将原本代码中的函数实现修改成了虚函数，这里进行重新定义即可
//在sync.c的代码中。
extern volatile UNS32 cnt_value;
volatile int32_t reload_value = 0x30D3;
const int32_t pos_reload = 11539;
const int32_t pwm_reload = 12499;


// 定义参数
#define MAX_ARR_ADJUSTMENT  100     // 单次最大ARR调整量（±100计数）
#define SYNC_CYCLES_TARGET  8       // 理想SYNC周期内PWM周期数

static int32_t residual_error = 0;
volatile int32_t delta = 0;

#define ARR_MIN  11249  // 12499 - 1250
#define ARR_MAX  13749  // 12499 + 1250

int32_t clamp(int32_t value, int32_t min, int32_t max) {
    return (value < min) ? min : (value > max) ? max : value;
}


static bool first_flag = true;
static int32_t sync_delay = 0;
void _post_sync(CO_Data* d)
{


	//First
	//cnt_value = pwmv2_get_counter_value(HPM_PWM1,0);

	//delta = (int32_t)cnt_value - (int32_t)reload_value;

	//if(((delta < 400) && (delta > 0)) || ((delta > -400) && (delta < 0)))
	//	HPM_PWM1->CNT_GLBCFG |= PWMV2_CNT_GLBCFG_TIMER_RESET_SET((0x07));
	
	//Second
	//cnt_value = pwmv2_get_counter_value(HPM_PWM1,0);
	//delta = (int32_t)cnt_value - 6740 + residual_error;

	//// 计算ARR调整量（限制范围）
 //   int32_t arr_adjust = delta / SYNC_CYCLES_TARGET;
 //   arr_adjust = clamp(arr_adjust, -MAX_ARR_ADJUSTMENT, MAX_ARR_ADJUSTMENT);

	//int32_t new_reload = arr_adjust + pwm_reload;


	////if(cnt_value > 2400)
	//{
	//	pwmv2_shadow_register_unlock(HPM_PWM1);


	//	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(0), new_reload, 0, false);				//for reload
	//	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(1), 0, 0, false);                     //for start         first interrupt
	//	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(2), (new_reload >> 1), 0, false);			//for half reload   second interrupt 
	//	pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(3), (new_reload - 2400), 0, false);		//for reload *3 / 4	position interrupt	

	//	pwmv2_shadow_register_lock(HPM_PWM1);
	//}

	//// 更新残余误差
 //   residual_error = (delta - (arr_adjust * SYNC_CYCLES_TARGET)) % pwm_reload;
	
		//third
		if(first_flag)
		{
			//reset the counter all 
			HPM_PWM1->CNT_GLBCFG |= PWMV2_CNT_GLBCFG_TIMER_RESET_SET((0x07));
			sync_delay++;
			if(sync_delay > 5)
			{
				first_flag = false;
			}
		}
		else 
		{

			cnt_value = pwmv2_get_counter_value(HPM_PWM1,0);
			int32_t delta = cnt_value - pos_reload + 4800;
			

			//// 计算ARR调整量（限制范围）
		    int32_t arr_adjust = delta;
		    arr_adjust = clamp(arr_adjust, -MAX_ARR_ADJUSTMENT, MAX_ARR_ADJUSTMENT);
			int32_t new_reload = pwm_reload - arr_adjust;

			//if(cnt_value > 2400)
			{
				pwmv2_shadow_register_unlock(HPM_PWM1);


				pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(0), new_reload, 0, false);				//for reload
				//pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(1), 0, 0, false);                     //for start         first interrupt
				//pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(2), (new_reload >> 1), 0, false);			//for half reload   second interrupt 
				//pwmv2_set_shadow_val(HPM_PWM1, PWMV2_SHADOW_INDEX(3), (new_reload - 2400), 0, false);		//for reload *3 / 4	position interrupt	

				pwmv2_shadow_register_lock(HPM_PWM1);
			}

			residual_error = (delta - arr_adjust) % 12500;
		}



		gpio_toggle_pin(HPM_GPIO0, GPIO_DO_GPIOB, 24);
	
	




	(void)d;
}



//volatile int32_t max_range  = 0;
////timer interrupt declear
//void canopen_timer_test_isr(void)
//{
//    if (gptmr_check_status(CANOPEN_TEST_GPTMR, GPTMR_CH_RLD_STAT_MASK(CANOPEN_TEST_GPTMR_CH))) {

//        gptmr_clear_status(CANOPEN_TEST_GPTMR, GPTMR_CH_RLD_STAT_MASK(CANOPEN_TEST_GPTMR_CH));
        

//        //canopen timer handler

//		//First
//		//cnt_value = pwmv2_get_counter_value(HPM_PWM1,0);

//		//delta = (int32_t)cnt_value - (int32_t)reload_value;

//		//if(((delta < 400) && (delta > 0)) || ((delta > -400) && (delta < 0)))
//		//	HPM_PWM1->CNT_GLBCFG |= PWMV2_CNT_GLBCFG_TIMER_RESET_SET((0x07));


  
//    }
//}
//SDK_DECLARE_EXT_ISR_M(CANOPEN_TEST_GPTMR_IRQ, canopen_timer_test_isr);



//static void canopen_timer_test_init(void)
//{
    
//    gptmr_channel_config_t config;

//    gptmr_channel_get_default_config(CANOPEN_TEST_GPTMR, &config);

//    /* Configure the TIMER clock to 1MHz */
//    clock_set_source_divider(CANOPEN_TEST_GPTMR_CLOCK, clk_src_osc24m, 24U);

//    config.reload = 500;
//    gptmr_channel_config(CANOPEN_TEST_GPTMR, CANOPEN_TEST_GPTMR_CH, &config, false);
//    gptmr_start_counter(CANOPEN_TEST_GPTMR, CANOPEN_TEST_GPTMR_CH);

//    gptmr_enable_irq(CANOPEN_TEST_GPTMR, GPTMR_CH_RLD_IRQ_MASK(CANOPEN_TEST_GPTMR_CH));
//    intc_m_enable_irq_with_priority(CANOPEN_TEST_GPTMR_IRQ, 3);

//}
