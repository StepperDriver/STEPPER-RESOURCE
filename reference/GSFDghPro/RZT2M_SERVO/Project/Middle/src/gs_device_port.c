#include        "gs_device_port.h"
#include	"DspCpu.h"
#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include        "shm_io.h"
#include        "gs_enc.h"
#include        "gs_device_manager.h"

int32_t *gs_get_sev_inc_fed(int16_t n_axis)
{
  return &gSevDrv.sev_obj[n_axis].pos.enco.enc_cnt_out;
}


int16_t  gs_set_sev_mode_chg_method(int16_t n_axis,int16_t me)
{
  gSevDrv.sev_obj[n_axis].pos.apio.prm.mask_flag.bit.EXOIN=me;
   
  return TRUE;
}

int32_t  gs_get_pp_pcmd(int16_t n_axis)
{
  int32_t pp_cmd=pGS_SHMDATA->region[n_axis].wd_region.pp_cmd;
  return (pp_cmd<<8);
}

int16_t  gs_set_inn_fl_fed(int16_t n_axis,int16_t chl,int32_t fed)
{
  if(chl==0)
  {
    pGS_SHMDATA->region[n_axis].rd_region.enc_fed_pos=fed;
  }
  else
  {
    pGS_SHMDATA->region[n_axis].rd_region.enc_fed_pos_2=fed;
  }
  return TRUE;
}

int16_t gs_get_enc_finish(int16_t n_axis,int16_t n_enc_chl)
{
  return gSevDrv.sev_obj[n_axis].cur.rsv.prm.abs_type.all;
}

int32_t gs_get_csp_cmd(int16_t n_axis)
{
  return pGS_SHMDATA->region[n_axis].wd_region.csp_cmd;
}

int32_t gs_get_csv_cmd(int16_t n_axis)
{
  return pGS_SHMDATA->region[n_axis].wd_region.csv_cmd;
}

int16_t gs_get_cst_cmd(int16_t n_axis)
{
  return pGS_SHMDATA->region[n_axis].wd_region.cst_cmd;
}

int16_t gs_set_csv_fed(int16_t n_axis,int32_t *vel)
{
  pGS_SHMDATA->region[n_axis].rd_region.csv_fed_vel=*vel;
  return TRUE;
}

int16_t gs_set_cst_fed(int16_t n_axis,int16_t *cst)
{
  pGS_SHMDATA->region[n_axis].rd_region.cst_fed_tqr=*cst;
  return TRUE;
}

int16_t gs_get_abs_enc_finish(int16_t n_axis,int16_t chl)
{
  return ((chl==0?gSevDrv.sev_obj[n_axis].cur.rsv.prm.abs_type.bit.FISH:gSevDrv.sev_obj[n_axis].cur.rsv.senc_cfg.bit.FISH));
}

int16_t gs_port_set_tqr_fed(int16_t n_axis,int32_t *tqr)
{
  int16_t cur_tqr;
  gs_cst_gear_out((const void *)get_axis_enc_handle_ctx(n_axis,0),*tqr,&cur_tqr);
  gs_set_cst_fed(n_axis,&cur_tqr);
  return TRUE;
  
}
