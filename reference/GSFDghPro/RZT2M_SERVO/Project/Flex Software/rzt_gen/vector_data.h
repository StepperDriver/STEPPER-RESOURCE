/* generated vector header file - do not edit */
        #ifndef VECTOR_DATA_H
        #define VECTOR_DATA_H
        #include "bsp_api.h"
                /* Number of interrupts allocated */
        #ifndef VECTOR_DATA_IRQ_COUNT
        #define VECTOR_DATA_IRQ_COUNT    (7)
        #endif
        /* ISR prototypes */
        void r_icu_isr(void);
        void cmt_cm_int_isr(void);
        void spi_rxi_isr(void);
        void spi_txi_isr(void);
        void spi_eri_isr(void);
        void spi_tei_isr(void);

        /* Vector table allocations */
        #define VECTOR_NUMBER_IRQ1 ((IRQn_Type) 7) /* IRQ1 (External pin interrupt 1) */
        #define VECTOR_NUMBER_IRQ8 ((IRQn_Type) 14) /* IRQ8 (External pin interrupt 8) */
        #define VECTOR_NUMBER_CMT0_CMI ((IRQn_Type) 53) /* CMT0_CMI (CMT0 Compare match) */
        #define VECTOR_NUMBER_SPI3_SPRI ((IRQn_Type) 443) /* SPI3_SPRI (SPI3 Reception buffer full) */
        #define VECTOR_NUMBER_SPI3_SPTI ((IRQn_Type) 444) /* SPI3_SPTI (SPI3 Transmit buffer empty) */
        #define VECTOR_NUMBER_SPI3_SPEI ((IRQn_Type) 446) /* SPI3_SPEI (SPI3 errors) */
        #define VECTOR_NUMBER_SPI3_SPCEND ((IRQn_Type) 447) /* SPI3_SPCEND (SPI3 Communication complete) */
        typedef enum IRQn {
            SoftwareGeneratedInt0 = -32,
            SoftwareGeneratedInt1 = -31,
            SoftwareGeneratedInt2 = -30,
            SoftwareGeneratedInt3 = -29,
            SoftwareGeneratedInt4 = -28,
            SoftwareGeneratedInt5 = -27,
            SoftwareGeneratedInt6 = -26,
            SoftwareGeneratedInt7 = -25,
            SoftwareGeneratedInt8 = -24,
            SoftwareGeneratedInt9 = -23,
            SoftwareGeneratedInt10 = -22,
            SoftwareGeneratedInt11 = -21,
            SoftwareGeneratedInt12 = -20,
            SoftwareGeneratedInt13 = -19,
            SoftwareGeneratedInt14 = -18,
            SoftwareGeneratedInt15 = -17,
            DebugCommunicationsChannelInt = -10,
            PerformanceMonitorCounterOverflowInt = -9,
            CrossTriggerInterfaceInt = -8,
            VritualCPUInterfaceMaintenanceInt = -7,
            HypervisorTimerInt = -6,
            VirtualTimerInt = -5,
            NonSecurePhysicalTimerInt = -2,
            IRQ1_IRQn = 7, /* IRQ1 (External pin interrupt 1) */
            IRQ8_IRQn = 14, /* IRQ8 (External pin interrupt 8) */
            CMT0_CMI_IRQn = 53, /* CMT0_CMI (CMT0 Compare match) */
            SPI3_SPRI_IRQn = 443, /* SPI3_SPRI (SPI3 Reception buffer full) */
            SPI3_SPTI_IRQn = 444, /* SPI3_SPTI (SPI3 Transmit buffer empty) */
            SPI3_SPEI_IRQn = 446, /* SPI3_SPEI (SPI3 errors) */
            SPI3_SPCEND_IRQn = 447, /* SPI3_SPCEND (SPI3 Communication complete) */
            SHARED_PERIPHERAL_INTERRUPTS_MAX_ENTRIES = BSP_VECTOR_TABLE_MAX_ENTRIES
        } IRQn_Type;
        #endif /* VECTOR_DATA_H */
