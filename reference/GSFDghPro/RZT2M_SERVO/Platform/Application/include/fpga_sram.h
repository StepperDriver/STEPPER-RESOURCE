#ifndef __FPGA_SRAM_H
#define __FPGA_SRAM_H

#ifdef __cplusplus
extern "C"{
#endif

#include "driver_bsc.h"


/* public define base address -----------------------------------------------*/
#define CS0_BASE_MOR    (0x50000000) /* Use non-cacheable mirror address */ 
#define CS0_BASE        (0x70000000) /* address */ 

#define sram_write16(address)    (*((volatile uint16_t *)(CS0_BASE_MOR + address)))
  
#define sram_write32(address)    (*((volatile uint32_t *)(CS0_BASE_MOR + address)))


extern void fpga_sram_init(void);






#ifdef __cplusplus
}
#endif

#endif
