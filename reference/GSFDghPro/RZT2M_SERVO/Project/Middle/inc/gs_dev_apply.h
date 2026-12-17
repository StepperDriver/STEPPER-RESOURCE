#pragma once
#ifndef GS_DEV_APPLY_H
#define GS_DEV_APPLY_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Apply a configuration change for a specific device instance.
 *
 * Strategy:
 * 1) If driver supports "apply" hot-update (optional), call it.
 * 2) Otherwise perform a safe re-init: stop -> destroy -> create_from_instance -> start.
 *
 * Currently implemented for encoder class as a reference.
 */
int gs_dev_apply(uint16_t cls, uint16_t instance,int16_t n_enc_chl);

#ifdef __cplusplus
}
#endif
#endif /* GS_DEV_APPLY_H */
