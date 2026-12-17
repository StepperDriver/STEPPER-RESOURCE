#include "gs_od_write.h"
#include "gs_param_store.h"
#include "gs_dev_apply.h"

/* In a real product you may want "deferred commit" (batch writes then commit once). */
static int commit_and_apply(uint16_t cls, uint16_t instance,int16_t n_enc_chl)
{
    int rc = gs_param_store_commit();
    if (rc != 0) return rc;
    return gs_dev_apply(cls, instance,n_enc_chl);
}

int gs_od_write_u16(uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, uint16_t v)
{
    int rc = gs_param_set_u16(cls, instance, prop_id, v);
    if (rc != 0) return rc;
    return commit_and_apply(cls, instance,n_enc_chl);
}
int gs_od_write_u32(uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, uint32_t v)
{
    int rc = gs_param_set_u32(cls, instance, prop_id, v);
    if (rc != 0) return rc;
    return commit_and_apply(cls, instance,n_enc_chl);
}
int gs_od_write_i8(uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, int8_t v)
{
    int rc = gs_param_set_i8(cls, instance, prop_id, v);
    if (rc != 0) return rc;
    return commit_and_apply(cls, instance,n_enc_chl);
}
int gs_od_write_i32(uint16_t cls, uint16_t instance, int16_t n_enc_chl,uint16_t prop_id, int32_t v)
{
    int rc = gs_param_set_i32(cls, instance, prop_id, v);
    if (rc != 0) return rc;
    return commit_and_apply(cls, instance,n_enc_chl);
}
