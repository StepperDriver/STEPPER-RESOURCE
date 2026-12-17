#ifndef GS_DEVICE_PORT_H
#define GS_DEVICE_PORT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
  
  
int32_t *gs_get_sev_inc_fed(int16_t n_axis);
  
int16_t  gs_set_sev_mode_chg_method(int16_t n_axis,int16_t me);
int32_t  gs_get_pp_pcmd(int16_t n_axis);

int16_t  gs_set_inn_fl_fed(int16_t n_axis,int16_t chl,int32_t fed,int32_t touch_pos);
int16_t gs_get_enc_finish(int16_t n_axis,int16_t n_enc_chl);
 int16_t  gs_set_touch_init_pos(int16_t n_axis,int32_t fed);

int32_t gs_get_csp_cmd(int16_t n_axis);
int32_t gs_get_csv_cmd(int16_t n_axis);
int16_t gs_get_cst_cmd(int16_t n_axis);

int16_t gs_set_csv_fed(int16_t n_axis,int32_t *vel);
int16_t gs_set_vel_sts(int16_t n_axis,uint16_t vel_sts);

int16_t gs_set_cst_fed(int16_t n_axis,int16_t *cst);

int16_t gs_get_abs_enc_finish(int16_t n_axis,int16_t chl);
int16_t gs_port_set_tqr_fed(int16_t n_axis,int32_t *tqr);

int16_t gs_get_fieldbus_err(void);

  #ifdef __cplusplus
}
#endif

#endif
