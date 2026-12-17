#include "drv_sflash.h"
#include "hal_sflash.h"
#include "misc_export.h"
#include "misc_log.h"
#include "hal_data.h"

//#include "qspi_flash.h"

#define FLASH_DEVICE_START_ADDRESS              (0x60000000)
#define FLASH_SIZE_PAGE                         (0x40U)

static drv_sflash_data_t sflash_driver_data[] = 
{
	{
		.ctrl = &spi_flash_ctrl,
        .cfg  = &spi_flash_cfg,
	},

};

static void _delay_100us(void);
static void _flash_enable_quad(xspi_qspi_instance_ctrl_t *m_ctrl);
static uint8_t _flash_standard_cmd(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t standard_cmd);
static uint8_t _flash_standard_cmd_read(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t standard_cmd,uint8_t rlen);
static fsp_err_t _flash_wait_write_end(xspi_qspi_instance_ctrl_t *m_ctrl);

static void _flash_chip_erase(xspi_qspi_instance_ctrl_t *m_ctrl);
static int16_t _flash_sector_erase(xspi_qspi_instance_ctrl_t *m_ctrl,uint32_t addr , uint8_t sectornum);
static int16_t _flash_buffer_read(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes);
static void _flash_buffer_write(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes);

static int16_t _spi_wr(hal_sflash_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
static int16_t _qspi_read(hal_sflash_t *const me,uint32_t addr,sflash_qspi_read_cmd_format_t *qread_format,uint8_t *rbuf,uint32_t rlen);


static hal_sflash_ops_t _ops = 
{
	.wr = _spi_wr,
	.delay = _delay_100us,
	.qspi_read = _qspi_read,

};

static hal_sflash_t dev_sflash[MISC_ARRAY_NUM(sflash_driver_data)];

static const char *sflash_name[MISC_ARRAY_NUM(sflash_driver_data)] = 
{
	DEV_NAME_SERIAL_FLASH,

};

static hal_flash_desc_t chip_desc[MISC_ARRAY_NUM(sflash_driver_data)] = 
{
	/*| capacity | write_mode | erase_gran | erase_gran_cmd |qspi read| read mode| overtime count|*/

	//0x1F = SFLASH_NORMAL_SPI_READ | SFLASH_DUAL_OUTPUT | SFLASH_DUAL_IO | SFLASH_QUAD_OUTPUT | SFLASH_QUAD_IO
	{4L*1024L*1024L, SFLASH_WM_PAGE_256B, 4096, SFLASH_CMD_SECTOR_ERASE_4KB,false,0x1F,2000000,FLASH_DEVICE_START_ADDRESS,0x40},	//max chip erase time is 200s 
	
};

int16_t drv_sflash_init(void)
{
	int16_t rtn = SERVO_OK;

	for (uint16_t i = 0; i < MISC_ARRAY_NUM(sflash_driver_data); i++) 
	{
		//Open the flash
		R_XSPI_QSPI_Open(sflash_driver_data[i].ctrl,sflash_driver_data[i].cfg);

		_flash_enable_quad(sflash_driver_data[i].ctrl);

		//register into device
		rtn = hal_sflash_register(&dev_sflash[i], sflash_name[i], &chip_desc[i], &_ops,&sflash_driver_data[i]);

	}

	return rtn;
}
MISC_INIT_DRIVER_EXPORT(drv_sflash_init);



//delay operation
static void _delay_100us(void)
{
	R_BSP_SoftwareDelay(100, BSP_DELAY_UNITS_MICROSECONDS);
}

//we can use nonblocking function

static int16_t _spi_wr(hal_sflash_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen)
{

	drv_sflash_data_t *m_drv = (drv_sflash_data_t *)me->base.driver_data;

	
	//get command
	switch (wbuf[0]) 
	{
		case SFLASH_CMD_WRITE_ENABLE:
			(void)R_XSPI_QSPI_SpiProtocolSet(m_drv->ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
			_flash_standard_cmd(m_drv->ctrl,SFLASH_CMD_WRITE_ENABLE);
			
		break;
		case SFLASH_CMD_WRITE_DISABLE:
			(void)R_XSPI_QSPI_SpiProtocolSet(m_drv->ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
			_flash_standard_cmd(m_drv->ctrl,SFLASH_CMD_WRITE_DISABLE);
		break;
		case SFLASH_CMD_READ_STATUS_REGISTER:
		{
			uint8_t flash_status;
			(void)R_XSPI_QSPI_SpiProtocolSet(m_drv->ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
			flash_status = _flash_standard_cmd_read(m_drv->ctrl,SFLASH_CMD_READ_STATUS_REGISTER,1);

			*rbuf = (flash_status & 0xFF);
		}
		break;
		case SFLASH_CMD_ERASE_CHIP:

			_flash_chip_erase(m_drv->ctrl);

		break;
		case SFLASH_CMD_SECTOR_ERASE_4KB://sector erase
		{
			uint32_t offset;
			offset = ((wbuf[1] << 16) | (wbuf[2] << 8)|( wbuf[3] << 0));

			_flash_sector_erase(m_drv->ctrl,offset,1);
		}
		break;
		case SFLASH_CMD_PAGE_PROGRAM:
		{
            wlen -= 4;
			uint32_t dst_addr = ((wbuf[1] << 16) | (wbuf[2] << 8)|( wbuf[3] << 0));
			_flash_buffer_write(m_drv->ctrl,(uint8_t *)&wbuf[4],dst_addr,wlen);

		}
		break;
		case SFLASH_CMD_READ_DATA:
		{
			uint32_t dst_addr = ((wbuf[1] << 16) | (wbuf[2] << 8)|( wbuf[3] << 0));

			_flash_buffer_read(m_drv->ctrl,rbuf,dst_addr,rlen);
		
		}
		break;
	
	}

	return SERVO_OK;
	
}

static int16_t _qspi_read(hal_sflash_t *const me,uint32_t addr,sflash_qspi_read_cmd_format_t *qread_format,uint8_t *rbuf,uint32_t rlen)
{
	(void)me;
	(void)addr;
	(void)qread_format;
	(void)rbuf;
	(void)rlen;


	return SERVO_OK;
}



static uint8_t _flash_standard_cmd_read(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t standard_cmd,uint8_t rlen)
{

    uint8_t m_status;
    
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = standard_cmd,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = rlen,
        .dummy_cycles   = 0U
    };
    
    (void)R_XSPI_QSPI_DirectTransfer(m_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
    
    m_status = qspi_direct_transfer.data;
    
    return m_status;

}
/**
* @brief  flash standard commond send
* @param  standard_cmd : spi flash standard commond
* @retval void
*/
static uint8_t _flash_standard_cmd(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t standard_cmd)
{
	uint8_t m_status;
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = standard_cmd,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 0U,
        .dummy_cycles   = 0U
    };

    //make RZ/T2M into 1s-1s-1s(standard spi)
    (void)R_XSPI_QSPI_SpiProtocolSet(m_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    (void)R_XSPI_QSPI_DirectTransfer(m_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
  
	m_status = qspi_direct_transfer.data;
    
    return m_status;
}


/**
* @brief  enable quad spi mode
* @param  void
* @retval none
*/
/* static function -------------------------------------------------------------*/
static void _flash_enable_quad(xspi_qspi_instance_ctrl_t *m_ctrl)
{
    /* For following settings, temporary set protocol 1S-1S-1S */
    R_XSPI_QSPI_SpiProtocolSet(m_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = SFLASH_CMD_WRITE_ENABLE,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 0U,
        .dummy_cycles   = 0U
    };
    
    
    //init into qspi mode
    /* Send the Write Enable (WREN) command to enable writing to the status register */
    (void)R_XSPI_QSPI_DirectTransfer(m_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    
    
    qspi_direct_transfer.command = SFLASH_CMD_READ_STATUS_REGISTER_2;
    qspi_direct_transfer.command_length = 0x01U;
    qspi_direct_transfer.data_length = 0x01U;
     (void)R_XSPI_QSPI_DirectTransfer(m_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    /* Send the Write Status Register (WRSR) command. Values for status register and configuration register are set in
     * the data field. In the status register, set QE to 1 and other bits to their default setting.
     */
    qspi_direct_transfer.command     = SFLASH_CMD_WRITE_STATUS_REGISTER_2;
    qspi_direct_transfer.data        =  0x02U;
    qspi_direct_transfer.data_length = 1U;
    (void)R_XSPI_QSPI_DirectTransfer(m_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    

    /* Wait for status register to update. */
    (void)_flash_wait_write_end(m_ctrl);
    
    
    /* Execute the Enable QPI (EQPI) command to enter QSPI mode. After entering QPI mode on the device, change the SPI
     * protocol to QPI mode on the MCU peripheral. */
    qspi_direct_transfer.command     = SFLASH_CMD_READ_STATUS_REGISTER_2;
    qspi_direct_transfer.data        = 0U;
    qspi_direct_transfer.data_length = 0U;
    (void)R_XSPI_QSPI_DirectTransfer(m_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
    
    
    (void) R_XSPI_QSPI_SpiProtocolSet(m_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
  
}

/**
* @brief  wait flash write finish
* @param  void
* @retval fsp_err_t
*/
static fsp_err_t _flash_wait_write_end(xspi_qspi_instance_ctrl_t *m_ctrl)
{

    spi_flash_status_t status = {.write_in_progress = true};
    int32_t time_out          = 120000;
    fsp_err_t err = FSP_SUCCESS;
    
    
    /* Wait for status register to update. */
    do
    {
        //delay 50us
        R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MICROSECONDS);
        /* Get status from QSPI flash device */
        err = R_XSPI_QSPI_StatusGet(m_ctrl, &status);
        
        if (FSP_SUCCESS != err)
        {
            //assert erro
            return err;
        }
        /* Decrement time out to avoid infinite loop in case of consistent failure */
        --time_out;
        if(time_out <= 0)
        {     
            //wait for 1 mins
            //flash operation is very very slowly,so sometimes we need more time
            //assert erro
            return FSP_ERR_TIMEOUT;
        }
        
    }while (true == status.write_in_progress);
    
    
    return err;
    
}

/**
* @brief  erase flash chpi
* @param  void
* @retval none
*/
static void _flash_chip_erase(xspi_qspi_instance_ctrl_t *m_ctrl)
{
    //commond format
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = SFLASH_CMD_ERASE_CHIP,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 0U,
        .dummy_cycles   = 0U
    };
    
    //make RZ/T2M into 1s-1s-1s(standard spi)
    (void)R_XSPI_QSPI_SpiProtocolSet(m_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    //enable write
    _flash_standard_cmd(m_ctrl,SFLASH_CMD_WRITE_ENABLE);
    
    //send erase commond
    (void)R_XSPI_QSPI_DirectTransfer(m_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    
    //wait erase finish
    //_flash_wait_write_end(m_ctrl);
}


/**
* @brief  erase flash block (4KB 32KB 64KB)
* @param  addr：rease address
          cmd: FLASH_CMD_SECTOR_ERASE_4KB 
               FLASH_CMD_BLOCK_ERASE_32KB 
               FLASH_CMD_BLOCK_ERASE_64KB
* @retval none
*/
static int16_t _flash_erase(xspi_qspi_instance_ctrl_t *m_ctrl,uint16_t erase_cmd,uint32_t addr)
{
    //commond format
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = erase_cmd,
        .address        = (addr & 0xffffff),
        .data           = 0U,
        .command_length = 1U,
        .address_length = 3U,
        .data_length    = 0U,
        .dummy_cycles   = 0U
    };
    
    //make RZ/T2M into 1s-1s-1s(standard spi)
    (void)R_XSPI_QSPI_SpiProtocolSet(m_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    //enable write
    _flash_standard_cmd(m_ctrl,SFLASH_CMD_WRITE_ENABLE);
    
    //send erase commond
    (void)R_XSPI_QSPI_DirectTransfer(m_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);

      
    //wait erase finish
    //_flash_wait_write_end(m_ctrl);
    
    return 0;
  
}

static int16_t _flash_sector_erase(xspi_qspi_instance_ctrl_t *m_ctrl,uint32_t addr , uint8_t sectornum)
{
    uint8_t i;
    uint32_t addrtemp;
    
    addrtemp = addr & 0xffffff;
    
    for(i = 0;i < sectornum ;i++)
    {
      
        if(0 != _flash_erase(m_ctrl,SFLASH_CMD_SECTOR_ERASE_4KB ,addrtemp))
        {
            return 1;
        }
        
        addrtemp += 0x1000U;
    }
  
  
    return 0;
}



static int16_t _flash_buffer_read(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
    uint8_t data;
    addr = addr & 0xffffff;
    uint8_t *dest = (uint8_t *)(FLASH_DEVICE_START_ADDRESS - 0x20000000 + addr);  //xSPI0_CS0 memory, 
    (void) R_XSPI_QSPI_SpiProtocolSet(m_ctrl, SPI_FLASH_PROTOCOL_1S_4S_4S);
   
    memcpy(pbuffer,dest,number_bytes);
    
     //dummy read ;fix GSQD and virtual read
    if((((uint32_t)dest) % 4 == 3) || (number_bytes % 4 == 3))
    {
        memcpy(&data,(dest + number_bytes),1);
    }
    
    return 0;
    
}




/**
* @brief  flash write ,handle the adress to call the function of R_XSPI_QSPI_Write
* @param  void
* @retval none
*/
static void _flash_write(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
    uint8_t * dest;
    (void) R_XSPI_QSPI_SpiProtocolSet(m_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    /*---------- Write Data via write API ----------*/
    dest = (uint8_t *)(FLASH_DEVICE_START_ADDRESS - 0x20000000 + addr);  //xSPI0_CS0 memory, non-cache area use.
    
    (void)R_XSPI_QSPI_Write(m_ctrl, pbuffer, dest, number_bytes);

}

/**
* @brief  flash write ,handle the adress to call the function of R_XSPI_QSPI_Write
* @param  void
* @retval none
*/
static void _flash_buffer_write(xspi_qspi_instance_ctrl_t *m_ctrl,uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
    uint8_t number_page = 0;
    uint8_t number_left = 0;
    uint8_t addr_mod = 0;
    uint8_t count = 0;
    uint8_t temp = 0;
    
    addr = addr & 0xffffff;
    
    //mod If addr is a multiple of FLASH_SIZE_PAGE, the resulting addr_mod value is 0
    addr_mod = addr % FLASH_SIZE_PAGE;
    
    //calculast how many bytes can aligne in the page address
    count = FLASH_SIZE_PAGE - addr_mod;
    
    //calculast how many pages to write
    number_page = number_bytes / FLASH_SIZE_PAGE;
    
    //calculate the number of bytes left
    number_left = number_bytes % FLASH_SIZE_PAGE;
    
    
    //addr_mod == 0 the address is aligned
    if(addr_mod == 0)
    {
        //number_bytes < flash_size_page
        if(number_page == 0)
        {
           //write
           _flash_write(m_ctrl,pbuffer,addr,number_bytes);
           
           //wait write finish
           _flash_wait_write_end(m_ctrl);
        }
        else
        {
            while(number_page--)
            {
                //write
                _flash_write(m_ctrl,pbuffer,addr,FLASH_SIZE_PAGE);
                   
                //wait write finish
                _flash_wait_write_end(m_ctrl);
                
                //update address
                addr += FLASH_SIZE_PAGE;
                
                //update buffer point
                pbuffer += FLASH_SIZE_PAGE;
                  
            }
            if(number_left != 0)
            {
                //write the left bytes
               _flash_write(m_ctrl,pbuffer,addr,number_left);
               
               //wait write finish
               _flash_wait_write_end(m_ctrl);
            }
        } 
    }
    else//address donot aligned page adress
    {
        //number_bytes < flash_size_page
        if(number_page == 0)
        {
            //one page can not write over
            if(number_left > count)
            {
                temp = number_left - count;
                //write this page
                _flash_write(m_ctrl,pbuffer,addr,count);
               
                //wait write finish
                _flash_wait_write_end(m_ctrl);
               
                //update address and buffer pointer
                addr += count;
                pbuffer += count;
               
                //write this page
                _flash_write(m_ctrl,pbuffer,addr,temp);
               
                //wait write finish
            	_flash_wait_write_end(m_ctrl);
               
            }
            else
            {
                //write this page
                _flash_write(m_ctrl,pbuffer,addr,number_bytes);
               
                //wait write finish
                _flash_wait_write_end(m_ctrl);
            }
            
        }
        else//number_bytes > flash_size_page
        {
            number_bytes -= count;
            number_page = number_bytes / FLASH_SIZE_PAGE;
            number_left = number_bytes % FLASH_SIZE_PAGE;
            
            //write this page
            _flash_write(m_ctrl,pbuffer,addr,count);
               
            //wait write finish
            _flash_wait_write_end(m_ctrl);
            
            //update addr buffe pointer
            addr += count;
            pbuffer += count;
            
            while(number_page--)
            {
                //write
                _flash_write(m_ctrl,pbuffer,addr,FLASH_SIZE_PAGE);
                   
                //wait write finish
                _flash_wait_write_end(m_ctrl);
                
                //update address
                addr += FLASH_SIZE_PAGE;
                
                //update buffer point
                pbuffer += FLASH_SIZE_PAGE;   
            }
            if(number_left != 0)
            {
                //write the left bytes
                _flash_write(m_ctrl,pbuffer,addr,number_left);
           
                //wait write finish
                _flash_wait_write_end(m_ctrl);
            }
        }   
    } 
}

