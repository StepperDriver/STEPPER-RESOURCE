#include "gs_drv_registry.h"


/* Optional runtime registry (kept small for embedded). */
#ifndef GS_DRV_MAX_CLASS
#define GS_DRV_MAX_CLASS   8
#endif

#ifndef GS_DRV_MAX_ITEMS_PER_CLASS
#define GS_DRV_MAX_ITEMS_PER_CLASS  16
#endif

typedef struct
{
    const void *items[GS_DRV_MAX_ITEMS_PER_CLASS];
    size_t count;
} gs_drv_bucket_t;

static gs_drv_bucket_t g_runtime[GS_DRV_MAX_CLASS];
static gs_drv_registry_view_t g_views[GS_DRV_MAX_CLASS];
static const gs_drv_registry_view_t kEmpty = { 0, 0 };

int gs_drv_register(gs_drv_class_e cls, const void *driver_desc)
{
    if (!driver_desc) return -1;
    if ((int)cls <= 0 || (int)cls >= GS_DRV_MAX_CLASS) return -2;

    gs_drv_bucket_t *b = &g_runtime[(int)cls];
    if (b->count >= (size_t)GS_DRV_MAX_ITEMS_PER_CLASS) return -3;

    b->items[b->count++] = driver_desc;
    return 0;
}

/* -------- Link-time registry scan --------
 * We scan the gsdrv_rec section for records and build per-class views.
 * If a class has runtime-registered drivers, they take precedence.
 */
static void gs_drv_build_view_from_records(gs_drv_class_e cls,
                                            gs_drv_registry_view_t *out,
                                            const gs_drv_record_t *start,
                                            const gs_drv_record_t *stop)
{
    static const void *cache[GS_DRV_MAX_CLASS][GS_DRV_MAX_ITEMS_PER_CLASS];
    size_t n = 0;

    for (const gs_drv_record_t *p = start; p < stop; ++p)
    {
        if ((gs_drv_class_e)p->cls == cls && p->driver)
        {
            if (n < (size_t)GS_DRV_MAX_ITEMS_PER_CLASS)
            {
                cache[(int)cls][n++] = p->driver;
            }
        }
    }

    out->items = (n > 0u) ? (const void * const *)cache[(int)cls] : (const void * const *)0;
    out->count = n;
}

#if defined(__ICCARM__)  /* IAR */
  #include <intrinsics.h>
  /* IAR provides these to get section boundaries */
  #pragma section = "gsdrv_rec"

  static void gs_drv_build_view(gs_drv_class_e cls, gs_drv_registry_view_t *out)
  {
      const gs_drv_record_t *start = (const gs_drv_record_t *)__section_begin("gsdrv_rec");
      const gs_drv_record_t *stop  = (const gs_drv_record_t *)__section_end("gsdrv_rec");
      if (!start || !stop || start >= stop)
      {
          out->items = (const void * const *)0;
          out->count = 0;
          return;
      }
      gs_drv_build_view_from_records(cls, out, start, stop);
  }

#elif defined(__GNUC__) || defined(__clang__)

extern const uint32_t __gsdrv_rec_start[];
extern const uint32_t __gsdrv_rec_end[];

static void gs_drv_build_view(uint16_t cls, gs_drv_registry_view_t *out)
{
    const gs_drv_record_t *start = (const gs_drv_record_t *)__gsdrv_rec_start;
    const gs_drv_record_t *stop  = (const gs_drv_record_t *)__gsdrv_rec_end;

    if (start >= stop)
    {
        out->items = (const void * const *)0;
        out->count = 0;
        return;
    }

    gs_drv_build_view_from_records(cls, out, start, stop);
}

#else
  static void gs_drv_build_view(gs_drv_class_e cls, gs_drv_registry_view_t *out)
  {
      (void)cls;
      out->items = (const void * const *)0;
      out->count = 0;
  }
#endif

#if defined(__GNUC__) || defined(__clang__) || defined(__ICCARM__)
/* Keep weak so projects can override the whole registry policy if desired. */
  #if defined(__GNUC__) || defined(__clang__)
    __attribute__((weak))
  #endif
#endif
const gs_drv_registry_view_t* gs_drv_get_registry(gs_drv_class_e cls)
{

    if ((int)cls <= 0 || (int)cls >= GS_DRV_MAX_CLASS)
    {
        return &kEmpty;
    }

    /* Runtime wins if present. */
    if (g_runtime[(int)cls].count > 0u)
    {
        g_views[(int)cls].items = (const void * const *)g_runtime[(int)cls].items;
        g_views[(int)cls].count = g_runtime[(int)cls].count;
        return &g_views[(int)cls];
    }

    gs_drv_build_view(cls, &g_views[(int)cls]);
    if (g_views[(int)cls].count > 0u)
    {
        return &g_views[(int)cls];
    }

    return &kEmpty;
}
