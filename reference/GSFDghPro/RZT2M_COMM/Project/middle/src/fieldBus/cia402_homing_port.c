#include "cia402_homing_port.h"
#include "shm_io.h"
/* Default stubs (make the library compile).
 * Replace these bodies in your project to bind to real signals.
 */

//uint16_t cia402_hm_get_inn_statusword(uint16_t axis)
//{
//  (void)axis;
//  return 0u;
//}

//uint8_t cia402_hm_get_sev_mode(uint16_t axis)
//{
//  (void)axis;
//  return 0u;
//}

int32_t cia402_hm_get_pos_ctl_err(uint16_t axis)
{
  (void)axis;
  return 0;
}

int32_t cia402_hm_get_mask_errc(uint16_t axis)
{
  (void)axis;
  return 0;
}

uint16_t cia402_hm_get_fix_pos_flag(uint16_t axis)
{
  (void)axis;
  uint16_t u16Tmp=0;
  shm_read_u16(axis,SHM_F_FIX_POS_FLAG,&u16Tmp);
  return u16Tmp;
}

uint16_t  cia402_hm_get_home_finish_flag(uint16_t axis)
{
  (void)axis;
  uint16_t u16Tmp=0;
  shm_read_u16(axis,SHM_F_HOME_FINISH_FLAG,&u16Tmp);
  return u16Tmp;
}

int16_t cia402_hm_get_home_type(uint16_t axis)
{
  (void)axis;
  int16_t i16Tmp=0;
  shm_read_u16(axis,SHM_F_FIX_POS_FLAG,&i16Tmp);
  return i16Tmp;
}

void cia402_hm_set_home_statusword(Cia402ModeLegacyExt* ext, uint16_t home_stsword)
{
  (void)home_stsword;
  ext->ecat_stsword_home_shadow.ALL=home_stsword;
}
