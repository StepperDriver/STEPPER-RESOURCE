#include "cia402_ext_params.h"

int cia402_ext_snapshot(const Cia402ExtParams* p, Cia402ExtParams* out)//,保证数据完整性是读端用来“安全读取外部参数块”的函数：把 extend_ctl 指向的那块“易变参数”（可能正在被写端更新）拷贝成一份一致的快照，避免读到“写了一半”的数据
{
  if (!p || !out) return -1;
  if (p->hdr.magic != CIA402_EXT_MAGIC) return -2;
  if (p->hdr.ver   != CIA402_EXT_VER)   return -3;
  if (p->hdr.size  != (uint16_t)sizeof(Cia402ExtParams)) return -4;

  for (;;) {
    uint32_t s1 = p->hdr.seq;
    if (s1 & 1u) continue;          /* writing */

    *out = *p;                      /* whole copy */

    uint32_t s2 = p->hdr.seq;
    if (s1 == s2 && !(s2 & 1u)) {
      return 0;                     /* stable snapshot */
    }
  }
}


/* Write-side helpers: use odd/even seq to prevent torn reads */
void cia402_ext_begin_write(Cia402ExtParams* p)
{
  p->hdr.seq++; /* odd */
}

void cia402_ext_end_write(Cia402ExtParams* p)
{
  p->hdr.seq++; /* even */
}

void cia402_ext_init(Cia402ExtParams* p)
{
  if (!p) return;

  p->hdr.magic = CIA402_EXT_MAGIC;
  p->hdr.ver   = CIA402_EXT_VER;
  p->hdr.size  = (uint16_t)sizeof(Cia402ExtParams);
  p->hdr.seq   = 0u;

  p->mode_hint = 0;
  p->common_timeout_ms = 0u;

  /* default masks */
  p->m.pp.pos_kp  = 0;

  /* HM defaults */
  //p->m.hm.home_type = 0;
  p->m.hm.timeout_ms = 0u;
  p->m.hm.HomeStep = 0u;
  p->m.hm.HomeStartMaskBit = 0u;
  p->m.hm.HomeStop = 0u;
  p->m.hm.homeFinish = 0u;
  p->m.hm.home_finish_delay = 0u;

  p->m.csp.csp_filter = 0;
  p->m.csp.csp_limit  = 0;
}

/* Example: update CSP (mode 8) params */
//void cia402_ext_update_csp(Cia402ExtParams* p, int32_t filter, int32_t limit)
//{
//  if (!p) return;
//  cia402_ext_begin_write(p);
//
//  p->mode_hint = 8;
//  p->m.csp.csp_filter = filter;
//  p->m.csp.csp_limit  = limit;
//
//  cia402_ext_end_write(p);
//}
