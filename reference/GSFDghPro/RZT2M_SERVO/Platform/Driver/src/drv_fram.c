#include "drv_fram.h"
#include "hal_fram.h"
#include "misc_config.h"
#include "misc_basic.h"

static drv_fram_data_t _fram_drv_data[] = 
{
	{
		//spi configure
		.ctrl = &g_spi3_ctrl,
		.cfg  = &g_spi3_cfg, 
	},
};

static uint8_t _readwrite_byte(hal_fram_t *const me,uint8_t data);

static int16_t _fram_spi_wr(hal_fram_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
static int16_t _fram_cs(hal_fram_t *const me,bool level);


static hal_fram_ops_t _ops = 
{
	
	.wr = _fram_spi_wr,
	.cs = _fram_cs,
	.get_time = NULL,

};

static hal_fram_t _fram_dev[MISC_ARRAY_NUM(_fram_drv_data)];
static hal_fram_desc_t _fram_desc[MISC_ARRAY_NUM(_fram_drv_data)] = 
{
	{
		//65536 bytes
		.capacity   = 0x20000,
		.page_bytes = 0,
		.page_delay = 0,	
	},
};

static const char* _fram_name[MISC_ARRAY_NUM(_fram_drv_data)] =
{ 
	DEV_NAME_FRAM,

};


int16_t drv_fram_init(void)
{

	//spi init
	for (uint16_t i = 0; i < MISC_ARRAY_NUM(_fram_drv_data); i++) 
	{
		//open spi
		R_SPI_Open(_fram_drv_data[i].ctrl,_fram_drv_data[i].cfg);

		uint32_t spcmd = _fram_drv_data[i].ctrl->p_regs->SPCMD[0];
		/* Configure 8-Bit Mode.  */
		spcmd &= ~R_SPI0_SPCMD_SPB_Msk;
		spcmd |= 0x7 << R_SPI0_SPCMD_SPB_Pos;
		
		_fram_drv_data[i].ctrl->p_regs->SPCMD[0] = spcmd;
		
			/* Clear the status register. */
		_fram_drv_data[i].ctrl->p_regs->SPSRC = (R_SPI0_SPSRC_SPDRFC_Msk) | (R_SPI0_SPSRC_OVRFC_Msk) | (R_SPI0_SPSRC_MODFC_Msk) |
								(R_SPI0_SPSRC_PERFC_Msk) | (R_SPI0_SPSRC_UDRFC_Msk);

		/* Clear the FIFO status */
		_fram_drv_data[i].ctrl->p_regs->SPFCR = R_SPI0_SPFCR_SPFRST_Msk;

		/* Disable the transmit end interrupt */
		_fram_drv_data[i].ctrl->p_regs->SPCR_b.CENDIE = 0;
		
		/* test disable all interrupt*/
		_fram_drv_data[i].ctrl->p_regs->SPCR_b.SPEIE = 0;
		_fram_drv_data[i].ctrl->p_regs->SPCR_b.SPRIE = 0;
		_fram_drv_data[i].ctrl->p_regs->SPCR_b.SPIIE = 0;
		_fram_drv_data[i].ctrl->p_regs->SPCR_b.SPDRES = 0;
		_fram_drv_data[i].ctrl->p_regs->SPCR_b.SPTIE = 0;
		
		/* Enable the SPI Transfer. */
		_fram_drv_data[i].ctrl->p_regs->SPCR_b.SPE = 1;
		
		_fram_drv_data[i].ctrl->p_regs->SPSRC = R_SPI0_SPSRC_SPTEFC_Msk;
		_fram_drv_data[i].ctrl->p_regs->SPSRC_b.SPDRFC = 1;
		
		hal_fram_register(&_fram_dev[i],_fram_name[i],&_fram_desc[i],&_ops,&_fram_drv_data[i]);
		
	}

	return SERVO_OK;
}




static int16_t _fram_spi_wr(hal_fram_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen)
{
	uint32_t i = 0;
	drv_fram_data_t *m_drv =  (drv_fram_data_t *)me->base.driver_data;

	
	if(NULL == rbuf)
	{
		//write
		for(i = 0;i < wlen;i++)
		{
			_readwrite_byte(me,wbuf[i]);

		}
	}
	else if (NULL == wbuf) 
	{
		//read
		for(i = 0;i < rlen;i++)
		{
			rbuf[i] = _readwrite_byte(me,0xFF);

		}
	}
	else 
	{
		//read write
		for(i = 0;i < wlen;i++)
		{
			rbuf[i] = _readwrite_byte(me,wbuf[i]);

		}

//		for(i = 0;i < rlen;i++)
//		{
//			 _readwrite_byte(me,0xFF);
//		}
	}
	
	return SERVO_OK;
}

static uint8_t _readwrite_byte(hal_fram_t *const me,uint8_t data)
{
    uint8_t tx_buffer;
    uint8_t rx_buffer;
    drv_fram_data_t *m_drv =  (drv_fram_data_t *)me->base.driver_data;

    tx_buffer = data;
    
    //I should put a timeout in the WHILE loop but I don't

    /* Enable the SPI Transfer. */
    while(m_drv->ctrl->p_regs->SPTFSR_b.TFDN != 4)
    {
      
    }
    
    m_drv->ctrl->p_regs->SPDR = tx_buffer;
    
    /* Clear transmit buffer empty flag */
    m_drv->ctrl->p_regs->SPSRC = R_SPI0_SPSRC_SPTEFC_Msk;

    
    while(m_drv->ctrl->p_regs->SPRFSR_b.RFDN == 0)
    {
        
    }
    rx_buffer = m_drv->ctrl->p_regs->SPDR & 0xff;
    
    if (1 == m_drv->ctrl->p_regs->SPSR_b.SPDRF)
    {
        m_drv->ctrl->p_regs->SPSRC_b.SPDRFC = 1;
    }

    /* Clear the receive buffer full flag */
    m_drv->ctrl->p_regs->SPSRC = R_SPI0_SPSRC_SPRFC_Msk;
    
//    m_drv->ctrl->p_regs->SPCR_b.SPE = 0;
    return rx_buffer;
}

static int16_t _fram_cs(hal_fram_t *const me,bool level)
{
	drv_fram_data_t *m_drv =  (drv_fram_data_t *)me->base.driver_data;
	
	if(level)
	{
		m_drv->ctrl->p_regs->SSLP_b.SSL0P = 1;
	}
	else 
	{
		m_drv->ctrl->p_regs->SSLP_b.SSL0P = 0;
	}

	return SERVO_OK;
}


