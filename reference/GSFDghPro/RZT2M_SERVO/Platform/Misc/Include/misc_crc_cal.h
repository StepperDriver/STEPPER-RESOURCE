#ifndef __MISC_CRC_CAL_H__
#define __MISC_CRC_CAL_H__

#include "misc_basic.h"

#ifdef __cplusplus
extern "C"{
#endif // DEBUG

enum
{
    STORAGE_TYPE_LITTLE_ENDIAN = 0,
    STORAGE_TYPE_BIG_ENDIAN
};

uint16_t crc16_lookup_tbl(uint8_t *data_p, uint32_t data_len);
uint16_t crc16_lookup_tbl_continue(uint16_t crc,uint8_t *data_p, uint32_t data_len);
void crc16_insert_code(uint8_t *data_p, uint32_t data_len, uint8_t strg_type);
int16_t crc16_check_code(uint8_t *data_p, uint32_t data_len, uint8_t strg_type);


#ifdef __cplusplus
}
#endif // DEBUG

#endif
