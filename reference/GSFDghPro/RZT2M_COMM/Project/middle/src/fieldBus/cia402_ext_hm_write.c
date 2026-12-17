#include "cia402_ext_hm_write.h"
#include <string.h>

void cia402_ext_update_hm_all(Cia402ExtParams* p, const Cia402ExtHm* in)
{
  if (!p || !in) return;
  cia402_ext_begin_write(p);
  p->m.hm = *in;
  cia402_ext_end_write(p);
}

void cia402_ext_update_hm_params(Cia402ExtParams* p, const Cia402ExtHm* in_params_only)
{
  if (!p || !in_params_only) return;

  cia402_ext_begin_write(p);

  /* keep runtime state */
  uint8_t  step = p->m.hm.HomeStep;
  uint8_t  mask = p->m.hm.HomeStartMaskBit;
  uint8_t  stop = p->m.hm.HomeStop;
  uint8_t  fin  = p->m.hm.homeFinish;
  uint16_t dly  = p->m.hm.homeDelay;
  uint16_t dlyl = p->m.hm.homeDelayLimit;
  uint16_t hdc  = p->m.hm.haltDelayCount;
  uint8_t  hf   = p->m.hm.haltFlag;
  uint16_t ffd  = p->m.hm.home_finish_delay;

  p->m.hm = *in_params_only;

  p->m.hm.HomeStep         = step;
  p->m.hm.HomeStartMaskBit = mask;
  p->m.hm.HomeStop         = stop;
  p->m.hm.homeFinish       = fin;
  p->m.hm.homeDelay        = dly;
  p->m.hm.homeDelayLimit   = dlyl;
  p->m.hm.haltDelayCount   = hdc;
  p->m.hm.haltFlag         = hf;
  p->m.hm.home_finish_delay= ffd;

  cia402_ext_end_write(p);
}

/* TEMPLATE ONLY: fill this based on your real legacy struct (ST_ECATHOMEPARA, etc.) */
void cia402_map_homepara_to_ext_hm_template(const void* legacy_homepara, Cia402ExtHm* dst)
{
  (void)legacy_homepara;
  if (!dst) return;
  memset(dst, 0, sizeof(*dst));

  /* Example:
   * const ST_ECATHOMEPARA* src = (const ST_ECATHOMEPARA*)legacy_homepara;
   * dst->home_type            = src->phome_type ? *src->phome_type : 0;
   * dst->home_sw_sch_vel_cmd  = src->phome_sw_sch_vel_cmd ? *src->phome_sw_sch_vel_cmd : 0;
   * dst->HomeStep             = src->HomeStep;
   * ...
   */
}
