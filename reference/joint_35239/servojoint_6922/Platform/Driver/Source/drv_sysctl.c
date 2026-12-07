#include "drv_sysctl.h"
#include "hal_sysctl.h"
#include "misc_export.h"
#include "hpm_soc.h"
#include "hpm_interrupt.h"
#include "board.h"
#include "hpm_ppor_drv.h"
#include "hpm_l1c_drv.h"

static int16_t _enable_interrupt(hal_sysctl_t *const me);
static int16_t _disable_interrupt(hal_sysctl_t *const me);
static int16_t _reset(hal_sysctl_t *const me,int8_t core);
static int16_t _release(hal_sysctl_t *const me,int8_t core);
static int16_t _jump(hal_sysctl_t *const me,uint32_t addr);

#define SOC_ROM_API_ARG_REG (*(volatile uint32_t *)(0xF40D4000UL + 0U))
#define SOC_XPI_PERSIST_REG (*(volatile uint32_t *)(0xF40D4000UL + 4U))
#define SOC_ROM_FLAG_REG (*(volatile uint32_t *)(0xF40D4000UL + 8U))

static hal_sysctl_ops_t _ops = 
{
  .enable_interrupt  = _enable_interrupt,
  .disable_interrupt = _disable_interrupt,
  .reset             = _reset,
  .release           = _release,
  .jump              = _jump,

};

static drv_sysctrl_data_t sysdrv_data= 
{
	.base        = HPM_SYSCTL,
	.core1_entry = CORE1_ENTRY_ADDR,
};

static hal_sysctl_t sysctl_dev;

static const char *adc_dev_name = DEV_NAME_SYS;




int16_t drv_sysctl_init(void)
{
	//init clock
	board_init_clock();
	board_init_pmp();

	hal_sysctl_register(&sysctl_dev, adc_dev_name, &_ops, &sysdrv_data);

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

    disable_global_irq(CSR_MSTATUS_MIE_MASK);
    SOC_ROM_FLAG_REG = 0;                            // warning: this is rom reset flag,
    ppor_sw_reset(HPM_PPOR, 1000);

    while (1)
    {
    }


	return SERVO_OK;
}



static int16_t _release(hal_sysctl_t *const me,int8_t core)
{
	
	drv_sysctrl_data_t *drv_data = (drv_sysctrl_data_t *)me->base.driver_data;
	
	switch (core) {

		case HPM_CORE1:
			sysctl_set_cpu_entry(drv_data->base, HPM_CORE1, drv_data->core1_entry);
			sysctl_release_cpu(drv_data->base, HPM_CORE1);
		break;
		default:

		break;
	
	}
	return SERVO_OK;
}


static int16_t _jump(hal_sysctl_t *const me,uint32_t addr)
{
	(void)me;

    disable_global_irq(CSR_MSTATUS_MIE_MASK);
    disable_global_irq(CSR_MSTATUS_UIE_MASK);
    l1c_dc_writeback_all();
	l1c_dc_invalidate_all();
    l1c_dc_disable();
    l1c_ic_disable();
    fencei();
	__asm("mv a0, %0" ::"r"(addr));
    __asm("jr a0");
    // WFI();
    while (1)
    {
    }
	return SERVO_OK;
}
