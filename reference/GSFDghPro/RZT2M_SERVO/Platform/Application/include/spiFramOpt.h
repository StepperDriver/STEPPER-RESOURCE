#ifndef API_MR25H10_H
#define API_MR25H10_H

#ifdef __cplusplus
extern "C"{
#endif


#include "DspCpu.h"
  
//调用
#define			FLASH_READ_ERROR_CODE_ID		21845
  

void SclFramOpt_Write16(Uint32 addr, Uint16 *dat);
void SclFramOpt_Write32(Uint32 addr, Uint32 *dat);
void SclFramOpt_Write64(Uint32 addr, Uint64 *dat);
void SclFramOpt_Read16(Uint32 addr, Uint16 *dat);
void SclFramOpt_Read32(Uint32 addr, Uint32 *dat);
void SclFramOpt_Read64(Uint32 addr, Uint64 *dat);


void SclFram_Write16(Uint8 axis, Uint32 offAddr, Uint16 *dat);
void SclFram_Write32(Uint8 axis, Uint32 offAddr, Uint32 *dat);
void SclFram_Write64(Uint8 axis, Uint32 offAddr, Uint64 *dat);
void SclFramInit_Read16(Uint8 axis, Uint32 offAddr, Uint16 *dat);
void SclFramInit_Read32(Uint8 axis, Uint32 offAddr, Uint32 *dat);
void SclFramInit_Read64(Uint8 axis, Uint32 offAddr, Uint64 *dat);

extern	int16     gFlashReadErrSts;     

#ifdef __cplusplus
}
#endif


#endif
