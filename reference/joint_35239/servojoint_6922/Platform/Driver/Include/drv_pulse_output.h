#ifndef __DRV_PULOUT_H
#define __DRV_PULOUT_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hal_pulse_output.h"
#include "hpm_clock_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct drv_pulout_data
{

	//pulse output index
	uint8_t index;
    hal_pulout_cfg_t cfg;

    QEOV2_Type *    base;
    clock_name_t    clock_name;
    TRGM_Type *     trgm_base;

    uint32_t        dest;
    uint32_t        src;

}drv_pulout_data_t;









int16_t drv_pulout_init(void);


#ifdef __cplusplus
}
#endif

#endif



