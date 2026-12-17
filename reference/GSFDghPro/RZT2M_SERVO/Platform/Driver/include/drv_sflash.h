#ifndef __DRV_SFLASH_H
#define __DRV_SFLASH_H


#include "misc_basic.h"
#include "r_xspi_qspi.h"

#ifdef __cplusplus
extern "C" {
#endif








typedef struct drv_sflash_data
{
	xspi_qspi_instance_ctrl_t *ctrl;
    spi_flash_cfg_t const *cfg;

}drv_sflash_data_t;







int16_t drv_sflash_init(void);


#ifdef __cplusplus
}
#endif

#endif
