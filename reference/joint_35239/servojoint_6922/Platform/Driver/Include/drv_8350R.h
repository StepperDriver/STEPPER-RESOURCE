#ifndef __DRV_8305R_H
#define __DRV_8305R_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "hpm_spi_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DRV8350_SCLK_FREQ_MAX (1000000)

#define DRV8350_ENABLE_OUTPUT_LEVEL		(1)
#define DRV8350_DISABLE_OUTPUT_LEVEL	(0)

typedef struct drv_8305_data
{
	//spi
	SPI_Type * spi_base;
	uint32_t spi_clock;
	clock_name_t spi_clock_name;
	spi_control_config_t control_config;
	uint8_t cs_index;

    //CS
    uint32_t cs_gpio_index;
	uint8_t  cs_pin;
	
	//gpio
	GPIO_Type * gpio_base;
	uint32_t ioc_index;
	uint32_t gpio_index;
	uint8_t  pin;


}drv_8305_data_t;







int16_t drv_8350s_init(void);

#ifdef __cplusplus
}
#endif

#endif