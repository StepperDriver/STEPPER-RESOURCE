/**
 * @file    modbus_pdu.c
 * @brief   modbus pdu source file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-6
 *
 * @attention
 *
 * All rights reserved.</center></h2>
 *
 */
#include "modbus_pdu.h"
#include "misc_assert.h"

MISC_DEFINE_THIS_MODULE("modbus_pdu")

/**
 * @brief convert the bool list to byte and put in bufer

 @endverbatim
 * @param   m_list coil status list 
 * @param   len    the coil list length
 * @param   m_pbuffer   respond buffer
 * @return  the count of bytes
 */
static uint16_t modbus_pdu_convert_bool_to_byte(const bool *m_list , uint16_t len ,\
                                                uint8_t * const m_pbuffer);

/**
 * @brief convert the bool list to byte and put in bufer

 @endverbatim
 * @param   m_list register status list 
 * @param   len    the register list length
 * @param   m_pbuffer   respond buffer
 * @return  the count of bytes
 */
static uint16_t modbus_pdu_convert_register_to_byte(const uint16_t *m_list , \
                                                    uint16_t len ,\
                                                    uint8_t * const m_pbuffer);


/**
 * @brief generate the pdu respond frame

 @endverbatim
 * @param   m_preqbuffer modbus recieve buffer pointer
 * @param   m_pcoillist  the coil list buffer pointer
 * @param   m_preglist   the register buffer pointer
 * @param   m_prspbuffer modbus respond pdu buffer pointer
 * @return  the buffer length of pdu
 */
uint16_t modbus_pdu_generate_rsp_frame( const uint8_t *m_preqbuffer,\
                                        const bool * m_pcoillist,\
                                        const uint16_t * m_preglist,\
                                        uint8_t * const m_prspbuffer)
{
    uint16_t buffer_len = 0;
    uint16_t op_count;
    uint16_t byte_count;
    modbus_fc_t fc;

    fc = m_preqbuffer[1];

    //set function code
    m_prspbuffer[buffer_len++] = fc;

    //file the respond buffer for each function code
    switch (fc)
    {
    case MODBUS_FC_READ_COILS:
    case MODBUS_FC_READ_DISCRETE_INPUTS:

        MISC_ASSERT(m_pcoillist != NULL);
        //get the count of operation coil
        op_count = (m_preqbuffer[4] << 8) | m_preqbuffer[5];
        //convert bool list
        byte_count = modbus_pdu_convert_bool_to_byte(m_pcoillist,op_count,\
                                                    &m_prspbuffer[buffer_len+1]);
        m_prspbuffer[buffer_len++] = byte_count;
        buffer_len += byte_count;
        break;
    case MODBUS_FC_READ_HOLDING_REGISTERS:
    case MODBUS_FC_READ_INPUT_REGISTERS:

        MISC_ASSERT(m_preglist != NULL);
        //get the count of operation register
        op_count = (m_preqbuffer[4] << 8) | m_preqbuffer[5];
        //convert register list
        byte_count = modbus_pdu_convert_register_to_byte(m_preglist,op_count,\
                                                        &m_prspbuffer[buffer_len+1]);
        m_prspbuffer[buffer_len++] = byte_count;
        buffer_len += byte_count;

        break;
    case MODBUS_FC_WRITE_SINGLE_COIL:
        
        MISC_ASSERT(m_pcoillist != NULL);
        //output address
        m_prspbuffer[buffer_len++] = m_preqbuffer[2];
        m_prspbuffer[buffer_len++] = m_preqbuffer[3];
        
        //echo
        m_prspbuffer[buffer_len++] = (*m_pcoillist == SERVO_ENABLE) ? 0xFF:0x00;
        m_prspbuffer[buffer_len++] = 0x00;
        break;
    case MODBUS_FC_WRITE_SINGLE_REGISTER:

        MISC_ASSERT(m_preglist != NULL);
        //output address
        m_prspbuffer[buffer_len++] = m_preqbuffer[2];
        m_prspbuffer[buffer_len++] = m_preqbuffer[3];

        //echo
        m_prspbuffer[buffer_len++] = (*m_preglist >> 8) & 0xFF;
        m_prspbuffer[buffer_len++] = (*m_preglist >> 0) & 0xFF;

        break;
    case MODBUS_FC_WRITE_MULTIPLE_COILS:
    case MODBUS_FC_WRITE_MULTIPLE_REGISTERS:
        //output address
        m_prspbuffer[buffer_len++] = m_preqbuffer[2];
        m_prspbuffer[buffer_len++] = m_preqbuffer[3];
        m_prspbuffer[buffer_len++] = m_preqbuffer[4];
        m_prspbuffer[buffer_len++] = m_preqbuffer[5];
        break;

    default:
        break;
    }

    return buffer_len;
}









static uint16_t modbus_pdu_convert_bool_to_byte(const bool *m_list , uint16_t len ,\
                                                uint8_t * const m_pbuffer)
{
    uint16_t length = 0;

    if(len > 0)
    {
        //make sure the buffer length enougth 
        length = ((len - 1) >> 3) + 1;

        //convert
        for(uint16_t i = 0; i < length; i++)
        {
            m_pbuffer[i] = 0;
            for(uint16_t j = 0; j < 8;j++)
            {
                if(((i<<3)+j) < len)
                {
                    m_pbuffer[i] = m_pbuffer[i] + ((uint8_t)m_list[i*8+j] << j);
                }
            }
        }
    }

    return length;
}


static uint16_t modbus_pdu_convert_register_to_byte(const uint16_t *m_list ,\
                                                uint16_t len ,\
                                                uint8_t * const m_pbuffer)
{
    uint16_t length = 0;
    if(len > 0)
    {
        for (uint16_t i = 0; i < len; i++)
        {
            m_pbuffer[length++] = ((m_list[i] >> 8) &0xFF);
            m_pbuffer[length++] = (m_list[i] &0xFF);
        }
        
    }
    return length;
}