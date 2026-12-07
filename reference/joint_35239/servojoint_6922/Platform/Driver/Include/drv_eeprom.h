#ifndef __DRV_EEPROM_H
#define __DRV_EEPROM_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "hpm_spi_drv.h"

#ifdef __cplusplus
extern "C" {
#endif


#define EEPROM0_ADDR (0x50)


typedef struct drv_eeprom_data
{

	//IIC
    uint8_t         slave_addr;
	I2C_Type*       i2c_base;
	uint32_t        i2c_clock;
	clock_name_t    i2c_clock_name;


}drv_eeprom_data_t;






int16_t drv_eeprom_init(void);

#ifdef __cplusplus
}
#endif

#endif


