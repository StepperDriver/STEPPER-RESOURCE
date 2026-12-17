#ifndef __BSP_H
#define __BSP_H

#ifdef __cplusplus
extern "C"{
#endif

#include "stdlib.h"
#include "driver_spi.h"
#include "qspi_flash.h"   
    
//#include "sio_char.h"
//#include "uart_communicate.h"




extern void gt_bsp_init(void);


extern void EI_RZT2M(void);
extern void DI_RZT2M(void);

extern int16_t enable_irq(void);
extern int16_t disable_irq(void);

#ifdef __cplusplus
}
#endif

#endif
