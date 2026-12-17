#include "qspi_flash.h"
#include "misc_basic.h"



/* public function ------------------------------------------------------*/

void qspi_flash_init(void);
int16_t qspi_flash_chip_erase(void);
void qspi_flash_standard_cmd(uint8_t standard_cmd);
int16_t qspi_flash_erase(uint16_t erase_cmd,uint32_t addr);
int16_t qspi_flash_sector_erase(uint32_t addr , uint8_t sectornum);
int16_t qspi_flash_buffer_read(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes);
int16_t qspi_flash_buffer_write(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes);


uint32_t qspi_flash_read_jedec_id(void);
fsp_err_t qspi_flash_wait_write_end(void);
uint8_t qspi_flash_status_read(uint16_t cmd);
/* static function ------------------------------------------------------*/

misc_used static void qspi_flash_enable_quad(void);
misc_used static void qspi_flash_disable_quad(void);
misc_used static void qspi_flash_write(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes);


/**
* @brief  init flash (enable quad mode)
* @param  void
* @retval none
*/
void qspi_flash_init(void)
{
 
    //init qspi
    qspi_init();
    
    qspi_flash_enable_quad();
    //qspi_flash_disable_quad();

    
}



/**
* @brief  read flash jedec id
* @param  jedec id
* @retval none
*/
uint32_t qspi_flash_read_jedec_id(void)
{
    uint8_t data[3];
    uint32_t jedec_id;
    
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = FLASH_CMD_JEDEC_ID,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 3U,
        .dummy_cycles   = 0U
    };
    
    //quad read
    (void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
    
    data[0] = (qspi_direct_transfer.data >> 16) & 0xff;
    data[1] = (qspi_direct_transfer.data >> 8) & 0xff;
    data[2] = (qspi_direct_transfer.data );
    
    jedec_id = ((data[2] << 16) | (data[1] << 8) | (data[0]));
    
    return jedec_id;
    
}

uint8_t qspi_flash_status_read(uint16_t cmd)
{
    uint8_t m_status;
    
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = cmd,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 1U,
        .dummy_cycles   = 0U
    };
    
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
    
    m_status = qspi_direct_transfer.data;
    
    return m_status;
}


/**
* @brief  wait flash write finish
* @param  void
* @retval fsp_err_t
*/
fsp_err_t qspi_flash_wait_write_end(void)
{

    spi_flash_status_t status = {.write_in_progress = true};
    int32_t time_out          = 120000;
    fsp_err_t err = FSP_SUCCESS;
    
    
    /* Wait for status register to update. */
    do
    {
        //delay 50us
        R_BSP_SoftwareDelay(50, BSP_DELAY_UNITS_MICROSECONDS);
        /* Get status from QSPI flash device */
        err = R_XSPI_QSPI_StatusGet(&spi_flash_ctrl, &status);
        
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
* @brief  flash standard commond send
* @param  standard_cmd : spi flash standard commond
* @retval void
*/
void qspi_flash_standard_cmd(uint8_t standard_cmd)
{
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
    (void)R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
  
}



/**
* @brief  erase flash chpi
* @param  void
* @retval none
*/
int16_t qspi_flash_chip_erase(void)
{
    //commond format
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = FLASH_CMD_CHIP_ERASE,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 0U,
        .dummy_cycles   = 0U
    };
    
    //make RZ/T2M into 1s-1s-1s(standard spi)
    (void)R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    //enable write
    qspi_flash_standard_cmd(FLASH_CMD_WRITE_ENABLE);
    
    //send erase commond
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    
    //wait erase finish
    return qspi_flash_wait_write_end();
}

/**
* @brief  erase flash block (4KB 32KB 64KB)
* @param  addr：rease address
          cmd: FLASH_CMD_SECTOR_ERASE_4KB 
               FLASH_CMD_BLOCK_ERASE_32KB 
               FLASH_CMD_BLOCK_ERASE_64KB
* @retval none
*/
int16_t qspi_flash_erase(uint16_t erase_cmd,uint32_t addr)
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
    (void)R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    //enable write
    qspi_flash_standard_cmd(FLASH_CMD_WRITE_ENABLE);
    
    //send erase commond
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl,&qspi_direct_transfer,SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);

      
    //wait erase finish
    return qspi_flash_wait_write_end();
  
}

int16_t qspi_flash_sector_erase(uint32_t addr , uint8_t sectornum)
{
    uint8_t i;
    uint32_t addrtemp;
    
    addrtemp = addr & 0xffffff;
    
    for(i = 0;i < sectornum ;i++)
    {
      
        if(0 != qspi_flash_erase(FLASH_CMD_SECTOR_ERASE_4KB ,addrtemp))
        {
            return 1;
        }
        
        addrtemp += 0x1000U;
    }
  
  
    return 0;
}


/**
* @brief  write buffer into flash ;;;;; must erase the sector before write
* @param  pbuffer : data buffer pointer addr:the address to write number_byte :the number of buffer
* @retval none
*/

#if 1
int16_t qspi_flash_buffer_write(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
    uint8_t number_page = 0;
    uint8_t number_left = 0;
    uint8_t addr_mod = 0;
    uint8_t count = 0;
    uint8_t temp = 0;
    int16_t rtn = 0;
    
    addr = addr & 0xffffff;
    
    //mod If addr is a multiple of FLASH_SIZE_PAGE, the resulting addr_mod value is 0
    addr_mod = addr % FLASH_SIZE_PAGE;
    
    //calculast how many bytes can aligne in the page address
    count = FLASH_SIZE_PAGE - addr_mod;
    
    //calculast how many pages to write
    number_page = number_bytes / FLASH_SIZE_PAGE;
    
    //calculate the number of bytes left
    number_left = number_bytes % FLASH_SIZE_PAGE;
    
    ////enable write
    //qspi_flash_standard_cmd(FLASH_CMD_WRITE_ENABLE);
    
    //addr_mod == 0 the address is aligned
    if(addr_mod == 0)
    {
        //number_bytes < flash_size_page
        if(number_page == 0)
        {
           //write
           qspi_flash_write(pbuffer,addr,number_bytes);
           
           //wait write finish
           rtn = qspi_flash_wait_write_end();
           if(rtn)
           {
               goto exit;
           }
        }
        else
        {
            while(number_page--)
            {
                //write
                qspi_flash_write(pbuffer,addr,FLASH_SIZE_PAGE);
                   
                //wait write finish
                rtn = qspi_flash_wait_write_end();
                
                //update address
                addr += FLASH_SIZE_PAGE;
                
                //update buffer point
                pbuffer += FLASH_SIZE_PAGE;
                if(rtn)
                {
                    goto exit;
                }
            }
            if(number_left != 0)
            {
                //write the left bytes
               qspi_flash_write(pbuffer,addr,number_left);
               
               //wait write finish
               rtn = qspi_flash_wait_write_end();
                if(rtn)
                {
                    goto exit;
                }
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
                qspi_flash_write(pbuffer,addr,count);
               
                //wait write finish
                rtn = qspi_flash_wait_write_end();
                if(rtn)
                {
                    goto exit;
                }
                //update address and buffer pointer
                addr += count;
                pbuffer += count;
               
                //write this page
                qspi_flash_write(pbuffer,addr,temp);
               
                //wait write finish
                rtn =  qspi_flash_wait_write_end();
                if(rtn)
                {
                    goto exit;
                }
            }
            else
            {
                //write this page
                qspi_flash_write(pbuffer,addr,number_bytes);
               
                //wait write finish
                rtn = qspi_flash_wait_write_end();
                if(rtn)
                {
                    goto exit;
                }
            }
            
        }
        else//number_bytes > flash_size_page
        {
            number_bytes -= count;
            number_page = number_bytes / FLASH_SIZE_PAGE;
            number_left = number_bytes % FLASH_SIZE_PAGE;
            
            //write this page
            qspi_flash_write(pbuffer,addr,count);
               
            //wait write finish
            rtn = qspi_flash_wait_write_end();
            if(rtn)
            {
                goto exit;
            }
            
            //update addr buffe pointer
            addr += count;
            pbuffer += count;
            
            while(number_page--)
            {
                //write
                qspi_flash_write(pbuffer,addr,FLASH_SIZE_PAGE);
                   
                //wait write finish
                rtn = qspi_flash_wait_write_end();
                if(rtn)
                {
                    goto exit;
                }
                
                //update address
                addr += FLASH_SIZE_PAGE;
                
                //update buffer point
                pbuffer += FLASH_SIZE_PAGE;   
            }
            if(number_left != 0)
            {
                //write the left bytes
                qspi_flash_write(pbuffer,addr,number_left);
           
                //wait write finish
                rtn = qspi_flash_wait_write_end();
                if(rtn)
                {
                    goto exit;
                }
            }
        }   
    } 
        return 0;

exit:
    return rtn;
}

#endif

#if 0
int16_t qspi_flash_buffer_write(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
    uint8_t * dest;
    addr = addr & 0xffffff;
    
    uint16_t num_page = number_bytes / FLASH_SIZE_PAGE;
    uint16_t num_left = number_bytes % FLASH_SIZE_PAGE;
    
    uint16_t num_four = num_left / 4;
    uint16_t num_one  = num_left % 4;
    
    ////enable write
    (void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    qspi_flash_standard_cmd(FLASH_CMD_WRITE_ENABLE);
    if(num_page != 0)
    {
      
        for(uint16_t i = 0; i < num_page; i++)
        {
            dest = (uint8_t *)(FLASH_DEVICE_START_ADDRESS - 0x20000000 + addr);  //xSPI0_CS0 memory, non-cache area use.
            (void)R_XSPI_QSPI_Write(&spi_flash_ctrl, pbuffer, dest, FLASH_SIZE_PAGE);
            
            qspi_flash_wait_write_end();
            
            addr += FLASH_SIZE_PAGE;
            pbuffer += FLASH_SIZE_PAGE;
            
        }
        
    }
    
    if(num_four != 0)
    {
      
        for(uint16_t i = 0; i < num_four; i++)
        {
            dest = (uint8_t *)(FLASH_DEVICE_START_ADDRESS - 0x20000000 + addr);  //xSPI0_CS0 memory, non-cache area use.
            (void)R_XSPI_QSPI_Write(&spi_flash_ctrl, pbuffer, dest, 4);
            
            qspi_flash_wait_write_end();
            
            addr += 4;
            pbuffer += 4;
            
        } 
      
    }

    
    if(num_one != 0)
    {

        //test
        for(uint16_t i = 0; i < num_one ;i++)
        {
            
            spi_flash_direct_transfer_t qspi_test_direct_transfer_write =
            {
                .command        = FLASH_CMD_PAGE_PROGRAM,
                .address        = addr,
                .data           = *(pbuffer + i),
                .command_length = 1U,
                .address_length = 3U,
                .data_length    = 1U,
                .dummy_cycles   = 0U
            };
            
            qspi_flash_standard_cmd(FLASH_CMD_WRITE_ENABLE);
            
            R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_test_direct_transfer_write, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);

            qspi_flash_wait_write_end();
            
            addr += 1;

        }
    }

    return 0;
}
#endif


/**
* @brief  read buffer from flash
* @param  pbuffer : data buffer pointer addr:the address to read number_byte :the number of data to read
* @retval none
*/
#if 0
int16_t qspi_flash_buffer_read(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
  
    uint32_t i ;
    addr = addr & 0xffffff;
    volatile uint8_t *dest = (uint8_t *)(FLASH_DEVICE_START_ADDRESS - 0x20000000 + addr);  //xSPI0_CS0 memory, non-cache area use.
    
    //the number of read must aligned to 4 bytes
    //and then the left bytes can read one byte by one byte
    uint16_t number_word = number_bytes / FLASH_WORD_ACCESS_SIZE;
    uint16_t number_left = number_bytes % FLASH_WORD_ACCESS_SIZE;
    uint16_t number_half = number_left / FLASH_HALF_WORD_ACCESS_SIZE;
    uint16_t number_byte = number_left % FLASH_HALF_WORD_ACCESS_SIZE;

    
    //quad read
    (void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_4S_4S);

    /* Word access */
    if(number_word != 0)
    {
        uint32_t * p_word_aligned_dest = (uint32_t *) dest;
        uint32_t * p_word_aligned_src  = (uint32_t *) pbuffer;
        for (i = 0; i < number_word; i++)
        {
            *p_word_aligned_src = *p_word_aligned_dest;
            p_word_aligned_dest++;
            p_word_aligned_src++;
        }
    }
    
    dest = dest + number_word * FLASH_WORD_ACCESS_SIZE;
    pbuffer = pbuffer + number_word * FLASH_WORD_ACCESS_SIZE;
    
    if(number_half != 0)
    {
        uint16_t * p_word_half_dest = (uint16_t *) dest;
        uint16_t * p_word_half_src  = (uint16_t *) pbuffer;
        for (i = 0; i < number_half; i++)
        {
            *p_word_half_src = *p_word_half_dest;
             p_word_half_dest++;
             p_word_half_src++;
        }
      
    }
    
    dest = dest + number_half * FLASH_HALF_WORD_ACCESS_SIZE - 0x40000000;
    pbuffer = pbuffer + number_half * FLASH_HALF_WORD_ACCESS_SIZE;
    /* Byte access */
    if(number_byte != 0)
    {
        uint8_t * p_byte_dest = (uint8_t *) dest;
        uint8_t * p_byte_src  = (uint8_t *) pbuffer;
        for (i = 0; i < number_byte; i++)
        {
          (void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
          
            spi_flash_direct_transfer_t qspi_test_direct_transfer_read =
            {
                .command        = 0x03U,  /* 4READ instruction */
                .address        = (uint32_t)p_byte_dest,
                .data           = 0U,
                .command_length = 1U,
                .address_length = 3U,
                .data_length    = 1U,
                 /* 4READ instruction needs (2+4) dummy cycles */
                .dummy_cycles   = 0U
            };
            
            R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_test_direct_transfer_read, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
            R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_test_direct_transfer_read, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
            
            *p_byte_src = qspi_test_direct_transfer_read.data;
        }
   
    }

      return 0;
}

#endif

#if 1

int16_t qspi_flash_buffer_read(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
  
    uint8_t data;
//    uint32_t i ;
    addr = addr & 0xffffff;
    uint8_t *dest = (uint8_t *)(FLASH_DEVICE_START_ADDRESS - 0x20000000 + addr);  //xSPI0_CS0 memory, non-cache area use.
    
    //the number of read must aligned to 4 bytes
    //and then the left bytes can read one byte by one byte
//    uint16_t number_word = number_bytes / FLASH_WORD_ACCESS_SIZE;
//    uint16_t number_left = number_bytes % FLASH_WORD_ACCESS_SIZE;
//    
    //quad read
    (void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_4S_4S);
   
//    /* Word access */
//    if(number_word != 0)
//    {
//        uint32_t * p_word_aligned_dest = (uint32_t *) dest;
//        uint32_t * p_word_aligned_src  = (uint32_t *) pbuffer;
//        for (i = 0; i < number_word; i++)
//        {
//            *p_word_aligned_src = *p_word_aligned_dest;
//            p_word_aligned_dest++;
//            p_word_aligned_src++;
//        }
//    }
//    
//    /* Byte access */
//    if(number_left != 0)
//    {
//        for (i = 0; i < number_left; i++)
//        {
//            pbuffer[(number_word * FLASH_WORD_ACCESS_SIZE + i)] = *(dest + i + number_word * FLASH_WORD_ACCESS_SIZE);
//        }
//    }
    
    memcpy(pbuffer,dest,number_bytes);

    //dummy read
    if(number_bytes % 4 == 3)
    {
        memcpy(&data,(dest + number_bytes),1);
    }
    //(void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
 
    return 0;
    
}

#endif

/**
* @brief  flash write ,handle the adress to call the function of R_XSPI_QSPI_Write
* @param  void
* @retval none
*/
static void qspi_flash_write(uint8_t *pbuffer,uint32_t addr,uint16_t number_bytes)
{
    uint8_t * dest;
    (void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    /*---------- Write Data via write API ----------*/
    dest = (uint8_t *)(FLASH_DEVICE_START_ADDRESS - 0x20000000 + addr);  //xSPI0_CS0 memory, non-cache area use.
    
    (void)R_XSPI_QSPI_Write(&spi_flash_ctrl, pbuffer, dest, number_bytes);

    
}


/**
* @brief  enable quad spi mode
* @param  void
* @retval none
*/
/* static function -------------------------------------------------------------*/
static void qspi_flash_enable_quad(void)
{
    /* For following settings, temporary set protocol 1S-1S-1S */
    R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = FLASH_CMD_WRITE_ENABLE,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 0U,
        .dummy_cycles   = 0U
    };
    
    
    //init into qspi mode
    /* Send the Write Enable (WREN) command to enable writing to the status register */
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    
    
    qspi_direct_transfer.command = FLASH_CMD_READ_STATUS_REGISTER_2;
    qspi_direct_transfer.command_length = 0x01U;
    qspi_direct_transfer.data_length = 0x01U;
     (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    /* Send the Write Status Register (WRSR) command. Values for status register and configuration register are set in
     * the data field. In the status register, set QE to 1 and other bits to their default setting.
     */
    qspi_direct_transfer.command     = FLASH_CMD_WRITE_STATUS_REGISTER_2;
    qspi_direct_transfer.data        =  0x02U;
    qspi_direct_transfer.data_length = 1U;
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    

    /* Wait for status register to update. */
    (void)qspi_flash_wait_write_end();
    
    
    /* Execute the Enable QPI (EQPI) command to enter QSPI mode. After entering QPI mode on the device, change the SPI
     * protocol to QPI mode on the MCU peripheral. */
    qspi_direct_transfer.command     = FLASH_CMD_READ_STATUS_REGISTER_2;
    qspi_direct_transfer.data        = 0U;
    qspi_direct_transfer.data_length = 0U;
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
    
    
    (void) R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
  
}


/**
* @brief  disable quad spi mode
* @param  void
* @retval none
*/
static void qspi_flash_disable_quad(void)
{
  
    spi_flash_direct_transfer_t qspi_direct_transfer =
    {
        .command        = FLASH_CMD_ENABLE_RESET,
        .address        = 0U,
        .data           = 0U,
        .command_length = 1U,
        .address_length = 0U,
        .data_length    = 0U,
        .dummy_cycles   = 0U
    };
    
    //make RZ/T2M into 1s-1s-1s(standard spi)
    (void)R_XSPI_QSPI_SpiProtocolSet(&spi_flash_ctrl, SPI_FLASH_PROTOCOL_1S_1S_1S);
    
    //wait the flash is not busy
    qspi_flash_wait_write_end();
    
    //enable reset 
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    
    //reset device
    qspi_direct_transfer.command = FLASH_CMD_RESET_DEVICE;
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    
    //we need delay more than 30us
    R_BSP_SoftwareDelay(50,BSP_DELAY_UNITS_MICROSECONDS);
    
    //enable write no-volatile register
    qspi_flash_standard_cmd(FLASH_CMD_VOLATILE_ENABLE);
    
    //disable quad spi but now the software cannot set QE as 0
    //不知道为什么现在关不掉QE位不能清零
    qspi_direct_transfer.command = FLASH_CMD_WRITE_STATUS_REGISTER_2;
    qspi_direct_transfer.data = 0x00U;
    qspi_direct_transfer.data_length = 1;
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
    
    //wait the flash is not busy
    qspi_flash_wait_write_end();
    
    //read status1
    qspi_direct_transfer.command = FLASH_CMD_READ_STATUS_REGISTER_1;
    qspi_direct_transfer.data_length = 1;
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
    
    //read status2
    qspi_direct_transfer.command = FLASH_CMD_READ_STATUS_REGISTER_2;
    qspi_direct_transfer.data_length = 1;
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
    
    //read status3
    qspi_direct_transfer.command = FLASH_CMD_READ_STATUS_REGISTER_3;
    qspi_direct_transfer.data_length = 1;
    (void)R_XSPI_QSPI_DirectTransfer(&spi_flash_ctrl, &qspi_direct_transfer, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
}



