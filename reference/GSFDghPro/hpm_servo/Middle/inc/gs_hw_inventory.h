#pragma once
#ifndef GS_HW_INVENTORY_H
#define GS_HW_INVENTORY_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    GS_HW_NONE = 0,
    GS_HW_GPIO,
    GS_HW_ADC,
    GS_HW_ENCODER,
    GS_HW_PWM,
    GS_HW_UART,
    GS_HW_SPI
} gs_hw_type_e;

/* Generic static resource descriptor */
typedef struct
{
    gs_hw_type_e type;
    uint16_t     id;        /* resource id: gpio0/adc3/enc1 ... */
    uint16_t     flags;     /* direction, pull, invert, etc. project-defined */
    uintptr_t    base;      /* register base (optional) */
    int32_t      irq;       /* IRQ number (optional, -1 if none) */
    int32_t      pin;       /* pin number (optional, -1 if none) */
    int32_t      alt;       /* alternate function (optional, -1 if none) */
} gs_hw_res_t;

typedef struct
{
    const gs_hw_res_t *items;
    size_t count;
} gs_hw_inventory_t;

/* Optional capability summary (easy for "how many") */
typedef struct
{
    uint16_t gpio_in;
    uint16_t gpio_out;
    uint16_t adc_ch;
    uint16_t enc_ch;
} gs_hw_caps_t;

/* Board-provided static inventory and caps (weak defaults exist). */
const gs_hw_inventory_t* gs_hw_get_inventory(void);
const gs_hw_caps_t*      gs_hw_get_caps(void);

/* Convenience query helpers */
size_t                  gs_hw_count(gs_hw_type_e type);
const gs_hw_res_t*      gs_hw_get_by_index(gs_hw_type_e type, uint16_t index);
const gs_hw_res_t*      gs_hw_find(gs_hw_type_e type, uint16_t id);

#ifdef __cplusplus
}
#endif
#endif /* GS_HW_INVENTORY_H */
