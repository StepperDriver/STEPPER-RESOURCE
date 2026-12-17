#ifndef _ECATOBJTRANS_H_
#define _ECATOBJTRANS_H_

#include "d_bsp_api.h"
#include "ecat_def.h"

DRIVER_HEADER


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
void ec_config_pdo_entry(uint16_t n_axis);
DRIVER_FOOTER

#endif
