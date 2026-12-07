/**
 * @file    modbus_pdu.h
 * @brief   Modbus pdu header file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-6
 * @attention
 * All rights reserved.</center></h2>
 *
 */

#ifndef __MODBUS_PDU_H
#define __MODBUS_PDU_H

#include "misc_basic.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/** 
 * classic ModBus frame:
 * /----------------------------------------------------------------------------------/
 * /  <-------------------------------------adu------------------------------------>  /
 * /                      <--------------------pdu------------------->                /
 * / /----------------------------------------------------------------------------/   /
 * / /      address     /     function code     /      data field     /     crc   /   /
 * / /----------------------------------------------------------------------------/   /
 * /----------------------------------------------------------------------------------/
*/

/** @defgroup Modbus_Function_Codes Modbus Function Codes
 * @{
 */
// #define MODBUS_FC_READ_COILS               0x01
// #define MODBUS_FC_READ_DISCRETE_INPUTS     0x02
// #define MODBUS_FC_READ_HOLDING_REGISTERS   0x03
// #define MODBUS_FC_READ_INPUT_REGISTERS     0x04
// #define MODBUS_FC_WRITE_SINGLE_COIL        0x05
// #define MODBUS_FC_WRITE_SINGLE_REGISTER    0x06
// #define MODBUS_FC_READ_EXCEPTION_STATUS    0x07
// #define MODBUS_FC_WRITE_MULTIPLE_COILS     0x0F
// #define MODBUS_FC_WRITE_MULTIPLE_REGISTERS 0x10
// #define MODBUS_FC_REPORT_SLAVE_ID          0x11
// #define MODBUS_FC_MASK_WRITE_REGISTER      0x16
// #define MODBUS_FC_WRITE_AND_READ_REGISTERS 0x17
#define MODBUS_FUNC_CODE\
        X_MACRO(MODBUS_FC_READ_COILS                , 0x01)\
        X_MACRO(MODBUS_FC_READ_DISCRETE_INPUTS      , 0x02)\
        X_MACRO(MODBUS_FC_READ_HOLDING_REGISTERS    , 0x03)\
        X_MACRO(MODBUS_FC_READ_INPUT_REGISTERS      , 0x04)\
        X_MACRO(MODBUS_FC_WRITE_SINGLE_COIL         , 0x05)\
        X_MACRO(MODBUS_FC_WRITE_SINGLE_REGISTER     , 0x06)\
        X_MACRO(MODBUS_FC_READ_EXCEPTION_STATUS     , 0x07)\
        X_MACRO(MODBUS_FC_WRITE_MULTIPLE_COILS      , 0x0F)\
        X_MACRO(MODBUS_FC_WRITE_MULTIPLE_REGISTERS  , 0x10)\
        X_MACRO(MODBUS_FC_REPORT_SLAVE_ID           , 0x11)\
        X_MACRO(MODBUS_FC_MASK_WRITE_REGISTER       , 0x16)\
        X_MACRO(MODBUS_FC_WRITE_AND_READ_REGISTERS  , 0x17)\

/**
 * @brief   Modbus exception code
 * 
 */
typedef enum
{

    #define     X_MACRO(a,b) a = b ,
    MODBUS_FUNC_CODE
    #undef      X_MACRO    

}modbus_fc_t;                    
/**
 * @}
 */


/** @defgroup Modbus_Constants Modbus Constants
 * @{
 */

#define MODBUS_BROADCAST_ADDRESS 0 /**< Modbus broadcast address */

/** @name Quantity limit of Coils
 @verbatim
    Modbus_Application_Protocol_V1_1b.pdf (chapter 6 section 1 page 12)
    Quantity of Coils to read (2 bytes): 1 to 2000 (0x7D0)
    (chapter 6 section 11 page 29)
    Quantity of Coils to write (2 bytes): 1 to 1968 (0x7B0)

 @endverbatim
 * @{
 */
#define MODBUS_MAX_READ_BITS  2000
#define MODBUS_MAX_WRITE_BITS 1968
/**
 * @}
 */

/** @name Quantity limit of Registers
 @verbatim
    Modbus_Application_Protocol_V1_1b.pdf (chapter 6 section 3 page 15)
    Quantity of Registers to read (2 bytes): 1 to 125 (0x7D)
    (chapter 6 section 12 page 31)
    Quantity of Registers to write (2 bytes) 1 to 123 (0x7B)
    (chapter 6 section 17 page 38)
    Quantity of Registers to write in R/W registers (2 bytes) 1 to 121 (0x79)

 @endverbatim
 * @{
 */
#define MODBUS_MAX_READ_REGISTERS     125
#define MODBUS_MAX_WRITE_REGISTERS    123
#define MODBUS_MAX_WR_WRITE_REGISTERS 121
#define MODBUS_MAX_WR_READ_REGISTERS  125
/**
 * @}
 */


/**
 @verbatim
    The size of the MODBUS PDU is limited by the size constraint inherited from
    the first MODBUS implementation on Serial Line network (max. RS485 ADU = 256
    bytes). Therefore, MODBUS PDU for serial line communication = 256 - Server
    address (1 byte) - CRC (2 bytes) = 253 bytes.

 @endverbatim
 */
#define MODBUS_MAX_PDU_LENGTH 253

/**
 @verbatim
    Consequently:
    - RTU MODBUS ADU = 253 bytes + Server address (1 byte) + CRC (2 bytes) = 256
    bytes.
    - TCP MODBUS ADU = 253 bytes + MBAP (7 bytes) = 260 bytes.
    so the maximum of both backend in 260 bytes. This size can used to allocate
    an array of bytes to store responses and it will be compatible with the two
    backends.

 @endverbatim
 */
#define MODBUS_MAX_ADU_LENGTH 260
/**
 * @}
 */


/**
 * @brief   Modbus exception code
 * 
 @verbatim
    Consequently:
    -Modbus_Application_Protocol_V1_1b.pdf (page 48)

 @endverbatim
 */
typedef enum {
    MODBUS_OK                               = 0X00,
    MODBUS_EXCEPTION_ILLEGAL_FUNCTION,
    MODBUS_EXCEPTION_ILLEGAL_DATA_ADDRESS,
    MODBUS_EXCEPTION_ILLEGAL_DATA_VALUE,
    MODBUS_EXCEPTION_SLAVE_OR_SERVER_FAILURE,
    MODBUS_EXCEPTION_ACKNOWLEDGE,
    MODBUS_EXCEPTION_SLAVE_OR_SERVER_BUSY,
    MODBUS_EXCEPTION_NEGATIVE_ACKNOWLEDGE,
    MODBUS_EXCEPTION_MEMORY_PARITY,
    MODBUS_EXCEPTION_NOT_DEFINED,
    MODBUS_EXCEPTION_GATEWAY_PATH,
    MODBUS_EXCEPTION_GATEWAY_TARGET,
    MODBUS_EXCEPTION_UNKNOW                 = 0xff
}modbus_expcode_t;

/**
 *@ brief   Modbus backend type
 */
typedef enum {
    MODBUS_BACKEND_TYPE_RTU = 0, /**< RTU */
    MODBUS_BACKEND_TYPE_TCP      /**< TCP */
} modbus_backend_type_t;

/**
 * @brief   Modbus received message type
 *
 @verbatim
    ---------- Request     Indication ----------
    | Client | ---------------------->| Server |
    ---------- Confirmation  Response ----------

 @endverbatim
 */
typedef enum {

    MODBUS_MSG_INDICATION,  /**< Host-side request message */
    MODBUS_MSG_CONFIRMATION /**< Server-side request message */

} modbus_msg_type_t;


/**
 * @brief   contains the modbus header parameter structure
 */
typedef struct modbus_sft {
    int slave;    /**< slave address */
    int function; /**< function code */
    int t_id;     /**< Transaction identifier */
} modbus_sft_t;

/** @addtogroup modbus pdu operation functions
 * @{
 */

uint16_t modbus_pdu_generate_rsp_frame( const uint8_t *m_preqbuffer,\
                                        const bool *m_pcoillist,\
                                        const uint16_t *m_preglist,\
                                        uint8_t * const m_prspbuffer);



/**
 * @}
 */


#ifdef __cplusplus
}
#endif // __cplusplus

#endif // !__MODBUS_PDU_H



