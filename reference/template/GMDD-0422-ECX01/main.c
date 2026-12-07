/*
 * main.c - GMDD-0422-ECX01 LED blink demo (S1/S2)
 *
 * After clock setup, GPTMR0 generates a 1ms tick and the LED toggles
 * every 500ms. LED temporarily uses the EVK's PE15 (active high); once
 * the ECX01 schematic arrives, only the LED_* macros need updating.
 */
#include "hpm_soc.h"
#include "hpm_clock_drv.h"
#include "hpm_gptmr_drv.h"
#include "hpm_gpio_drv.h"
#include "hpm_interrupt.h"

/* LED: PE15 / HPM_GPIO0 / GPIOE, active high */
#define LED_GPIO            HPM_GPIO0
#define LED_PORT            GPIO_DI_GPIOE
#define LED_PIN             (15u)
#define LED_ON_LEVEL        (1u)
#define LED_IOC_PAD         IOC_PAD_PE15
#define LED_IOC_FUNC        IOC_PE15_FUNC_CTL_GPIO_E_15
#define LED_TOGGLE_MS       (500u)

#define TICK_GPTMR          HPM_GPTMR0
#define TICK_GPTMR_IRQn     IRQn_GPTMR0
#define TICK_IRQ_PRIORITY   (1u)

volatile uint32_t g_tick_1ms;   /* debugger watch point */

static void led_init(void)
{
    HPM_IOC->PAD[LED_IOC_PAD].FUNC_CTL = LED_IOC_FUNC;   /* mux pad to GPIO */
    gpio_set_pin_output_with_initial(LED_GPIO, LED_PORT, LED_PIN, !LED_ON_LEVEL);
}

static void tick_timer_init(void)
{
    gptmr_channel_config_t cfg;
    uint32_t reload;

    clock_add_to_group(clock_gptmr0, 0);
    reload = clock_get_frequency(clock_gptmr0) / 1000u;   /* 1ms */

    gptmr_channel_get_default_config(TICK_GPTMR, &cfg);
    cfg.reload = reload;
    gptmr_channel_config(TICK_GPTMR, 0, &cfg, false);

    gptmr_clear_status(TICK_GPTMR, GPTMR_CH_RLD_STAT_MASK(0));
    gptmr_enable_irq(TICK_GPTMR, GPTMR_CH_RLD_IRQ_MASK(0)); 
    intc_m_enable_irq_with_priority(TICK_GPTMR_IRQn, TICK_IRQ_PRIORITY);

    gptmr_start_counter(TICK_GPTMR, 0);
}

SDK_DECLARE_EXT_ISR_M(TICK_GPTMR_IRQn, isr_tick_1ms)
void isr_tick_1ms(void)
{
    gptmr_clear_status(TICK_GPTMR, GPTMR_CH_RLD_STAT_MASK(0));
    g_tick_1ms++;
}

int main(void)
{
    uint32_t last_toggle = 0;

    clock_add_to_group(clock_cpu0, 0);
    clock_add_to_group(clock_gpio, 0);
    led_init();                 /* start dark to avoid a power-on flash */
    tick_timer_init();

    while (1) {
        if ((uint32_t)(g_tick_1ms - last_toggle) >= LED_TOGGLE_MS) {
            last_toggle = g_tick_1ms;
            gpio_toggle_pin(LED_GPIO, LED_PORT, LED_PIN);
        }
    }

    return 0;
}
