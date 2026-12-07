#include "hpm_gptmr_drv.h"
#include "board.h"
#include "inter_master.h"
#include "drv_canopen.h"
#include "GoogolJoint.h"
#include "hpm_gpio_drv.h"
#include "hal_interface.h"

static TIMEVAL last_time_set = 0;
static volatile mcan_rx_message_t s_can_rx_buf;
volatile bool has_sent_out = true;
volatile uint32_t time_out = 0;

//static drv_mcan_data_t canopen_driverdata = 
//{
//	.base = CANOPEN_MCAN,
//	.baudrate = 1000000,
//	.has_sent_out = true,
//	.last_time_set = 0,
//	.s_can_rx_buf = {0},

//};

drv_can_fifo_t gcan_rx_fifo = {0}; 


void fifo_push_from_isr(const Message *msg) 
{
    uint32_t next_head = (gcan_rx_fifo.head + 1) & FIFO_MASK;
    if (next_head == gcan_rx_fifo.tail) 
    {
        gcan_rx_fifo.drop_count++;
        return; 
    }
    gcan_rx_fifo.buffer[gcan_rx_fifo.head] = *msg;

    __asm volatile ("fence rw, rw" ::: "memory");
    gcan_rx_fifo.head = next_head;               
}


bool fifo_pop_in_main(Message *msg) 
{
    if (gcan_rx_fifo.head == gcan_rx_fifo.tail) 
    {
        return false;
    }
    *msg = gcan_rx_fifo.buffer[gcan_rx_fifo.tail]; 

    __asm volatile ("fence rw, rw" ::: "memory");
    gcan_rx_fifo.tail = (gcan_rx_fifo.tail + 1) & FIFO_MASK;
    return true;
}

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

        //canDispatch(&GoogolJoint_Data,&msg);
        fifo_push_from_isr(&msg);
    }
    /* New message is available in RXFIFO1 */
    if ((flags & MCAN_INT_RXFIFO1_NEW_MSG) != 0U) {
        mcan_read_rxfifo(base, 1, (mcan_rx_message_t *) &s_can_rx_buf);

        msg.cob_id = s_can_rx_buf.std_id;
        msg.rtr    = s_can_rx_buf.rtr;
        msg.len    = s_can_rx_buf.dlc;
        memcpy((uint8_t *)&msg.data,(uint8_t *)&s_can_rx_buf.data_8,s_can_rx_buf.dlc);

        //canDispatch(&GoogolJoint_Data,&msg);
        fifo_push_from_isr(&msg);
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

                msg.cob_id = s_can_rx_buf.std_id;
                msg.rtr    = s_can_rx_buf.rtr;
                msg.len    = s_can_rx_buf.dlc;
                memcpy((uint8_t *)&msg.data, (uint8_t *)&s_can_rx_buf.data_8, s_can_rx_buf.dlc);
                fifo_push_from_isr(&msg);
            }
        }
    }


    /* Transmit completed */
    if ((flags & MCAN_EVENT_TRANSMIT) != 0U) {
        has_sent_out = true;
    }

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
    //status = mcan_transmit_blocking(CANOPEN_MCAN, &tx_buf);
	
	status = mcan_transmit_via_txbuf_nonblocking(CANOPEN_MCAN, 0, &tx_buf);

    if (status != status_success) {
        return 0;
    }
	
	do 
	{

		board_delay_us(1);
		time_out++;

	}while (!has_sent_out && time_out <= CANOPEN_SEND_TIMEOUT);

	time_out = 0;
    has_sent_out = false;


    //printf("Sent echo message back\n");
    return 1;
}

static void canopen_mcanpin_init(void)
{

    HPM_IOC->PAD[IOC_PAD_PB01].FUNC_CTL = IOC_PB01_FUNC_CTL_MCAN0_RXD;

    HPM_IOC->PAD[IOC_PAD_PB00].FUNC_CTL = IOC_PB00_FUNC_CTL_MCAN0_TXD;

    HPM_IOC->PAD[IOC_PAD_PB02].FUNC_CTL = IOC_PB02_FUNC_CTL_MCAN0_STBY;

	//FIXME:pin for canopen sync 
	uint32_t pad_ctl;
	HPM_IOC->PAD[IOC_PAD_PB26].FUNC_CTL = IOC_PB26_FUNC_CTL_GPIO_B_26;

	pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);		
	HPM_IOC->PAD[IOC_PAD_PB26].PAD_CTL = pad_ctl;

	////gpio set as output
	gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOB,26);
	gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOB,26,0);
	
}


static void canopen_mcan_init(void)
{

    uint32_t can_src_clk_freq = 0;
    //init pin
    canopen_mcanpin_init();
  
    //init clock
    /* Set the CAN0 peripheral clock to 80MHz */
    //clock_add_to_group(CANOPEN_MCAN_CLOCK, 1);
    //clock_set_source_divider(CANOPEN_MCAN_CLOCK, clk_src_pll1_clk0, 10);
    //can_src_clk_freq = clock_get_frequency(CANOPEN_MCAN_CLOCK);

	can_src_clk_freq = board_init_can_clock(CANOPEN_MCAN);
    MCAN_Type *base = CANOPEN_MCAN;
    mcan_config_t can_config;
	mcan_deinit(base);
    mcan_get_default_config(base, &can_config);
    can_config.baudrate = 1000000; /* 1Mbps */
    can_config.mode = mcan_mode_normal;
    
    hpm_stat_t status = mcan_init(base, &can_config, can_src_clk_freq);
    if (status != status_success) {
        //printf("CAN initialization failed, error code: %d\n", status);
        return;
    }

    mcan_enable_interrupts(base, MCAN_EVENT_RECEIVE | MCAN_EVENT_TRANSMIT);
	mcan_enable_txbuf_transmission_interrupt(base, ~0UL);
    intc_m_enable_irq_with_priority(CANOPEN_MCAN_IRQ, 1);
    
}

static void canopen_timer_init(void)
{
    
    gptmr_channel_config_t config;

    gptmr_channel_get_default_config(CANOPEN_GPTMR, &config);



    /* Configure the TIMER clock to 24MHz */
	clock_add_to_group(clock_gptmr4, 1);
    clock_set_source_divider(CANOPEN_GPTMR_CLOCK, clk_src_osc24m, 1U);

    config.reload = TIMEVAL_MAX;
    gptmr_channel_config(CANOPEN_GPTMR, CANOPEN_GPTMR_CH, &config, false);
    gptmr_start_counter(CANOPEN_GPTMR, CANOPEN_GPTMR_CH);

    gptmr_enable_irq(CANOPEN_GPTMR, GPTMR_CH_RLD_IRQ_MASK(CANOPEN_GPTMR_CH));
    intc_m_enable_irq_with_priority(CANOPEN_GPTMR_IRQ, 2);

}

int16_t drv_canopen_init(void)
{
	int16_t rtn = SERVO_OK;
	//uint32_t data = 0;

	//timer init
	canopen_timer_init();

	//caninit
	canopen_mcan_init();

	return rtn;

}

//接收到同步报文进行同步处理
void _post_sync(CO_Data* d)
{
	(void)d;


	//output sync 
	gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOB,26,1);
	for(uint16_t i = 0;i < 5;i++)
	{
		i++;
	}
	gpio_write_pin(HPM_GPIO0, GPIO_DO_GPIOB,26,0);

}

//主站掉线处理
void _heartbeatError(CO_Data* d, UNS8 heartbeatID)
{
	//(void)d;
	(void)heartbeatID;
	
	//总线设置为停止
	setState(&GoogolJoint_Data, Stopped);

	//通知伺服总线异常
	hal_core_notice_fault(gdev_group.p_core);

	//发送主机掉线 紧急报文
	uint8_t data[5] = {0};
	data[0] = 0x1;
	sendEMCY(d, 0x8130,0x11, data);
	
}