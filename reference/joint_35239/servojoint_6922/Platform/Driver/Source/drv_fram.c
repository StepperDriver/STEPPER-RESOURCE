#include "drv_fram.h"
#include "hal_fram.h"
#include "misc_config.h"
#include "misc_basic.h"
#include "hpm_gpio_drv.h"
#include "hpm_l1c_drv.h"
static drv_fram_data_t _fram_drv_data[] = 
{
	{
		//spi configure
		.spi_base = HPM_SPI5,
		.spi_clock = 0,
		.spi_clock_name = clock_spi5,
		.cs_index = spi_cs_0,

		//gpio
		.gpio_base  = HPM_GPIO0,
		.gpio_index = GPIO_DO_GPIOD,
		.pin        = 11,
	},
};

static int16_t _fram_spi_wr(hal_fram_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
static int16_t _fram_cs(hal_fram_t *const me,bool level);
static uint64_t _get_time(hal_fram_t *const me);
static hal_fram_ops_t _ops = 
{
	
	.wr = _fram_spi_wr,
	.cs = _fram_cs,
	.get_time = _get_time,

};

static hal_fram_t _fram_dev[MISC_ARRAY_NUM(_fram_drv_data)];
static hal_fram_desc_t _fram_desc[MISC_ARRAY_NUM(_fram_drv_data)] = 
{
	{
		//65536 bytes
		.capacity   = 0x10000,
		.page_bytes = 0x80,
		.page_delay = 10,	//5ms
	},
};

static const char* _fram_name[MISC_ARRAY_NUM(_fram_drv_data)] =
{ 
	DEV_NAME_FRAM,

};

#define FREQ_1MHz (1000000UL)
uint64_t ticks_per_ms;

int16_t drv_fram_init(void)
{
	uint32_t pad_ctl;
	//configure struct
	spi_timing_config_t  timing_config  = {0};
	spi_format_config_t  format_config  = {0};

	//init the pin
	HPM_IOC->PAD[IOC_PAD_PD10].FUNC_CTL = IOC_PD10_FUNC_CTL_SPI5_SCLK | IOC_PAD_FUNC_CTL_LOOP_BACK_SET(1);;
	//HPM_IOC->PAD[IOC_PAD_PD11].FUNC_CTL = IOC_PD11_FUNC_CTL_SPI5_CS_0;
	HPM_IOC->PAD[IOC_PAD_PD12].FUNC_CTL = IOC_PD12_FUNC_CTL_SPI5_MISO;
	HPM_IOC->PAD[IOC_PAD_PD13].FUNC_CTL = IOC_PD13_FUNC_CTL_SPI5_MOSI;

	//set cs as gpio
	HPM_IOC->PAD[IOC_PAD_PD11].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0);
	pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);		
	HPM_IOC->PAD[IOC_PAD_PD11].PAD_CTL = pad_ctl;
	gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOD,11);
	gpio_write_pin(HPM_GPIO0,GPIO_DO_GPIOD,11,1);

	//for get time
	ticks_per_ms = (uint64_t)1000*(hpm_core_clock + FREQ_1MHz - 1U) / FREQ_1MHz;

	//spi
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(_fram_drv_data); i++) 
	{
		//init spi clock and get the clock frequency in Hz
		//spi clock
		clock_add_to_group(_fram_drv_data[i].spi_clock_name, 0);
		_fram_drv_data[i].spi_clock = clock_get_frequency(_fram_drv_data[i].spi_clock_name);

		//get spi master default timing config
		spi_master_get_default_timing_config(&timing_config);
		
		//the parameters are fixed,if the icmus are replaced
		timing_config.master_config.clk_src_freq_in_hz = _fram_drv_data[i].spi_clock;	//src clk

		//
		timing_config.master_config.sclk_freq_in_hz    = FRAM_SCLK_FREQ_MAX;			//slave max input frequency
		timing_config.master_config.cs2sclk            = spi_cs2sclk_half_sclk_4;		//50ns min sclk*(cs2clk+1)/2
		timing_config.master_config.csht               = spi_csht_half_sclk_16;			//500ns sclk*(csht+1)/2
		
		//set master timing configure
		spi_master_timing_init(_fram_drv_data[i].spi_base, &timing_config);
		
		//get master default format configure 
		spi_master_get_default_format_config(&format_config);

		format_config.master_config.addr_len_in_bytes = 2U;							//the address length in bytes
		format_config.common_config.data_len_in_bits  = 8U;							//data length in bits
		format_config.common_config.data_merge        = false;
		format_config.common_config.mosi_bidir        = false;
		format_config.common_config.lsb               = false;						//MSB		
	    format_config.common_config.mode = spi_master_mode;							//master mode ;run in mode 3
	    format_config.common_config.cpol = spi_sclk_high_idle;
	    format_config.common_config.cpha = spi_sclk_sampling_even_clk_edges;
		
		//set master format configure 
		spi_format_init(_fram_drv_data[i].spi_base, &format_config);

		//spi control config
		spi_master_get_default_control_config(&_fram_drv_data[i].spi_ctrl);
		_fram_drv_data[i].spi_ctrl.master_config.cmd_enable  = false;
		_fram_drv_data[i].spi_ctrl.master_config.addr_enable = false;
		_fram_drv_data[i].spi_ctrl.common_config.trans_mode  = spi_trans_write_read_together;
		_fram_drv_data[i].spi_ctrl.common_config.cs_index    = _fram_drv_data[i].cs_index;
		
		
		hal_fram_register(&_fram_dev[i],_fram_name[i],&_fram_desc[i],&_ops,&_fram_drv_data[i]);
		
	}

	return SERVO_OK;
}




static int16_t _fram_spi_wr(hal_fram_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen)
{
	hpm_stat_t stat;
	drv_fram_data_t *m_drv =  (drv_fram_data_t *)me->base.driver_data;

	
	if(NULL == rbuf)
	{
		//write
		m_drv->spi_ctrl.common_config.trans_mode = spi_trans_write_only;

	}
	else if (NULL == wbuf) 
	{
		//read
		m_drv->spi_ctrl.common_config.trans_mode = spi_trans_read_only;
	}
	else 
	{
		//read write
		m_drv->spi_ctrl.common_config.trans_mode = spi_trans_write_read_together;
	}
	//SPI transfer
	stat = spi_transfer(m_drv->spi_base,&m_drv->spi_ctrl,NULL,NULL,\
				(uint8_t *)wbuf,wlen,(uint8_t *)rbuf,rlen);

	if(stat != status_success)
	{
		return SERVO_NG;
	}
	else 
	{
		return SERVO_OK;
	}
}

static int16_t _fram_cs(hal_fram_t *const me,bool level)
{
	drv_fram_data_t *m_drv =  (drv_fram_data_t *)me->base.driver_data;
	
	if(level)
	{
		gpio_write_pin(m_drv->gpio_base,m_drv->gpio_index,m_drv->pin,1);
	}
	else 
	{
		gpio_write_pin(m_drv->gpio_base,m_drv->gpio_index,m_drv->pin,0);
	}

	return SERVO_OK;
}


static uint64_t _get_time(hal_fram_t *const me)
{
	(void)me;
	uint64_t time;

	time = hpm_csr_get_core_cycle()/ticks_per_ms;

	return time;
}