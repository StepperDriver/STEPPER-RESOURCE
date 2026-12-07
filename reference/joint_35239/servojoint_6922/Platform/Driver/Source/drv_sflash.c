#include "drv_sflash.h"
#include "hal_sflash.h"
#include "misc_export.h"
#include "misc_log.h"

#include "hpm_romapi_xpi_nor_def.h"
#include "hpm_romapi.h"
#include "hpm_l1c_drv.h"
#include "hpm_clock_drv.h"

#define FLASH_ERASE_BLOCK_CMD 0x20
//#define FLASH_ADDR_OFFSET_

static drv_sflash_data_t sflash_driver_data[] = 
{
	{
		.xpi_base = HPM_XPI0,
	},

};

static void _delay_100us(void);
static int16_t _spi_wr(hal_sflash_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
static int16_t _qspi_read(hal_sflash_t *const me,uint32_t addr,sflash_qspi_read_cmd_format_t *qread_format,uint8_t *rbuf,uint32_t rlen);


static hal_sflash_ops_t _ops = 
{
	.wr = _spi_wr,
	.delay = _delay_100us,
	.qspi_read = _qspi_read,

    //.read_xpi  = _read_xpi,
    //.erase_xpi = _erase_xpi,
    //.write_xpi = _write_xpi,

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
	{16L*1024L*1024L, SFLASH_WM_PAGE_256B, 4096, FLASH_ERASE_BLOCK_CMD,false,0x1F,2000000,0x80000000},	//max chip erase time is 200s 
	
};

int16_t drv_sflash_init(void)
{
	int16_t rtn = SERVO_OK;
	hpm_stat_t status;
	xpi_nor_config_option_t option;
	uint32_t flash_size;
	uint32_t back_plic[2][4];
	int cnt;

	for (uint16_t i = 0; i < MISC_ARRAY_NUM(sflash_driver_data); i++) 
	{
		//xpi nor flash config
		option.header.U  = 0xfcf90002U;
	    option.option0.U = 0x00000002U;
	    option.option1.U = 0x00001000U;

	    for(cnt = 0; cnt < 4; cnt++)
	    {
	        back_plic[0][cnt] = HPM_PLIC->TARGETINT[0].INTEN[cnt];
	        HPM_PLIC->TARGETINT[0].INTEN[cnt] = 0;
	        back_plic[1][cnt] = HPM_PLIC->TARGETINT[1].INTEN[cnt];
	        HPM_PLIC->TARGETINT[1].INTEN[cnt] = 0;
	    }

		status = rom_xpi_nor_auto_config(sflash_driver_data[i].xpi_base,\
										 &sflash_driver_data[i].s_xpi_nor_config, &option);
		
	    for(cnt = 0; cnt < 4; cnt++)
	    {
	        HPM_PLIC->TARGETINT[0].INTEN[cnt] = back_plic[0][cnt];
	        HPM_PLIC->TARGETINT[1].INTEN[cnt] = back_plic[1][cnt];
	    }

	    if (status != status_success) 
		{
	        MISC_LOG_ERROR("Error: rom_xpi_nor_auto_config\n");
	    }
	    if (!l1c_dc_is_enabled()) {
	        l1c_dc_enable();
	        l1c_dc_invalidate_all();
	    }
	    __asm volatile("fence rw, rw");
		

		//get flash sizeuse api
		rom_xpi_nor_get_property(sflash_driver_data[i].xpi_base, &sflash_driver_data[i].s_xpi_nor_config, 
            xpi_nor_property_total_size, &flash_size);
		
		chip_desc[i].capacity = flash_size;

		rom_xpi_nor_get_property(sflash_driver_data[i].xpi_base, &sflash_driver_data[i].s_xpi_nor_config, 
            xpi_nor_property_sector_size, &flash_size);
		chip_desc[i].erase_gran = flash_size;

		//status = rom_xpi_nor_get_config(sflash_driver_data[i].xpi_base, &sflash_driver_data[i].s_xpi_nor_config, &option);
		//if (status != status_success) {
	 //       return status;
	 //   }
		//register into device
		rtn = hal_sflash_register(&dev_sflash[i], sflash_name[i], &chip_desc[i], &_ops,&sflash_driver_data[i]);

	}

	return rtn;
}
MISC_INIT_DRIVER_EXPORT(drv_sflash_init);



//delay operation
static void _delay_100us(void)
{

	clock_cpu_delay_us(100);
}

//we can use nonblocking function
volatile int16_t test = 0;
static int16_t _spi_wr(hal_sflash_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen)
{

	drv_sflash_data_t *m_drv = (drv_sflash_data_t *)me->base.driver_data;
	hpm_stat_t status = 0;
    uint32_t sec_core_img_sys_addr;
    uint32_t aligned_start;
    uint32_t aligned_end;
    uint32_t aligned_size;

	
	//get command
	switch (wbuf[0]) 
	{
		case SFLASH_CMD_WRITE_ENABLE:
			status = ROM_API_TABLE_ROOT->xpi_nor_driver_if->enable_write(m_drv->xpi_base,\
													xpi_xfer_channel_auto,\
													&m_drv->s_xpi_nor_config,0);
		break;
		case SFLASH_CMD_WRITE_DISABLE:
			//FIXME:the hpm api don't have disable write;auto disable write enable bit

		break;
		case SFLASH_CMD_READ_STATUS_REGISTER:
		{
			uint16_t flash_status;
			status = rom_xpi_nor_get_status(m_drv->xpi_base,xpi_xfer_channel_auto,&m_drv->s_xpi_nor_config,0,&flash_status);

			*rbuf = (flash_status & 0xFF);
		}
		break;
		case SFLASH_CMD_ERASE_CHIP:

			status = rom_xpi_nor_erase_chip_nonblocking(m_drv->xpi_base, xpi_xfer_channel_auto, &m_drv->s_xpi_nor_config);

		break;
		case FLASH_ERASE_BLOCK_CMD://sector erase
		{
			uint32_t offset;
			offset = ((wbuf[1] << 16) | (wbuf[2] << 8)|( wbuf[3] << 0));

			//status = rom_xpi_nor_erase_sector(m_drv->xpi_base, xpi_xfer_channel_auto,&m_drv->s_xpi_nor_config,offset);
            status = rom_xpi_nor_erase_sector_nonblocking(m_drv->xpi_base, xpi_xfer_channel_auto,&m_drv->s_xpi_nor_config,offset);

		}
		break;
		case SFLASH_CMD_PAGE_PROGRAM:
		{
            wlen -= 4;
			uint32_t dst_addr = ((wbuf[1] << 16) | (wbuf[2] << 8)|( wbuf[3] << 0));
			status = rom_xpi_nor_program(m_drv->xpi_base, xpi_xfer_channel_auto,\
						 &m_drv->s_xpi_nor_config, (uint32_t*)&wbuf[4], dst_addr, wlen);
			
			//must be flush
			if (l1c_ic_is_enabled() || l1c_dc_is_enabled()) 
			{

				sec_core_img_sys_addr = core_local_mem_to_sys_address(HPM_CORE1, (uint32_t)(dst_addr + FLASH_ADDR_BASE));

	            aligned_start = HPM_L1C_CACHELINE_ALIGN_DOWN(sec_core_img_sys_addr);
	            aligned_end   = HPM_L1C_CACHELINE_ALIGN_UP(sec_core_img_sys_addr + wlen);
	            aligned_size  = aligned_end - aligned_start;
	            l1c_dc_flush(aligned_start, aligned_size);
			}
		}
		break;
		case SFLASH_CMD_READ_DATA:
		{
			uint32_t dst_addr = ((wbuf[1] << 16) | (wbuf[2] << 8)|( wbuf[3] << 0));

			//must be flush


			status = rom_xpi_nor_read(m_drv->xpi_base, xpi_xfer_channel_auto,\
						 &m_drv->s_xpi_nor_config, (uint32_t*)rbuf, dst_addr, rlen);
			
			if (l1c_ic_is_enabled() || l1c_dc_is_enabled()) 
			{

				sec_core_img_sys_addr = core_local_mem_to_sys_address(HPM_CORE1, (uint32_t)(dst_addr + FLASH_ADDR_BASE));

	            aligned_start = HPM_L1C_CACHELINE_ALIGN_DOWN(sec_core_img_sys_addr);
	            aligned_end   = HPM_L1C_CACHELINE_ALIGN_UP(sec_core_img_sys_addr + rlen);
	            aligned_size  = aligned_end - aligned_start;
	            l1c_dc_flush(aligned_start, aligned_size);
				l1c_dc_flush_all();
			}

			//must be flush
			if (l1c_ic_is_enabled() || l1c_dc_is_enabled()) 
			{

				sec_core_img_sys_addr = core_local_mem_to_sys_address(HPM_CORE1, (uint32_t)(rbuf));

	            aligned_start = HPM_L1C_CACHELINE_ALIGN_DOWN(sec_core_img_sys_addr);
	            aligned_end   = HPM_L1C_CACHELINE_ALIGN_UP(sec_core_img_sys_addr + rlen);
	            aligned_size  = aligned_end - aligned_start;
	            l1c_dc_flush(aligned_start, aligned_size);
				l1c_dc_flush_all();
			}
		
		}
		break;
	
	}

	
	if (status != status_success)
	{
		return SERVO_NG;
	}
	else 
	{
		return SERVO_OK;
	}
	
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



