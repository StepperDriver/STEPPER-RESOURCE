#ifndef CIA402_HOMING_PORT_H
#define CIA402_HOMING_PORT_H

#include "d_bsp_api.h"

#include "cia402_mode_policy.h"


DRIVER_HEADER

/* These functions are the ONLY project-dependent dependencies for homing in policy.
 * Implement them by reading your real project variables (PDO, shared memory, etc).
 */

/* Internal/servo statusword used by legacy homing logic (NOT CiA402 statusword 0x6041). */
//uint16_t cia402_hm_get_inn_statusword(uint16_t axis);

/* Servo mode selector used in legacy logic (FIX/STOP/TRA...). Return project-defined enum. */
//uint8_t  cia402_hm_get_sev_mode(uint16_t axis);

/* Position control error (legacy: gSevDrv...pos.ctl.err). */
int32_t  cia402_hm_get_pos_ctl_err(uint16_t axis);

/* Sequence mask flag ERRC (legacy: ...mask_flag.bit.ERRC). 0=false, nonzero=true */
int32_t  cia402_hm_get_mask_errc(uint16_t axis);

uint16_t  cia402_hm_get_fix_pos_flag(uint16_t axis);

/* home finish flag pointer in legacy (optional). 0/1 */
uint16_t  cia402_hm_get_home_finish_flag(uint16_t axis);

/* Optional: publish/record homing statusword (vendor specific home status). */
void cia402_hm_set_home_statusword(Cia402ModeLegacyExt* ext, uint16_t home_stsword);

int16_t cia402_hm_get_home_type(uint16_t axis);

DRIVER_FOOTER

#endif /* CIA402_HOMING_PORT_H */
