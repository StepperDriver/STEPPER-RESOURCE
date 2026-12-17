#include "shm_io.h"
#include <string.h>

#ifndef SHM_TOTAL_SIZE_BYTES
#define SHM_TOTAL_SIZE_BYTES ((uint32_t)sizeof(struct st_shm))
#endif

static int shm_range_check(uint32_t off, uint16_t len)
{
  uint32_t end = off + (uint32_t)len;
  if (end < off) return -2; /* overflow */
  if (end > SHM_TOTAL_SIZE_BYTES) return -3; /* out of range */
  return 0;
}

int shm_read_bytes(uint32_t off, void* dst, uint16_t len)
{
  if (dst == NULL) return -1;
  if (len == 0u) return 0;

  int rc = shm_range_check(off, len);
  if (rc != 0) return rc;

  const volatile uint8_t* base = (const volatile uint8_t*)pGS_SHMDATA;
  /* Copy byte-by-byte to safely read from volatile memory */
  uint8_t* d = (uint8_t*)dst;
  for (uint16_t i = 0u; i < len; i++) {
    d[i] = base[off + (uint32_t)i];
  }
  return 0;
}

int shm_write_bytes(uint32_t off, const void* src, uint16_t len)
{
  if (src == NULL) return -1;
  if (len == 0u) return 0;

  int rc = shm_range_check(off, len);
  if (rc != 0) return rc;

  volatile uint8_t* base = (volatile uint8_t*)pGS_SHMDATA;
  const uint8_t* s = (const uint8_t*)src;
  for (uint16_t i = 0u; i < len; i++) {
    base[off + (uint32_t)i] = s[i];
  }
  return 0;
}

static int shm_check_desc_and_size(uint16_t axis, ShmFieldKey key, uint16_t expect_size, const ShmFieldDesc** out_desc)
{
  const ShmFieldDesc* d = shm_field_desc_get(axis, key);
  if (d == NULL) return -1;
  if (d->size != expect_size) return -4;
  if (out_desc) *out_desc = d;
  return 0;
}

int shm_read_u16(uint16_t axis, ShmFieldKey key, uint16_t* out)
{
  if (out == NULL) return -1;
  const ShmFieldDesc* d = NULL;
  int rc = shm_check_desc_and_size(axis, key, (uint16_t)sizeof(uint16_t), &d);
  if (rc != 0) return rc;

  uint16_t v = 0u;
  rc = shm_read_bytes(shm_field_offset(axis, key), &v, (uint16_t)sizeof(v));
  if (rc == 0) *out = v;
  return rc;
}

int shm_read_u32(uint16_t axis, ShmFieldKey key, uint32_t* out)
{
  if (out == NULL) return -1;
  const ShmFieldDesc* d = NULL;
  int rc = shm_check_desc_and_size(axis, key, (uint16_t)sizeof(uint32_t), &d);
  if (rc != 0) return rc;

  uint32_t v = 0u;
  rc = shm_read_bytes(shm_field_offset(axis, key), &v, (uint16_t)sizeof(v));
  if (rc == 0) *out = v;
  return rc;
}

int shm_read_s32(uint16_t axis, ShmFieldKey key, int32_t* out)
{
  if (out == NULL) return -1;
  const ShmFieldDesc* d = NULL;
  int rc = shm_check_desc_and_size(axis, key, (uint16_t)sizeof(int32_t), &d);
  if (rc != 0) return rc;

  int32_t v = 0;
  rc = shm_read_bytes(shm_field_offset(axis, key), &v, (uint16_t)sizeof(v));
  if (rc == 0) *out = v;
  return rc;
}

int shm_write_u16(uint16_t axis, ShmFieldKey key, uint16_t v)
{
  const ShmFieldDesc* d = NULL;
  int rc = shm_check_desc_and_size(axis, key, (uint16_t)sizeof(uint16_t), &d);
  if (rc != 0) return rc;
  return shm_write_bytes(shm_field_offset(axis, key), &v, (uint16_t)sizeof(v));
}

int shm_write_u32(uint16_t axis, ShmFieldKey key, uint32_t v)
{
  const ShmFieldDesc* d = NULL;
  int rc = shm_check_desc_and_size(axis, key, (uint16_t)sizeof(uint32_t), &d);
  if (rc != 0) return rc;
  return shm_write_bytes(shm_field_offset(axis, key), &v, (uint16_t)sizeof(v));
}

int shm_write_s32(uint16_t axis, ShmFieldKey key, int32_t v)
{
  const ShmFieldDesc* d = NULL;
  int rc = shm_check_desc_and_size(axis, key, (uint16_t)sizeof(int32_t), &d);
  if (rc != 0) return rc;
  return shm_write_bytes(shm_field_offset(axis, key), &v, (uint16_t)sizeof(v));
}
