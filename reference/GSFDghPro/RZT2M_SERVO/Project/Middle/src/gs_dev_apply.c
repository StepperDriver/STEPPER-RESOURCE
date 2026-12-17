#include "gs_dev_apply.h"
#include "gs_dev_table.h"
#include "gs_enc.h"

/* NOTE:
 * In an industrial product, you would generalize this by introducing a
 * per-class device manager and keeping handles in a device model.
 *
 * For this framework demo, we keep a single encoder handle per instance in a small static array.
 */

#define GS_MAX_ENC_INST  8u
//static gs_enc_handle_t g_enc_handles[GS_MAX_ENC_INST];
//static uint8_t g_enc_inited[GS_MAX_ENC_INST];

static int enc_apply(uint16_t instance,int16_t n_enc_chl)
{
//    if (instance >= GS_MAX_ENC_INST) return -2;
//
//    /* if never created, create now */
//    if (!g_enc_inited[instance])
//    {
//        if (gs_enc_handle_create_from_instance(&g_enc_handles[instance],n_enc_chl, instance) != GS_ENC_OK)
//            return -3;
//        g_enc_inited[instance] = 1u;
//        (void)gs_enc_start(&g_enc_handles[instance]);
//        return 0;
//    }
//
//    /* re-init strategy (safe default): stop -> destroy -> create -> start */
//    (void)gs_enc_stop(&g_enc_handles[instance]);
//    gs_enc_handle_destroy(&g_enc_handles[instance]);
//
//    if (gs_enc_handle_create_from_instance(&g_enc_handles[instance],n_enc_chl,instance) != GS_ENC_OK)
//        return -4;
//
//    (void)gs_enc_start(&g_enc_handles[instance]);
    return 0;
}

int gs_dev_apply(uint16_t cls, uint16_t instance,int16_t n_enc_chl)
{
//    switch (cls)
//    {
//        case (uint16_t)GS_DRV_CLASS_AXIS1_FIRST_ENCODER:
//            return enc_apply(instance,n_enc_chl);
//
//        default:
//            return -1;
//    }
}
