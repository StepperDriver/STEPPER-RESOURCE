#ifndef GS_DEVICE_MANAGER_H
#define GS_DEVICE_MANAGER_H
#include "gs_enc.h"
#include "d_common_api.h"
#include "gs_axis_cfg.h"
#include "ecatCia402.h"

typedef struct {
    const gs_enc_driver_t *drv;
    gs_enc_handle_t handle;
} gs_enc_device_t;

typedef struct {
    gs_enc_device_t dev_enc[DEVICE_ENC_NUM];
    gs_enc_handle_t *fieldbus_map1;
    gs_enc_handle_t *fieldbus_map2;
    gs_axis_cfg_t axis_cfg;
    gs_axis_ctl_t axis_ctl;
    gs_axis_api_t axis_api;
} gs_axis_device_t;



typedef struct {
    gs_axis_device_t axis_enc[DEVICE_AXIS_NUM];
    gs_ecat_ctl_t m_ecat_ctl;
} gs_device_t;

extern gs_device_t g_devices;

gs_device_t * gs_device_root(void);
void gs_device_manager_init(gs_device_t *dev,void *ext_para);
gs_enc_handle_t* get_axis_enc_handle(int16_t n_axis,int16_t chl);
const gs_enc_cfg_t* get_axis_enc_handle_cfg(int16_t n_axis,int16_t chl);
const void* get_axis_enc_handle_ctx(int16_t n_axis,int16_t chl);
const gs_axis_cfg_t* get_axis_cfg(int16_t n_axis);
gs_axis_ctl_t* get_axis_ctl(int16_t n_axis);
gs_axis_api_t* get_axis_api(int16_t n_axis);
const gs_enc_cfg_t* get_axis_enc_cfg(int16_t n_axis,int16_t chl);
#endif


