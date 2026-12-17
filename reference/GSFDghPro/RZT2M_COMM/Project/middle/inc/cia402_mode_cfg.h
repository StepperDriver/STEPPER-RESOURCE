#ifndef CIA402_MODE_CFG_H
#define CIA402_MODE_CFG_H

#include "cia402_mode_policy.h"

DRIVER_HEADER

/* -------------------------------------------------------------------------- */
/* Per-axis config init/get */
void cia402_mode_cfg_axis_init(uint16_t axis, Cia402ModeLegacyExt* ext);

/* Get base config pointer for a given 0x6060 mode (may return NULL). */
const Cia402ModeCfgBase* cia402_mode_cfg_get(const Cia402ModeLegacyExt* ext, int8_t mode_cmd_6060);

/* Typed helpers */
static inline const Cia402ModeCfgProfPos* cia402_mode_cfg_as_prof_pos(const Cia402ModeLegacyExt* ext, int8_t mode)
{
  const Cia402ModeCfgBase* b = cia402_mode_cfg_get(ext, mode);
  return (mode == (int8_t)CIA402_MOO_PROFILE_POSITION) ? (const Cia402ModeCfgProfPos*)b : (const Cia402ModeCfgProfPos*)0;
}

static inline const Cia402ModeCfgHoming* cia402_mode_cfg_as_homing(const Cia402ModeLegacyExt* ext, int8_t mode)
{
  const Cia402ModeCfgBase* b = cia402_mode_cfg_get(ext, mode);
  return (mode == (int8_t)CIA402_MOO_HOMING) ? (const Cia402ModeCfgHoming*)b : (const Cia402ModeCfgHoming*)0;
}

static inline const Cia402ModeCfgCsp* cia402_mode_cfg_as_csp(const Cia402ModeLegacyExt* ext, int8_t mode)
{
  const Cia402ModeCfgBase* b = cia402_mode_cfg_get(ext, mode);
  return (mode == (int8_t)CIA402_MOO_CSP) ? (const Cia402ModeCfgCsp*)b : (const Cia402ModeCfgCsp*)0;
}

DRIVER_FOOTER

#endif /* CIA402_MODE_CFG_H */
