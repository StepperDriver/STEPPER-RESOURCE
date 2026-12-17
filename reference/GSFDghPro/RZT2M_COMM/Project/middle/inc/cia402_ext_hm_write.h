#ifndef CIA402_EXT_HM_WRITE_H
#define CIA402_EXT_HM_WRITE_H

#include "cia402_ext_params.h"

#ifdef __cplusplus
extern "C" {
#endif


/* Update homing block atomically (parameters + state) */
void cia402_ext_update_hm_all(Cia402ExtParams* p, const Cia402ExtHm* in);

/* Update only homing parameters (keeps runtime state) */
void cia402_ext_update_hm_params(Cia402ExtParams* p, const Cia402ExtHm* in_params_only);

/* Example mapping:
 * - From your legacy ST_ECATHOMEPARA (with pointers) to Cia402ExtHm values
 * - Provided as a template; edit it to match your real struct/field names.
 */
void cia402_map_homepara_to_ext_hm_template(const void* legacy_homepara, Cia402ExtHm* dst);

#ifdef __cplusplus
}
#endif

#endif /* CIA402_EXT_HM_WRITE_H */
