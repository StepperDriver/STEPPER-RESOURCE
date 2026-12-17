#include "hal_sflash.h"
#include "misc_assert.h"
#include "misc_log.h"
//#include "misc_config.h"


MISC_DEFINE_THIS_MODULE("HAL_SFLASH")

/**
 * retry process
 *
 * @param delay delay function for every retry. NULL will not delay for every retry.
 * @param retry retry counts
 * @param result SERVO_NG: retry timeout
 */
#define SFLASH_RETRY_PROCESS(delay, retry, result)                               \
    void (*__delay_temp)(void) = (void (*)(void))delay;                        \
    if (retry == 0) {result = SERVO_NG;break;}                         \
    else {if (__delay_temp) {__delay_temp();} retry --;}


static uint8_t _get_erase_state(hal_sflash_t *me,uint32_t start_addr,uint32_t len);
static uint16_t _update_erase_range(hal_sflash_t *m_sflash,uint8_t erase_state,uint32_t addr_start,uint32_t addr_end);
static uint16_t _get_erase_addr_len(hal_sflash_t *m_sflash,uint8_t erase_state,uint32_t *addr_start,uint32_t *size);

////get the flash jedec id
//static int16_t _read_jedec_id(hal_sflash_t *me)
//{
//	int16_t rtn = SERVO_OK;
//	MISC_ASSERT(me != NULL);
//	uint8_t cmd[1];
//	uint8_t rbuf[3];

//	cmd[0] = SFLASH_CMD_JEDEC_ID;
//	rtn = me->ops->wr(me,cmd,sizeof(cmd),rbuf,sizeof(rbuf));

//	if(rtn == SERVO_OK)
//	{
//		me->desc->mf_id		= rbuf[0];
//		me->desc->type_id		= rbuf[1];
//		me->desc->capacity_id	= rbuf[2];
//	}
//	else 
//	{
//		MISC_LOG_ERROR("Read spi flash JEDEC ID error.\r\n");
//	}
	
//	return rtn;

//}


static int16_t _wait_busy(hal_sflash_t *me)
{
	uint8_t status;
	int16_t rtn = SERVO_OK;
	uint32_t retry_count = me->desc->delay_time;

	while (true) 
	{
		rtn = hal_sflash_read_status(&me->base,&status);
		if(rtn == SERVO_OK && (status & SFLASH_STATUS_REGISTER_BUSY) == 0)
		{
			break;
		}

		SFLASH_RETRY_PROCESS(me->ops->delay, retry_count, rtn);
	}

	if(rtn != SERVO_OK || (status & SFLASH_STATUS_REGISTER_BUSY) != 0)
	{
		MISC_LOG_ERROR("Flash wait busy has an erro!\r\n");
	}

	return rtn;
}

static bool _is_busy(hal_sflash_t *me)
{
	uint8_t status;
	bool rtn = true;

	rtn = hal_sflash_read_status(&me->base,&status);
	if(rtn == SERVO_OK && (status & SFLASH_STATUS_REGISTER_BUSY) == 0)
	{
		rtn = false;
	}

	return rtn;
}

//reset serial flash
static int16_t _flash_reset(hal_sflash_t *me)
{
	uint8_t cmd;
	int16_t rtn = SERVO_OK;
	
	//reset enable
	cmd = SFLASH_CMD_ENABLE_RESET;
	rtn = me->ops->wr(me,&cmd,1,NULL,0);

	if(rtn == SERVO_OK)
	{
		rtn = _wait_busy(me);
	}
	else 
	{
		MISC_LOG_ERROR("reset serial flash failure!\r\n");
		return rtn;
	}
	
	//reset flash now
	cmd = SFLASH_CMD_RESET;
	rtn = me->ops->wr(me,&cmd,1,NULL,0);

	if(rtn == SERVO_OK)
	{
		rtn = _wait_busy(me);
	}

	if(rtn != SERVO_OK)
	{
		MISC_LOG_ERROR("Flash reset failed!\r\n");
	}

	return rtn;
}

//enable flash write bit
static int16_t _flash_write_enable(hal_sflash_t *me,bool enable)
{
	int16_t rtn = SERVO_OK;
	uint8_t cmd;
	uint8_t status;

	//set cmd
	(enable == true)?(cmd = SFLASH_CMD_WRITE_ENABLE):(cmd = SFLASH_CMD_WRITE_DISABLE);
	
	//set write enable
	rtn = me->ops->wr(me,&cmd,1,NULL,0);
	
	//get status register
	if(rtn == SERVO_OK)
	{
		rtn = hal_sflash_read_status(&me->base,&status);
	}
	
	//check status register
	if(rtn == SERVO_OK)
	{
		if(enable && ((status & SFLASH_STATUS_REGISTER_WEL) == 0))
		{
			return SERVO_NG;
		}
		else if (!enable && ((status & SFLASH_STATUS_REGISTER_WEL) != 0))
		{
			return SERVO_NG;
		}
	}
	
	return rtn;
}

//enable or disable 4-Byte addressing for flash
static int16_t _set_4byte_addr_mode(hal_sflash_t *me ,bool enable)
{
	int16_t rtn = SERVO_OK;
	uint8_t cmd;

	rtn = _flash_write_enable(me , true);

	if(rtn != SERVO_OK)
	{
		return rtn;
	}

	if(enable)
	{
		cmd = SFLASH_CMD_ENTER_4B_ADDRESS_MODE;
	}
	else 
	{
		cmd = SFLASH_CMD_EXIT_4B_ADDRESS_MODE;
	}

	me->ops->wr(me,&cmd,1,NULL,0);

	if(rtn == SERVO_OK)
	{
		me->addr_in_4byte = enable ? true : false;
	}
	
	return rtn;
}

static int16_t _qspi_set_read_cmd_format(hal_sflash_t *me ,uint8_t ins, uint8_t ins_lines, uint8_t addr_lines,
        uint8_t dummy_cycles, uint8_t data_lines)
{
	if(me->desc->capacity <= (1L << 24))
	{
		me->qread_format.instruction = ins;
		me->qread_format.address_size = 24;
	}
	else 
	{
		if(ins == SFLASH_CMD_READ_DATA)
		{
			me->qread_format.instruction = ins + 0x10;
		}
		else 
		{
			me->qread_format.instruction = ins + 0x01;
		}
		me->qread_format.address_size = 32;
	}

    me->qread_format.instruction_lines = ins_lines;
    me->qread_format.address_lines = addr_lines;
    me->qread_format.alternate_bytes_lines = 0;
    me->qread_format.dummy_cycles = dummy_cycles;
    me->qread_format.data_lines = data_lines;

	return SERVO_OK;
}

static void _make_address_byte_array(hal_sflash_t *me, uint32_t addr, uint8_t *array) {
    
	uint8_t len, i;

    len = me->addr_in_4byte ? 4 : 3;
	
	//get address
    for (i = 0; i < len; i++) {
        array[i] = (addr >> ((len - (i + 1)) * 8)) & 0xFF;
    }
}


static uint8_t wcmd_buf[5+SFLASH_WRITE_MAX_PAGE_SIZE];

static int16_t _page256_or_1_byte_write(hal_sflash_t *me , uint32_t addr, uint32_t size, uint16_t write_gran,
        const uint8_t *data)
{
	MISC_ASSERT(write_gran == 1 || write_gran == 256);
	int16_t rtn = SERVO_OK;
	uint16_t cmd_size = 0;
	uint32_t data_size;
	
	//check
	if((addr + size) > me->desc->capacity)
	{
		MISC_LOG_ERROR("Flash write error!\r\n");
		return SERVO_NG;
	}

	/* loop write operate. write unit is write granularity */
	while (size) 
	{
		//enable flash write
		rtn = _flash_write_enable(me, true);
		if(rtn != SERVO_OK)
		{
			goto _exit;
		}

		//set cmd and address
		wcmd_buf[0] = SFLASH_CMD_PAGE_PROGRAM;
		_make_address_byte_array(me, addr, &wcmd_buf[1]);
		cmd_size = me->addr_in_4byte ? 5 : 4;
		
		/* make write align and calculate next write address */
		if(addr % write_gran != 0)
		{
			if(size > (write_gran - (addr % write_gran)))
			{
				data_size = write_gran - (addr % write_gran);
			}
			else 
			{
				data_size = size;
			}

		}
		else 
		{
			//if(size > write_gran)
			//{
			//	data_size = write_gran;
			//}
			//else 
			{
				data_size = size;
			}
		}

		size -= data_size;
		addr += data_size;

		//set data
		memcpy(&wcmd_buf[cmd_size], data,data_size);

		rtn = me->ops->wr(me,wcmd_buf,(cmd_size+data_size),NULL,0);
		if(rtn != SERVO_OK)
		{
			goto _exit;
		}
		
		//wait write finish 
		rtn = _wait_busy(me);
		if(rtn != SERVO_OK)
		{
			goto _exit;
		}
		data += data_size;
	}

_exit:
	//disable write
	_flash_write_enable(me, false);
	
	return rtn;
}

int16_t hal_sflash_register(hal_sflash_t * const me, const char *name,hal_flash_desc_t *m_desc,
                        const hal_sflash_ops_t *ops, void *driver_data)
{

	MISC_ASSERT(me != NULL);
	MISC_ASSERT(name != NULL);
	MISC_ASSERT(ops != NULL);
	//MISC_ASSERT(m_desc != NULL);
	MISC_ASSERT(ops->wr != NULL);

	int16_t rtn = SERVO_OK;

	hal_device_attr_t attr =
	{
		.name = (char *)name,

		.type = HAL_DEVICE_SF,
	};

	//register to base object
	rtn = hal_device_register(&me->base, &attr,driver_data);
	
	//set operation code
	me->ops = ops;
	
	//configure the chip information

	//NOW:configure by driver table
	if(m_desc != NULL)
	{
		me->desc = m_desc;
		if(me->desc->qspi_read == true)
		{
			//default read cmd
			me->qread_format.instruction = SFLASH_CMD_READ_DATA;
		}

		//reset flash
		rtn = _flash_reset(me);
		if(rtn != SERVO_OK)
		{
			return rtn;
		}

		//setup flash according to table
		if(me->desc->write_mode & SFLASH_WM_AAI)
		{
			//all disable
			rtn = hal_sflash_write_status(&me->base, true, 0x00);
		}

		if(rtn != SERVO_OK)
		{
			return rtn;
		}
	
		/* if the flash is large than 16MB (256Mb) then enter in 4-Byte addressing mode */
		if(me->desc->capacity > (1L << 24))
		{
			rtn = _set_4byte_addr_mode(me,true);
		}
	}
	else 
	{
		//TODO:if the user don't configure flash chip information then using SFDP parameter
		//rtn = _read_jedec_id(me);
		MISC_LOG_ERROR("the SFDP branch are not support!Need driver register the describe table\r\n");
	}


    me->addr_llim = 0;
    me->addr_ulim = 0;


	return rtn;

}



/**
 * write status register
 *
 * @param m_device flash device
 * @param is_volatile true: volatile mode, false: non-volatile mode
 * @param status register status
 *
 * @return result
 */
int16_t hal_sflash_write_status(hal_device_t *m_device, bool is_volatile, uint8_t status) 
{
	MISC_ASSERT(m_device != NULL);

	hal_sflash_t *m_flash = (hal_sflash_t *)m_device;
	
	uint8_t cmd[2];
	int16_t rtn = SERVO_OK;

	if(is_volatile)
	{
		cmd[0] = SFLASH_VOLATILE_SR_WRITE_ENABLE;
		rtn    = m_flash->ops->wr(m_flash,cmd,1,NULL,0);
	}
	else 
	{
		//TODO:write enable
		rtn = _flash_write_enable(m_flash,true);
	}

	if(rtn == SERVO_OK)
	{
		cmd[0] = SFLASH_CMD_WRITE_STATUS_REGISTER;
		cmd[1] = status;

		rtn    = m_flash->ops->wr(m_flash,cmd,2,NULL,0);
	}

	return rtn;
}

/**
 * read flash register status
 *
 * @param m_device flash device
 * @param status register status
 *
 * @return result
 */
int16_t hal_sflash_read_status(hal_device_t *m_device, uint8_t *status)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(status   != NULL);

	hal_sflash_t *m_flash = (hal_sflash_t *)m_device;

	uint8_t cmd = SFLASH_CMD_READ_STATUS_REGISTER;

	return m_flash->ops->wr(m_flash,&cmd,1,status,1);
}


/**
 * enable flash qspi read(Qread)
 *
 * @param m_device		flash device
 * @param data_lines	data lines
 *
 * @return result
 */
int16_t hal_sflash_fast_read_enable(hal_device_t *m_device, uint8_t data_lines)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data_lines == 1 || data_lines == 2 || data_lines == 4);
	
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;
	uint16_t read_mode = SFLASH_NORMAL_SPI_READ;
	
	if(m_sflash->desc->qspi_read == false)
	{
		return SERVO_NG;
	}

	read_mode = m_sflash->desc->read_mode;

    /* determine qspi supports which read mode and set read_cmd_format struct */
    switch (data_lines) {
    case 1:
        _qspi_set_read_cmd_format(m_sflash, SFLASH_CMD_READ_DATA, 1, 1, 0, 1);
        break;
    case 2:
        if (read_mode & SFLASH_DUAL_IO) 
		{
            _qspi_set_read_cmd_format(m_sflash, SFLASH_CMD_DUAL_IO_READ_DATA, 1, 2, 4, 2);
        } else if (read_mode &SFLASH_DUAL_OUTPUT) 
		{
            _qspi_set_read_cmd_format(m_sflash, SFLASH_CMD_DUAL_OUTPUT_READ_DATA, 1, 1, 8, 2);
        } else 
		{
            _qspi_set_read_cmd_format(m_sflash, SFLASH_CMD_READ_DATA, 1, 1, 0, 1);
        }
        break;
    case 4:
        if (read_mode & SFLASH_QUAD_IO) 
		{
            _qspi_set_read_cmd_format(m_sflash, SFLASH_CMD_QUAD_IO_READ_DATA, 1, 4, 6, 4);
        } else if (read_mode & SFLASH_QUAD_OUTPUT) 
		{
            _qspi_set_read_cmd_format(m_sflash, SFLASH_CMD_QUAD_OUTPUT_READ_DATA, 1, 1, 8, 4);
        } else 
		{
            _qspi_set_read_cmd_format(m_sflash, SFLASH_CMD_READ_DATA, 1, 1, 0, 1);
        }
        break;
    }

	return SERVO_OK;

}


 /**
 * get erase block
 *
 * @note It will erase align by erase granularity.
 *
 * @param m_device flash device
 * @param block size
 *
 * @return result
 */
int16_t hal_sflash_get_erase_block(hal_device_t *m_device, uint32_t* block)
{

	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(block     != NULL);
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;

	*block = m_sflash->desc->erase_gran;

	return SERVO_OK;
}

/**
 * read flash data
 *
 * @param m_device flash device
 * @param addr start address
 * @param data read data pointer
 * @param len read size
 *
 * @return result
 */
 int16_t hal_sflash_read(hal_device_t *m_device,uint32_t addr ,uint8_t *data,uint32_t len)
 {
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data     != NULL);
	uint8_t cmd[5 + SFLASH_READ_DUMMY_BYTE_CNT];
	uint8_t cmd_size;
	uint8_t i = 0;

	int16_t rtn = SERVO_OK;
	
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;

    if(addr >= m_sflash->desc->addr_base)
    {

        addr -= m_sflash->desc->addr_base;
    }

	if((addr + len) > m_sflash->desc->capacity)
	{
		MISC_LOG_ERROR("Flash address out of range!\r\n");
		return SERVO_NG;
	}

	//WAITE BUSY
	rtn = _wait_busy(m_sflash);

	//serial flash idle start read operation
	if(rtn == SERVO_OK)
	{
		//qspi read
		if(m_sflash->desc->qspi_read && m_sflash->qread_format.instruction != SFLASH_CMD_READ_DATA)
		{
			rtn = m_sflash->ops->qspi_read(m_sflash,addr,&m_sflash->qread_format,data,len);
		}
		else //fast read
		{
			//set command
#ifdef	SFLASH_USING_FAST_READ
			cmd[0] = SFLASH_CMD_FAST_READ_DATA;
#else
			cmd[0] = SFLASH_CMD_READ_DATA;
#endif
			//set sddress
			_make_address_byte_array(m_sflash,addr,&cmd[1]);
			cmd_size = m_sflash->addr_in_4byte? 5 : 4;

			//set dummy data
			for(i = 0;i < SFLASH_READ_DUMMY_BYTE_CNT;i++)
			{
				cmd[cmd_size] = SFLASH_DUMMY_DATA;
				cmd_size ++;
			}

			//read
			rtn = m_sflash->ops->wr(m_sflash,cmd,cmd_size,data,len);
		}
	}
	
	return rtn;

 }

 /**
 * erase all flash data
 *
 * @param m_device flash device
 *
 * @return result
 */
 int16_t hal_sflash_chip_erase(hal_device_t *m_device)
 {
	MISC_ASSERT(m_device != NULL);
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;
	uint16_t rtn = SERVO_OK;
	uint8_t cmd = SFLASH_CMD_ERASE_CHIP;
	
	//write enable
	rtn = _flash_write_enable(m_sflash, true);
	if(rtn != SERVO_OK)
	{
		goto _exit;
	}
	
	//FIXME:write chip erase command (some serial flash's chip erase operaion is defferent.
	rtn = m_sflash->ops->wr(m_sflash,&cmd,1,NULL,0);

	if(rtn != SERVO_OK)
	{
		MISC_LOG_ERROR("Flash erase error!\r\n");
		goto _exit;
	}
	
	//waite erase finish
	rtn = _wait_busy(m_sflash);

_exit:
	
	//disable write
	_flash_write_enable(m_sflash, false);

    //update range
    m_sflash->addr_llim = 0;
    m_sflash->addr_ulim = m_sflash->desc->capacity;

	return rtn;
 }

 /**
 * erase flash data
 *
 * @note It will erase align by erase granularity.
 *
 * @param m_device flash device
 * @param addr start address
 * @param num erase block num
 *
 * @return result
 */
 int16_t hal_sflash_erase_sector(hal_device_t *m_device,uint32_t addr,uint32_t num)
 {
    MISC_ASSERT(m_device != NULL);

	int16_t rtn = SERVO_OK;
    hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;

    //Sector count converted to erase length
    uint32_t size = num * m_sflash->desc->erase_gran;

    rtn = hal_sflash_erase(m_device,addr,size);

    return rtn;
 }

 /**
 * erase flash data
 *
 * @note It will erase align by erase granularity.
 *
 * @param m_device flash device
 * @param addr start address
 * @param size erase size
 *
 * @return result
 */
 int16_t hal_sflash_erase(hal_device_t *m_device,uint32_t addr,uint32_t size)
 {
	MISC_ASSERT(m_device != NULL);
	int16_t rtn = SERVO_OK;
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;
	uint8_t cmd[5];
	uint8_t cmd_size;
	uint8_t cur_erase_cmd;
    uint8_t erase_state = 0xFF;
	uint16_t cur_erase_size;
    uint32_t addr_start = 0,addr_end = 0;

	//check address and get offset
    if(addr >= m_sflash->desc->addr_base)
    {
        addr -= m_sflash->desc->addr_base;
    }

	if((addr + size) > m_sflash->desc->capacity)
	{
		MISC_LOG_ERROR("Flase erase address is out of range\r\n");
		return SERVO_NG;
	}

    //DONE:get erase state and check
    erase_state = _get_erase_state(m_sflash, addr , size);
    if(_get_erase_addr_len(m_sflash,erase_state,&addr,&size) != SERVO_OK)
    {
        //the operation do not need erase ,return directly
        return SERVO_OK;
    }
	
	//whether chip erase
	if((addr == 0) && (size == m_sflash->desc->capacity))
	{
		return hal_sflash_chip_erase(m_device);
	}

    addr_start = addr;
    addr_end   = addr + size;

	/* loop erase operate. erase unit is erase granularity */
	while (size) 
	{
		cur_erase_cmd  = m_sflash->desc->erase_gran_cmd;
		cur_erase_size = m_sflash->desc->erase_gran; 
		
		//write enable
		rtn = _flash_write_enable(m_sflash, true);
		if(rtn != SERVO_OK)
		{
			MISC_LOG_ERROR("Flash erase error!\r\n");
			goto _exit;
		}
		//set sector erase cmd
		cmd[0] = cur_erase_cmd;
		_make_address_byte_array(m_sflash,addr,&cmd[1]);
		
		cmd_size = m_sflash->addr_in_4byte ? 5 : 4;

		rtn = m_sflash->ops->wr(m_sflash,cmd , cmd_size,NULL,0);
		if(rtn != SERVO_OK)
		{
			MISC_LOG_ERROR("Flash sector erase error!\r\n");
			goto _exit;
		}
		
		//wait erase finish
		rtn = _wait_busy(m_sflash);
		if(rtn != SERVO_OK)
		{
			goto _exit;
		}

        /* make erase align and calculate next erase address */
		if (addr % cur_erase_size != 0) //not align
		{
			if (size > (cur_erase_size - (addr % cur_erase_size))) 
			{
                size -= (cur_erase_size - (addr % cur_erase_size));
                addr += (cur_erase_size - (addr % cur_erase_size));
            }
			else
			{
                goto _exit;
            }
		}
		else //align with erase size
		{
			if(size > cur_erase_size)
			{
				size -= cur_erase_size;
				addr += cur_erase_size;
			}
			else 
			{
				goto _exit;
			}
		
		}
	}


_exit:
    
    if(rtn == SERVO_OK)
    {
        rtn = _update_erase_range(m_sflash,erase_state, addr_start, addr_end);
    }

	//disable write
	_flash_write_enable(m_sflash, false);

	return rtn;

 }


 /**
 * erase one sector without waiting for completion (non-blocking)
 *
 * @note Issues a single-sector erase command and returns immediately.
 *       Returns SERVO_NG if the flash is still busy from a prior operation.
 *       Poll completion afterwards with hal_sflash_wait_busy().
 *
 * @param m_device flash device
 * @param addr     sector start address
 *
 * @return result
 */
int16_t hal_sflash_erase_sector_nonblock(hal_device_t *m_device,uint32_t addr)
{
	MISC_ASSERT(m_device != NULL);

	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;
	int16_t rtn = SERVO_OK;
	uint32_t erase_size;

	uint8_t cmd[5];
	uint8_t cmd_size;
	uint8_t erase_state = 0xFF;
	uint32_t addr_start = 0,addr_end = 0;

	if(_is_busy(m_sflash))
	{
		return SERVO_NG;
	}

	//check address and get offset
	if(addr >= m_sflash->desc->addr_base)
	{
		addr -= m_sflash->desc->addr_base;
	}

	erase_size = m_sflash->desc->erase_gran;

	if((addr + erase_size) > m_sflash->desc->capacity)
	{
		MISC_LOG_ERROR("Flase erase address is out of range\r\n");
		return SERVO_NG;
	}

	//DONE:get erase state and check
	erase_state = _get_erase_state(m_sflash, addr , erase_size);
	if(_get_erase_addr_len(m_sflash,erase_state,&addr,&erase_size) != SERVO_OK)
	{
		//the operation do not need erase ,return directly
		return SERVO_OK;
	}

	addr_start = addr;
	addr_end   = addr + erase_size;

	//write enable
	rtn = _flash_write_enable(m_sflash, true);
	if(rtn != SERVO_OK)
	{
		MISC_LOG_ERROR("Flash erase error!\r\n");
		goto _exit;
	}
	//set sector erase cmd
	cmd[0] = m_sflash->desc->erase_gran_cmd;
	_make_address_byte_array(m_sflash,addr,&cmd[1]);

	cmd_size = m_sflash->addr_in_4byte ? 5 : 4;

	rtn = m_sflash->ops->wr(m_sflash,cmd , cmd_size,NULL,0);
	if(rtn != SERVO_OK)
	{
		MISC_LOG_ERROR("Flash sector erase error!\r\n");
		goto _exit;
	}

_exit:

	if(rtn == SERVO_OK)
	{
		rtn = _update_erase_range(m_sflash,erase_state, addr_start, addr_end);
	}

	//disable write
	_flash_write_enable(m_sflash, false);

	return rtn;
}

 /**
 * write flash data (no erase operate)
 *
 * @param m_device flash device
 * @param addr start address
 * @param data write data
 * @param len  write size
 *
 * @return result
 */
int16_t hal_sflash_write(hal_device_t *m_device,uint32_t addr , const uint8_t *data,uint32_t len)
{
	MISC_ASSERT(m_device != NULL);
	MISC_ASSERT(data     != NULL);

    uint8_t write_state = 0xFF;

	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;
	int16_t rtn = SERVO_OK;
    
    //check error
	if(_is_busy(m_sflash))
	{
		rtn = SERVO_NG;
	}
    
    if(addr >= m_sflash->desc->addr_base)
    {
        addr -= m_sflash->desc->addr_base;
    }
    
    //get write state and check
	write_state = _get_erase_state(m_sflash, addr, len);
	if(write_state != SFLASH_ERASE_STATE_1)
	{
		return SERVO_NG;
	}

	if(m_sflash->desc->write_mode & SFLASH_WM_PAGE_256B)
	{
		rtn = _page256_or_1_byte_write(m_sflash, addr,len,256,data);
	}
	else if (m_sflash->desc->write_mode & SFLASH_WM_AAI) 
	{
		//TODO:auto address increment write mode
		MISC_LOG_ERROR("Auto address write mode branch is not support!\r\n");
	}
	else if (m_sflash->desc->write_mode & SFLASH_WM_DUAL_BUFFER) 
	{
		//TODO:dual buffer write mode
		MISC_LOG_ERROR("Dual buffer write mode branch is not support!\r\n");
	}
    
    //update writeable region
    m_sflash->addr_llim = addr + len;
	
	return rtn;
}

/**
 * erase and write flash data
 *
 * @param m_device flash device
 * @param addr start address
 * @param data write data
 * @param len  write size
 *
 * @return result
 */
int16_t hal_sflash_erase_write(hal_device_t *m_device,uint32_t addr , const uint8_t *data,uint32_t len) 
{
    int16_t rtn = SERVO_OK;

    rtn = hal_sflash_erase(m_device, addr, len);

    if (rtn == SERVO_OK)
	{
        rtn = hal_sflash_write(m_device, addr, data, len);
    }

    return rtn;
}

int16_t hal_sflash_wait_busy(hal_device_t *m_device)
{
	MISC_ASSERT(m_device != NULL);
    
    hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;
    
    return _wait_busy(m_sflash);
  
}

static uint8_t _get_erase_state(hal_sflash_t *me,uint32_t start_addr,uint32_t len)
{
    uint8_t state = 0;
    uint32_t end_addr = len + start_addr;

    state = (end_addr   < me->addr_llim)?(state | 0x01):(state & 0xE);
    state = (end_addr   <= me->addr_ulim)?(state | 0x02):(state & 0xD);

    state = (start_addr <  me->addr_llim)?(state | 0x04):(state & 0xB);
    state = (start_addr <=  me->addr_ulim)?(state | 0x08):(state & 0x7);

    return state;
}



static uint16_t _update_erase_range(hal_sflash_t *m_sflash,uint8_t erase_state,uint32_t addr_start,uint32_t addr_end)
{
    volatile uint32_t ltmp = 0;

    //get really range
    switch (erase_state) 
    {
        case SFLASH_ERASE_STATE_1:
            ;
        break;
        case SFLASH_ERASE_STATE_3:
            ltmp = (addr_end - addr_start - (m_sflash->desc->erase_gran - addr_start % m_sflash->desc->erase_gran));
            ltmp = (ltmp % m_sflash->desc->erase_gran == 0) ? (ltmp / m_sflash->desc->erase_gran):(ltmp / m_sflash->desc->erase_gran + 1);
            addr_end = addr_start + ltmp * m_sflash->desc->erase_gran + (m_sflash->desc->erase_gran - addr_start % m_sflash->desc->erase_gran);

            m_sflash->addr_ulim  = addr_end;
        break;

        case SFLASH_ERASE_STATE_4:
            
            addr_start = (addr_start / m_sflash->desc->erase_gran) * m_sflash->desc->erase_gran;
            m_sflash->addr_llim  = addr_start;
        break;

        default:

            ltmp = (addr_end - addr_start - (m_sflash->desc->erase_gran - addr_start % m_sflash->desc->erase_gran));
            ltmp = (ltmp % m_sflash->desc->erase_gran == 0) ? (ltmp / m_sflash->desc->erase_gran):(ltmp / m_sflash->desc->erase_gran + 1);
            addr_end = addr_start + ltmp * m_sflash->desc->erase_gran + (m_sflash->desc->erase_gran - addr_start % m_sflash->desc->erase_gran);

            addr_start = (addr_start / m_sflash->desc->erase_gran) * m_sflash->desc->erase_gran;

            m_sflash->addr_llim  = addr_start;
            m_sflash->addr_ulim  = addr_end;
        break;
    }
    
    return SERVO_OK;
}


static uint16_t _get_erase_addr_len(hal_sflash_t *m_sflash,uint8_t erase_state,uint32_t *addr_start,uint32_t *size)
{
    uint32_t addr = *addr_start;
    uint32_t len  = *size;
    switch (erase_state) 
    {
        case SFLASH_ERASE_STATE_1:
            //do not need erase 
            return SERVO_NG;
        break;

        case SFLASH_ERASE_STATE_3:
            
            len  = addr + len - m_sflash->addr_ulim;
            addr = m_sflash->addr_ulim;
             
            break;
        case SFLASH_ERASE_STATE_4:
            len = m_sflash->addr_llim - addr;
            break;
        default:

        break;
    }

    *addr_start = addr;
    *size       = len;

    return SERVO_OK;
}





int16_t hal_sflash_erase_xpi(hal_device_t *m_device,uint32_t addr,uint32_t cnt)
{
	MISC_ASSERT(m_device != NULL);
	int16_t rtn = SERVO_OK;
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;
	uint16_t cur_erase_size;

    cnt *= m_sflash->desc->erase_gran;

    if(addr >= m_sflash->desc->addr_base)
    {

        addr -= m_sflash->desc->addr_base;
    }

	if((addr + cnt) > m_sflash->desc->capacity)
	{
		MISC_LOG_ERROR("Flase erase address is out of range\r\n");
		return SERVO_NG;
	}

	//whether chip erase
	if((addr == 0) && (cnt == m_sflash->desc->capacity))
	{
		return hal_sflash_chip_erase(m_device);
	}

	/* loop erase operate. erase unit is erase granularity */
	while (cnt) 
	{
		cur_erase_size = m_sflash->desc->erase_gran; 
		
        if(m_sflash->ops->erase_xpi != NULL)
        {
           rtn = m_sflash->ops->erase_xpi(m_sflash,addr);
        }

		if(rtn != SERVO_OK)
		{
			MISC_LOG_ERROR("Flash sector erase error!\r\n");
			goto _exit;
		}

        /* make erase align and calculate next erase address */
		if (addr % cur_erase_size != 0) //not align
		{
			if (cnt > (cur_erase_size - (addr % cur_erase_size))) 
			{
                cnt -= (cur_erase_size - (addr % cur_erase_size));
                addr += (cur_erase_size - (addr % cur_erase_size));
            }
			else
			{
                goto _exit;
            }
		}
		else //align with erase size
		{
			if(cnt > cur_erase_size)
			{
				cnt -= cur_erase_size;
				addr += cur_erase_size;
			}
			else 
			{
				goto _exit;
			}
		
		}
	}


_exit:
	
	return rtn;


}

int16_t hal_sflash_read_xpi(hal_device_t *m_device,uint32_t addr ,uint8_t *data,uint32_t size)
{
	MISC_ASSERT(m_device != NULL);
	int16_t rtn = SERVO_OK;
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;

    if(addr >= m_sflash->desc->addr_base)
    {

        addr -= m_sflash->desc->addr_base;
    }

    if(m_sflash->ops->read_xpi != NULL)
    {
        rtn = m_sflash->ops->read_xpi(m_sflash,addr,data,size);
    }
    
    return rtn;

}


int16_t hal_sflash_write_xpi(hal_device_t *m_device,uint32_t addr , const uint8_t *data,uint32_t len)
{
	MISC_ASSERT(m_device != NULL);
	int16_t rtn = SERVO_OK;
	hal_sflash_t *m_sflash = (hal_sflash_t *)m_device;

    if(addr >= m_sflash->desc->addr_base)
    {

        addr -= m_sflash->desc->addr_base;
    }

    if(m_sflash->ops->write_xpi != NULL)
    {
        rtn = m_sflash->ops->write_xpi(m_sflash,addr,data,len);
    }
    
    return rtn;

}



