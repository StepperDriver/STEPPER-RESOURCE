
#include "gs_enc.h"
#include "gs_drv_registry.h"

static int idle_init(void *ctx){ return 0; }
static int idle_start(void *ctx){ return 0; }
static int idle_poll(void *ctx, gs_enc_state_t *st){ st->position = 0; return 0; }
static int idle_stop(void *ctx){ return 0; }

static const gs_enc_ops_t ops = {
    .init = idle_init,
    .start = idle_start,
    .poll = idle_poll,
    .stop = idle_stop
};

static const gs_enc_driver_t g_driver_idle = {
    .name = "enc_idle",
    .ops = &ops
};

GS_DRV_REGISTER(GS_DRV_CLASS_ENCODER, &g_driver_idle)
