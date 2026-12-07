/*
 * led.c - On-board RGB LED PWM driver (HPM6E00EVK RevB)
 *
 * Follows the SDK sample samples/rgb_led/src/rgb_led.c (config_pwm):
 *   - channel ch uses counter = ch/2, cmp1 = 2*ch, cmp2 = 2*ch+1
 *   - each channel owns 3 consecutive shadow registers: reload / cmp1 / cmp2
 *   - counter reload source and both cmp sources must be bound to the shadows
 *   - LED is active high while PWMv2 outputs high at cmp1 == 0, so invert output
 * Brightness = cmp1 / reload.
 */
#include "board.h"
#include "hpm_pwmv2_drv.h"
#include "hpm_clock_drv.h"
#include "led.h"

#define LED_PWM_FREQ_HZ (20000U)

typedef struct {
    PWMV2_Type *pwm;
    clock_name_t clk_name;
    pwm_channel_t ch;
    uint8_t shadow_base;   /* reload = base, cmp1 = base+1, cmp2 = base+2 */
    uint32_t reload;
} led_chan_t;

static led_chan_t s_led[3] = {
    { HPM_PWM1, clock_pwm1, pwm_channel_6, 0U, 0U },   /* R: PE14 */
    { HPM_PWM1, clock_pwm1, pwm_channel_7, 3U, 0U },   /* G: PE15 */
    { HPM_PWM0, clock_pwm0, pwm_channel_4, 0U, 0U },   /* B: PE04 */
};

/* on/off per channel (R/G/B) for each color */
static const uint8_t s_color_tbl[LED_COLOR_MAX][3] = {
    { 0, 0, 0 },   /* OFF     */
    { 1, 0, 0 },   /* RED     */
    { 0, 1, 0 },   /* GREEN   */
    { 0, 0, 1 },   /* BLUE    */
    { 1, 1, 0 },   /* YELLOW  */
    { 0, 1, 1 },   /* CYAN    */
    { 1, 0, 1 },   /* MAGENTA */
    { 1, 1, 1 },   /* WHITE   */
};

static void led_chan_init(led_chan_t *cfg)
{
    PWMV2_Type *pwm = cfg->pwm;
    pwm_counter_t counter = (pwm_counter_t)(cfg->ch / 2U);
    uint8_t cmp1 = (uint8_t)(cfg->ch * 2U);
    uint8_t cmp2 = (uint8_t)(cfg->ch * 2U + 1U);
    uint8_t shd_reload = cfg->shadow_base;
    uint8_t shd_cmp1 = (uint8_t)(cfg->shadow_base + 1U);
    uint8_t shd_cmp2 = (uint8_t)(cfg->shadow_base + 2U);
    uint32_t reload;

    clock_add_to_group(cfg->clk_name, 0);
    reload = clock_get_frequency(cfg->clk_name) / LED_PWM_FREQ_HZ - 1U;
    cfg->reload = reload;

    pwmv2_disable_shadow_lock_feature(pwm);

    pwmv2_disable_counter(pwm, counter);
    pwmv2_reset_counter(pwm, counter);

    /* reload / cmp1 / cmp2 initial values, cmp1 = 0 means darkest */
    pwmv2_set_shadow_val(pwm, shd_reload, reload, 0, false);
    pwmv2_set_shadow_val(pwm, shd_cmp1, 0, 0, false);
    pwmv2_set_shadow_val(pwm, shd_cmp2, reload, 0, false);

    pwmv2_counter_select_data_offset_from_shadow_value(pwm, counter, shd_reload);
    pwmv2_set_reload_update_time(pwm, counter, pwm_reload_update_on_shlk);

    pwmv2_select_cmp_source(pwm, cmp1, cmp_value_from_shadow_val, shd_cmp1);
    pwmv2_cmp_update_trig_time(pwm, cmp1, pwm_shadow_register_update_on_shlk);
    pwmv2_select_cmp_source(pwm, cmp2, cmp_value_from_shadow_val, shd_cmp2);
    pwmv2_cmp_update_trig_time(pwm, cmp2, pwm_shadow_register_update_on_shlk);

    pwmv2_issue_shadow_register_lock_event(pwm);

    pwmv2_counter_burst_disable(pwm, counter);
    pwmv2_disable_four_cmp(pwm, (pwm_channel_t)HPM_NUM_TO_EVEN_FLOOR(cfg->ch));

    pwmv2_enable_output_invert(pwm, cfg->ch);

    /* later cmp1 updates take effect at reload */
    pwmv2_cmp_update_trig_time(pwm, cmp1, pwm_shadow_register_update_on_reload);

    pwmv2_channel_enable_output(pwm, cfg->ch);
    pwmv2_enable_counter(pwm, counter);
    pwmv2_start_pwm_output(pwm, counter);
}

void led_init(void)
{
    uint32_t i;

    init_led_pins_as_pwm();
    for (i = 0; i < 3U; i++) {
        led_chan_init(&s_led[i]);
    }
}

void led_set_rgb(float r, float g, float b)
{
    float duty[3];
    uint32_t i;

    duty[0] = r;
    duty[1] = g;
    duty[2] = b;

    for (i = 0; i < 3U; i++) {
        float d = duty[i];
        uint32_t value;

        if (d < 0.0f) {
            d = 0.0f;
        }
        if (d > 100.0f) {
            d = 100.0f;
        }

        value = (uint32_t)(((float)s_led[i].reload * d) / 100.0f);
        pwmv2_set_shadow_val(s_led[i].pwm, (uint8_t)(s_led[i].shadow_base + 1U), value, 0, false);
        pwmv2_issue_shadow_register_lock_event(s_led[i].pwm);
    }
}

void led_set_color(led_color_t color, float level)
{
    if (color >= LED_COLOR_MAX) {
        color = LED_OFF;
    }
    led_set_rgb(s_color_tbl[color][0] ? level : 0.0f,
                s_color_tbl[color][1] ? level : 0.0f,
                s_color_tbl[color][2] ? level : 0.0f);
}

void led_all_on(void)
{
    led_set_rgb(100.0f, 100.0f, 100.0f);
}

void led_off(void)
{
    led_set_rgb(0.0f, 0.0f, 0.0f);
}
