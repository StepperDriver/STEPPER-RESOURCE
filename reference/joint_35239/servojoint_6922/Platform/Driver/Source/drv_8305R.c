#include "drv_8350R.h"
#include "hal_predrive.h"
#include "misc_config.h"
#include "hpm_gpio_drv.h"

static drv_8305_data_t driver_data[] = 
{

	{
		//SPI
		.spi_base = HPM_SPI6,
		.spi_clock = 0,
		.spi_clock_name = clock_spi6,
		.cs_index = spi_cs_1,

        //cs
        .cs_gpio_index = GPIO_DO_GPIOD,
		.cs_pin        = 25,
		
		//Enable pin
		.gpio_base  = HPM_GPIO0,
		.ioc_index  = IOC_PAD_PC14,
		.gpio_index = GPIO_DO_GPIOC,
		.pin        = 14
	}

};

static int16_t _spi_cs(hal_predrive_t *const me,bool level);
static int16_t _enable(hal_predrive_t *const me,bool enable);
static int16_t _spi_wr(hal_predrive_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);

static hal_predrive_ops_t _ops = 
{
    .cs     = _spi_cs,
	.wr     = _spi_wr,
	.enable = _enable,
};

static hal_predrive_t predrv_dev[MISC_ARRAY_NUM(driver_data)];

static const char* predrv_dev_name[MISC_ARRAY_NUM(driver_data)] = 
{
	DEV_NAME_PRE_DRIVE,
};


int16_t drv_8350s_init(void)
{
	int16_t rtn = SERVO_OK;
	uint32_t pad_ctl;
	//configure struct
	spi_timing_config_t  timing_config  = {0};
	spi_format_config_t  format_config  = {0};
	
	//GPIO init
    HPM_IOC->PAD[IOC_PAD_PD26].FUNC_CTL = IOC_PD26_FUNC_CTL_SPI6_SCLK | IOC_PAD_FUNC_CTL_LOOP_BACK_MASK;
    HPM_IOC->PAD[IOC_PAD_PD25].FUNC_CTL = IOC_PD25_FUNC_CTL_SPI6_CS_1;
    HPM_IOC->PAD[IOC_PAD_PD28].FUNC_CTL = IOC_PD28_FUNC_CTL_SPI6_MISO;
    HPM_IOC->PAD[IOC_PAD_PD29].FUNC_CTL = IOC_PD29_FUNC_CTL_SPI6_MOSI;

	//set cs as gpio
	//HPM_IOC->PAD[IOC_PAD_PD25].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0);
	//pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);		
	//HPM_IOC->PAD[IOC_PAD_PD25].PAD_CTL = pad_ctl;
	//gpio_set_pin_output(HPM_GPIO0, GPIO_DO_GPIOD,25);
	//gpio_write_pin(HPM_GPIO0,GPIO_DO_GPIOD,25,1);

	for(uint16_t i = 0; i < MISC_ARRAY_NUM(driver_data);i++)
	{

		//spi clock enable
		clock_add_to_group(driver_data[i].spi_clock_name, 0);
		driver_data[i].spi_clock = clock_get_frequency(driver_data[i].spi_clock_name);

		//FIXME:the parameters are fixed,if the drv8350 are replaced
		timing_config.master_config.clk_src_freq_in_hz = driver_data[i].spi_clock;
		timing_config.master_config.sclk_freq_in_hz    = DRV8350_SCLK_FREQ_MAX;			//slave max input frequency
		timing_config.master_config.cs2sclk            = spi_cs2sclk_half_sclk_2;		//50ns min sclk*(cs2clk+1)/2
		timing_config.master_config.csht               = spi_csht_half_sclk_14;			//500ns sclk*(csht+1)/2
		
		//set master timing configure
		spi_master_timing_init(driver_data[i].spi_base, &timing_config);
		
		//fromat
		spi_master_get_default_format_config(&format_config);
		format_config.master_config.addr_len_in_bytes = 2U;							//the address length in bytes
		format_config.common_config.data_len_in_bits  = 8U;							//data length in bits
		format_config.common_config.data_merge        = false;
		format_config.common_config.mosi_bidir        = false;
		format_config.common_config.lsb               = false;						//MSB		
	    format_config.common_config.mode = spi_master_mode;							
	    format_config.common_config.cpol = spi_sclk_low_idle;
	    format_config.common_config.cpha = spi_sclk_sampling_even_clk_edges;
		//

		//set master format configure 
		spi_format_init(driver_data[i].spi_base, &format_config);

	    /* set SPI control config for master */
	    spi_master_get_default_control_config(&driver_data[i].control_config);
	    driver_data[i].control_config.master_config.cmd_enable = false;  /* cmd phase control for master */
	    driver_data[i].control_config.master_config.addr_enable = false; /* address phase control for master */
	    driver_data[i].control_config.common_config.trans_mode = spi_trans_write_read_together;
		driver_data[i].control_config.common_config.cs_index   = driver_data[i].cs_index;

		//gpio set for enable drv8350s
		//set pin as gpio output pull up
		HPM_IOC->PAD[driver_data[i].ioc_index].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0);
		uint32_t pad_ctl = IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1);		
		HPM_IOC->PAD[driver_data[i].ioc_index].PAD_CTL = pad_ctl;
		gpio_set_pin_output(driver_data[i].gpio_base, driver_data[i].gpio_index,driver_data[i].pin);
		gpio_write_pin(driver_data[i].gpio_base, driver_data[i].gpio_index,driver_data[i].pin,DRV8350_DISABLE_OUTPUT_LEVEL);


		//register
		hal_predrive_register(&predrv_dev[i], predrv_dev_name[i], &_ops, &driver_data[i]);
	}
	
	return rtn;
}

static int16_t _enable(hal_predrive_t *const me,bool enable)
{
	drv_8305_data_t *m_drv =  (drv_8305_data_t *)me->base.driver_data;

	if(enable)
	{
		gpio_write_pin(m_drv->gpio_base, m_drv->gpio_index,m_drv->pin,DRV8350_ENABLE_OUTPUT_LEVEL);	
	}
	else
	{
		gpio_write_pin(m_drv->gpio_base, m_drv->gpio_index,m_drv->pin,DRV8350_DISABLE_OUTPUT_LEVEL);
	}

	return SERVO_OK;
}


static int16_t _spi_wr(hal_predrive_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen)
{
	
	hpm_stat_t stat;
	drv_8305_data_t *m_drv =  (drv_8305_data_t *)me->base.driver_data;
	
	//SPI transfer
	stat = spi_transfer(m_drv->spi_base,&m_drv->control_config,NULL,NULL,\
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

static int16_t _spi_cs(hal_predrive_t *const me,bool level)
{
	//drv_8305_data_t *m_drv =  (drv_8305_data_t *)me->base.driver_data;
	
	//if(level)
	//{
	//	gpio_write_pin(m_drv->gpio_base,m_drv->cs_gpio_index,m_drv->cs_pin,1);
	//}
	//else 
	//{
	//	gpio_write_pin(m_drv->gpio_base,m_drv->cs_gpio_index,m_drv->cs_pin,0);
	//}

	return SERVO_OK;
}

