#include "drv_sysctl.h"
#include "hal_sysctl.h"
#include "misc_export.h"
#include "hpm_soc.h"
#include "hpm_interrupt.h"
#include "board.h"

static int16_t _enable_interrupt(hal_sysctl_t *const me);
static int16_t _disable_interrupt(hal_sysctl_t *const me);
static int16_t _reset(hal_sysctl_t *const me,int8_t core);
static int16_t _release(hal_sysctl_t *const me,int8_t core);


static hal_sysctl_ops_t _ops = 
{
	.enable_interrupt  = _enable_interrupt,
	.disable_interrupt = _disable_interrupt,
	.reset             = _reset,
	.release           = _release,

};

static hal_sysctl_t sysctl_dev;

static const char *adc_dev_name = DEV_NAME_SYS;




int16_t drv_sysctl_init(void)
{
	//init clock
	//board_init_clock();
	clock_update_core_clock();
	board_init_pmp();

	hal_sysctl_register(&sysctl_dev, adc_dev_name, &_ops, NULL);

	return SERVO_OK;
}
MISC_INIT_SYSTEM_EXPORT(drv_sysctl_init);





static int16_t _enable_interrupt(hal_sysctl_t *const me)
{
	(void)me;

	enable_global_irq(CSR_MSTATUS_MIE_MASK);

	return SERVO_OK;
}



static int16_t _disable_interrupt(hal_sysctl_t *const me)
{
	(void)me;

	disable_global_irq(CSR_MSTATUS_MIE_MASK);

	return SERVO_OK;
}


static int16_t _reset(hal_sysctl_t *const me,int8_t core)
{
	(void)me;
	(void)core;




	return SERVO_OK;
}



static int16_t _release(hal_sysctl_t *const me,int8_t core)
{
	(void)me;
	(void)core;



	return SERVO_OK;
}

