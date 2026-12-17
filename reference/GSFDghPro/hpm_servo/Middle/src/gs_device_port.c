#include        "gs_device_port.h"
#include	"DspCpu.h"
#include	"SevObjMang.h"
#include	"SevTaskSched.h"
#include        "shm_io.h"
#include        "gs_enc.h"
#include        "gs_device_manager.h"
#include        "gs_param_store.h"

int32_t *gs_get_sev_inc_fed(int16_t n_axis)
{
  return &gSevDrv.sev_obj[n_axis].pos.enco.enc_cnt_out;
}


int16_t  gs_set_sev_mode_chg_method(int16_t n_axis,int16_t me)
{
  //gSevDrv.sev_obj[n_axis].pos.apio.prm.mask_flag.bit.EXOIN=me;
  gSevDrv.sev_obj[n_axis].pos.seq.prm.usr_mode_cfg = USR_MODE_FROM_FIXED_PRM;
  return TRUE;
}

int32_t  gs_get_pp_pcmd(int16_t n_axis)
{
  return pGS_SHMDATA->region[n_axis].wd_region.pp_cmd;
}


 int16_t  gs_set_inn_fl_fed(int16_t n_axis,int16_t chl,int32_t fed,int32_t touch_pos)
{

  
  if(chl==0)
  {
    /*pGS_SHMDATA->region[n_axis].rd_region.ppcmd=0x00002356;
    pGS_SHMDATA->region[n_axis].rd_region.pos_err=0x00001256;
    pGS_SHMDATA->region[n_axis].rd_region.port_home_finish_flag=0x1234;
    pGS_SHMDATA->region[n_axis].rd_region.port_fix_pos_flag=0x2345;
    pGS_SHMDATA->region[n_axis].rd_region.port_home_type=0x3456;
    pGS_SHMDATA->region[n_axis].rd_region.csv_fed_vel=0x00004567;
    pGS_SHMDATA->region[n_axis].rd_region.cst_fed_tqr=0x5678;
    pGS_SHMDATA->region[n_axis].rd_region.enc_fed_pos=0x00006789; 
    //pGS_SHMDATA->region[n_axis].rd_region.rsv_align0=0xAAAA;
    pGS_SHMDATA->shm_end_var[0]=0x1234;*/
    #if (FIELDBUS_BUS_TEST==1)
        pGS_SHMDATA->region[n_axis].rd_region.enc_fed_pos=1234;
    #else
	pGS_SHMDATA->region[n_axis].rd_region.enc_fed_pos=fed;
        #endif
	
        pGS_SHMDATA->region[n_axis].rd_region.touch_pos=touch_pos;
  }
  else
  {
    pGS_SHMDATA->region[n_axis].rd_region.enc_fed_pos_2=fed;

    
  }
  return TRUE;
}


 int16_t  gs_set_touch_init_pos(int16_t n_axis,int32_t fed)
{
  pGS_SHMDATA->region[n_axis].rd_region.touch_pos=fed;
}

int16_t gs_get_enc_finish(int16_t n_axis,int16_t n_enc_chl)
{
  return gSevDrv.sev_obj[n_axis].cur.rsv.prm.abs_type.all;
}

int32_t gs_get_csp_cmd(int16_t n_axis)
{
#if (FIELDBUS_BUS_TEST==1)
  static int32_t cmd_tmp=0;
  return cmd_tmp++;
#else
  return pGS_SHMDATA->region[n_axis].wd_region.csp_cmd;
#endif
  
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
#if (FIELDBUS_BUS_TEST==1)
    pGS_SHMDATA->region[n_axis].rd_region.csv_fed_vel=1234;
#else

  pGS_SHMDATA->region[n_axis].rd_region.csv_fed_vel=*vel;
  #endif

  return TRUE;
}

int16_t gs_set_vel_sts(int16_t n_axis,uint16_t vel_sts)
{
   pGS_SHMDATA->region[n_axis].rd_region.vel_sts=vel_sts;

  return TRUE;
}

int16_t gs_set_cst_fed(int16_t n_axis,int16_t *cst)
{
#if (FIELDBUS_BUS_TEST==1)
  pGS_SHMDATA->region[n_axis].rd_region.cst_fed_tqr=4567;
#else
  pGS_SHMDATA->region[n_axis].rd_region.cst_fed_tqr=*cst;
  #endif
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

int16_t gs_get_fieldbus_err(void)
{
  uint16_t u16Val=0;
  shm_read_u16(0u, SHM_F_FIELDBUS_ERR, &u16Val);
  if(u16Val!=0)
  {
    u16Val=4;
    *g_fpga_map.dev.pfpga_fieldbus_change_type=u16Val;
  }
  else 
  {
    *g_fpga_map.dev.pfpga_fieldbus_change_type=0;
  }
  

  return TRUE;
}
