#pragma once
#ifndef GS_DRV_REGISTRY_H
#define GS_DRV_REGISTRY_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "gs_types.h"

typedef struct
{
    const void * const *items;
    size_t count;
} gs_drv_registry_view_t;

/* -------------------------
 * Industrial link-time registration
 * -------------------------
 * Each driver can self-register at link-time by placing a record into a special
 * linker section. This avoids maintaining a central list.
 *
 * Supported:
 *  - GCC/Clang: section("gsdrv_rec") + __start/__stop symbols
 *  - IAR ICCARM: #pragma location="gsdrv_rec" + __root + __section_begin/__section_end
 */
typedef struct
{
    uint16_t cls;          /* gs_drv_class_e */
    uint16_t reserved;
    const void *driver;    /* pointer to driver descriptor */
} gs_drv_record_t;


/* ---- Toolchain glue ---- */
#if defined(__ICCARM__)  /* IAR */
  #include <intrinsics.h>
  #define GS_DRV_USED        __root
  /* Create a unique symbol name using line number. */
  #define GS_DRV__JOIN2(a,b) a##b
  #define GS_DRV__JOIN(a,b)  GS_DRV__JOIN2(a,b)
  #define GS_DRV_REGISTER(cls_, driver_desc_)                                             \
      GS_DRV_USED const gs_drv_record_t GS_DRV__JOIN(gs_drv__rec_, __LINE__) @ "gsdrv_rec" = \
      { (uint16_t)(cls_), 0u, (const void*)(driver_desc_) };

#elif defined(__GNUC__) || defined(__clang__)

#define GS_DRV_USED               __attribute__((used))
#define GS_DRV_SECTION(name)      __attribute__((section(name)))
#define GS_DRV_ALIGN(n)           __attribute__((aligned(n)))
#define GS_DRV__JOIN2(a, b)       a##b
#define GS_DRV__JOIN(a, b)        GS_DRV__JOIN2(a, b)

#define GS_DRV_REGISTER(cls_, driver_desc_)                                        \
    static const gs_drv_record_t                                                   \
    GS_DRV_USED                                                                    \
    GS_DRV_SECTION(".gsdrv_rec")                                                   \
    GS_DRV_ALIGN(4)                                                                \
    GS_DRV__JOIN(gs_drv__rec_, __LINE__) = {                                       \
        (uint16_t)(cls_),                                                          \
        0u,                                                                        \
        (const void *)(driver_desc_)                                               \
    }

#else
  #define GS_DRV_REGISTER(cls_, driver_desc_) /* not supported; use runtime register or override */
#endif

/* =========================
 * Registry API
 * ========================= */
const gs_drv_registry_view_t* gs_drv_get_registry(gs_drv_class_e cls);
int gs_drv_register(gs_drv_class_e cls, const void *driver_desc);


#ifdef __cplusplus
}
#endif
#endif /* GS_DRV_REGISTRY_H */
