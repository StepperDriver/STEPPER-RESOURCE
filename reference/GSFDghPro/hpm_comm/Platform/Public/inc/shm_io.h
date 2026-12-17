#ifndef INC_SHM_IO_H_
#define INC_SHM_IO_H_

#include <stdint.h>
#include "shm_fields.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Raw byte IO by absolute offset (relative to struct st_shm base). */
int shm_read_bytes(uint32_t off, void* dst, uint16_t len);
int shm_write_bytes(uint32_t off, const void* src, uint16_t len);

/* Typed helpers by axis + key. Return 0 on success, negative on error. */
int shm_read_u16(uint16_t axis, ShmFieldKey key, uint16_t* out);
int shm_read_u32(uint16_t axis, ShmFieldKey key, uint32_t* out);
int shm_read_s32(uint16_t axis, ShmFieldKey key, int32_t* out);

int shm_write_u16(uint16_t axis, ShmFieldKey key, uint16_t v);
int shm_write_u32(uint16_t axis, ShmFieldKey key, uint32_t v);
int shm_write_s32(uint16_t axis, ShmFieldKey key, int32_t v);

#ifdef __cplusplus
}
#endif

#endif /* INC_SHM_IO_H_ */
