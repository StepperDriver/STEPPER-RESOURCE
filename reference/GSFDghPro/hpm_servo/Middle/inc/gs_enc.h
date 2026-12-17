#pragma once
#ifndef GS_ENC_H
#define GS_ENC_H

#include <stdint.h>
#include <stddef.h>

#include "gs_hw_inventory.h"
#include "gs_props.h"

#include "gs_drv_registry.h"

#ifdef __cplusplus
extern "C" {
#endif

/* =========================
 * Basic types / error codes
 * ========================= */
typedef int16_t  gs_axis_id_t;

typedef enum
{
    GS_ENC_OK = 0,
    GS_ENC_E_PARAM = -1,
    GS_ENC_E_UNSUPPORTED = -2,
    GS_ENC_E_COMM = -3,
    GS_ENC_E_TIMEOUT = -4,
    GS_ENC_E_STATE = -5
} gs_enc_err_e;


typedef enum
{
    GS_ENC_TYPE_NONE=0,
    GS_ENC_TYPE_INC=1,
    GS_ENC_TYPE_ABS,
    GS_ENC_TYPE_SINCOS_ABS,
    GS_ENC_TYPE_VIRTUAL_ABS
} gs_enc_type;

/* =========================
 * Configuration / State
 * ========================= */
typedef struct
{
    int16_t n_axis;
    int16_t n_enc_chl;
    int16_t field_out_path;
    gs_enc_type   enc_type;        /* legacy enum/int from your project */
    uint16_t      gs_abs_multi_flag;
    int32_t fbNorFactorNum;//给控制器输出分辨率
    int32_t fbNorFactorDen;//编码器输出分辨率
    int32_t fbNorFactorDenHalf;
    int32_t fbNorFactorNumHalf;
    int32_t in_rev;
    
    uint16_t pulseOutRev;
    int32_t singleOffset;
    uint32_t multiOffset;
    uint32_t multiReso;
    int32_t multiResoHalf;
    
    int32_t v_fbNorFactor;
    int32_t v_rfNorFactor;
    uint16_t pcmd_dir;
    uint16_t vfb_dir;
    
    int32_t pulse_shift;
    int32_t fieldbus_pulse_shift;
    int32_t fieldbus_shift;
    uint16_t high_resolution;
    uint16_t fieldbus_high_resolution;
    int64_t mt_acc_feed_a;
    int64_t mt_acc_feed_b;
    
    int32_t feed_a;

    /*
     * Runtime position-error compensation source.
     * The source is in encoder-feedback counts (maf_pfb_cnt domain).
     * Only the primary fieldbus feedback encoder binds this pointer; NULL disables
     * compensation. The core converts it to fieldbus output units in gs_enc_poll().
     */
    const volatile long *pos_err_comp_src;
    uint16_t pcmd;
    uint16_t set_22E1;

    
} gs_enc_cfg_t;

typedef struct st_gs_enc_ctx
{
  gs_enc_cfg_t *pcfg;
  int16_t ready;
  int32_t singlelst;
  int32_t multilst;
  
  int32_t outEncReso;
  
  int64_t accAbsFedPosIncOffset;
  int64_t accAbsFedPosInc;
  int32_t accAbsFedPos;
  
  int16_t iStep;
}gs_enc_ctx_t;

typedef struct
{
    int32_t   pos_raw;          /* driver result before core compensation */
    int32_t   pos_out;          /* final result after core compensation */
    uint16_t  status;          /* driver-defined bits */
    uint16_t  comm_err;
    uint32_t  sample_cnt;
} gs_enc_state_t;

struct gs_enc_driver;

/* Opaque handle used by application code. */
typedef struct
{
    gs_axis_id_t axis;
    gs_enc_cfg_t cfg;
    gs_enc_state_t st;

    void *ctx;                         /* driver context (unknown to core) */
    const struct gs_enc_driver *drv;   /* bound driver */
} gs_enc_handle_t;

/* =========================
 * Driver interface (ops)
 * ========================= */
typedef struct
{
    gs_enc_err_e (*init)(void *ctx, gs_enc_cfg_t *cfg);
    /* Optional extended init with resolved hardware resources (device instance table). */
    gs_enc_err_e (*init_ex)(void *ctx, const gs_enc_cfg_t *cfg, const gs_hw_res_t *res, size_t res_count);
    void         (*deinit)(void *ctx);

    gs_enc_err_e (*start)(void *ctx);
    gs_enc_err_e (*stop)(void *ctx);

    gs_enc_err_e (*read_abs)(void *ctx, int32_t *pos_raw); /* optional */
    gs_enc_err_e (*read_inc)(void *ctx, int32_t *pos_raw); /* optional */

    gs_enc_err_e (*clear_alarm)(void *ctx);                /* optional */

    /* Optional: driver may update the whole state atomically. */
    gs_enc_err_e (*poll)(void *ctx, gs_enc_state_t *st);
} gs_enc_ops_t;

typedef struct gs_enc_driver
{
    //int16_t          enc_type;          /* match cfg.enc_type */
    const char      *name;
    size_t           ctx_size;
    gs_enc_ops_t     *ops;
} gs_enc_driver_t;

/* =========================
 * Framework API
 * ========================= */
gs_enc_err_e gs_enc_handle_create(gs_enc_handle_t *h, gs_axis_id_t axis, const gs_enc_cfg_t *cfg);
/* Create from device instance table (device-tree like). */
gs_enc_err_e gs_enc_handle_create_from_instance(gs_enc_handle_t *h,int16_t n_enc_chl, uint16_t instance);
void         gs_enc_handle_destroy(gs_enc_handle_t *h);

gs_enc_err_e gs_enc_start(gs_enc_handle_t *h);
gs_enc_err_e gs_enc_stop(gs_enc_handle_t *h);

gs_enc_err_e gs_enc_read_abs(gs_enc_handle_t *h, int32_t *pos_raw);
gs_enc_err_e gs_enc_read_inc(gs_enc_handle_t *h, int32_t *pos_raw);

gs_enc_err_e gs_enc_clear_alarm(gs_enc_handle_t *h);
gs_enc_err_e gs_enc_poll(gs_enc_handle_t *h);

gs_enc_err_e gs_csp_gear_in(const void *ctx,int32_t *csp_in,int64_t *csp_out);
gs_enc_err_e gs_pp_gear_in(const void *ctx,int32_t *pp_in,int64_t *pp_out);

gs_enc_err_e gs_get_gear_inc_enc_out(void *ctx, int32_t *pos_raw);
gs_enc_err_e gs_get_gear_abs_enc_out(void *ctx, int32_t *pos_raw);
gs_enc_err_e gs_get_gear_sincos_abs_enc_out(void *ctx, int32_t *pos_raw);

gs_enc_err_e gs_csv_gear_out(const void *ctx,int32_t *vel_in,int32_t *vel_out);
gs_enc_err_e gs_csv_gear_in(const void *ctx,int32_t *vel_in,int32_t *vel_out);

gs_enc_err_e gs_cst_gear_in(const void *ctx,int16_t *cst_in,int16_t *cst_out);
gs_enc_err_e gs_cst_gear_out(const void *ctx,int16_t cst_in,int16_t *cst_out);

gs_enc_err_e gs_set_home_finish_action(void *ctx);


gs_enc_err_e gs_get_enc_gear_err(void *ctx,int32_t err,int32_t *out);

void gs_enc_driver_init();
gs_enc_err_e gs_enc_init(void *ctx,gs_enc_cfg_t *cfg);
/* =========================
 * Driver registry (generic)
 * ========================= */

#ifdef __cplusplus
}
#endif

#endif /* GS_ENC_H */
