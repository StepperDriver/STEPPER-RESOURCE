#ifndef __DRV_TIMER_H
#define __DRV_TIMER_H


#include "misc_basic.h"
#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "hpm_gptmr_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TIMER_IRQ_BASE		HPM_GPTMR0
#define TIMER_IRQn			IRQn_GPTMR0
#define TIMER_IRQ_CHANNEL	(0)

//#define ALARM_IRQ_BASE		HPM_GPTMR1
//#define ALARM_IRQn			IRQn_GPTMR1
//#define ALARM_IRQ_CHANNEL	(0)

typedef struct drv_timer_data
{

	GPTMR_Type *timer_base;

	uint8_t     timer_channel;
	uint8_t     timer_irqn;
	uint8_t     irq_priority;
	clock_name_t clock_name;
	uint32_t    period;			//us

}drv_timer_data_t;













int16_t drv_timer_init(void);

#ifdef __cplusplus
}
#endif

#endif
