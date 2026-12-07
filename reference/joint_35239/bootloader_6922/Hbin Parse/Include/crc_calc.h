#ifndef __CRC_CALC_H__
#define __CRC_CALC_H__

#include "result_val_def.h"
#include <stdint.h>

enum
{
    STORAGE_TYPE_LITTLE_ENDIAN = 0,
    STORAGE_TYPE_BIG_ENDIAN
};

uint16_t crc16_lookup_tbl(uint8_t *data_p, uint32_t data_len);
void crc16_insert_code(uint8_t *data_p, uint32_t data_len, uint8_t strg_type);
retcode_t crc16_check_code(uint8_t *data_p, uint32_t data_len, uint8_t strg_type);

#endif
