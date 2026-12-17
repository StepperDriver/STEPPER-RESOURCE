/***********************************************************************************************************************
 * DISCLAIMER
 * This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products. No
 * other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
 * applicable laws, including copyright laws.
 * THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING
 * THIS SOFTWARE, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED. TO THE MAXIMUM
 * EXTENT PERMITTED NOT PROHIBITED BY LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES
 * SHALL BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO THIS
 * SOFTWARE, EVEN IF RENESAS OR ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
 * Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability of
 * this software. By using this software, you agree to the additional terms and conditions found by accessing the
 * following link:
 * http://www.renesas.com/disclaimer
 *
 * Copyright (C) 2023 Renesas Electronics Corporation. All rights reserved.
 ***********************************************************************************************************************/

#ifndef _MODBUSSERIAL_INTERNAL_H_
#define _MODBUSSERIAL_INTERNAL_H_

#include <modbusSerial.h>
#include <modbusMaster.h>
#include <modbusSlave.h>
#include "modbusCommon.h"

/*===============================================================================================================================*/
/* D E F I N E                                                                                                                   */
/*===============================================================================================================================*/

/**
 * Macros for accessing the global variables
 */
#define MB_SERIAL_STACK_MODE    (gt_serial_stack_info.u8_stack_mode)
#define MB_SERIAL_SLAVE_ID      (gt_serial_stack_info.u8_slave_id)
#define MB_UART_CHANNEL         (gt_serial_stack_info.u8_uart_channel)
#define MB_TIMER_CHANNEL        (gt_serial_stack_info.u8_timer_channel)
#define RETRY_COUNT             (gt_serial_stack_info.u8_retry_count)
#define RESPONSE_TIME_OUT       (gt_serial_stack_info.u32_response_timeout_us)
#define TURNAROUND_DELAY        (gt_serial_stack_info.u32_turnaround_delay_us)
#define INTER_CHAR_TIMEOUT_US   (gt_serial_stack_info.u32_interchar_timeout_us)
#define INTER_FRAME_TIMEOUT_US  (gt_serial_stack_info.u32_interframe_timeout_us)

/**
 * Macro for setting GPIO port
 */
#define GPIO_SET()            gt_serial_stack_info.fp_gpio_set_ptr()

/**
 * Macro for clearing GPIO port
 */
#define GPIO_RESET()          gt_serial_stack_info.fp_gpio_reset_ptr()

/**
 * Macro for accepting the data
 */
#define START_ACCEPTING_SERIAL_DATA()   (gu8_discard_data = 0)

/**
 * Macro for discarding the data
 */
#define START_IGNORING_SERIAL_DATA()    (gu8_discard_data = 1)

/**
 * Macro to accept the data
 */
#define IS_DATA_TO_BE_ACCEPTED()        (gu8_discard_data == 0)

/**
 * For differentiating Broadcast and unicast (based on slave ID)
 */
#define BROADCAST_MODE       (0x00)
#define UNICAST_MODE         (0x01)

/**
 * For Default inter character and inter frame delay
 */
#define DELAY_INTR_CHAR      (750UL)  /** in microseconds */
#define DELAY_INTR_FRAME     (1750UL) /** in microseconds */

/**
 * For defining the packet size during framing
 */
#define SERIAL_FUNC_CODE_READ_PKT_LEN            (6)
#define SERIAL_FUNC_CODE_WRITE_PKT_LEN           (7)
#define SERIAL_FUNC_CODE_READ_WRITE_PKT_LEN      (11)

/**
 * Defines used to indicate the maximum MODBUS packet length in RTU and ASCII mode
 */
#define MAX_RTU_PACKET_LEN                       (256)
#define MAX_ASCII_PACKET_LEN                     (510)

/**
 * For ASCII conversion and CRC and LRC calculation
 */
#define ASCII_START_CHAR                         (0x3A)
#define ASCII_START_CHAR_IDX                     (0)
#define ASCII_CONVERT_START_IDX                  (1)
#define SHIFT_EIGHT_BIT                          (8)
#define SHIFT_FOUR_BIT                           (4)
#define CRC_INIT_VAL                             (0xFF)
#define CRC_LEN                                  (2)
#define IDX_ZERO                                 (0)
#define IDX_ONE                                  (1)
#define IDX_TWO                                  (2)
#define LRC_INIT_VAL                             (0)
#define LRC_LEN                                  (1)
#define CHAR_NINE                                '9'
#define CHAR_A                                   'a'
#define CHAR_ZERO                                '0'
#define DECIMAL_TEN                              (10)
#define DECIMAL_THIRTY_TWO                       (32)

/**
 * Defines for ending characters in ASCII packet
 */
#define ASCII_END_CHAR_CR                        (0x0D)
#define ASCII_END_CHAR_LF                        (0x0A)

/**
 * Defines used to convert the 2 byte data to single byte
 */
#define MASK_HIGH                                (0x00FF)
#define MASK_LOW                                 (0xFF00)

/**
 * For defining offset values for arrays used in framing and parsing
 */
#define SLAVE_ID_IDX                         0
#define FUNC_CODE_IDX                        SLAVE_ID_IDX + 1
#define EXP_CODE_IDX                         FUNC_CODE_IDX + 1
#define NUM_OF_BYT_IDX                       FUNC_CODE_IDX + 1
#define DATA_IDX                             NUM_OF_BYT_IDX + 1
#define ADDRESS_IDX                          FUNC_CODE_IDX + 1
#define ADDRESS_IDX_LO                       ADDRESS_IDX + 1
#define REG_VALUE_IDX                        ADDRESS_IDX_LO + 1
#define VALUE_IDX                            ADDRESS_IDX_LO + 1
#define VALUE_IDX_LO                         VALUE_IDX + 1
#define REQ_ADDRESS_IDX                      FUNC_CODE_IDX + 1
#define REQ_QUANTITY_IDX                     REQ_ADDRESS_IDX + 2
#define REQ_NUM_BYT_IDX                      REQ_QUANTITY_IDX + 2
#define REQ_OUTPUT_VALUE_IDX                 REQ_NUM_BYT_IDX + 1
#define REQ_WRITE_ADDRESS_IDX                6
#define REQ_NUM_WRITE_IDX                    REQ_WRITE_ADDRESS_IDX + 2
#define REQ_NUM_BYT_WRITE_IDX                REQ_NUM_WRITE_IDX + 2
#define REQ_READ_WRITE_VALUE_IDX             REQ_NUM_BYT_WRITE_IDX + 1
#define WRITE_NUM_BYTES                      6

#define CRC_FIELD_SIZE                       (2)
#define EXP_NUM_BYTES                        (3)
#define EXP_INVALID_FUNC                     (0x80)

/**
 * For defining the function code and exception code
 */
#define SUCCESS_EXP_CODE                     (0x00)

/**
 * For verifying slave ID range in validation functions
 */
#define SLAVE_ID_LOW_RANGE                   (0x00)
#define SLAVE_ID_HI_RANGE                    (0xF7)
#define MIN_SLAVE_ID                         (1)
#define MAX_SLAVE_ID                         (247)
#define BROADCAST_ID                         (0)

/**
 * For verifying initial modbus configuration
 */
#define MIN_RESPONSE_TIMEOUT_MS             (1000)
#define MAX_RESPONSE_TIMEOUT_MS             (60* 1000)
#define MIN_TURNAROUND_DELAY_MS             (200)
#define MAX_TURNAROUND_DELAY_MS             (300)
#define MAX_RETRY_COUNT                     (10)
#define MAX_INTER_FRAME_TIME_OUT_US         (5000)
#define MAX_ASCII_INTER_CHAR_DELAY_US       (4000000)

/**
 * Error codes
 */
#define ERR_INVALID_RESP_TIME                (0x20)
#define ERR_INVALID_TURNAROUND_DELAY         (0x21)
#define ERR_INVALID_TIMER_PARAM              (0x23)
#define ERR_INVALID_CHANNEL                  (0x25)
#define ERR_INVALID_BAUDRATE                 (0x26)
#define ERR_INVALID_PARITY                   (0x27)
#define ERR_INVALID_STOPBIT                  (0x28)
#define ERR_FRAME_PKT                        (0x29)
#define ERR_UART_RECV_OPERATION              (0x33)


/**
 * Calculating inter character and inter frame delay based on baud rate
 */
#define INTER_CHAR_DELAY_TIMEOUT_US(value)   ((1.5 * 1000 * 11 * 1000) /(value))
#define INTER_FRAME_DELAY_TIMEOUT_US(value)  ((3.5 * 1000 * 11 * 1000) /(value))
#define MILLI_TO_MICRO(value)                (value * 1000)
#define MICRO_TO_MILLI(value)                (value / 1000)

/**
 * MODBUS serial events
 */
#define HDL_MASTER_REQ  (1)
#define HDL_SLAVE_REQ   (2)

/**
 * For defining timer interval
 */
#define MODBUS_TIMER_INTERVAL                       (1)             // 1[msec]

/**
 * Macro for validating PDU size
 */
#define READ_COIL_PKT_SIZE_CONST                    (6 + CRC_LEN)
#define READ_DISCRETE_INPUT_PKT_SIZE_CONST          (6 + CRC_LEN)
#define READ_HOLDING_REG_PKT_SIZE_CONST             (6 + CRC_LEN)
#define READ_INPUT_REG_PKT_SIZE_CONST               (6 + CRC_LEN)
#define WRITE_SINGLE_COIL_PKT_SIZE_CONST            (6 + CRC_LEN)
#define WRITE_SINGLE_REG_PKT_SIZE_CONST             (6 + CRC_LEN)
#define WRITE_MULTIPLE_COIL_PKT_SIZE_CONST          (7 + CRC_LEN)
#define WRITE_MULTIPLE_REG_PKT_SIZE_CONST           (7 + CRC_LEN)
#define READ_WRITE_MULTIPLE_REG_PKT_SIZE_CONST      (11 + CRC_LEN)

#define READ_COIL_RESP_PKT_SIZE_CONST               (3 + CRC_LEN)
#define READ_DISCRETE_INPUT_RESP_PKT_SIZE_CONST     (3 + CRC_LEN)
#define READ_HOLDING_REG_RESP_PKT_SIZE_CONST        (3 + CRC_LEN)
#define READ_INPUT_REG_RESP_PKT_SIZE_CONST          (3 + CRC_LEN)
#define WRITE_SINGLE_COIL_RESP_PKT_SIZE_CONST       (6 + CRC_LEN)
#define WRITE_SINGLE_REG_RESP_PKT_SIZE_CONST        (6 + CRC_LEN)
#define WRITE_MULTIPLE_COIL_RESP_PKT_SIZE_CONST     (6 + CRC_LEN)
#define WRITE_MULTIPLE_REG_RESP_PKT_SIZE_CONST      (6 + CRC_LEN)
#define READ_WRITE_MULTIPLE_REG_RESP_PKT_SIZE_CONST (3 + CRC_LEN)

/*===============================================================================================================================*/
/* E N U M                                                                                                                   */
/*===============================================================================================================================*/
/**
 * For receiving bytes from uart when it is in ASCII mode
 */
typedef enum {
  UART_WAIT_FOR_COLON = 0x0,              /** waiting for colon */
  UART_WAIT_FOR_LF,                       /** waiting for LF */
  UART_WAIT_FOR_PKT                      /** Waiting for packet */
}UART_STATE;

/**
 * For handling timer when receiving bytes from uart
 */
typedef enum {
  INTER_CHAR_DELAY = 0x0,
  INTER_FRAME_DELAY
}TIMER_STATE;

/*===============================================================================================================================*/
/* S T R U C T U R E                                                                                                             */
/*===============================================================================================================================*/

/**
 * Structure for MODBUS serial stack information
 */
typedef struct _stack_info
{
  uint8_t            u8_stack_mode;                /**< Mode in which the MODBUS serial stack should work in  */
  uint8_t            u8_slave_id;                  /**< Address of MODBUS slave (Only applicable in slave mode) */
  uint8_t            u8_uart_channel;              /**< The hardware UART channel to be used by the MODBUS serial stack */
  uint8_t            u8_timer_channel;             /**< The hardware timer channel to be used by the MODBUS serial stack */
  uint32_t           u32_response_timeout_us;      /**< Response shall be received within this time out */
  uint32_t           u32_turnaround_delay_us;      /**< Delay in between consecutive requests in broadcast mode */
  uint32_t           u32_interchar_timeout_us;     /**< Inter character delay time out for the RTU/ASCII packet */
  uint32_t           u32_interframe_timeout_us;    /**< Inter frame delay for the RTU packet */
  uint8_t            u8_retry_count;               /**< Number of retries to be done in case of an error */
  fp_gpio_callback_t fp_gpio_init_ptr;             /**< Callback function pointer to invoke the initialize the GPIO used for RS485 direction control */
  fp_gpio_callback_t fp_gpio_set_ptr;              /**< Callback function pointer to set the GPIO used for RS485 direction control */
  fp_gpio_callback_t fp_gpio_reset_ptr;            /**< Callback function pointer to reset the GPIO used for RS485 direction control  */
}serial_stack_info_t;

typedef struct _stack_info* p_serial_stack_info_t;

/**
 * This structure contains the information required to form a request packet which is sent to server
 */
typedef struct _mbserial_queue_elmnt
{
  fp_callback_notify_t  fpt_callback_notify;                /**< Function pointer for the call back notification in non blocking API mode.
                                                                 If this argument is set to NULL then it is in blocking mode.*/
  void*             pu8_output_response;                    /**< Pointer to the response structure from the API */
  void*             pu8_input_request;                      /**< Pointer to the request structure from the API */
  uint32_t          u32_num_of_bytes;                       /**< Specifies the number of bytes in the data packet field */
  uint8_t           aru8_data_packet[MAX_DATA_SIZE];        /**< Contains the data provided by the user application */
  uint8_t           u8_cmd_mode;                            /**< Contains whether the stack is in unicast or broadcast mode */
  uint8_t           u8_slave_id;                            /**< Contains slave id in the request */
  uint8_t           u8_func_code;                           /**< Contains function code in the request */
}mbserial_queue_elmnt_t;

typedef struct _mbserial_queue_elmnt* p_mbserial_queue_elmnt_t;

/**
* This structure contains the information required for communication using the mailbox
*/
typedef struct _mbserial_mlbx_elmnt
{
      void*       pu8_mailbox_elmnt;       /**< Pointer to the data to be sent to mailbox */
      uint32_t    u32_mailbox_elmnt_type;  /**< Specifies the type of the data to be sent */
}mbserial_mlbx_elmnt_t;

typedef struct _mbserial_mlbx_elmnt* p_mbserial_mlbx_elmnt_t;

/*===============================================================================================================================*/
/* Global variable declarations                                                                                                  */
/*===============================================================================================================================*/

/**
 * To store the MODBUS application APIs registered by the user
 */
extern p_slave_map_init_t    pt_slave_map_init;

/**
 * To store serial stack information received from serial_stack_init_info_t structure provided by the user
 */
extern serial_stack_info_t                     gt_serial_stack_info;

/**
 * Array to store received packet
 */
extern uint8_t     gu8_mb_rcv_pkt[MAX_RECV_DATA_SIZE];

/**
 * Variable to store received length
 */
extern uint32_t    gu32_recv_pkt_len;

/**
 * Array to store send packet
 */
extern uint8_t     gu8_mb_snd_pkt[MAX_SND_DATA_SIZE];

/**
 * Variable to store send length
 */
extern uint32_t    gu32_snd_pkt_len;

/**
 * Variable to discard data received after inter character delay
 */
extern uint8_t     gu8_discard_data;

extern uint8_t     gu8_read_char;

/*===============================================================================================================================*/
/* P R O T O T Y P E S                                                                                                           */
/*===============================================================================================================================*/

/** @brief MODBUS serial frame packet
 *
 *  This function frames a packet with the information provided by the user application.
 *  Depending on the mode of the stack, structure is passed to corresponding functions.
 *  For RTU (both master and slave), Modbus_rtu_frame_pkt() is invoked. Similarly for ASCII (both master and slave),
 *  Modbus_ascii_frame_pkt() is invoked. If the stack is in Slave mode additional framing is needed which is done by
 *  invoking the Modbus_slave_frame_response().
 *
 *  @param[out]     pu8_mb_snd_pkt              Pointer to the array storing packet to be send.
 *  @param[out]     pu32_snd_pkt_len            Length of the packet framed
 *  @param[in,out]  pt_mbserial_queue_elmnt     Structure pointer containing user information
 *
 *  @retval void
 */
 void_t Modbus_serial_frame_pkt(
                                puint8_t                 pu8_mb_snd_pkt,
                                puint32_t                pu32_snd_pkt_len,
                                p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS RTU frame packet
 *
 *  This function frames a packet for RTU device with the information provided by
 *  the user application. For calculating CRC, calculate_crc() is used.
 *
 *  @param[out]    pu8_mb_snd_pkt           Pointer to the array storing packet to be send.
 *  @param[out]    pu32_snd_pkt_len         Length of the packet framed
 *  @param[in,out] pt_mbserial_queue_elmnt  Structure pointer containing user information
 *
 *  @retval void
 */
 void_t Modbus_rtu_frame_pkt(
                             puint8_t                 pu8_mb_snd_pkt,
                             puint32_t                pu32_snd_pkt_len,
                             p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS ASCII frame packet
 *
 *  This function frames a packet for ASCII device with the information provided by
 *  the user application. For calculating LRC, calculate_lrc() is used.
 *
 *  @param[out]    pu8_mb_snd_pkt          Pointer to the array storing packet to be send.
 *  @param[out]    pu32_snd_pkt_len        Length of the packet framed
 *  @param[in,out] pt_mbserial_queue_elmnt Structure pointer containing user information
 *
 *  @retval void
 */
 void_t Modbus_ascii_frame_pkt(
                               puint8_t                 pu8_mb_snd_pkt,
                               puint32_t                pu32_snd_pkt_len,
                               p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS serial send packet
 *
 *  This function sends the prepared packet to lower layer (transport layer).
 *
 *  @param[in] pu8_mb_snd_pkt       Pointer to the MODBUS send packet array.
 *  @param[in] u32_snd_pkt_len      Length of the MODBUS send packet
 *
 *  @retval void
 */
 void_t Modbus_serial_send_pkt(
                               puint8_t pu8_mb_snd_pkt,
                               uint32_t u32_snd_pkt_len);

/** @brief MODBUS serial send packet
 *
 *  This function sends the prepared packet through UART.
 *  Depending on the mode of the stack, the corresponding functions are invoked.
 *  For RTU (both master and slave), Modbus_rtu_send() is invoked. Similarly for ASCII (both master and slave)
 *  Modbus_ascii_send() is invoked.
 *
 *  @param[in] pu8_mb_snd_pkt       Pointer to the MODBUS send packet array.
 *  @param[in] u32_snd_pkt_len      Length of the MODBUS send packet
 *
 *  @retval void
 */
 void_t Modbus_serial_send(
                           puint8_t pu8_mb_snd_pkt,
                           uint32_t u32_snd_pkt_len);


/** @brief MODBUS serial parse packet
 *
 *  This function parse the received packet and updates the structure that contains information to be provided to the user.
 *  Depending on the mode of the stack, the corresponding functions are invoked.
 *  For RTU (both master and slave), Modbus_rtu_parse_pkt() is invoked. Similarly for ASCII (both master and slave)
 *  Modbus_ascii_parse_pkt() is invoked.
 *
 *  @param[in]    pu8_mb_recv_pkt           Pointer to the MODBUS receive packet array
 *  @param[in]    pu32_recv_pkt_len         Length of the MODBUS receive packet
 *  @param[out]   pt_mbserial_queue_elmnt   Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
 uint32_t Modbus_serial_parse_pkt(
                                  puint8_t                 pu8_mb_recv_pkt,
                                  puint32_t                pu32_recv_pkt_len,
                                  p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS RTU parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]   pu8_mb_recv_pkt            Pointer to the MODBUS receive packet array.
 *  @param[in]   pu32_recv_pkt_len          Length of the MODBUS receive packet
 *  @param[out] pt_mbserial_queue_elmnt     Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
 uint32_t Modbus_rtu_parse_pkt(
                               puint8_t                 pu8_mb_recv_pkt,
                               puint32_t                pu32_recv_pkt_len,
                               p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS ASCII parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]    pu8_mb_recv_pkt           Pointer to the MODBUS receive packet array.
 *  @param[in]    pu32_recv_pkt_len         Length of the MODBUS receive packet
 *  @param[out]   pt_mbserial_queue_elmnt   Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
 uint32_t Modbus_ascii_parse_pkt(
                                 puint8_t                 pu8_mb_recv_pkt,
                                 puint32_t                pu32_recv_pkt_len,
                                 p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS Master parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]    pu8_mb_recv_pkt            Pointer to the MODBUS receive packet array.
 *  @param[in]    pu32_recv_pkt_len          Length of the MODBUS receive packet
 *  @param[out]   pt_mbserial_queue_elmnt    Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII master stack mode
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU master stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
 uint32_t Modbus_master_parse_pkt(
                                  puint8_t                 pu8_mb_recv_pkt,
                                  puint32_t                pu32_recv_pkt_len,
                                  p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

 /** @brief MODBUS Slave parse packet
 *
 *  This function parses the packet received from UART. The structure that contains information to be provided to the user is updated.
 *
 *  @param[in]    pu8_mb_recv_pkt            Pointer to the MODBUS receive packet array.
 *  @param[in]    pu32_recv_pkt_len          Length of the MODBUS receive packet
 *  @param[out]   pt_mbserial_queue_elmnt    Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on parsing of packet received is successful
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII slave stack mode
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU slave stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_MEM_ALLOC if memory allocation fails
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
 uint32_t Modbus_slave_parse_pkt(
                                 puint8_t                 pu8_mb_recv_pkt,
                                 puint32_t                pu32_recv_pkt_len,
                                 p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS master validate packet
 *
 *  This function validates the packet received from UART and returns error if validation fails.
 *
 *  @param[in] pt_mbserial_queue_elmnt  Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on validation of packet received is successful
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII master stack mode
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU master stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
 uint32_t Modbus_master_validate_pkt(
                                     p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS slave validate packet
 *
 *  This function validates the packet received from UART and returns error if validation fails.
 *
 *  @param[in] pt_mbserial_queue_elmnt   Structure pointer that contains information to be provided to the user
 *
 *  @retval ERR_OK on validation of packet received is successful
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII slave stack mode
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_SLAVE_ID_MISMATCH if the slave id in the request is not its own slave id or broadcast id
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU slave stack mode
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
 uint32_t Modbus_slave_validate_pkt(
                                    p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS serial cyclic Redundancy check calculation
 *
 *  This function calculates the CRC of the packet.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          Length of the MODBUS packet
 *
 *  @retval calculated CRC value
 */
 uint32_t Modbus_rtu_crc_calculate(
                                   puint8_t pu8_mb_pkt,
                                   uint32_t u32_pkt_len);

 /** @brief MODBUS serial longitudinal Redundancy check calculation
 *
 *  This function calculates the LRC of the packet.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          Length of the MODBUS packet
 *
 *  @retval calculated LRC value
 */
 uint8_t Modbus_ascii_lrc_calculate(
                                    puint8_t pu8_mb_pkt,
                                    uint32_t u32_pkt_len);

 /** @brief MODBUS serial cyclic Redundancy check validation
 *
 *  This function validates the CRC of the received packet. The CRC of the received
 *  packet is calculated and compared with the value present in the packet. If both
 *  values are same, CRC validation is successful.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          Length of the MODBUS packet
 *
 *  @retval ERR_OK if validation of CRC is successful
 *  @retval ERR_CRC_CHECK if validation fails
 */
 uint32_t Modbus_rtu_crc_validate(
                                  puint8_t pu8_mb_pkt,
                                  uint32_t u32_pkt_len);

/** @brief MODBUS serial longitudinal Redundancy check validation
 *
 *  This function validates the LRC of the received packet. The LRC of the received
 *  packet is calculated and compared with the value present in the packet. If both
 *  values are same, LRC validation is successful.
 *
 *  @param[in] pu8_mb_pkt           Pointer to the MODBUS packet array.
 *  @param[in] u32_pkt_len          Length of the MODBUS packet
 *
 *  @retval ERR_OK on validation of LRC is successful
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 */
 uint32_t Modbus_ascii_lrc_validate(
                                    puint8_t pu8_mb_pkt,
                                    uint32_t u32_pkt_len);

 /** @brief MODBUS RTU to ASCII Conversion
 *
 *  This function converts the MODBUS PDU in hex form to its ASCII values.
 *
 *  @param[in] pu8_rtu_pkt            Pointer to the input RTU array.
 *  @param[in] u32_rtu_pkt_size  Number of bytes in the in the input RTU array.
 *  @param[out] pu8_ascii_pkt            Pointer to the output ASCII array.
 *  @param[out] pu32_ascii_pkt_size Pointer to return number of bytes in the in the output ASCII array.
 *
 *  @retval void
 */
 void_t Modbus_rtu_to_ascii(
                            puint8_t pu8_rtu_pkt,
                            uint32_t u32_rtu_pkt_size,
                            puint8_t pu8_ascii_pkt,
                            puint32_t pu32_ascii_pkt_size);

 /** @brief MODBUS ASCII to RTU Conversion
 *
 *  This function converts the array of ASCII values to its equivalent hex values.
 *
 *  @param[in] pu8_ascii_pkt           Pointer to the input ASCII array.
 *  @param[in] u32_ascii_pkt_size    Number of bytes in the input ASCII array.
 *  @param[out] pu8_rtu_pkt         Pointer to return the output RTU array.
 *  @param[out] pu32_rtu_pkt_size   Pointer to return the number of bytes in the in the output RTU array.
 *
 *  @retval void
 */
 void_t Modbus_ascii_to_rtu(
                            puint8_t  pu8_ascii_pkt,
                            uint32_t  u32_ascii_pkt_size,
                            puint8_t  pu8_rtu_pkt,
                            puint32_t pu32_rtu_pkt_size);

 /** @brief MODBUS Master frame check
 *
 *  This function validates the slave id and function code.
 *
 *  @param[in] pu8_mb_recv_pkt      Pointer to the MODBUS receive packet array.
 *  @param[in] u32_recv_pkt_len     length of the MODBUS receive packet
 *
 *  @retval ERR_OK on success
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
 uint32_t Modbus_master_frame_check(
                                    puint8_t pu8_mb_recv_pkt,
                                    uint32_t u32_recv_pkt_len);

/** @brief Modbus Slave frame check
 *
 *  This function validates the slave id and function code.
 *
 *  @param[in] pu8_mb_recv_pkt      Pointer to the MODBUS receive packet array.
 *  @param[in] u32_recv_pkt_len     length of the MODBUS receive packet
 *
 *  @retval ERR_OK on success
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is invalid
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 *  @retval ERR_OK_WITH_NO_RESPONSE if no response for broadcast packet is required
 */
 uint32_t Modbus_slave_frame_check(
                                   puint8_t pu8_mb_recv_pkt,
                                   uint32_t u32_recv_pkt_len);

 /** @brief RS485 Transmit enable
 *
 *  This function switches RS485 transceiver to transmission mode.
 *
 *  @retval void
 */
 void_t Modbus_RS485_TX_enable(
                               void);

 /** @brief RS485 Transmit disable
 *
 *  This function switches RS485 transceiver to reception mode.
 *
 *  @retval void
 */
 void_t Modbus_RS485_TX_disable(
                                void);

/** @brief MODBUS Slave frame response
 *
 *  This function is invoked when the stack is in slave mode(RTU or ASCII).
 *  The mb_serial structure is updated using the information from response structure provided by the user Application.
 *
 *  @param[out] pt_mbserial_queue_elmnt     Structure pointer containing user information
 *
 *  @retval void
 */
void_t Modbus_slave_frame_response(
                                   p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS Master frame request
 *
 *  This function is invoked when the stack is in master mode(RTU or ASCII).
 *  The mb_serial structure is updated using the information from request structure provided by the user Application.
 *
 *  @param[out] pt_mbserial_queue_elmnt     Structure pointer containing user information
 *
 *  @retval void
 */
void_t Modbus_master_frame_request(
                                   p_mbserial_queue_elmnt_t pt_mbserial_queue_elmnt);

/** @brief MODBUS ASCII receive character
 *
 *  This function is invoked if the stack mode is ASCII master or slave when a character is received
 *
 *  @param u8_read_char received character
 *
 *  @retval none
 */
void_t Modbus_ascii_recv_char(
                              uint8_t u8_read_char);

/** @brief MODBUS RTU receive character for MODBUS RTU master and slave mode
 *
 *  This function is invoked if the stack mode is RTU when a character is received
 *
 *  @param u8_recv_char received character
 *
 *  @retval none
 */

void_t Modbus_rtu_recv_char(
                            uint8_t u8_recv_char);

/** @brief MODBUS RTU receive character for master stack mode
 *
 *  This function is invoked if the stack mode is RTU master when a character is received
 *
 *  @param u8_recv_char received character
 *
 *  @retval none
 */
void_t Modbus_recv_char_master(
                               uint8_t u8_recv_char);

/** @brief MODBUS timer Interrupt Handler
 *
 *  This function handles timer ISR
 *
 *  @retval none
 *
 */
void Modbus_timer_handler(
                          void );

#endif  /* _MODBUSSERIAL_INTERNAL_H_ */
/* End of File */
