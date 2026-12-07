#ifndef __DRV_PULIN_H
#define __DRV_PULIN_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hal_pulse_input.h"
#include "hpm_clock_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct drv_pulin_data
{

	//pulse output index
	uint8_t index;
    hal_pulin_cfg_t cfg;
    TRGM_Type * trgm_base;

    QEIV2_Type * qei_base;
    uint8_t      qei_in;
    uint8_t      plb_out;

	//gpio for abz fault
	GPIO_Type * gpio_base;
	uint32_t ioc_index;
	uint32_t gpio_index;
	uint8_t  pin;

    //position
    uint32_t pos_in;
    uint32_t pos_lst;

}drv_pulin_data_t;









int16_t drv_pulin_init(void);


#ifdef __cplusplus
}
#endif

#endif



