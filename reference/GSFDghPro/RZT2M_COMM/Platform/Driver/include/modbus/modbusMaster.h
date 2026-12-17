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

#ifndef _MODBUSMASTER_H_
#define _MODBUSMASTER_H_

/*===============================================================================================================================*/
/* I N C L U D E                                                                                                                 */
/*===============================================================================================================================*/
#include "modbusTypedef.h"

/*===============================================================================================================================*/
/* T Y P E D E F                                                                                                                 */
/*===============================================================================================================================*/
/**
 * @brief Call back function pointer for notification
 *
 * This call back function is only applicable in master mode configuration of MODBUS stack.
 *
 * Application developer can assign a call back function to this function pointer in non-blocking call of master mode APIs.
 * Stack invokes the registered call back function when read/write request get response from slave side.
 * If user set this argument to NULL, the APIs become act as blocking call.
 *
 * @param[in]  u32_resp_code      Response code
 * @retval void
 */
typedef void (*fp_callback_notify_t)(uint32_t u32_resp_code);

/**
 * @brief Call back function pointer for notification
 *
 * This call back function is only applicable in master mode configuration of MODBUS stack.
 *
 * Application developer can assign a call back function to this function pointer in non-blocking call of master mode APIs.
 * Stack invokes the registered call back function when read/write request get response from slave side.
 * If user set this argument to NULL, the APIs become act as blocking call.
 *
 * @param[in]  u32_resp_code      Response code
 * @retval void
 */
typedef void (*fp_mb_callback_notify_t)(uint32_t u32_resp_code);


/*===============================================================================================================================*/
/* P R O T O T Y P E S                                                                                                   */
/*===============================================================================================================================*/

/** @brief MODBUS read coils
 *
 *  This API is used to read data from coils when requested.
 *  If this API returns an error, the data field in the response structure will be invalid.
 *
 *  @param[in]  pt_req_read_coils       Structure pointer to read coil request
 *  @param[out] pt_resp_read_coils      Structure pointer to read coil response
 *  @param[in]  fp_callback_notify      Function pointer argument for the call back notification in non blocking API mode.
                                        If this argument is set to NULL API become blocking.
 *
 *  @retval ERR_OK if coil read is successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_NUM_OF_COILS if the number of coils provided is not within the specified limit
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_read_coils(
                           p_req_read_coils_t       pt_req_read_coils,
                           p_resp_read_coils_t      pt_resp_read_coils,
                           fp_callback_notify_t     fp_callback_notify);

/** @brief MODBUS read discrete inputs
 *
 *  This API is used to read data from discrete input when requested.
 *  If this API returns an error, the data field in the response structure will be invalid.
 *
 *  @param[in]  pt_req_read_inputs      Structure pointer to read input request
 *  @param[out] pt_resp_read_inputs     Structure pointer to read input response
 *  @param[in]  fp_callback_notify      Function pointer argument for the call back notification in non blocking API mode.
 *                                      If this argument is set to NULL API become blocking.
 *  @retval ERR_OK on discrete input read successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_NUM_OF_INPUTS if the number of inputs provided is not within the specified limit
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_read_discrete_inputs(
                                     p_req_read_inputs_t    pt_req_read_inputs,
                                     p_resp_read_inputs_t   pt_resp_read_inputs,
                                     fp_callback_notify_t   fp_callback_notify);

/** @brief MODBUS read holding registers
 *
 *  This API is used to read data from holding registers when requested.
 *  If this API returns an error, the data field in the response structure will be invalid.
 *
 *  @param[in]  pt_req_read_holding_reg   Structure pointer to read holding reg request
 *  @param[out] pt_resp_read_holding_reg  Structure pointer to read holding reg response
 *  @param[in]  fp_callback_notify        Function pointer argument for the call back notification in non blocking API mode.
 *                                        If this argument is set to NULL API become blocking.
 *  @retval ERR_OK if holding register read successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_NUM_OF_REG if the number of registers provided is not within the specified limit
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_read_holding_registers(
                                       p_req_read_holding_reg_t  pt_req_read_holding_reg,
                                       p_resp_read_holding_reg_t pt_resp_read_holding_reg,
                                       fp_callback_notify_t      fp_callback_notify);

/** @brief MODBUS read input registers
 *
 *  This API is used to read data from input registers when requested.
 *  If this API returns an error, the data field in the response structure will be invalid.
 *
 *  @param[in]  pt_req_read_input_reg   Structure pointer to read input reg request
 *  @param[out] pt_resp_read_input_reg  Structure pointer to read input reg response
 *  @param[in]  fp_callback_notify      Function pointer argument for the call back notification in non blocking API mode.
 *                                      If this argument is set to NULL API become blocking.
 *  @retval ERR_OK if input register read successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_NUM_OF_REG if the number of registers provided is not within the specified limit
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_read_input_registers(
                                     p_req_read_input_reg_t  pt_req_read_input_reg,
                                     p_resp_read_input_reg_t pt_resp_read_input_reg,
                                     fp_callback_notify_t    fp_callback_notify);

/** @brief MODBUS write single coil
 *
 *  This API is used to write data to single coil when requested.
 *
 *  @param[in]  pt_req_write_single_coil  Structure pointer to write single coil request
 *  @param[out] pt_resp_write_single_coil Structure pointer to write single coil response
 *  @param[in]  fp_callback_notify        Function pointer argument for the call back notification in non blocking API mode.
 *                                        If this argument is set to NULL API become blocking.
 *  @retval ERR_OK if single coil write is successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_OUTPUT_VALUE if the value of the registers is invalid
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_write_single_coil(
                                  p_req_write_single_coil_t  pt_req_write_single_coil,
                                  p_resp_write_single_coil_t pt_resp_write_single_coil,
                                  fp_callback_notify_t       fp_callback_notify);

/** @brief MODBUS write single register
 *
 *  This API is used to write data to single register when requested.
 *
 *  @param[in]  pt_req_write_single_reg   Structure pointer to write single reg request
 *  @param[out] pt_resp_write_single_reg  Structure pointer to write single reg response
 *  @param[in]  fp_callback_notify        Function pointer argument for the call back notification in non blocking API mode.
 *                                        If this argument is set to NULL API become blocking.
 *  @retval ERR_OK if single register write is successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_write_single_reg(
                                 p_req_write_single_reg_t  pt_req_write_single_reg,
                                 p_resp_write_single_reg_t pt_resp_write_single_reg,
                                 fp_callback_notify_t     fp_callback_notify);

/** @brief MODBUS write multiple coils
 *
 *  This API is used to write data to multiple coils when requested.
 *
 *  @param[in]  pt_req_write_multiple_coils   Structure pointer to write multiple coils request
 *  @param[out] pt_resp_write_multiple_coils  Structure pointer to write multiple coils response
 *  @param[in]  fp_callback_notify            Function pointer argument for the call back notification in non blocking API mode.
 *                                            If this argument is set to NULL API become blocking.
 *  @retval ERR_OK if write multiple coil write successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_NUM_OF_OUTPUTS if the number of outputs is invalid
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_write_multiple_coils(
                                     p_req_write_multiple_coils_t  pt_req_write_multiple_coils,
                                     p_resp_write_multiple_coils_t pt_resp_write_multiple_coils,
                                     fp_callback_notify_t          fp_callback_notify);

/** @brief MODBUS write multiple registers
 *
 *  This API is used to write data to multiple registers when requested
 *
 *  @param[in]  pt_req_write_multiple_reg  Structure pointer to write multiple reg request
 *  @param[out] pt_resp_write_multiple_reg Structure pointer to write multiple reg response
 *  @param[in]  fp_callback_notify         Function pointer argument for the call back notification in non blocking API mode.
 *                                         If this argument is set to NULL API become blocking.
 *  @retval ERR_OK if multiple register write is successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_NUM_OF_REG if the number of registers is invalid
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_write_multiple_reg(
                                   p_req_write_multiple_reg_t  pt_req_write_multiple_reg,
                                   p_resp_write_multiple_reg_t pt_resp_write_multiple_reg,
                                   fp_callback_notify_t        fp_callback_notify);

/** @brief MODBUS read and write multiple registers
 *
 *  This API is used to read and write data to multiple registers when requested.
 *  If this API returns an error, the data field in the response structure will be invalid.
 *
 *  @param[in]  pt_req_read_write_multiple_reg   Structure pointer to read and write multiple reg request
 *  @param[out] pt_resp_read_write_multiple_reg  Structure pointer to read and write multiple reg response
 *  @param[in]  fp_callback_notify           Function pointer argument for the call back notification in non blocking API mode.
 *                                               If this argument is set to NULL API become blocking.
 *  @retval ERR_OK if read/write multiple register is successful
 *  @retval ERR_SYSTEM_INTERNAL for mailbox send or receive failure
 *  @retval ERR_ILLEGAL_OUTPUT_VALUE if the value of the registers is invalid
 *  @retval ERR_INVALID_SLAVE_ID if the slave ID is not valid
 *  @retval ERR_MEM_ALLOC if the memory allocation fail
 *  @retval ERR_SLAVE_ID_MISMATCH if master receives a response from another slave (not from the requested slave)
 *  @retval ERR_CRC_CHECK if CRC validation fails for RTU stack mode
 *  @retval ERR_LRC_CHECK if LRC validation fails for ASCII stack mode
 *  @retval ERR_FUN_CODE_MISMATCH if master receives a response for another function code(not for the requested function code)
 *  @retval ERR_ILLEGAL_FUNCTION if the function code is invalid or if function code is disabled in the stack
 *  @retval ERR_ILLEGAL_DATA_VALUE if data value given is invalid
 */
uint32_t Modbus_read_write_multiple_reg(
                                        p_req_read_write_multiple_reg_t  pt_req_read_write_multiple_reg,
                                        p_resp_read_write_multiple_reg_t pt_resp_read_write_multiple_reg,
                                        fp_callback_notify_t         fp_callback_notify);

/**
 * @brief Call back function for notification
 *
 * This is the default call back function invoked by the master stack if the caller has not registered their own call back handler.
 * It is only applicable in master mode configuration of MODBUS stack.
 *
 * Stack invokes the registered call back function when read/write request get response from slave side.
 *
 * @param[in]  u32_resp_code      Response code/Error code
 * @retval void
 */
void Modbus_callback_notify(uint32_t u32_resp_code);

#endif /* _MODBUSMASTER_H_ */

/* End of File */
