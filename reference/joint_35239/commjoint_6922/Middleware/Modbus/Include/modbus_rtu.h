/**
 * @file    modbus_rtu.h
 * @brief   Modbus rtu header file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-6
 * @attention
 * All rights reserved.</center></h2>
 *
 */

#ifndef __MODBUS_RTU_H
#define __MODBUS_RTU_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus


/** @addtogroup modbus pdu operation functions
 * @{
 */

bool modbus_rtu_check_frame_integrality(const uint8_t *m_preqbuffer,uint16_t len);
uint16_t modbus_rtu_generate_rsp_frame( const uint8_t *m_preqbuffer,\
                                        const bool *m_pcoillist,\
                                        const uint16_t *m_preglist,\
                                        uint8_t * const m_prspbuffer);

uint16_t modbus_rtu_generate_exception_frame(const uint8_t *m_preqbuffer,\
                                            const uint8_t m_expcode,\
                                            uint8_t *const m_prspbuffer);

/**
 * @}
 */

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // !__MODBUS_RTU_H

