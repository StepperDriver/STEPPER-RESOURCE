/* generated vector source file - do not edit */
        #include "bsp_api.h"
        /* Do not build these data structures if no interrupts are currently allocated because IAR will have build errors. */
        #if VECTOR_DATA_IRQ_COUNT > 0
        BSP_DONT_REMOVE const fsp_vector_t g_vector_table[BSP_ICU_VECTOR_MAX_ENTRIES] =
        {
                        [7] = r_icu_isr, /* IRQ1 (External pin interrupt 1) */
            [14] = r_icu_isr, /* IRQ8 (External pin interrupt 8) */
            [53] = cmt_cm_int_isr, /* CMT0_CMI (CMT0 Compare match) */
            [443] = spi_rxi_isr, /* SPI3_SPRI (SPI3 Reception buffer full) */
            [444] = spi_txi_isr, /* SPI3_SPTI (SPI3 Transmit buffer empty) */
            [446] = spi_eri_isr, /* SPI3_SPEI (SPI3 errors) */
            [447] = spi_tei_isr, /* SPI3_SPCEND (SPI3 Communication complete) */
        };
        #endif
