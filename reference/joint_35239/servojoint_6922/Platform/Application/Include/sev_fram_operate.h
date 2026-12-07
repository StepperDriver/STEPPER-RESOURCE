#ifndef __SEV_FRAM_OPERATE
#define __SEV_FRAM_OPERATE

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // DEBUG






















int16_t sev_param_write8(uint32_t m_offset, uint8_t *m_data,int16_t m_axis);
int16_t sev_param_write16(uint32_t m_offset, uint16_t *m_data,int16_t m_axis);
int16_t sev_param_write32(uint32_t m_offset, uint32_t *m_data,int16_t m_axis);
int16_t sev_param_write64(uint32_t m_offset, uint64_t *m_data,int16_t m_axis);

int16_t sev_param_read8(uint32_t m_offset, uint8_t *m_data,int16_t m_axis);
int16_t sev_param_read16(uint32_t m_offset, uint16_t *m_data,int16_t m_axis);
int16_t sev_param_read32(uint32_t m_offset, uint32_t *m_data,int16_t m_axis);
int16_t sev_param_read64(uint32_t m_offset, uint64_t *m_data,int16_t m_axis);


#ifdef __cplusplus
}
#endif // DEBUG


#endif // !__SEV_FRAM_OPERATE
