/*****************************************************************
File:        hal_sflash.h
Summary:     serial flash peripheral abstraction layer
			 Serial Flash Discoverable Parameter(SFDP)
Autor:       zhang.dechong
Date:        2024/9/1
Amendment record:
*****************************************************************/
#ifndef __HAL_SFLASH_H
#define __HAL_SFLASH_H

#include "hal_device.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/* dummy data count for fast read data and etc */
#ifndef SFLASH_READ_DUMMY_BYTE_CNT
	#ifdef SFLASH_USING_FAST_READ
	#define SFLASH_READ_DUMMY_BYTE_CNT                       1
	#else
	#define SFLASH_READ_DUMMY_BYTE_CNT                       0
	#endif
#endif


/*
 * all defined supported command
 */
#ifndef SFLASH_CMD_WRITE_ENABLE
#define SFLASH_CMD_WRITE_ENABLE                          0x06
#endif

#ifndef SFLASH_CMD_WRITE_DISABLE
#define SFLASH_CMD_WRITE_DISABLE                         0x04
#endif

#ifndef SFLASH_CMD_READ_STATUS_REGISTER
#define SFLASH_CMD_READ_STATUS_REGISTER                  0x05
#endif

#ifndef SFLASH_VOLATILE_SR_WRITE_ENABLE
#define SFLASH_VOLATILE_SR_WRITE_ENABLE                  0x50
#endif

#ifndef SFLASH_CMD_WRITE_STATUS_REGISTER
#define SFLASH_CMD_WRITE_STATUS_REGISTER                 0x01
#endif

#ifndef SFLASH_CMD_PAGE_PROGRAM
#define SFLASH_CMD_PAGE_PROGRAM                          0x02
#endif

#ifndef SFLASH_CMD_AAI_WORD_PROGRAM
#define SFLASH_CMD_AAI_WORD_PROGRAM                      0xAD
#endif

#ifndef SFLASH_CMD_ERASE_CHIP
#define SFLASH_CMD_ERASE_CHIP                            0xC7
#endif

#ifndef SFLASH_CMD_READ_DATA
#define SFLASH_CMD_READ_DATA                             0x03
#endif

#ifndef SFLASH_CMD_FAST_READ_DATA
#define SFLASH_CMD_FAST_READ_DATA                        0x0B
#endif

#ifndef SFLASH_CMD_DUAL_OUTPUT_READ_DATA
#define SFLASH_CMD_DUAL_OUTPUT_READ_DATA                 0x3B
#endif

#ifndef SFLASH_CMD_DUAL_IO_READ_DATA
#define SFLASH_CMD_DUAL_IO_READ_DATA                     0xBB
#endif

#ifndef SFLASH_CMD_QUAD_IO_READ_DATA
#define SFLASH_CMD_QUAD_IO_READ_DATA                     0xEB
#endif

#ifndef SFLASH_CMD_QUAD_OUTPUT_READ_DATA
#define SFLASH_CMD_QUAD_OUTPUT_READ_DATA                 0x6B
#endif

#ifndef SFLASH_CMD_MANUFACTURER_DEVICE_ID
#define SFLASH_CMD_MANUFACTURER_DEVICE_ID                0x90
#endif

#ifndef SFLASH_CMD_JEDEC_ID
#define SFLASH_CMD_JEDEC_ID                              0x9F
#endif

#ifndef SFLASH_CMD_READ_UNIQUE_ID
#define SFLASH_CMD_READ_UNIQUE_ID                        0x4B
#endif

#ifndef SFLASH_CMD_READ_SFDP_REGISTER
#define SFLASH_CMD_READ_SFDP_REGISTER                    0x5A
#endif

#ifndef SFLASH_CMD_ENABLE_RESET
#define SFLASH_CMD_ENABLE_RESET                          0x66
#endif

#ifndef SFLASH_CMD_RESET
#define SFLASH_CMD_RESET                                 0x99
#endif

#ifndef SFLASH_CMD_ENTER_4B_ADDRESS_MODE
#define SFLASH_CMD_ENTER_4B_ADDRESS_MODE                 0xB7
#endif

#ifndef SFLASH_CMD_EXIT_4B_ADDRESS_MODE
#define SFLASH_CMD_EXIT_4B_ADDRESS_MODE                  0xE9
#endif


#ifndef SFLASH_CMD_READ_STATUS_REGISTER_2
#define SFLASH_CMD_READ_STATUS_REGISTER_2               0x35
#endif

#ifndef SFLASH_CMD_WRITE_STATUS_REGISTER_2
#define SFLASH_CMD_WRITE_STATUS_REGISTER_2             0X31
#endif

#ifndef SFLASH_CMD_SECTOR_ERASE_4KB
#define SFLASH_CMD_SECTOR_ERASE_4KB                    0x20
#endif


#ifndef SFLASH_WRITE_MAX_PAGE_SIZE
#define SFLASH_WRITE_MAX_PAGE_SIZE                        256
#endif

/* send dummy data for read data */
#ifndef SFLASH_DUMMY_DATA
#define SFLASH_DUMMY_DATA                                0xFF
#endif


/**
 * status register bits
 */
enum 
{
    SFLASH_STATUS_REGISTER_BUSY = (1 << 0),                  /**< busing */
    SFLASH_STATUS_REGISTER_WEL = (1 << 1),                   /**< write enable latch */
    SFLASH_STATUS_REGISTER_SRP = (1 << 7),                   /**< status register protect */
};

/**
 * flash program(write) data mode
 */
typedef enum sflash_write_mode
{
    SFLASH_WM_PAGE_256B = 1 << 0,                            /**< write 1 to 256 bytes per page */
    SFLASH_WM_BYTE = 1 << 1,                                 /**< byte write */
    SFLASH_WM_AAI = 1 << 2,                                  /**< auto address increment */
    SFLASH_WM_DUAL_BUFFER = 1 << 3,                          /**< dual-buffer write, like AT45DB series */
}sflash_write_mode_t;

/**
 * flash read data mode
 */
typedef enum sflash_qspi_read_mode 
{

    SFLASH_NORMAL_SPI_READ = 1 << 0,               /**< mormal spi read mode */
    SFLASH_DUAL_OUTPUT = 1 << 1,                   /**< qspi fast read dual output */
    SFLASH_DUAL_IO = 1 << 2,                       /**< qspi fast read dual input/output */
    SFLASH_QUAD_OUTPUT = 1 << 3,                   /**< qspi fast read quad output */
    SFLASH_QUAD_IO = 1 << 4,                       /**< qspi fast read quad input/output */

}sflash_qspi_read_mode_t;

/**
 * flash  erase state
 */
typedef enum sflash_erase_state
{
    SFLASH_ERASE_STATE_0 = 0,
    SFLASH_ERASE_STATE_1 = 0x0A,
    SFLASH_ERASE_STATE_2 = 0x0F,
    SFLASH_ERASE_STATE_3 = 0x08,
    SFLASH_ERASE_STATE_4 = 0x0E,
    SFLASH_ERASE_STATE_5 = 0x0C,

}sflash_erase_state_t;

/**
 * QSPI flash read cmd format
 */
typedef struct sflash_qspi_read_cmd_format{

    uint8_t instruction;
    uint8_t instruction_lines;
    uint8_t address_size;
    uint8_t address_lines;
    uint8_t alternate_bytes_lines;
    uint8_t dummy_cycles;
    uint8_t data_lines;

}sflash_qspi_read_cmd_format_t;



typedef struct hal_flash_desc
{

    //char *name;                                 /**< flash chip name */
    //uint8_t mf_id;                              /**< manufacturer ID */
    //uint8_t type_id;                            /**< memory type ID */
    //uint8_t capacity_id;                        /**< capacity ID */
    uint32_t capacity;                          /**< flash capacity (bytes) */
    uint16_t write_mode;                        /**< write mode @see sflash_write_mode_t */
    uint32_t erase_gran;                        /**< erase granularity (bytes) */
    uint8_t erase_gran_cmd;                     /**< erase granularity size block command */
	bool     qspi_read;							/**< fast read enable */
	uint16_t read_mode;							/**< read mode @see sflash_qspi_read_cmd_format_t */
	uint32_t delay_time;						/**< delay time for retry */
    uint32_t addr_base;                         /**< flash start address */
    uint16_t page_size;                         /**< flash one page size */

}hal_flash_desc_t;
  
typedef struct hal_sflash
{
    hal_device_t base;
    hal_flash_desc_t *desc;
	
	bool addr_in_4byte;							/**< flash is in 4-Byte addressing */
	
	sflash_qspi_read_cmd_format_t qread_format;	/**< Qspi read format*/

    uint32_t addr_llim;                         /**< the range of writeable region*/
    uint32_t addr_ulim;                         /**< the range of writeable region*/

    const struct hal_sflash_ops *ops;			/**< flash operation function pointer from driver*/
  
}hal_sflash_t;
  
typedef struct hal_sflash_ops
{

    void (*delay)(void);
	int16_t(*wr)(hal_sflash_t *const me,const uint8_t *wbuf,uint32_t wlen,uint8_t *rbuf,uint32_t rlen);
	int16_t(*qspi_read)(hal_sflash_t *const me,uint32_t addr,sflash_qspi_read_cmd_format_t *qread_format,uint8_t *rbuf,uint32_t rlen);
   
}hal_sflash_ops_t;


int16_t hal_sflash_register(hal_sflash_t * const me, const char *name,hal_flash_desc_t *m_desc,
                        const hal_sflash_ops_t *ops, void *driver_data);


//flash status register operation function
int16_t hal_sflash_write_status(hal_device_t *m_device, bool is_volatile, uint8_t status);
int16_t hal_sflash_read_status(hal_device_t *m_device, uint8_t *status);
int16_t hal_sflash_fast_read_enable(hal_device_t *m_device, uint8_t data_lines);
int16_t hal_sflash_get_erase_block(hal_device_t *m_device, uint32_t* block);

//flash operation function 
int16_t hal_sflash_chip_erase(hal_device_t *m_device);
int16_t hal_sflash_erase(hal_device_t *m_device,uint32_t addr,uint32_t size);
int16_t hal_sflash_erase_sector(hal_device_t *m_device,uint32_t addr,uint32_t num);
int16_t hal_sflash_read(hal_device_t *m_device,uint32_t addr ,uint8_t *data,uint32_t size);
int16_t hal_sflash_write(hal_device_t *m_device,uint32_t addr , const uint8_t *data,uint32_t len);
int16_t hal_sflash_erase_write(hal_device_t *m_device,uint32_t addr , const uint8_t *data,uint32_t len);
int16_t hal_sflash_wait_busy(hal_device_t *m_device);

int16_t hal_sflash_erase_sector_nonblock(hal_device_t *m_device,uint32_t addr);
int16_t hal_sflash_write_nonblock(hal_device_t *m_device,uint32_t addr , const uint8_t *data,uint32_t len);


#ifdef __cplusplus
}
#endif

#endif
