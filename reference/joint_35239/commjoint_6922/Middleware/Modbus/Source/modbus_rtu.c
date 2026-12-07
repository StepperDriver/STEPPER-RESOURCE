/**
 * @file    modbus_rtu.c
 * @brief   modbus rtu source file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-6
 *
 * @attention
 *
 * All rights reserved.</center></h2>
 *
 */
#include "modbus_rtu.h"
#include "modbus_pdu.h"
#include "modbus_crc16.h"

/**
 * @brief generate the pdu respond frame

 @endverbatim
 * @param   m_preqbuffer modbus recieve buffer pointer
 * @param   m_pcoillist  the coil list buffer pointer
 * @param   m_preglist   the register buffer pointer
 * @param   m_prspbuffer modbus respond pdu buffer pointer
 * @return  the buffer length of rtu
 */
uint16_t modbus_rtu_generate_rsp_frame( const uint8_t *m_preqbuffer,\
                                        const bool *m_pcoillist,\
                                        const uint16_t *m_preglist,\
                                        uint8_t * const m_prspbuffer)
{   
    uint16_t len = 0;
    uint16_t crc = 0;

    //fill the slave address
    m_prspbuffer[len++] = m_preqbuffer[0];

    //fill the pdu
    len += modbus_pdu_generate_rsp_frame(m_preqbuffer,m_pcoillist,m_preglist,&m_prspbuffer[len]);

    //calculate respond frame crc
    crc = modbus_crc16_calculate(m_prspbuffer,len);

    //fill the crc value
    m_prspbuffer[len++] = ((crc >> 8) & 0xFF);
    m_prspbuffer[len++] = (crc & 0xFF);

    //return the length of the respond 
    return len;

}


/**
 * @brief generate the pdu exception code respond frame

 @endverbatim
 * @param   m_preqbuffer modbus recieve buffer pointer
 * @param   m_expcode  modbus exception code
 * @param   m_prspbuffer modbus respond pdu buffer pointer
 * @return  the buffer length of rtu for exception frame
 */
uint16_t modbus_rtu_generate_exception_frame(const uint8_t *m_preqbuffer,\
                                        const uint8_t m_expcode,\
                                        uint8_t *const m_prspbuffer)
{
    uint16_t len = 0;

    m_prspbuffer[len++] = m_preqbuffer[0];
    m_prspbuffer[len++] = m_preqbuffer[1] | 0x80;
    m_prspbuffer[len++] = m_expcode;

    return len;

}

/**
 * @brief check the rtu frame integrality

 @endverbatim
 * @param   m_preqbuffer modbus recieve buffer pointer
 * @param   len  the length of modbus recieve buffer include crc value
 * @return  SERVO_TRUE/SERVO_FALSE
 */
bool modbus_rtu_check_frame_integrality(const uint8_t *m_preqbuffer,uint16_t len)
{
    bool rtn;
    //calculate crc value
    rtn = (modbus_crc16_calculate(m_preqbuffer,len) == 0x00)?SERVO_TRUE:SERVO_FALSE;


    return rtn;

}

