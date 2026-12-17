#ifndef __DRV_FRAM_H
#define __DRV_FRAM_H


#include "misc_basic.h"
#include "hal_data.h"

#ifdef __cplusplus
extern "C" {
#endif

//FRAM heighest communcation frequency 10MHz
#define FRAM_SCLK_FREQ_MAX	(10000000UL)


typedef struct drv_fram_data
{

	spi_instance_ctrl_t *ctrl;
	spi_cfg_t     const *cfg;

}drv_fram_data_t;






int16_t drv_fram_init(void);

#ifdef __cplusplus
}
#endif

#endif
