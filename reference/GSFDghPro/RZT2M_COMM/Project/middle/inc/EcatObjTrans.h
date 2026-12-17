#ifndef _ECATOBJTRANS_H_
#define _ECATOBJTRANS_H_

#include "d_bsp_api.h"
#include "ecat_def.h"

DRIVER_HEADER

#define MODBUS_TO_ECAT_SUBINDEX_CNT   2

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
    uint8_t md_keep_order;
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
} agile_modbus_slave_util_t;

// 声明外部的数据字典 (在 app_modbus_data.c 中定义)
extern const agile_modbus_slave_util_t slave_util;

#define ECAT_USER_OBJECT_START_INDEX            0x2000
#define ECAT_USER_OBJECT_OTHER_INDEX            0x1010

#define OBJ_ADPOINTPOS_START_ADDR       0xE000
#define OBJ_ADPOINTPOS_END_ADDR         0xE0FF

#define BITS2BYTES(b) ((b + 7U) >> 3)

void ecatWriteObjTrans(uint16_t Index, uint8_t Subindex, uint8_t CompleteAccess);
void ecatReadObjTrans(uint16_t Index, uint8_t Subindex, uint8_t CompleteAccess);


UINT8 ecat_sdo_read_func(UINT16 Index, UINT8 Subindex, UINT32 Size, UINT16 MBXMEM * pData, UINT8 bCompleteAccess);
UINT8 ecat_sdo_write_func(UINT16 Index, UINT8 Subindex, UINT32 Size, UINT16 MBXMEM * pData, UINT8 bCompleteAccess);

int16_t ecatReadObj(uint16_t Index, uint8_t Subindex, uint32_t Size, uint8_t bCompleteAccess,uint8_t  * pData,void *pPara);
int16_t ecatWriteObj(uint16_t Index, uint8_t Subindex, uint32_t Size, uint8_t bCompleteAccess,uint8_t  * pData,void *pPara);

uint16_t ecatDataSizeToType(uint16_t size);

DRIVER_FOOTER

#endif
