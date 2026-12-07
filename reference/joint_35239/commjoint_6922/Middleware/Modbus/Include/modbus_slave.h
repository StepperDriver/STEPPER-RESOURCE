/**
 * @file    modbus_slave.h
 * @brief   Modbus slave header file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-11
 * @attention
 * All rights reserved.</center></h2>
 *
 */
#ifndef __MODBUS_SLAVE_H
#define __MODBUS_SLAVE_H

#include "modbus_pdu.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus


/**
 * @brief   Modbus baud rate and timeout structure
 * 
 */
typedef struct
{

	uint32_t bps;
	uint32_t timeout_us;

}modbus_bps_t;



/**
 * @brief   Modbus slave config structure
 * 
 */
typedef struct modbus_slave_cfg
{
    uint8_t address;    /**< modbus slave address */

    modbus_bps_t bps;   

    uint16_t reg_start;             /**< modbus slave register starting address */
    uint16_t reg_limit;             /**< modbus slave register limitation */

    uint16_t coil_start;            /**< modbus slave coil starting address */
    uint16_t coil_limit;            /**< modbus slave coil limitation */

}modbus_slave_cfg_t;


/**
 * @brief   modbus slave states(fsm)
 */
typedef enum modbus_slave_states
{
    
    MODBUS_SLAVE_STATES_RECIEVE     =   0x00,
    MODBUS_SLAVE_STATES_PARSE       =   0x01,
    MODBUS_SLAVE_STATES_REQUEST     =   0x02,
    MODBUS_SLAVE_STATES_EXCEPTION   =   0x03,
    MODBUS_SLAVE_STATES_SEND        =   0x04,

}modbus_slave_states_t;

typedef struct modbus_slave modbus_slave_t;

/**
 * @brief   modbus slave operation function
 */
typedef struct modbus_slave_ops
{
    //for timer
    void(*fp_clear_timer)(void);
    void(*fp_stop_timer)(void);
    void(*fp_start_timer)(void);

    //for RS485
    void(*fp_rs485_turn_send)(void);
    void(*fp_rs485_turn_receive)(void);
    void(*fp_rs485_sender)(const uint8_t *p_buffer , uint16_t len ,bool *state);

    //for modbus function code
    modbus_expcode_t (*fp_read_holding_reg)(modbus_slave_t *m_slave,\
                                                uint16_t *const reg_list);/**< 0x03*/
    modbus_expcode_t (*fp_write_single_reg)(modbus_slave_t *m_slave,\
                                                uint16_t *const reg_list);/**< 0x06*/
    modbus_expcode_t (*fp_write_multi_reg)(modbus_slave_t *m_slave,\
                                                uint16_t *const reg_list);/**< 0x10*/

}modbus_slave_ops_t;

/**
 * @brief   contains the modbus slave parameter structure
 */
struct modbus_slave
{
    uint8_t address;                /**< modbus slave address */

    bool rx_states;                 /**< modbus slave receive states */
    bool tx_states;                 /**< modbus slave send states */
    uint16_t req_len;                           /**< modbus slave rx length */ 
    uint8_t req_buffer[MODBUS_MAX_ADU_LENGTH];  /**< modbus slave rx buffer */ 
    uint16_t rsp_len;                           /**< modbus slave tx length */ 
    uint8_t rsp_buffer[MODBUS_MAX_ADU_LENGTH];  /**< modbus slave tx buffer */

    modbus_slave_states_t state;    /**< modbus slave states */
    modbus_expcode_t expcode;       /**< modbus slave exception code */

    modbus_slave_cfg_t cfg;         /**< modbus slave config */

    uint16_t reg_start;             /**< modbus slave register starting address */
    uint16_t reg_limit;             /**< modbus slave register limitation */

    uint16_t coil_start;            /**< modbus slave coil starting address */
    uint16_t coil_limit;            /**< modbus slave coil limitation */

    modbus_slave_ops_t *ops;        /**< modbus slave operation function */ 
    void *user_data;                /**< modbus slave user data pointer */ 

};





/** @addtogroup modbus slave operation functions
 * @{
 */

/**
 * @brief   modbus public function
 */
int16_t modbus_slave_set_address(modbus_slave_t *m_slave,uint8_t addr);
int16_t modbus_slave_process_loop(modbus_slave_t *m_slave);
int16_t modbus_slave_receive(modbus_slave_t *m_slave,uint8_t data);
int16_t modbus_slave_timer_handle(modbus_slave_t *m_slave);
int16_t modbus_slave_init(modbus_slave_t *m_slave , modbus_slave_ops_t *m_ops,\
                            modbus_slave_cfg_t *m_cfg,void *m_userdata);

/**
 * @brief   modbus private function
 */
modbus_expcode_t modbus_slave_validity_check(modbus_slave_t *m_slave);
modbus_expcode_t modbus_slave_parse_frame(modbus_slave_t *m_slave);
uint16_t modbus_slave_request_process(modbus_slave_t *m_slave);


/**
 * @}
 */

#ifdef __cplusplus
}
#endif // __cplusplus

#endif // !__MODBUS_SLAVE_H

