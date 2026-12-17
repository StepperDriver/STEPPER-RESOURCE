#ifndef GS_TYPES_H
#define GS_TYPES_H
#include <stdint.h>
#include <stddef.h>

typedef enum
{
    GS_DRV_CLASS_NONE    = 0,
    GS_DRV_CLASS_AXIS1_FIRST_ENCODER = 1,
    GS_DRV_CLASS_AXIS1_SECOND_ENCODER=2,
    /* Extend here: GS_DRV_CLASS_UART, GS_DRV_CLASS_SPI, ... */
} gs_drv_class_e;


#endif
