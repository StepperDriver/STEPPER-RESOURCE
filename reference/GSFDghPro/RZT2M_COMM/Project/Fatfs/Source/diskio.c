/*-----------------------------------------------------------------------*/
/* Low level disk I/O module SKELETON for FatFs     (C)ChaN, 2019        */
/*-----------------------------------------------------------------------*/
/* If a working storage control module is available, it should be        */
/* attached to the FatFs via a glue function rather than modifying it.   */
/* This is an example of glue functions to attach various exsisting      */
/* storage control modules to the FatFs module with a defined API.       */
/*-----------------------------------------------------------------------*/

#include "ff.h"			/* Obtains integer types */
#include "diskio.h"		/* Declarations of disk functions */
#include "qspi_flash.h"
#include "bsp_api.h"

/* Definitions of physical drive number for each drive */
//#define DEV_RAM		0	/* Example: Map Ramdisk to physical drive 0 */
//#define DEV_MMC		1	/* Example: Map MMC/SD card to physical drive 1 */
//#define DEV_USB		2	/* Example: Map USB MSD to physical drive 2 */
#define SPI_FLASH_DISK_ID               0
#define VIRTUAL_DISK_ID            1
// #define SPI_FLASH_DISK_ID               1
// #define VIRTUAL_DISK_ID            0

#define SPI_FLASH_DISK_SECTOR_START_ADDR    0x60300000
#define SPI_FLASH_DISK_SECTOR_COUNT         256
#define SPI_FLASH_DISK_SECTOR_SIZE          4096

#define VIRTUAL_DISK_SECTOR_COUNT           250
#define VIRTUAL_DISK_SECTOR_SIZE            512
#define VIRTUAL_DISK_SIZE                   (VIRTUAL_DISK_SECTOR_COUNT * VIRTUAL_DISK_SECTOR_SIZE)

char *s_virtual_disk = NULL;

/*-----------------------------------------------------------------------*/
/* Get Drive Status                                                      */
/*-----------------------------------------------------------------------*/

DSTATUS disk_status (
	BYTE pdrv		/* Physical drive nmuber to identify the drive */
)
{
	DSTATUS stat = 0;
    uint32_t Flash_id;


	switch (pdrv) {
        case SPI_FLASH_DISK_ID :
            Flash_id = qspi_flash_read_jedec_id();
            if(Flash_id != FLASH_ID_W25Q32JV)
            {
                stat |= STA_NOINIT;
            }
            break;
        
        case VIRTUAL_DISK_ID :
            if(s_virtual_disk == NULL)
            {
                stat |= STA_NOINIT;
            }
            break;
	}

	return stat;
}



/*-----------------------------------------------------------------------*/
/* Inidialize a Drive                                                    */
/*-----------------------------------------------------------------------*/

DSTATUS disk_initialize (
	BYTE pdrv				/* Physical drive nmuber to identify the drive */
)
{
    static bool s_spi_flash_is_init = false;

	switch (pdrv) {
        case SPI_FLASH_DISK_ID :
            if(!s_spi_flash_is_init)
            {
                qspi_flash_init();
                s_spi_flash_is_init = true;
            }
            return disk_status(SPI_FLASH_DISK_ID);
        
        case VIRTUAL_DISK_ID :
            if(s_virtual_disk == NULL)
            {
                s_virtual_disk = (char *)malloc(VIRTUAL_DISK_SIZE);
                if(s_virtual_disk == NULL)
                {
                    return STA_NOINIT;
                }
                
                memset(s_virtual_disk, 0, VIRTUAL_DISK_SIZE);
            }

            return RES_OK;
	}

	return STA_NOINIT;
}



/*-----------------------------------------------------------------------*/
/* Read Sector(s)                                                        */
/*-----------------------------------------------------------------------*/

DRESULT disk_read (
	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
	BYTE *buff,		/* Data buffer to store read data */
	LBA_t sector,	/* Start sector in LBA */
	UINT count		/* Number of sectors to read */
)
//DRESULT disk_read (
//	BYTE pdrv,		/* Physical drive nmuber to identify the drive */
//	BYTE *buff,		/* Data buffer to store read data */
//	DWORD sector,	/* Start sector in LBA */
//	UINT count		/* Number of sectors to read */
//)
{
	//DRESULT res;
    int16_t ret;
    

	switch (pdrv) {
        case SPI_FLASH_DISK_ID :
            /*==============================Test==============================*/
            // TEST_IO_HIGH(3);
            /*============================Test end============================*/
            ret = qspi_flash_buffer_read(buff, (SPI_FLASH_DISK_SECTOR_START_ADDR + (sector * SPI_FLASH_DISK_SECTOR_SIZE)), (count * SPI_FLASH_DISK_SECTOR_SIZE));
            /*==============================Test==============================*/
            // TEST_IO_LOW(3);
            /*============================Test end============================*/
            return (DRESULT)ret;

        case VIRTUAL_DISK_ID :
            memcpy(buff, s_virtual_disk + (sector * VIRTUAL_DISK_SECTOR_SIZE), count * VIRTUAL_DISK_SECTOR_SIZE);
            return RES_OK;

	}


	return RES_PARERR;
}



/*-----------------------------------------------------------------------*/
/* Write Sector(s)                                                       */
/*-----------------------------------------------------------------------*/

#if FF_FS_READONLY == 0

DRESULT disk_write (
	BYTE pdrv,			/* Physical drive nmuber to identify the drive */
	const BYTE *buff,	/* Data to be written */
	LBA_t sector,		/* Start sector in LBA */
	UINT count			/* Number of sectors to write */
)
//DRESULT disk_write (
//	BYTE pdrv,			/* Physical drive nmuber to identify the drive */
//	const BYTE *buff,	/* Data to be written */
//	DWORD sector,		/* Start sector in LBA */
//	UINT count			/* Number of sectors to write */
//)
{
	
	//DRESULT res;
    int16_t ret;
        
	switch (pdrv) {
        case SPI_FLASH_DISK_ID :
            /*==============================Test==============================*/
            // TEST_IO_HIGH(3);
            /*============================Test end============================*/
            ret = qspi_flash_sector_erase((SPI_FLASH_DISK_SECTOR_START_ADDR + (sector * SPI_FLASH_DISK_SECTOR_SIZE)),count);
            ret = qspi_flash_buffer_write((uint8_t*)buff,(SPI_FLASH_DISK_SECTOR_START_ADDR + (sector * SPI_FLASH_DISK_SECTOR_SIZE)),(count * SPI_FLASH_DISK_SECTOR_SIZE));
            /*==============================Test==============================*/
            // TEST_IO_LOW(3);
            /*============================Test end============================*/
            return (DRESULT)ret;

        case VIRTUAL_DISK_ID :
            memcpy(s_virtual_disk + (sector * VIRTUAL_DISK_SECTOR_SIZE), buff, count * VIRTUAL_DISK_SECTOR_SIZE);
            return RES_OK;

	}

	return RES_PARERR;
}

#endif


/*-----------------------------------------------------------------------*/
/* Miscellaneous Functions                                               */
/*-----------------------------------------------------------------------*/

DRESULT disk_ioctl (
	BYTE pdrv,		/* Physical drive nmuber (0..) */
	BYTE cmd,		/* Control code */
	void *buff		/* Buffer to send/receive control data */
)
{
	
	//DRESULT res;
    // int16_t ret;
        
	switch (pdrv) {
        case SPI_FLASH_DISK_ID :
            switch (cmd) {
                case GET_SECTOR_COUNT: *(DWORD *)buff = (DWORD)SPI_FLASH_DISK_SECTOR_COUNT; break;
                case GET_SECTOR_SIZE:  *(WORD *)buff = SPI_FLASH_DISK_SECTOR_SIZE; break;
                case GET_BLOCK_SIZE:   *(DWORD *)buff = 1; break; // 通常为擦除块大小，这里设为1
                case CTRL_SYNC:        break;
                default: return RES_PARERR;
            }
            return RES_OK;
                
        case VIRTUAL_DISK_ID :
            switch (cmd) {
                case GET_SECTOR_COUNT: *(DWORD *)buff = (DWORD)VIRTUAL_DISK_SECTOR_COUNT; break;
                case GET_SECTOR_SIZE:  *(WORD *)buff = VIRTUAL_DISK_SECTOR_SIZE; break;
                case GET_BLOCK_SIZE:   *(DWORD *)buff = 1; break; // 内存盘没有擦除块概念
                case CTRL_SYNC:        break;
                default: return RES_PARERR;
            }
            return RES_OK;
	}

	return RES_PARERR;
}

