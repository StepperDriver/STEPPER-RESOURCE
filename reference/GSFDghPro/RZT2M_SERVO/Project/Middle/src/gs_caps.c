
#include "gs_caps.h"
#include "gs_drv_registry.h"
#include <string.h>

#define GS_FEAT_MODBUS        (1u<<0)
#define GS_FEAT_MODBUS_RTU    (1u<<1)
#define GS_FEAT_MODBUS_TCP    (1u<<2)
#define GS_FEAT_AI            (1u<<3)
#define GS_FEAT_DI            (1u<<4)
#define GS_FEAT_DO            (1u<<5)
#define GS_FEAT_ENCODER       (1u<<6)
#define GS_FEAT_ENC_CAPTURE   (1u<<7)

static gs_caps_snapshot_t g_caps;

void gs_caps_init_snapshot(void)
{
    memset(&g_caps, 0, sizeof(g_caps));
    g_caps.caps_version = 1;

    const gs_hw_caps_t* caps = gs_hw_get_caps();

    g_caps.di_count = caps->gpio_in;
    g_caps.do_count = caps->gpio_out;
    g_caps.ai_count = caps->adc_ch;
    g_caps.enc_count = caps->enc_ch;

    if (g_caps.ai_count) g_caps.feature_bits0 |= GS_FEAT_AI;
    if (g_caps.di_count) g_caps.feature_bits0 |= GS_FEAT_DI;
    if (g_caps.do_count) g_caps.feature_bits0 |= GS_FEAT_DO;
    if (g_caps.enc_count) g_caps.feature_bits0 |= GS_FEAT_ENCODER;

#ifdef ENABLE_MODBUS
    g_caps.feature_bits0 |= GS_FEAT_MODBUS;
#endif

    const gs_dev_table_t* devtab = gs_dev_get_table();

    for (size_t i = 0; i < devtab->count; i++)
    {
        const gs_dev_instance_t* d = &devtab->items[i];

        if (d->cls == GS_DRV_CLASS_AXIS1_FIRST_ENCODER)
        {
            for (size_t r = 0; r < d->res_count; r++)
            {
                if (d->res[r].role & GS_ROLE_ENC_CAPTURE)
                {
                    g_caps.feature_bits0 |= GS_FEAT_ENC_CAPTURE;
                }
            }
        }
    }
}

const gs_caps_snapshot_t* gs_caps_get(void)
{
    return &g_caps;
}
