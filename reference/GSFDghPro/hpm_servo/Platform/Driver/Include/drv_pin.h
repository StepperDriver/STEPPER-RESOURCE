#ifndef __DRV_PIN_H
#define __DRV_PIN_H


#include "misc_basic.h"
#include "hpm_soc.h"


#ifdef __cplusplus
extern "C" {
#endif





typedef struct drv_pin_data
{

	GPIO_Type * base;

	uint32_t ioc_index;

	uint8_t mode;

	uint32_t gpio_index;
	uint8_t  pin;
	uint8_t  default_level;
    uint8_t  int_flag;
    uint8_t  trigger;
    uint32_t irq;
    uint32_t priority;


}drv_pin_data_t;






int16_t drv_pin_init(void);

#ifdef __cplusplus
}
#endif

#endif
