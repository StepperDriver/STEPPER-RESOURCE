#include "cia402_port.h"
#include "cia402_port_cfg.h"
#include "cia402_mode_api.h"
#include "cia402_mode_cfg.h"
#include "d_shm_api.h"
#include "cia402_prof_pos_port.h"

#include "d_bsp_api.h"
#include "shm_io.h"
#include "cia402_pds_hsm.h"

/* =============================
 * Helpers
 * ============================= */
static uint8_t cia402_port_axis_valid(uint16_t axis)
{
    return (axis < (uint16_t)CIA402_AXIS_COUNT) ? 1u : 0u;
}

uint16_t cia402_port_get_controlword(uint16_t axis)
{
   if (!cia402_port_axis_valid(axis)) {
        return 0u;
    }
   return (uint16_t)CIA402_PORT_GET_CONTROLWORD(axis);

}

uint16_t  sev_port_get_drv_sts(uint16_t axis)
{
  return pGS_SHMDATA->region[axis].rd_region.sev_sts_word;
}

int32_t cia402_port_get_position_actual(uint16_t axis)
{
  return CIA402_PORT_GET_POS_ACT(axis);
}

uint16_t  sev_port_get_sev_mode(uint16_t axis)
{
  return pGS_SHMDATA->region[axis].rd_region.sev_cur_mode;
}

uint16_t  sev_port_get_usr_mode(uint16_t axis)
{
  return pGS_SHMDATA->region[axis].rd_region.usr_cur_mode;
}

int8_t cia402_port_get_drv_mode(uint16_t axis)
{
  switch(pGS_SHMDATA->region[axis].rd_region.sev_cur_mode)
  {
      case	PROF_VEL_INS_MODE:
      {
              return PROFILE_VELOCITY_ECAT_MODE;
              break;
      }
      case	HOME_INS_MODE:
      {
              return HOMING_ECAT_MODE;
              break;
      }	
      case	INTEP_POS_INS_MODE:
      {
              return PROFILE_POS_ECAT_MODE;
              break;
      }		
      case	SYN_POS_INS_MODE:
      {
              return CYC_SYN_POS_ECAT_MODE;
              break;
      }			
      case	SYN_VEL_INS_MODE:
      {
              return CYC_SYN_VEL_ECAT_MODE;
              break;
      }			
      case	SYN_TQR_INS_MODE:
      {
              return CYC_SYN_TQR_ECAT_MODE;
              break;
      }	
      case	QUIK_STOP_INS_MODE:
      {
              return CUSTOM_PATTERN_QUICNSTOP;
              break;
      }
      case     IDLE_INS_MODE:
      {
              //return RESV_ECAT_MODE;
              break;
      }
  default:
    {
      
      break;
    }
  }
  return CUSTOM_PATTERN_NONE;
}

uint16_t  sev_port_get_ctl_source(uint16_t axis)
{
    return 0;//0 ߣ1
}

uint8_t cia402_port_get_drv_falt(uint16_t axis)
{
    (void)axis;
    /* TODO: return DrvMchSts->bit.FALT (1 = fault) */
    return 0u;
}

uint8_t cia402_port_get_drv_rtso(uint16_t axis)
{
    (void)axis;
    /* TODO: return DrvMchSts->bit.RTSO (1 = drive on reached) */
    return 0u;
}

uint8_t cia402_port_get_drv_sos(uint16_t axis)
{
    (void)axis;
    /* TODO: return DrvMchSts->bit.SOS () */
    return 0u;
}

uint8_t cia402_port_get_drv_rss(uint16_t axis)
{
    (void)axis;
    /* TODO: return DrvMchSts->bit.RSS (1 = speed non-zero / or your RSS meaning) */
    return 0u;
}

uint16_t cia402_port_get_quickstop_option_code(uint16_t axis)
{
    (void)axis;
    /* TODO: return 0x605A (Quick stop option code) from your SDO mirror */
    return 0u;
}

uint8_t cia402_port_get_pos_loop_allow(uint16_t axis)
{
    (void)axis;
    /* TODO: return your project gating condition, keep same semantics as old code */
    return 1u;
}

uint8_t cia402_port_get_al_status(uint16_t axis)
{
    (void)axis;
    /* Optional: if unused, return 0. Otherwise return EtherCAT AL state */
    return 0u;
}

uint8_t cia402_port_get_gantry_master(uint16_t axis)
{
    (void)axis;
    /* Optional legacy behavior; if unused return 0 */
    return 0u;
}

uint16_t cia402_port_get_reset_alarm_time_limit(uint16_t axis)
{
    (void)axis;
    /* Optional legacy behavior; if unused return 0 */
    return 0u;
}

uint16_t cia402_port_get_alarm_pulse_out_time(uint16_t axis)
{
    (void)axis;
    /* Optional legacy behavior; if unused return 0 */
    return 0u;
}

void cia402_port_set_statusword(uint16_t axis, uint16_t statusword)
{
    (void)axis;
    (void)statusword;
    
    CIA402_PORT_SET_STATUSWORD(axis,statusword);
    /* TODO: write TxPDO 0x6041 Statusword (basic bits from PDS) */
}

void sev_port_set_cmd(uint16_t axis, uint16_t act_cmd)
{
    (void)axis;
    (void)act_cmd;
    /* TODO: map to your internal act_tmp / servo on-off command */
    pGS_SHMDATA->region[axis].wd_region.sev_ctl_word=act_cmd;
}

void sev_port_set_reset_out(uint16_t axis, uint8_t reset_out)
{
    (void)axis;
    (void)reset_out;
    /* TODO: map to your reset output bit (e.g., EcatCtlWord.BIT.Reset -> DO) */
}

//这个给刚哥
void cia402_port_set_mode_req(uint16_t axis, uint16_t mode_req)
{
    (void)axis;
    (void)mode_req;
    /* TODO: map to your mode_tmp or mode request variable */
    pGS_SHMDATA->region[axis].wd_region.sev_set_mode=(uint16_t)mode_req;
}

void cia402_port_set_mode_display_6061(uint16_t axis, int8_t mode_display)
{
#ifdef CIA402_PORT_SET_MODEDISPLAY6061
    CIA402_PORT_SET_MODEDISPLAY6061(axis, mode_display);
#else
    (void)axis;
    (void)mode_display;
    CIA402_PORT_SET_MODEDISPLAY(axis,mode_display);
    
    /* TODO: write TxPDO 0x6061 Modes of operation display */
#endif
}


#define CIA402_CSP_POS_SYNC_STATE_IDLE          (0u)
#define CIA402_CSP_POS_SYNC_STATE_WAIT_FIRST    (1u)
#define CIA402_CSP_POS_SYNC_STATE_WAIT_SECOND   (2u)
#define CIA402_CSP_POS_SYNC_ERR_LIMIT           (36000000LL)

static uint8_t cia402_port_csp_pos_sync_enabled(uint16_t axis)
{
    u_ecat_ext_info ext;

    ext.all = 0u;
    if (shm_read_u32(axis, SHM_F_ECAT_EXT_CFG, &ext.all) != 0)
    {
        return 0u;
    }

    return (uint8_t)ext.bit.csp_pos_sync_en;
}

void cia402_port_apply_action_flags(uint16_t axis, uint32_t action_flags)
{
    if (!cia402_port_axis_valid(axis))
    {
        return;
    }

    /* Clear the latched offset only on a clear event. */
    if ((action_flags & CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET) != 0u)
    {
        CIA402_PORT_SET_TAR_POS_OFFSET(axis, 0);
        CIA402_PORT_SET_CSP_POS_SYNC_STATE(axis, CIA402_CSP_POS_SYNC_STATE_IDLE);
        return;
    }

    /* Cancel a pending request without introducing an offset step. */
    if ((action_flags & CIA402_PDS_ACTF_CANCEL_POS_SYNC) != 0u)
    {
        CIA402_PORT_SET_CSP_POS_SYNC_STATE(axis, CIA402_CSP_POS_SYNC_STATE_IDLE);
        return;
    }

    /* Transition 4 arms a single synchronization request. */
    if ((action_flags & CIA402_PDS_ACTF_SYNC_POS_CMD_BUF) != 0u)
    {
        if ((cia402_port_csp_pos_sync_enabled(axis) != 0u) &&
            (CIA402_PORT_GET_MODEOPER(axis) == CYCLIC_SYNC_POSITION_MODE))
        {
            CIA402_PORT_SET_CSP_POS_SYNC_STATE(axis, CIA402_CSP_POS_SYNC_STATE_WAIT_FIRST);
        }
    }

    /* CIA402_PDS_ACTF_CLR_INTER_MODE keeps its existing project-specific semantics. */
}

void cia402_port_csp_pos_sync_process(uint16_t axis)
{
    tDrvInsStsW drv_sts;
    uint8_t sync_state;
    int64_t actual;
    int64_t target;
    int64_t offset;

    if (!cia402_port_axis_valid(axis))
    {
        return;
    }

    sync_state = CIA402_PORT_GET_CSP_POS_SYNC_STATE(axis);

    if (sync_state == CIA402_CSP_POS_SYNC_STATE_IDLE)
    {
        return;
    }

    /* CSP only: cancel a pending request if the mode changes. */
    if (CIA402_PORT_GET_MODEOPER(axis) != CYCLIC_SYNC_POSITION_MODE)
    {
        CIA402_PORT_SET_CSP_POS_SYNC_STATE(
            axis, CIA402_CSP_POS_SYNC_STATE_IDLE);
        return;
    }

    drv_sts.all = sev_port_get_drv_sts(axis);

    /* Recheck the live fault bit before executing the pending sync. */
    if (drv_sts.bit.FALT != 0u)
    {
        CIA402_PORT_SET_CSP_POS_SYNC_STATE(axis, CIA402_CSP_POS_SYNC_STATE_IDLE);
        return;
    }

    /*
     * Two consecutive SOS-valid cycles are required:
     * WAIT_FIRST  -- SOS=1 --> WAIT_SECOND
     * WAIT_SECOND -- SOS=1 --> synchronize
     * Any SOS=0 restarts the window at WAIT_FIRST.
     */
    if (!drv_sts.bit.SOS)
    {
        CIA402_PORT_SET_CSP_POS_SYNC_STATE(
            axis, CIA402_CSP_POS_SYNC_STATE_WAIT_FIRST);
        return;
    }

    if (sync_state == CIA402_CSP_POS_SYNC_STATE_WAIT_FIRST)
    {
        CIA402_PORT_SET_CSP_POS_SYNC_STATE(
            axis, CIA402_CSP_POS_SYNC_STATE_WAIT_SECOND);
        return;
    }

    if (sync_state != CIA402_CSP_POS_SYNC_STATE_WAIT_SECOND)
    {
        CIA402_PORT_SET_CSP_POS_SYNC_STATE(
            axis, CIA402_CSP_POS_SYNC_STATE_IDLE);
        return;
    }

    /*
     * csp_cmd = TargetPosition + TargetPositionOffset
     * At synchronization:
     * TargetPositionOffset = PositionActualValue - TargetPosition
     */
    actual = (int64_t)CIA402_PORT_GET_POS_ACT(axis);
    target = (int64_t)CIA402_PORT_GET_TAR_POS(axis);
    offset = target-actual;

    if ((offset > -CIA402_CSP_POS_SYNC_ERR_LIMIT) &&
        (offset <  CIA402_CSP_POS_SYNC_ERR_LIMIT) &&
        (offset >= (-2147483647LL - 1LL)) &&
        (offset <= 2147483647LL))
    {
        CIA402_PORT_SET_TAR_POS_OFFSET(axis, (int32_t)offset);
    }

    /* One synchronization attempt per Operation Enabled session. */
    CIA402_PORT_SET_CSP_POS_SYNC_STATE(
        axis, CIA402_CSP_POS_SYNC_STATE_IDLE);
}

void cia402_port_set_cia_state_mirror(uint16_t axis, uint16_t cia_state)
{
    (void)axis;
    (void)cia_state;
    /* Optional: keep your legacy variable synchronized for debugging/compat:
     * pGS_Para->Cia_ServoMchSts = cia_state;
     */
  if(cia402_al_state()<=1)
  {
    CIA402_PORT_REFRESH_LOCAL_POS_FED(axis);
    CIA402_PORT_REFRESH_LOCAL_POS_FED_2(axis);
    CIA402_PORT_REFRESH_LOCAL_VEL_FED(axis);
    CIA402_PORT_REFRESH_LOCAL_TQR_FED(axis);

    cia402_port_alarm_publish(axis);
    CIA402_PORT_REFRESH_LOCAL_POS_ERR_FED(axis)   ;
  }
  
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var1=CIA402_PORT_GET_CONTROLWORD(axis);
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var2=CIA402_PORT_GET_STATUSWORD(axis);
  
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var3=CIA402_PORT_GET_TAR_POS_OFFSET(axis);
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var4=CIA402_PORT_GET_TAR_POS(axis);
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var5=CIA402_PORT_GET_PP_CMD(axis);
  
}

void cia402_port_set_statusword_external(uint16_t axis, uint16_t statusword)
{
#ifdef CIA402_PORT_SET_STATUSWORD_EXTERNAL
    CIA402_PORT_SET_STATUSWORD_EXTERNAL(axis, statusword);
#else
    (void)axis;
    (void)statusword;
    /* TODO: publish vendor/home status extension (legacy EcatStsWord_home.ALL) */
#endif
}

void cia402_clear_home_step()
{
#ifdef CIA402_PORT_CLEAR_HOME_STEP
    CIA402_PORT_CLEAR_HOME_STEP();
#else
    /* TODO: clear your project's homing internal step/state here.
     * Example: pEcatPara->HomePara[axis].home_action_id = HOME_ACTION_IDLE;
     * Keep as no-op if not used.
     */
#endif
}

/* One-shot application override for 0x6060 (mode command). */
static int16_t s_mode_override[CIA402_AXIS_COUNT];
static uint8_t s_mode_override_inited = 0u;

static void cia402_port_mode_override_init(void)
{
    if (s_mode_override_inited) return;
    for (uint16_t i = 0; i < (uint16_t)CIA402_AXIS_COUNT; i++) {
        s_mode_override[i] = -1;
    }
    s_mode_override_inited = 1u;
}

void cia402_port_set_mode_override(uint16_t axis, int8_t mode_cmd_6060)
{
    if (axis >= (uint16_t)CIA402_AXIS_COUNT) return;
    cia402_port_mode_override_init();
    s_mode_override[axis] = (int16_t)mode_cmd_6060;
}

void cia402_port_clear_mode_override(uint16_t axis)
{
    if (axis >= (uint16_t)CIA402_AXIS_COUNT) return;
    cia402_port_mode_override_init();
    s_mode_override[axis] = -1;
}


/* 0x6060 Modes of operation (command). Bind to your RxPDO mapping. */
uint8_t cia402_port_get_set_mode_display(uint16_t axis)
{
    cia402_port_mode_override_init();
    if (axis < (uint16_t)CIA402_AXIS_COUNT && s_mode_override[axis] >= 0) {
        uint8_t v = (uint8_t)s_mode_override[axis];
        /* consume one-shot override */
        s_mode_override[axis] = -1;
        return v;
    }
#ifdef CIA402_PORT_GET_SETMODEDISPLAY
    return (uint8_t)CIA402_PORT_GET_SETMODEDISPLAY(axis);
#else
    (void)axis;
    return 0u;
#endif
}


/* ---- Profile Position (PP) legacy variables accessors (default stubs) ---- */
uint16_t cia402_port_pp_is_link_net_pcmd(Cia402ModeCtx* c) 
{
  Cia402ModeLegacyExt* ext = (Cia402ModeLegacyExt*)c->extend_ctl;
  const Cia402ModeCfgBase* cfg = cia402_mode_cfg_get(ext, (int8_t)CIA402_MOO_PROFILE_POSITION);
  
  return cfg->pcmd_src; 
}

uint8_t cia402_port_pp_driver_mode_change_ready(uint16_t axis, int8_t setModeDisplay) 
{ 
  (void)axis; 
  (void)setModeDisplay; 
  return 1u; 
}

//uint8_t cia402_port_pp_get_drv_trs(uint16_t axis) { 
//  (void)
//axis; 
//return 0u; 
//}

//uint8_t cia402_port_pp_get_drv_rss(uint16_t axis) { (void)axis; return 0u; }
//int8_t  cia402_port_pp_get_sev_mode(uint16_t axis) { (void)axis; return 0; }
//uint8_t cia402_port_pp_get_set_new_pos_flag(uint16_t axis) { (void)axis; return 0u; }
//void    cia402_port_pp_set_set_new_pos_flag(uint16_t axis, uint8_t v) { (void)axis; (void)v; }
void    cia402_port_pp_set_tnest(uint16_t axis, uint8_t v) { 
  (void)axis; 
  (void)v; 
  pGS_SHMDATA->region[axis].wd_region.pp_tar_pos_online_update=v;
}

//void    cia402_port_pp_set_posCmdBuf(uint16_t axis, int32_t v) { (void)axis; (void)v; }
void    cia402_port_pp_set_pos_cmd_offset(uint16_t axis, int32_t v) { 
  (void)axis; 
  (void)v; 
  int64_t pos_cmd_buf;
  pos_cmd_buf=(int64_t)v+(int64_t)CIA402_PORT_GET_TAR_POS(axis);
  pGS_SHMDATA->region[axis].wd_region.pp_cmd=(int32_t)(pos_cmd_buf);//<<8);
}

void    cia402_port_pp_set_proPosDiff(uint16_t axis, int32_t v) { (void)axis; (void)v; }

int32_t cia402_port_pp_calc_reverse_ppcmd(uint16_t axis) 
{
  (void)axis;
  return pGS_SHMDATA->region[axis].rd_region.ppcmd; 
}

int32_t cia402_port_get_target_position(uint16_t axis) 
{ 
  (void)axis; 
  return CIA402_PORT_GET_TAR_POS(axis);
}
//void    cia402_port_pp_set_home_finish(uint16_t axis, uint8_t v) { (void)axis; (void)v; }


void    cia402_port_pp_home_shadow_set_modefun(uint16_t axis, uint8_t v) { (void)axis; (void)v; }
uint16_t cia402_port_pp_home_shadow_get(Cia402ModeLegacyExt* ext) { return ext->ecat_stsword_home_shadow.ALL; }

void cia402_port_alarm_publish(uint16_t axis)
{
    CIA402_PORT_SET_ERR_CODE(axis,0);
}
void cia402_port_update_tx_cmd(uint16_t axis)
{
  pGS_SHMDATA->region[axis].wd_region.csp_cmd=((int64_t)CIA402_PORT_GET_TAR_POS(axis))+(int64_t)CIA402_PORT_GET_TAR_POS_OFFSET(axis);
  pGS_SHMDATA->region[axis].wd_region.csv_cmd=CIA402_PORT_GET_TAR_VEL(axis);
  pGS_SHMDATA->region[axis].wd_region.cst_cmd=CIA402_PORT_GET_TAR_TOR(axis);
}
   /*int32_t s_pos =1;
   int32_t test = 0xffffffff,test4 = 0,test2 = 0,test5=0,test6=0,test7=0;
uint16_t test1 = 0,test3 = 0;*/
void cia402_port_update_rx_cmd(uint16_t axis)
{
  CIA402_PORT_REFRESH_LOCAL_POS_FED(axis)   ; 
  //LocalAxes[axis].Objects.objPositionActualValue=pGS_SHMDATA->region[axis].rd_region.enc_fed_pos;    

/*s_pos=pGS_SHMDATA->region[axis].rd_region.port_home_finish_flag; 
test=pGS_SHMDATA->region[axis].rd_region.port_fix_pos_flag;  
test1=pGS_SHMDATA->region[axis].rd_region.port_home_type;
test2=pGS_SHMDATA->region[axis].rd_region.csv_fed_vel;  
test4=pGS_SHMDATA->region[axis].rd_region.cst_fed_tqr;  
test5=pGS_SHMDATA->region[axis].rd_region.enc_fed_pos;  
test6=pGS_SHMDATA->shm_end_var[0];
//test7=pGS_SHMDATA->region[axis].rd_region.rsv_align0;*/

  CIA402_PORT_REFRESH_LOCAL_POS_FED_2(axis)   ;   
  CIA402_PORT_REFRESH_LOCAL_VEL_FED(axis)   ;     
  CIA402_PORT_REFRESH_LOCAL_TQR_FED(axis) ;
  CIA402_PORT_REFRESH_LOCAL_POS_ERR_FED(axis)   ;

  CIA402_PORT_SET_ERR_CODE(axis,0);
}



int16_t cia402_al_state()
{
  int16_t al_status;
  HW_EscReadDWord(al_status,ESC_AL_STATUS_OFFSET);
  return al_status;
}

void cia402_port_hm_set_home_n35_flag(uint16_t axis, int16_t v) { 
  (void)axis; 
  (void)v; 
  pGS_SHMDATA->region[axis].wd_region.set_home_n35_en_flag=v;
}

int16_t getSevEncChl(uint16_t axis)
{
  u_home_ext_info home_info;
  shm_read_u16(axis,SHM_F_INDEX_SEL , &home_info.all);
  return home_info.bit.ZSEL;
}

int16_t getTouchProbeExtNum(uint16_t axis,uint16_t chl)
{
  uint16_t touch_probe_io = 0xFFFFu;
  uint16_t io_pos;

  if (shm_read_u16(axis, SHM_F_TOUCH_PROBE_IO_NUM, &touch_probe_io) != 0)
  {
    return -1;
  }

  /*
   * Shared-memory packing from the Servo core:
   *   low byte  -> probe 1 IO position
   *   high byte -> probe 2 IO position
   */
  if (chl == 0u)
  {
    io_pos = touch_probe_io & 0x00FFu;
  }
  else if (chl == 1u)
  {
    io_pos = (touch_probe_io >> 8) & 0x00FFu;
  }
  else
  {
    return -1;
  }

  /* Product-supported external probe inputs are input 5/6/11. */
  if ((io_pos != 4u) && (io_pos != 5u) && (io_pos != 10u))
  {
    return -1;
  }

  return (int16_t)io_pos;
}


int16_t getDevRuning(uint16_t axis)
{
  return pGS_SHMDATA->region[axis].rd_region.dev_run;
}
