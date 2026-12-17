#include "drv_sysctl.h"
#include "hal_sysctl.h"
#include "misc_export.h"
#include "hal_data.h"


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
	.rsvd = 1,
};

static hal_sysctl_t sysctl_dev;

static char *adc_dev_name = DEV_NAME_SYS;




int16_t drv_sysctl_init(void)
{
	//init clock
	hal_sysctl_register(&sysctl_dev, adc_dev_name, &_ops, &sysdrv_data);

	return SERVO_OK;
}






static int16_t _enable_interrupt(hal_sysctl_t *const me)
{
	(void)me;

    //config external irq & Enable interrupt. */
    R_ICU_ExternalIrqOpen(&g_external_irq8_ctrl,&g_external_irq8_cfg);
    R_ICU_ExternalIrqOpen(&g_external_irq1_ctrl,&g_external_irq1_cfg);
    R_CMT_Open(&g_timer0_ctrl, &g_timer0_cfg);

    /* Enable the external interrupt. */
    /* Enable not required when used with ELC or DMAC. */
    R_ICU_ExternalIrqEnable(&g_external_irq8_ctrl);
    R_ICU_ExternalIrqEnable(&g_external_irq1_ctrl);

    /* Start the timer. */
    (void) R_CMT_Start(&g_timer0_ctrl);

    __enable_irq();

    __asm volatile ("cpsie i");
    __asm volatile ("isb");

	return SERVO_OK;
}



static int16_t _disable_interrupt(hal_sysctl_t *const me)
{
	(void)me;

    R_ICU_ExternalIrqClose(&g_external_irq8_ctrl);
    R_ICU_ExternalIrqClose(&g_external_irq1_ctrl);

    R_CMT_Close(&g_timer0_ctrl);

    R_ICU_ExternalIrqDisable(&g_external_irq8_ctrl);
    R_ICU_ExternalIrqDisable(&g_external_irq1_ctrl);

    R_CMT_Stop(&g_timer0_ctrl);


    __disable_irq();

    __asm volatile ("cpsid i");
    __asm volatile ("isb");

	return SERVO_OK;
}


static int16_t _reset(hal_sysctl_t *const me,int8_t core)
{
	/*Disable protect*/
	R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_LPC_RESET);
	__asm volatile ("isb");

	switch (core)
	{
		case 0:
			/*Reset CPU1*/
			R_BSP_CPUReset(BSP_RESET_CPU1);

			/*Reset CPU0 in Boot Mode*/
			R_BSP_SystemReset();
		break;

		case 1:
		/*Reset CPU1*/
			R_BSP_CPUReset(BSP_RESET_CPU1);
		break;
	}

	return SERVO_OK;
}



static int16_t _release(hal_sysctl_t *const me,int8_t core)
{

	drv_sysctrl_data_t *drv_data = (drv_sysctrl_data_t *)me->base.driver_data;

	switch (core) {

		case 1:
 #if (CFG_OPERATING_CORE_MODE == DUAL_CORE)

			R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_LPC_RESET);
			__asm volatile ("isb");

			//TODO: Release core1 from Reset status
			R_BSP_CPUResetRelease(BSP_RESET_CPU1);

			R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_LPC_RESET);
			__asm volatile ("isb");
#endif
		break;
		default:

		break;

	}
	return SERVO_OK;
}


static int16_t _jump(hal_sysctl_t *const me,uint32_t addr)
{
	(void)me;


	return SERVO_OK;
}
