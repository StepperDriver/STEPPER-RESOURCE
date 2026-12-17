#ifndef __DRV_FRAM_H
#define __DRV_FRAM_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "hpm_spi_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

//FRAM heighest communcation frequency 10MHz
#define FRAM_SCLK_FREQ_MAX	(80000000UL)


typedef struct drv_fram_data
{

	//SPI
	SPI_Type * spi_base;
	uint32_t spi_clock;
	clock_name_t spi_clock_name;
	uint8_t cs_index;
	spi_control_config_t spi_ctrl;

	//GPIO
	GPIO_Type * gpio_base;
	uint32_t gpio_index;
	uint8_t  pin;

}drv_fram_data_t;






int16_t drv_fram_init(void);

#ifdef __cplusplus
}
#endif

#endif
