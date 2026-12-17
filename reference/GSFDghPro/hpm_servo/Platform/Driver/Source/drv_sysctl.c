#include "drv_sysctl.h"
#include "hal_sysctl.h"
#include "misc_export.h"
#include "hpm_soc.h"
#include "hpm_interrupt.h"
#include "board.h"
#include "hpm_ppor_drv.h"
#include "hpm_l1c_drv.h"
#include "hpm_misc.h"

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
#ifdef DEBUG
    // 调试时释放core1的进入地址应为CORE1_ILM_LOCAL_BASE(向量表首个地址)，否则会导致core1调试异常
	.core1_entry = CORE1_ILM_LOCAL_BASE,
#else
    .core1_entry = CORE1_ENTRY_ADDR,
#endif
};

static hal_sysctl_t sysctl_dev;

static char *adc_dev_name = DEV_NAME_SYS;

static void _prune_unused_clocks(void)
{
	/* 两核产品代码均未引用的外设时钟，新增外设驱动前对照此清单调整 */
	static const clock_name_t unused_clk[] = {
		/* 电机外设家族：反馈/PWM 由 FPGA 承担 */
		clock_qei0, clock_qei1, clock_qei2, clock_qei3,
		clock_qeo0, clock_qeo1, clock_qeo2, clock_qeo3,
		clock_pwm0, clock_pwm1, clock_pwm2, clock_pwm3,
		clock_rdc0, clock_rdc1,
		clock_sdm0, clock_sdm1,
		clock_plb0, clock_sei0,
		clock_mtg0, clock_mtg1,
		clock_vsc0, clock_vsc1,
		clock_clc0, clock_clc1,
		/* 杂项安全/加速器 */
		clock_cmp0, clock_cmp1, clock_cmp2, clock_cmp3,
		clock_mbx0, clock_mbx1,
		clock_lobs, clock_rng, clock_sdp, clock_pka, clock_kman,
		clock_ffa0, clock_ntmr0,
		clock_ref0, clock_ref1,
		clock_tsn1, clock_tsn2, clock_tsn3,
		clock_crc0,
		/* 存储器/接口 */
		clock_femc,
		clock_i2c0, clock_i2c1, clock_i2c3,
		clock_adc0, clock_adc1,
		clock_gptmr2, clock_gptmr5, clock_gptmr6, clock_gptmr7,
	};

	for (uint32_t i = 0; i < sizeof(unused_clk) / sizeof(unused_clk[0]); i++) {
		clock_disable(unused_clk[i]);
	}
}

int16_t drv_sysctl_init(void)
{
	//init clock
	board_init_clock();
	_prune_unused_clocks();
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
