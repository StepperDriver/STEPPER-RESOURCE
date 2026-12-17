#ifndef __DRV_SFLASH_H
#define __DRV_SFLASH_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_romapi.h"

#ifdef __cplusplus
extern "C" {
#endif








typedef struct drv_sflash_data
{
	

	XPI_Type * xpi_base;
	xpi_nor_config_t s_xpi_nor_config;

}drv_sflash_data_t;







int16_t drv_sflash_init(void);


#ifdef __cplusplus
}
#endif

#endif
