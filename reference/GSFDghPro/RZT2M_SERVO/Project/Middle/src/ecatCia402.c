#include "ecatCia402.h"
#include "SevObjMang.h"
#include "d_shm_api.h"
#include "gs_param_store.h"
#include "gs_device_manager.h"
#include "gs_device_port.h"
#include "gs_press_easy_craft.h"

int16_t EcatSevMachine(void *p_sev,int16_t n_axis)
{
  
  
  //if ((uint16_t)n_axis >= (sizeof(g_axis_fpga_map)/sizeof(g_axis_fpga_map[0]))) return -1;
  int16_t n_enc=0;
  st_ecat_input_io_sts m_input_io={0};
  SERVO_OBJ	* m_sev;
  m_sev			=	(SERVO_OBJ *)(p_sev);

  const gs_axis_cfg_t *axis_cfg = get_axis_cfg(n_axis);
  gs_axis_ctl_t *axis_ctl = get_axis_ctl(n_axis);
  gs_axis_api_t *axis_api = get_axis_api(n_axis);
  AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(n_axis);
  
  //按总线周期来执行
  
  tDrvInsStsW sts_word_tmp;//保证原子性
  sts_word_tmp.all=axis_ctl->sev_ctl.sts_word;
//  static tDrvInsStsW test_sts_word={0};
  //static tDrvInsCtlW test_ctl_word={0};
//  static uint16_t cur_mode=2,set_mode=0;
  
  //为了高效，不然可以用shm_io进行操作,下面这些跟模式没有关系的，
  
  
  
  m_input_io.BIT.IoSts=*fpga_map->pfpga_input_io;
  
  //m_sev->pos.seq.ctl_word.all=pGS_SHMDATA->region[n_axis].wd_region.sev_ctl_word;
  //test_ctl_word.all=pGS_SHMDATA->region[n_axis].wd_region.sev_ctl_word;
  
  
  

  /* Optional per-axis pressure craft process. */
  if ((axis_api != (gs_axis_api_t *)0) &&
      (axis_ctl != (gs_axis_ctl_t *)0) &&
      (axis_api->press_craft_process != (gs_axis_press_craft_process_t)0))
  {
    if (axis_api->press_craft_process((void *)m_sev, n_axis, axis_cfg, axis_ctl) == TRUE)
    {
      sts_word_tmp.all = axis_ctl->press.mode_display;
    }
  }
  
  switch(sts_word_tmp.bit.OMSS)
  {
          case	PROF_VEL_INS_MODE:
          {
                  
                  break;
          }
          case	HOME_INS_MODE:
          {
                  pGS_SHMDATA->region[n_axis].rd_region.port_home_finish_flag=m_sev->mfj.home_finish_flag;
                  pGS_SHMDATA->region[n_axis].rd_region.port_fix_pos_flag=m_sev->pos.seq.fix_pos_flag;
                  pGS_SHMDATA->region[n_axis].rd_region.port_home_type=m_sev->mfj.prm.home_type;
                  
                  m_sev->pos.apio.home_n35_en_flag=pGS_SHMDATA->region[n_axis].wd_region.set_home_n35_en_flag;
                  
                  if(m_sev->pos.seq.fix_pos_flag == TRUE)
                  {
                    gs_set_home_finish_action((void *)get_axis_enc_handle_ctx(n_axis,n_enc));
                  }
                  break;
          }	
          /*case	INTEP_POS_INS_MODE:
          {
                  m_sev->pos.apio.prm.mask_flag.bit.TNEST=pGS_SHMDATA->region[n_axis].wd_region.pp_tar_pos_online_update;
                  pGS_SHMDATA->region[n_axis].rd_region.ppcmd=m_sev->pos.seq.pcmd_in_lst;//30FC
                  
                  // 写
                  *fpga_map->pfpga_pos_ref=gs_get_pp_pcmd(n_axis);
                  break;
          }*/		
          case	SYN_POS_INS_MODE:
          {
                 
                  break;
          }			
          case	SYN_VEL_INS_MODE:
          {
                 
                  break;
          }			
          case	SYN_TQR_INS_MODE:
          {
                 
                  break;
          }	
          case	QUIK_STOP_INS_MODE:
          {
                 
                  break;
          }
          case     IDLE_INS_MODE:
          {
                  
                  break;
          }
          default:
          {
                  
                  break;
          }
  }
  
  if(m_input_io.BIT.IoSts&m_sev->pos.apio.prm.pos_lim_sw_ioi_mask)
  {
    m_input_io.BIT.posLimitIo=1;
  }
  else
  {
    m_input_io.BIT.posLimitIo=0;
  }
  
  if(m_input_io.BIT.IoSts&m_sev->pos.apio.prm.neg_lim_sw_ioi_mask)
  {
    m_input_io.BIT.negLimitIo=1;
  }
  else
  {
    m_input_io.BIT.negLimitIo=0;
  }
  
  if(m_input_io.BIT.IoSts&m_sev->pos.apio.prm.home_sw_ioi_mask)
  {
    m_input_io.BIT.homeLimitIo=1;
  }
  else
  {
    m_input_io.BIT.homeLimitIo=0;
  }
  
  pGS_SHMDATA->region[n_axis].rd_region.input_io.ALL=m_input_io.ALL;
  
  
  pGS_SHMDATA->region[n_axis].rd_region.sev_sts_word=sts_word_tmp.all;//m_sev->pos.seq.sts_word.all;
  pGS_SHMDATA->region[n_axis].rd_region.sev_cur_mode=sts_word_tmp.bit.OMSS;//m_sev->pos.seq.prm.usr_mode;
  m_sev->pos.apio.prm.grad_three_task=pGS_SHMDATA->region[n_axis].wd_region.sev_set_mode;//EXOIN==TRUE
  pGS_SHMDATA->region[n_axis].rd_region.usr_cur_mode=m_sev->pos.seq.prm.usr_mode;
  

  return TRUE;
  
}


int16_t EcatSevInnData(void *p_sev,int16_t n_axis)
{
  SERVO_OBJ	* m_sev;
  m_sev			=	(SERVO_OBJ *)(p_sev);
  
  int32_t cur_vel;
  
  if(n_axis>DEVICE_AXIS_NUM)
  {
    return false;
  }
  
  const void* pctx1=g_devices.axis_enc[n_axis].dev_enc[0].handle.ctx;
  AxisFpgaMap *fpga_map = gs_fpga_axis_map_get(n_axis);
  gs_axis_ctl_t *axis_ctl = get_axis_ctl(n_axis);
  
  *fpga_map->psev_ctl_word=pGS_SHMDATA->region[n_axis].wd_region.sev_ctl_word;//写
  
  axis_ctl->sev_ctl.sts_word=m_sev->pos.seq.sts_word.all;//*pFPGA_AXIS1_DSP_RAM_SEV_STS_WORD;//
  
  for(int16_t n_enc=0;n_enc<DEVICE_ENC_NUM;n_enc++)
  {
  
    gs_enc_handle_t *enc_handle=get_axis_enc_handle(n_axis,n_enc);
    //const void* pctx=enc_handle->ctx;
    
    //定周期
    gs_enc_poll(enc_handle);
    gs_set_inn_fl_fed(n_axis,enc_handle->cfg.field_out_path,enc_handle->st.pos_raw);
  }
  
  switch(m_sev->pos.seq.sts_word.bit.OMSS)
  {
          case	SYN_POS_INS_MODE:
          {
            int32_t cps_cmd_in,csp_cmd_out;
            gs_get_csp_cmd(n_axis);
            gs_csp_gear_in(pctx1,&cps_cmd_in,&csp_cmd_out);
            *fpga_map->pfpga_pos_ref=csp_cmd_out;
            break;
          }
          case PROF_VEL_INS_MODE:
          case SYN_VEL_INS_MODE:
          {
            int32_t m_csv_cmd_in,m_csc_cmd_out;
            m_csv_cmd_in=gs_get_csv_cmd(n_axis);
            gs_csv_gear_in(pctx1,&m_csv_cmd_in,&m_csc_cmd_out);
            *fpga_map->pfpga_vel_ref=m_csc_cmd_out;
            m_sev->prft.prm.prob_pos_max=m_csv_cmd_in;
            
            break;
          }
          case	INTEP_POS_INS_MODE:
          {
                  m_sev->pos.apio.prm.mask_flag.bit.TNEST=pGS_SHMDATA->region[n_axis].wd_region.pp_tar_pos_online_update;
                  pGS_SHMDATA->region[n_axis].rd_region.ppcmd=m_sev->pos.seq.pcmd_in_lst;//30FC
                  
                  // 写
                  *fpga_map->pfpga_pos_ref=gs_get_pp_pcmd(n_axis);
                  break;
          }
          case SYN_TQR_INS_MODE:
          {
             int16_t cst_cmd_in,cst_cmd_out;
             cst_cmd_in=gs_get_cst_cmd(n_axis);
             gs_cst_gear_in(pctx1,&cst_cmd_in,&cst_cmd_out);
            *fpga_map->pfpga_tor_ref=(int32_t)cst_cmd_out;
            break;
          }
  }
  
  gs_csv_gear_out(pctx1,&m_sev->cur.rsv.mot_spd,&cur_vel);
  gs_set_csv_fed(n_axis,&cur_vel);

#if (OBSERVE_ECAT_BASE_OBJ==1)
  m_sev->prft.prm.prob_pos_min=cur_vel;
  m_sev->prft.qua_insp_data[0]=pGS_SHMDATA->region[n_axis].wd_region.obe_fieldbus_var1;
  m_sev->prft.qua_insp_data[1]=pGS_SHMDATA->region[n_axis].wd_region.obe_fieldbus_var2;
  m_sev->prft.qua_insp_data[2]=pGS_SHMDATA->region[n_axis].wd_region.obe_fieldbus_var3;
  m_sev->prft.qua_insp_data[3]=pGS_SHMDATA->region[n_axis].wd_region.obe_fieldbus_var4;//pGS_SHMDATA->region[n_axis].wd_region.pp_cmd;
#endif
  
  m_sev->prft.qua_insp_data[4]=g_devices.axis_enc[n_axis].fieldbus_map1->st.pos_raw;
  m_sev->prft.prm.prob_pos_max=g_devices.axis_enc[n_axis].fieldbus_map2->st.pos_raw;
//  m_sev->prft.prm.pre_hold_cmd=pGS_SHMDATA->m3CoreSts.ecat_observe_data1[2];//2016
//  m_sev->prft.prm.pre_hold_tim=pGS_SHMDATA->m3CoreSts.ecat_observe_data1[3];//201A
  
  return TRUE;
  
}
