#include "gs_enc.h"
#include "gs_dev_table.h"
#include "gs_cfg.h"
#include <string.h>
#include <stdlib.h>

#include "gs_device_manager.h"

/*
 * Convert the servo-side compensation value (maf_pfb_cnt domain) to the
 * fieldbus encoder output domain and apply the output-direction transform.
 *
 * For ABS/SINCOS, Cortex-R4 used to mutate the accumulated encoder position.
 * Here we keep that accumulator untouched and compensate only the published
 * sample. INC is handled before its gear conversion in gs_enc_registry.c so
 * integer-division rounding stays identical to the R4 calculation order.
 */
static int32_t gs_enc_apply_pos_err_comp(const gs_enc_handle_t *h, int32_t pos_raw)
{
    int64_t comp;
    int64_t corrected;

    if ((h == NULL) || (h->cfg.pos_err_comp_src == NULL))
    {
        return pos_raw;
    }

    /* Invalid scaling must never turn a successful encoder sample into a fault. */
    if ((h->cfg.fbNorFactorNum <= 0) || (h->cfg.fbNorFactorDen <= 0))
    {
        return pos_raw;
    }

    comp = (int64_t)(*h->cfg.pos_err_comp_src);
    comp = (comp * (int64_t)h->cfg.fbNorFactorNum) / (int64_t)h->cfg.fbNorFactorDen;

    /* pos_raw has already passed through pulseOutRev in the encoder driver. */
    if (h->cfg.pulseOutRev != 0u)
    {
        comp = -comp;
    }

    corrected = (int64_t)pos_raw + comp;
    return (int32_t)corrected;
}

static gs_enc_err_e gs_enc_commit_sample(gs_enc_handle_t *h, gs_enc_err_e e)
{
    if (e == GS_ENC_OK)
    {
        h->st.pos_out = gs_enc_apply_pos_err_comp(h, h->st.pos_raw);
        h->st.sample_cnt++;
    }

    return e;
}
/* Find a driver by encoder type. */
static const gs_enc_driver_t* gs_enc_find_driver(int16_t enc_type,int16_t n_axis,int16_t n_enc_chl)
{


  if(g_devices.axis_enc[n_axis].dev_enc[n_enc_chl].drv!=NULL)
    return g_devices.axis_enc[n_axis].dev_enc[n_enc_chl].drv;
 

  const gs_drv_registry_view_t *reg = gs_drv_get_registry((n_enc_chl==0?GS_DRV_CLASS_AXIS1_FIRST_ENCODER:GS_DRV_CLASS_AXIS1_SECOND_ENCODER));
    if (!reg || !reg->items || reg->count == 0u)
    {
        return NULL;
    }

    /* First match wins. */
//    for (size_t i = 0; i < reg->count; ++i)
//    {
//        const gs_enc_driver_t *d = (const gs_enc_driver_t*)reg->items[i];
//        if (d && d->enc_type == enc_type)
//        {
//            return d;
//        }
//    }

    /* Fallback to first entry (should be IDLE). */
    return (const gs_enc_driver_t*)reg->items[0];
}

gs_enc_err_e gs_enc_handle_create(gs_enc_handle_t *h, gs_axis_id_t axis,const gs_enc_cfg_t *cfg)
{
    if (!h || !cfg) return GS_ENC_E_PARAM;

    memset(h, 0, sizeof(*h));
    h->axis = axis;
    h->cfg = *cfg;

    h->drv = gs_enc_find_driver(h->cfg.enc_type,axis,cfg->n_enc_chl);
    if (!h->drv) return GS_ENC_E_STATE;

    if (h->drv->ctx_size > 0u)
    {
        h->ctx = calloc(1u, h->drv->ctx_size);
        if (!h->ctx) return GS_ENC_E_STATE;
    }

    /* If driver supports init_ex, call it (no resources here). */
    if (h->drv->ops->init_ex)
    {
        gs_enc_err_e e = h->drv->ops->init_ex(h->ctx, &h->cfg, (const gs_hw_res_t*)0, 0u);
        if (e != GS_ENC_OK)
        {
            gs_enc_handle_destroy(h);
            return e;
        }
    }
    else if (h->drv->ops->init)
    {
        gs_enc_err_e e = h->drv->ops->init(h->ctx,&h->cfg);
        if (e != GS_ENC_OK)
        {
            gs_enc_handle_destroy(h);
            return e;
        }
    }

    return GS_ENC_OK;
}

void gs_enc_handle_destroy(gs_enc_handle_t *h)
{
    if (!h) return;

    if (h->drv && h->drv->ops->deinit)
    {
        h->drv->ops->deinit(h->ctx);
    }

    free(h->ctx);
    memset(h, 0, sizeof(*h));
}

gs_enc_err_e gs_enc_start(gs_enc_handle_t *h)
{
    if (!h || !h->drv) return GS_ENC_E_PARAM;
    if (h->drv->ops->start) return h->drv->ops->start(h->ctx);
    return GS_ENC_E_UNSUPPORTED;
}

gs_enc_err_e gs_enc_stop(gs_enc_handle_t *h)
{
    if (!h || !h->drv) return GS_ENC_E_PARAM;
    if (h->drv->ops->stop) return h->drv->ops->stop(h->ctx);
    return GS_ENC_E_UNSUPPORTED;
}

gs_enc_err_e gs_enc_read_abs(gs_enc_handle_t *h, int32_t *pos_raw)
{
    if (!h || !h->drv || !pos_raw) return GS_ENC_E_PARAM;
    if (h->drv->ops->read_abs) return h->drv->ops->read_abs(h->ctx, pos_raw);
    return GS_ENC_E_UNSUPPORTED;
}

gs_enc_err_e gs_enc_read_inc(gs_enc_handle_t *h, int32_t *pos_raw)
{
    if (!h || !h->drv || !pos_raw) return GS_ENC_E_PARAM;
    if (h->drv->ops->read_inc) return h->drv->ops->read_inc(h->ctx, pos_raw);
    return GS_ENC_E_UNSUPPORTED;
}

gs_enc_err_e gs_enc_clear_alarm(gs_enc_handle_t *h)
{
    if (!h || !h->drv) return GS_ENC_E_PARAM;
    if (h->drv->ops->clear_alarm) return h->drv->ops->clear_alarm(h->ctx);
    return GS_ENC_E_UNSUPPORTED;
}

gs_enc_err_e gs_enc_poll(gs_enc_handle_t *h)
{
    gs_enc_err_e e;

    if (!h || !h->drv || !h->drv->ops) return GS_ENC_E_PARAM;

    if (h->drv->ops->poll)
    {
        e = h->drv->ops->poll(h->ctx, &h->st);
        return gs_enc_commit_sample(h, e);
    }

    /* Fallback: try read_abs/read_inc. */
    if (h->drv->ops->read_abs)
    {
        int32_t p = 0;
        e = h->drv->ops->read_abs(h->ctx, &p);
        if (e == GS_ENC_OK)
        {
            h->st.pos_raw = p;
        }
        return gs_enc_commit_sample(h, e);
    }

    if (h->drv->ops->read_inc)
    {
        int32_t p = 0;
        e = h->drv->ops->read_inc(h->ctx, &p);
        if (e == GS_ENC_OK)
        {
            h->st.pos_raw = p;
        }
        return gs_enc_commit_sample(h, e);
    }

    return GS_ENC_E_UNSUPPORTED;
}

gs_enc_err_e gs_enc_handle_create_from_instance(gs_enc_handle_t *h, int16_t n_enc_chl,uint16_t instance)
{
    
  const gs_dev_instance_t *dev = gs_dev_find((n_enc_chl==0?GS_DRV_CLASS_AXIS1_FIRST_ENCODER:GS_DRV_CLASS_AXIS1_SECOND_ENCODER), instance);
    gs_enc_cfg_t cfg;
    gs_hw_res_t res_buf[16];
    size_t res_n;

    if (!h || !dev) return GS_ENC_E_PARAM;

    cfg.enc_type = dev->dev_type;
    

    /* Optional properties override defaults (param-store overrides > TLV defaults) */
    {
        uint16_t t16;

        if (gs_cfg_get_u16(dev, GS_PROP_ENC_TYPE, &t16) == 0) cfg.enc_type = (int)t16;
//        if (gs_cfg_get_u32(dev, GS_PROP_CPR, &u32) == 0) cfg.counts_per_rev = (int)u32;
//        if (gs_cfg_get_i8 (dev, GS_PROP_DIR, &i8) == 0) cfg.direction = (int)i8;
//        if (gs_cfg_get_i32(dev, GS_PROP_ZERO, &i32) == 0) cfg.zero_offset = (int)i32;
    }
/* axis is mapped 1:1 to instance by default */
    {
        gs_enc_err_e e = gs_enc_handle_create(h, (gs_axis_id_t)instance, &cfg);
        if (e != GS_ENC_OK) return e;
    }

    /* If driver supports init_ex, re-init with resolved resources */
    if (h->drv && h->drv->ops->init_ex)
    {
        res_n = gs_dev_resolve_resources(dev, res_buf, sizeof(res_buf)/sizeof(res_buf[0]));
        /* Note: we do not call init() again. We call init_ex to let driver bind resources. */
        return h->drv->ops->init_ex(h->ctx, &h->cfg, res_buf, res_n);
    }

    return GS_ENC_OK;
}





