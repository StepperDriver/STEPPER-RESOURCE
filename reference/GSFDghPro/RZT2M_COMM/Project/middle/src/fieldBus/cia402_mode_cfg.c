#include "cia402_mode_cfg.h"
#include <string.h>
#include "shm_io.h"


/* Internal helper: convert 6060 value into a small index. */
static uint8_t mode_to_idx(int8_t m)
{
  /* Standard modes used are small positive ints (1,3,4,6,7,8,9,10).
   * Keep it simple: use the value itself when in range.
   */
  switch ((int)m) {
    case CIA402_MOO_PROFILE_POSITION: return MCFG_PP;
    case CIA402_MOO_PROFILE_VELOCITY: return MCFG_PV;
    case CIA402_MOO_PROFILE_TORQUE:   return MCFG_PT;
    case CIA402_MOO_HOMING:           return MCFG_HM;
    case CIA402_MOO_INTERP_POSITION:  return MCFG_IP;
    case CIA402_MOO_CSP:              return MCFG_CSP;
    case CIA402_MOO_CSV:              return MCFG_CSV;
    case CIA402_MOO_CST:              return MCFG_CST;
    default:                          return MCFG_IDLE;
  }
  return 0u;
}

void cia402_mode_cfg_axis_init(uint16_t axis, Cia402ModeLegacyExt* ext)
{
  (void)axis;
  
  if (!ext) return;

  /* Zero all runtime state that can be safely reset at init time */
  ext->homeDelay = 0u;
  ext->mode_chg_flag = 0u;
  ext->comp_delay_mode_cnt = 0u;
  ext->pp_halt_delay_cnt = 0u;
  ext->pp_halt_flag = 0u;

  /* Clear home shadow word */
  ext->ecat_stsword_home_shadow.ALL = 0u;

  /* ---- Fill per-mode configs (defaults) ----
   * You can later override these defaults per-axis using 'axis' if needed.
   * For example:
   *   if(axis==0) ext->cfg_store.homing.leave_delay_limit = 12;
   */

  /* Default */
  memset(&ext->cfg_store, 0, sizeof(ext->cfg_store));
  ext->cfg_store.def.base.enter_delay_cycles = 0u;
  ext->cfg_store.def.base.exit_delay_cycles  = 0u;
  ext->cfg_store.def.base.enter_actions      = 0u;
  ext->cfg_store.def.base.exit_actions       = 0u;

  /* PP */
  ext->cfg_store.pp.base = ext->cfg_store.def.base;
  ext->cfg_store.pp.halt_delay_limit = 20u; /* legacy hardcode */
  
  shm_read_u16(axis,SHM_F_CFG_PCMD_DIR,&ext->cfg_store.pp.base.ppcmd_dir);
  shm_read_u16(axis,SHM_F_PCMD_SRC,&ext->cfg_store.pp.base.pcmd_src);
  
  
  /* Homing */
  ext->cfg_store.homing.base = ext->cfg_store.def.base;
  ext->cfg_store.homing.leave_delay_limit = 10u; /* legacy default */

  /* CSP */
  ext->cfg_store.csp.base = ext->cfg_store.def.base;
  ext->cfg_store.csp.home_to_csp_display_delay = 10u;

  /* ---- Build map pointers ---- */
  for (uint16_t i = 0; i < CIA402_MODE_CFG_MAP_SIZE; ++i) {
    ext->cfg_map[i] = &ext->cfg_store.def.base;
  }

  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_PROFILE_POSITION) ] = &ext->cfg_store.pp.base;
  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_PROFILE_VELOCITY) ] = &ext->cfg_store.def.base;
  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_PROFILE_TORQUE) ]   = &ext->cfg_store.def.base;
  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_HOMING) ]           = &ext->cfg_store.homing.base;
  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_INTERP_POSITION) ]  = &ext->cfg_store.def.base;
  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_CSP) ]              = &ext->cfg_store.csp.base;
  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_CSV) ]              = &ext->cfg_store.def.base;
  ext->cfg_map[ mode_to_idx((int8_t)CIA402_MOO_CST) ]              = &ext->cfg_store.def.base;

  /* Mark inited */
  ext->cfg_inited = 1u;
  
}

const Cia402ModeCfgBase* cia402_mode_cfg_get(const Cia402ModeLegacyExt* ext, int8_t mode_cmd_6060)
{
  if (!ext) return 0;
  if (!ext->cfg_inited) return 0;

  const uint8_t idx = mode_to_idx(mode_cmd_6060);
  return ext->cfg_map[idx];
}

/* ---- Mode configuration helpers ---- */
const Cia402ModeCfgBase* cia402_mode_cfg_get_base(const void* extend_ctl, int8_t mode)
{
  const Cia402ModeLegacyExt* ext = (const Cia402ModeLegacyExt*)extend_ctl;
  if (ext == NULL) return NULL;

  return ext->cfg_map[mode_to_idx((int8_t)mode)];
}
