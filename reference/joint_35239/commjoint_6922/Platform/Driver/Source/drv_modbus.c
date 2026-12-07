#include "drv_modbus.h"
#include "misc_config.h"
#include "hpm_gptmr_drv.h"
#include "hpm_uart_drv.h"
#include "hpm_clock_drv.h"
#include "inter_master.h"
/**
 * @brief   modbus slave
 */
modbus_slave_t g_modbus_slave;

/**
 * @brief   mapping for modubus
 */
 #define MAPPING_GET_INDEX(x)	(((x) >> 16) & 0xFFFF)
 #define MAPPING_GET_SUB(x)		(((x) >> 8 ) & 0x00FF)
 #define MAPPING_GET_BL(x)		(((x) >> 0 ) & 0x00FF)
 #define BITS2BYTES(b)          ((b + 7U) >> 3)

uint32_t reg_mapping[MODBUS_HOLDING_REGISTER_END_ADDR] = 
{
	0x20000110,		//address 0x00 额定电流[0.1A]
	0x20000210,		//address 0x01 最大电流[0.1A]

};

/**
 * @brief   Modbus baud rate and timeout times buffer
 * 
 @verbatim

    Baud rate	Bit rate	 Bit time	 Character time	  3.5 character times
    2400	    2400 bits/s	  417 us	      4.6 ms	      16 ms
    4800	    4800 bits/s	  208 us	      2.3 ms	      8.0 ms
    9600	    9600 bits/s	  104 us	      1.2 ms	      4.0 ms
    19200	   19200 bits/s    52 us	      573 us	      2.0 ms
    38400	   38400 bits/s	   26 us	      286 us	      1.75 ms(1.0 ms)
    115200	   115200 bit/s	  8.7 us	       95 us	      1.75 ms(0.33 ms)

 @endverbatim
 */
const modbus_bps_t modbus_baud_rate[] = 
{
	{2400,	16000}, 
	{4800,	 8000}, 
	{9600,	 4000},
	{19200,	 2000},
	{38400,	 1000},
	{115200, 330},
	{128000, 330},
	{230400, 330}, 
};

/**
 * @brief   modbus slave config 
 */
static modbus_slave_cfg_t _cfg = 
{
    .address = 0xdc,
    .bps.bps = 115200,
    .bps.timeout_us = 330,
    .coil_start = 0x00,
    .coil_limit = 0x00,
    .reg_start  = 0x00,
    .reg_limit  = MODBUS_HOLDING_REGISTER_END_ADDR,
};



static modbus_slave_user_data_t _user_data = 
{
	.p_mapping = reg_mapping,


};

static void timer_config(uint32_t timeout_us);
static modbus_expcode_t _mapping_write(uint32_t mapping,uint16_t data);
static modbus_expcode_t _mapping_read(uint32_t mapping,uint16_t *pdata);

//for timer
static void _clear_timer(void);
static void _stop_timer(void);
static void _start_timer(void);

//for RS485
static void _rs485_turn_send(void);
static void _rs485_turn_receive(void);
static void _rs485_sender(const uint8_t *p_buffer , uint16_t len ,bool *state);

//for modbus function code
static modbus_expcode_t _read_holding_reg(modbus_slave_t *m_slave,\
                                                uint16_t *const reg_list);/**< 0x03*/
static modbus_expcode_t _write_single_reg(modbus_slave_t *m_slave,\
                                                uint16_t *const reg_list);/**< 0x06*/
static modbus_expcode_t _write_multi_reg(modbus_slave_t *m_slave,\
                                                uint16_t *const reg_list);/**< 0x10*/



//timer interrupt declear
void modbus_slave_timer_isr(void)
{
    if (gptmr_check_status(RS485_GPTMR, GPTMR_CH_RLD_STAT_MASK(RS485_GPTMR_CH))) {

        gptmr_clear_status(RS485_GPTMR, GPTMR_CH_RLD_STAT_MASK(RS485_GPTMR_CH));
        
        //modbus timer handler
        modbus_slave_timer_handle(&g_modbus_slave);

    }
}
SDK_DECLARE_EXT_ISR_M(RS485_GPTMR_IRQ, modbus_slave_timer_isr);

void uart_isr(void)
{
    uint8_t irq_id = uart_get_irq_id(RS485_UART);
    uint8_t data;
    if (irq_id == uart_intr_id_rx_data_avail) {
        while (uart_check_status(RS485_UART, uart_stat_data_ready)) {
            data = uart_read_byte(RS485_UART);
            modbus_slave_receive(&g_modbus_slave,data);
        }

    }
}
SDK_DECLARE_EXT_ISR_M(RS485_UART_IRQ, uart_isr)


/**
 * @brief   modbus slave operation 
 */
static modbus_slave_ops_t _ops = 
{
    .fp_clear_timer = _clear_timer,
    .fp_stop_timer  = _stop_timer,
    .fp_start_timer = _start_timer,

    .fp_rs485_turn_receive = _rs485_turn_receive,
    .fp_rs485_turn_send    = _rs485_turn_send,
    .fp_rs485_sender       = _rs485_sender,

    .fp_read_holding_reg   = _read_holding_reg,
    .fp_write_single_reg   = _write_single_reg,
    .fp_write_multi_reg    = _write_multi_reg,
};




int16_t drv_modbus_init(void)
{

    //TODO:init rs485 timer
    uart_config_t config = {0};
    //init rs485 gpio
    //set as gpio
    HPM_IOC->PAD[RS485_TX_GPIO].FUNC_CTL = IOC_PC23_FUNC_CTL_UART5_TXD;
    HPM_IOC->PAD[RS485_RX_GPIO].FUNC_CTL = IOC_PC22_FUNC_CTL_UART5_RXD;
    HPM_IOC->PAD[RS485_DE_GPIO].FUNC_CTL = IOC_PC21_FUNC_CTL_GPIO_C_21;


    uint32_t pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(0);
    //HPM_IOC->PAD[RS485_TX_GPIO].PAD_CTL  = pad_ctl;
    //HPM_IOC->PAD[RS485_RX_GPIO].PAD_CTL  = pad_ctl;
    HPM_IOC->PAD[RS485_DE_GPIO].PAD_CTL  = pad_ctl;
    HPM_GPIO0->OE[GPIO_DO_GPIOC].VALUE |= 1 << 21;
     //set as recieve
    HPM_GPIO0->DO[GPIO_DO_GPIOC].CLEAR   = 1 << 21;
    
    //init uart
    uart_default_config(RS485_UART, &config);\
    //baud rate 115200
    config.baudrate        = _cfg.bps.bps;
    //stop 2bits
    config.num_of_stop_bits = stop_bits_2;
    //tx/rx fifo
    config.rx_fifo_level    = uart_rx_fifo_trg_not_empty;
    config.tx_fifo_level    = uart_tx_fifo_trg_not_full;
    //get the clock frequency

    /* Configure the UART clock to 24MHz */
    clock_set_source_divider(RS485_UART_CLK_NAME, clk_src_osc24m, 1U);
    clock_add_to_group(RS485_UART_CLK_NAME, 0);

    config.src_freq_in_hz   = clock_get_frequency(RS485_UART_CLK_NAME);
    
    //modify donot use fifo
    config.fifo_enable = 0;
    //config
    uart_init(RS485_UART, &config);

    uart_enable_irq(RS485_UART, uart_intr_rx_data_avail_or_timeout);
    intc_m_enable_irq_with_priority(RS485_UART_IRQ, 1);

    //init timer
    timer_config(_cfg.bps.timeout_us);


    //register modbus slave
    modbus_slave_init(&g_modbus_slave,&_ops,&_cfg,&_user_data);



	
	return SERVO_OK;

}



//for timer
static void _clear_timer(void)
{
  gptmr_channel_reset_count(RS485_GPTMR,RS485_GPTMR_CH);
}

static void _stop_timer(void)
{
  
  gptmr_stop_counter(RS485_GPTMR,RS485_GPTMR_CH);
  //gptmr_disable_irq(RS485_GPTMR, GPTMR_CH_RLD_IRQ_MASK(RS485_GPTMR_CH));

}

static void _start_timer(void)
{
  //gptmr_enable_irq(RS485_GPTMR, GPTMR_CH_RLD_IRQ_MASK(RS485_GPTMR_CH));
  gptmr_start_counter(RS485_GPTMR,RS485_GPTMR_CH);
}

//for RS485
static void _rs485_turn_send(void)
{
  HPM_GPIO0->DO[GPIO_DO_GPIOC].SET   = 1 << 21;
}

static void _rs485_turn_receive(void)
{
  HPM_GPIO0->DO[GPIO_DO_GPIOC].CLEAR   = 1 << 21;
}

static void _rs485_sender(const uint8_t *p_buffer , uint16_t len ,bool *state)
{

	//send
	uint32_t retry = 0;
	for (uint16_t i = 0; i < len; i++) 
	{

		uart_send_byte(RS485_UART, p_buffer[i]);
	}

	//waiting the last byte
	while (!(RS485_UART->LSR & UART_LSR_TEMT_MASK)) 
	{
		if (retry > RS485_UART_DRV_RETRY_COUNT) 
		{
			break;
		}
		retry++;
	}

	*state = 0;

}

//for modbus function code
static modbus_expcode_t _read_holding_reg(struct modbus_slave *m_slave,\
                                                uint16_t *const reg_list)
{
    modbus_expcode_t rtn = MODBUS_OK;
    modbus_slave_user_data_t *m_pdata = (modbus_slave_user_data_t *)m_slave->user_data;
  
    uint16_t count = ((m_slave->req_buffer[4] << 8) | m_slave->req_buffer[5]);
    uint16_t address = ((m_slave->req_buffer[2] << 8) | m_slave->req_buffer[3]);

	for(uint16_t i = 0;i < count;i++)
	{
		rtn = _mapping_read(m_pdata->p_mapping[address + i], &reg_list[i]);

		if(rtn != MODBUS_OK)
		{
			goto _exit;
		}
	}

_exit:
    return rtn;
}


static modbus_expcode_t _write_single_reg(struct modbus_slave *m_slave,\
                                                uint16_t *const reg_list)
{
    modbus_expcode_t rtn = MODBUS_OK;

    modbus_slave_user_data_t *m_pdata = (modbus_slave_user_data_t *)m_slave->user_data;

    uint16_t address  = ((m_slave->req_buffer[2] << 8) | m_slave->req_buffer[3]);
    uint16_t value    = ((m_slave->req_buffer[4] << 8) | m_slave->req_buffer[5]);

	rtn = _mapping_write(m_pdata->p_mapping[address], value);
	if(rtn != MODBUS_OK)
	{
		goto _exit;
	}

	rtn = _mapping_read(m_pdata->p_mapping[address], reg_list);

_exit:
    return rtn;
}


static modbus_expcode_t _write_multi_reg(struct modbus_slave *m_slave,\
                                                uint16_t *const reg_list)
{
    (void)reg_list;
	uint16_t value;
    modbus_expcode_t rtn = MODBUS_OK;

    modbus_slave_user_data_t *m_pdata = (modbus_slave_user_data_t *)m_slave->user_data;

    uint16_t count = ((m_slave->req_buffer[4] << 8) | m_slave->req_buffer[5]);
    uint16_t address = ((m_slave->req_buffer[2] << 8) | m_slave->req_buffer[3]);


	for(uint16_t i = 0;i < count;i++)
	{
		value = ((m_slave->req_buffer[7+ 2*i] << 8) | m_slave->req_buffer[8 + 2*i]);
		rtn = _mapping_write(m_pdata->p_mapping[address + i], value);
		if(rtn != MODBUS_OK)
		{
			goto _exit;
		}
	}

_exit:

    return rtn;
}




static void timer_config(uint32_t timeout_us)
{
    uint32_t gptmr_freq;
    gptmr_channel_config_t config;

	clock_add_to_group(RS485_GPTMR_CLOCK, 0);

    gptmr_channel_get_default_config(RS485_GPTMR, &config);

    gptmr_freq = clock_get_frequency(RS485_GPTMR_CLOCK);
    config.reload = gptmr_freq / 1000000 * timeout_us;
    gptmr_channel_config(RS485_GPTMR, RS485_GPTMR_CH, &config, false);
    //gptmr_start_counter(RS485_GPTMR, RS485_GPTMR_CH);

    gptmr_enable_irq(RS485_GPTMR, GPTMR_CH_RLD_IRQ_MASK(RS485_GPTMR_CH));
    intc_m_enable_irq_with_priority(RS485_GPTMR_IRQ, 1);


}

static modbus_expcode_t _mapping_write(uint32_t mapping,uint16_t data)
{
	int16_t rtn = SERVO_OK;
	modbus_expcode_t excode = MODBUS_OK;
	uint32_t index = MAPPING_GET_INDEX(mapping);
	uint8_t subindex = MAPPING_GET_SUB(mapping);
	uint8_t bitlen = MAPPING_GET_BL(mapping);
	
	switch (BITS2BYTES(bitlen)) 
	{
		case 1:
			rtn = inter_master_write_one_bytes(&ginter_master, index,subindex, data,0);
		break;

		case 2:
			rtn = inter_master_write_two_bytes(&ginter_master, index,subindex, data,0);
		break;

		case 4:
			rtn = inter_master_write_four_bytes(&ginter_master, index,subindex, data,0);
		break;

		default:
			rtn = SERVO_NG;
		break;
	
	}

	if(rtn != SERVO_OK)
	{
		excode = MODBUS_EXCEPTION_SLAVE_OR_SERVER_FAILURE;
	}
	
	return excode;
	
}


static modbus_expcode_t _mapping_read(uint32_t mapping,uint16_t *pdata)
{
	int16_t rtn = SERVO_OK;
	modbus_expcode_t excode = MODBUS_OK;
	uint32_t index   = MAPPING_GET_INDEX(mapping);
	uint8_t subindex = MAPPING_GET_SUB(mapping);
	uint8_t bitlen   = MAPPING_GET_BL(mapping);
	uint32_t m_data;
	
	switch (BITS2BYTES(bitlen)) 
	{
		case 1:
		case 2:
		case 4:
			rtn = inter_master_read_bytes(&ginter_master, index,subindex, &m_data,0);
			*pdata = m_data & 0xFFFF;

			break;
		default:
			rtn = SERVO_NG;
		break;
	
	}

	if(rtn != SERVO_OK)
	{
		excode = MODBUS_EXCEPTION_SLAVE_OR_SERVER_FAILURE;
	}
	
	return excode;
	
}
