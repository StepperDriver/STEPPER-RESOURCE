/*
 * motor_pwm.c - 3-phase motor PWM (PWMv2) for HPM6E00EVK RevB
 *
 * PWM1 P0~P5 -> PE08~PE13 (init_pwm1_pins), 20 kHz, 6 independent channels.
 * Center-aligned scheme with shadow registers: each channel uses 2 cmp
 * (center +/- duty), same math as the SDK BLDC sample pwm_duty_set().
 *
 * Note: pwm_channel_t / pwm_counter_t / pwm_logic_* / pwm_fault_* come from
 * hpm_pwmv2_drv.h. This project has no hpm_pwm_regs.h, so the legacy pwm_ API
 * cannot be used for HPM6E00.
 *
 * NOTE: not used by main() yet, kept for later motor integration.
 */
#include "board.h"
#include "hpm_pwmv2_drv.h"
#include "hpm_clock_drv.h"
#include "motor_pwm.h"

#define MOTOR_PWM          HPM_PWM1
#define MOTOR_PWM_CLK_NAME clock_pwm1
#define MOTOR_PWM_FREQ_HZ  (20000U)

/* pwmv2_cmp_config_t.mode: 0 = output compare (same value as legacy API) */
#define PWM_CMP_MODE_OUTPUT_COMPARE (0U)

static uint32_t s_reload;

/* cmp index map: channel ch uses cmp[2*ch] (set) and cmp[2*ch+1] (clear) */
#define CMP_IDX_RISE(ch)        ((uint8_t)((ch) * 2U))
#define SHADOW_IDX_CMP(cmp_idx) ((uint8_t)((cmp_idx) + 1U)) /* shadow0 = reload */

float motor_pwm_init(void)
{
    pwmv2_config_t pwm_cfg;
    pwmv2_cmp_config_t cmp_cfg[2];
    uint32_t clk;
    uint32_t ch;

    /* Pin mux + clock */
    init_pwm1_pins();
    clock_add_to_group(MOTOR_PWM_CLK_NAME, 0);

    clk = clock_get_frequency(MOTOR_PWM_CLK_NAME);
    if (clk == 0U) {
        return 0.0f;
    }
    s_reload = clk / MOTOR_PWM_FREQ_HZ - 1U;

    /* reload value lives in shadow0 */
    pwmv2_shadow_register_unlock(MOTOR_PWM);
    pwmv2_set_shadow_val(MOTOR_PWM, PWMV2_SHADOW_INDEX(0), s_reload, 0, false);

    pwmv2_get_default_config(&pwm_cfg);
    pwm_cfg.enable_output = true;
    pwm_cfg.invert_output = false;
    pwm_cfg.enable_four_cmp = false;
    pwm_cfg.enable_async_fault = false;
    pwm_cfg.enable_sync_fault = false;
    pwm_cfg.logic = pwm_logic_four_cmp_or;
    pwm_cfg.fault_mode = pwm_fault_output_0;
    pwm_cfg.fault_recovery_trigger = pwm_fault_recovery_immediately;
    pwm_cfg.force_trigger = pwm_force_none;
    pwm_cfg.update_polarity_time = pwm_shadow_register_output_polarity_on_shlk;

    for (ch = 0; ch < MOTOR_PWM_CH_NUM; ch++) {
        /* 50% initial value: center +/- reload/4 */
        cmp_cfg[0] = (pwmv2_cmp_config_t){0};
        cmp_cfg[1] = (pwmv2_cmp_config_t){0};
        cmp_cfg[0].mode = PWM_CMP_MODE_OUTPUT_COMPARE;
        cmp_cfg[1].mode = PWM_CMP_MODE_OUTPUT_COMPARE;
        cmp_cfg[0].cmp_source = cmp_value_from_shadow_val;
        cmp_cfg[1].cmp_source = cmp_value_from_shadow_val;
        cmp_cfg[0].cmp_use_counter = pwm_counter_0;
        cmp_cfg[1].cmp_use_counter = pwm_counter_0;
        cmp_cfg[0].cmp = (s_reload >> 2);
        cmp_cfg[1].cmp = (s_reload >> 2) + (s_reload >> 1);

        (void)pwmv2_setup_waveform(MOTOR_PWM, (pwm_channel_t)ch, &pwm_cfg,
                                   CMP_IDX_RISE(ch), cmp_cfg, 2);
    }

    pwmv2_issue_shadow_register_lock_event(MOTOR_PWM);
    pwmv2_start_pwm_output(MOTOR_PWM, pwm_counter_0);

    return (float)clk / (float)(s_reload + 1U);
}

void motor_pwm_set_duty(uint8_t ch, float duty_percent)
{
    uint32_t half_cycle;
    uint32_t cmp_half;

    if (ch >= MOTOR_PWM_CH_NUM) {
        return;
    }
    if (duty_percent < 0.0f) {
        duty_percent = 0.0f;
    }
    if (duty_percent > 100.0f) {
        duty_percent = 100.0f;
    }

    /* Same as the SDK sample: center +/- (duty * reload / 2) */
    half_cycle = s_reload >> 1;
    cmp_half = (uint32_t)(((float)s_reload * duty_percent) / 200.0f);

    pwmv2_shadow_register_unlock(MOTOR_PWM);
    pwmv2_set_shadow_val(MOTOR_PWM, SHADOW_IDX_CMP(CMP_IDX_RISE(ch)),
                         half_cycle - cmp_half, 0, false);
    pwmv2_set_shadow_val(MOTOR_PWM, SHADOW_IDX_CMP(CMP_IDX_RISE(ch) + 1U),
                         half_cycle + cmp_half, 0, false);
    pwmv2_issue_shadow_register_lock_event(MOTOR_PWM);
}

uint32_t motor_pwm_get_reload(void)
{
    return s_reload;
}
