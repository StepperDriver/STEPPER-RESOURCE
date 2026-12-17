#include "gs_enc.h"
#include "gs_hw_inventory.h"
#include "gs_caps.h"
#include "gs_param_store.h"
#include "gs_cfg.h"
#include "gs_dev_apply.h"
#include "gs_od_write.h"
#include <stdio.h>

static void dump_hw(void)
{
    const gs_hw_caps_t *caps = gs_hw_get_caps();
    printf("HW caps: gpio_in=%u gpio_out=%u adc=%u enc=%u\n",
           (unsigned)caps->gpio_in, (unsigned)caps->gpio_out,
           (unsigned)caps->adc_ch, (unsigned)caps->enc_ch);

    printf("Inventory count: GPIO=%lu ADC=%lu ENC=%lu\n",
           (unsigned long)gs_hw_count(GS_HW_GPIO),
           (unsigned long)gs_hw_count(GS_HW_ADC),
           (unsigned long)gs_hw_count(GS_HW_ENCODER));
}


static void dump_enc0_props(void)
{
    const gs_dev_instance_t *dev = gs_dev_find(GS_DRV_CLASS_AXIS1_FIRST_ENCODER, 0u);
    if (!dev || !dev->props)
    {
        printf("enc0 props: none\n");
        return;
    }

    uint16_t t16;
    uint32_t u32;
    if (gs_prop_get_u16(dev->props, GS_PROP_ENC_TYPE, &t16) == 0)
        printf("enc0 prop: type=%u\n", (unsigned)t16);
    if (gs_prop_get_u32(dev->props, GS_PROP_CPR, &u32) == 0)
        printf("enc0 prop: cpr(default)=%lu\n", (unsigned long)u32);
    {
        uint32_t eff;
        if (gs_cfg_get_u32(dev, GS_PROP_CPR, &eff) == 0)
            printf("enc0 effective: cpr=%lu\n", (unsigned long)eff);
    }
}

static void dump_caps_snapshot(void)
{
    const gs_caps_snapshot_t *c = gs_caps_get();
    printf("Caps v%u: feat0=0x%08lx DI=%u DO=%u AI=%u ENC=%u\n",
           (unsigned)c->caps_version,
           (unsigned long)c->feature_bits0,
           (unsigned)c->di_count,
           (unsigned)c->do_count,
           (unsigned)c->ai_count,
           (unsigned)c->enc_count);
}

int example_main(void)
{
    gs_param_store_init();

    dump_hw();

    /* Build a one-time snapshot for OD/CoE reads */
    gs_caps_init_snapshot();
    dump_caps_snapshot();
    dump_enc0_props();

    /* Demo: emulate OD/CoE write: persist + apply (safe re-init) */
    (void)gs_od_write_u32((uint16_t)GS_DRV_CLASS_AXIS1_FIRST_ENCODER, 0u, 0u,(uint16_t)GS_PROP_CPR, 4096u);


    gs_enc_handle_t h;

    /* Option B: create by device instance table (device-tree like) */
    if (gs_enc_handle_create_from_instance(&h, 0u,0u) == GS_ENC_OK)
    {
        printf("created from device table: instance=0 drv=%s\n", (h.drv && h.drv->name) ? h.drv->name : "null");
        gs_enc_handle_destroy(&h);
    }

    /* Option A: create by explicit cfg */
    gs_enc_cfg_t cfg = {
        .enc_type = 0,        /* IDLE */
    };

    if (gs_enc_handle_create(&h, (gs_axis_id_t)0, &cfg) != GS_ENC_OK)
    {
        printf("create failed\n");
        return 1;
    }

    (void)gs_enc_start(&h);

    for (int i = 0; i < 3; ++i)
    {
        if (gs_enc_poll(&h) == GS_ENC_OK)
        {
            printf("sample=%lu pos_raw=%ld status=0x%04x drv=%s\n",
                   (unsigned long)h.st.sample_cnt,
                   (long)h.st.pos_raw,
                   (unsigned)h.st.status,
                   (h.drv && h.drv->name) ? h.drv->name : "null");
        }
    }

    (void)gs_enc_stop(&h);
    gs_enc_handle_destroy(&h);
    return 0;
}
