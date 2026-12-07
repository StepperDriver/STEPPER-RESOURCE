/**
 * @file    modbus_crc16.h
 * @brief   Modbus crc calculate header file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-6
 *
 * @attention
 * All rights reserved.</center></h2>
 *
 */

#ifndef __MODBUS_CRC16_H
#define __MODBUS_CRC16_H

//include header file
#include "misc_basic.h"


#ifdef __cplusplus
extern "C" {
#endif



uint16_t modbus_crc16_calculate(const uint8_t *m_ptr,uint8_t len);



#ifdef __cplusplus
}
#endif

#endif // !__MODBUS_CRC16_H