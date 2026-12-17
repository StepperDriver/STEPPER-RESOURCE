#include "cia402_port.h"
#include "cia402_port_cfg.h"
#include "cia402_mode_api.h"
#include "cia402_mode_cfg.h"
#include "d_shm_api.h"
#include "cia402_prof_pos_port.h"

#include "bsp_api.h"
#include "shm_io.h"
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


void cia402_port_apply_action_flags(uint16_t axis, uint32_t action_flags)
{
    (void)axis;
    (void)action_flags;

    /* Example:
     * if (action_flags & CIA402_PDS_ACTF_CLR_INTER_MODE)      { interpolation_clr = 1; }
     * if (action_flags & CIA402_PDS_ACTF_CLR_POS_CMD_OFFSET) { pos_cmd_offset = 0; }
     * if (action_flags & CIA402_PDS_ACTF_SYNC_POS_CMD_BUF)   { posCmdBuf = pposSyncCmd; }
     */
}

void cia402_port_set_cia_state_mirror(uint16_t axis, uint16_t cia_state)
{
    (void)axis;
    (void)cia_state;
    /* Optional: keep your legacy variable synchronized for debugging/compat:
     * pGS_Para->Cia_ServoMchSts = cia_state;
     */
  if(cia402_al_state()==0)
  {
    CIA402_PORT_REFRESH_LOCAL_POS_FED(axis);
    CIA402_PORT_REFRESH_LOCAL_POS_FED_2(axis);
    CIA402_PORT_REFRESH_LOCAL_VEL_FED(axis);
    CIA402_PORT_REFRESH_LOCAL_TQR_FED(axis);
  }
  
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var1=CIA402_PORT_GET_CONTROLWORD(axis);
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var2=CIA402_PORT_GET_STATUSWORD(axis);
  
  pGS_SHMDATA->region[axis].wd_region.obe_fieldbus_var3=CIA402_PORT_GET_MODEOPER(axis);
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
void cia402_port_update_cmd(uint16_t axis)
{
  pGS_SHMDATA->region[axis].wd_region.csp_cmd=CIA402_PORT_GET_TAR_POS(axis);
  pGS_SHMDATA->region[axis].wd_region.csv_cmd=CIA402_PORT_GET_TAR_VEL(axis);
  pGS_SHMDATA->region[axis].wd_region.cst_cmd=CIA402_PORT_GET_TAR_TOR(axis);
}

int16_t cia402_al_state()
{
  return R_ESC->AL_STATUS_b.ACTSTATE;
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
  uint16_t touch_probe_io;
  shm_read_u16(axis,SHM_F_TOUCH_PROBE_IO_NUM , &touch_probe_io);
  return 0;
}
