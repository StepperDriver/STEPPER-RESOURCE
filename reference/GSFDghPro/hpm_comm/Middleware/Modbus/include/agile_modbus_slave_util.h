/**
 * @file    agile_modbus_slave_util.h
 * @brief   The simple slave access header file provided by the Agile Modbus software package
 * @author  Ma Longwei (2544047213@qq.com)
 * @date    2022-07-28
 *
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2022 Ma Longwei.
 * All rights reserved.</center></h2>
 *
 */

#ifndef __PKG_AGILE_MODBUS_SLAVE_UTIL_H
#define __PKG_AGILE_MODBUS_SLAVE_UTIL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define MODBUS_TO_ECAT_SUBINDEX_CNT   2

/**
 * Defines used to indicate the exception function codes
 */

/** @addtogroup UTIL
 * @{
 */

/** @addtogroup SLAVE_UTIL
 * @{
 */

/** @defgroup SLAVE_UTIL_Exported_Types Slave Util Exported Types
 * @{
 */

/**
 * @brief   slave register mapping structure
 */
typedef struct agile_modbus_slave_util_map {
    int32_t md_start_addr;                                       /**<Start address */
    int32_t md_sum;                                         /**< end address */
    int16_t md_size[MODBUS_TO_ECAT_SUBINDEX_CNT];//按字来
    uint16_t index[MODBUS_TO_ECAT_SUBINDEX_CNT];
    uint8_t subindex[MODBUS_TO_ECAT_SUBINDEX_CNT];

    /**< 1: 字序固定，不受 getModbusDataInv() （SHM_F_MODBUS_INV_DATA）影响。
     *   仅给旧协议兼容表项使用，默认 0 = 跟随全局参数。*/
    uint8_t md_keep_order;
    
    int32_t (*get)(void *buf, int32_t bufsz);                     /**< Get register data interface */
    int32_t (*set)(int32_t index, int32_t len, void *buf, int32_t bufsz); /**< Set register data interface */
} agile_modbus_slave_util_map_t;

/**
 * @brief   slave function structure
 */
typedef struct agile_modbus_slave_util {
    const agile_modbus_slave_util_map_t *tab_bits;                                            /**< Coil register definition array */
    int32_t nb_bits;                                                                              /**<The number of coil register definition arrays */
    const agile_modbus_slave_util_map_t *tab_input_bits;                                      /**< Discrete input register definition array */
    int32_t nb_input_bits;                                                                        /**<The number of discrete input register definition arrays */
    const agile_modbus_slave_util_map_t *tab_registers;                                       /**< Holding register definition array */
    int32_t nb_registers;                                                                         /**< Number of holding register definition arrays */
    const agile_modbus_slave_util_map_t *tab_input_registers;                                 /**< Input register definition array */
    int32_t nb_input_registers;                                                                   /**<Input register definition array number */
    int32_t (*addr_check)(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info);       /**< Address checking interface */
    int32_t (*special_function)(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info); /**<Special function code processing interface */
    int32_t (*done)(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info, int32_t ret);    /**< Processing end interface */
} agile_modbus_slave_util_t;

/**
 * @}
 */

/** @addtogroup SLAVE_UTIL_Exported_Functions
 * @{
 */
int32_t agile_modbus_slave_util_callback(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info, const void *data);
/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */

#ifdef __cplusplus
}
#endif

#endif /* __PKG_AGILE_MODBUS_SLAVE_UTIL_H */
