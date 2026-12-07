/**
 * @file    modbus_slave_driver.h
 * @brief   Modbus slave driver header file
 * @author  zhang.dechong(zhang.dechong@googoltech.com)
 * @date    2024-6-12
 * @attention
 * All rights reserved.</center></h2>
 *
 */
#ifndef __MODBUS_SLAVE_DRIVER_H
#define __MODBUS_SLAVE_DRIVER_H

#include "modbus_slave.h"
#include "misc_basic.h"
#include "misc_config.h"

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus


/**
 * @brief   modbus slave holding register structure
 */
typedef union modbus_slave_holding_reg
{

   struct
   {

        uint16_t reg16_0;
        uint16_t reg16_1;
        uint16_t reg16_2;
        uint16_t reg16_3;

        uint32_t reg32_0;
        uint32_t reg32_1;
        uint32_t reg32_2;

   }param;

   uint16_t holding_reg[MODBUS_HOLDING_REGISTER_END_ADDR-1];

}modbus_slave_holding_reg_t;

/**
 * @brief   modbus slave user data
 */
typedef struct slave_user_data
{

    modbus_slave_holding_reg_t *reg;

}modbus_slave_user_data_t;



/**
 * @brief   modbus slave global 
 */
extern modbus_slave_t g_modbus_slave;


int16_t modbus_slave_driver_init(void);








#ifdef __cplusplus
}
#endif // __cplusplus

#endif // !__MODBUS_SLAVE_H
