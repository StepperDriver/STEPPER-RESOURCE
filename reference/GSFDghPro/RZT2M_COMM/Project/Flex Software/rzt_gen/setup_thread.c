/* generated thread source file - do not edit */
#include "setup_thread.h"


#if 1
                static StaticTask_t setup_thread_memory;
                #if defined(__ARMCC_VERSION)           /* AC6 compiler */
                static uint8_t setup_thread_stack[0x1000] BSP_PLACE_IN_SECTION(BSP_UNINIT_SECTION_PREFIX ".stack.thread") BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);
                #else
                static uint8_t setup_thread_stack[0x1000] BSP_PLACE_IN_SECTION(BSP_UNINIT_SECTION_PREFIX ".stack.setup_thread") BSP_ALIGN_VARIABLE(BSP_STACK_ALIGNMENT);
                #endif
                #endif
                TaskHandle_t setup_thread;
                void setup_thread_create(void);
                static void setup_thread_func(void * pvParameters);
                void rtos_startup_err_callback(void * p_instance, void * p_data);
                void rtos_startup_common_init(void);
cmt_instance_ctrl_t g_timer2_modbus_ctrl;
const timer_cfg_t g_timer2_modbus_cfg =
{
    .mode                = TIMER_MODE_ONE_SHOT,
    /* Actual period: 0.00074992 seconds. */ .period_counts = (uint32_t) 0x124f, .source_div = (timer_source_div_t)3,
    .channel             = 2,
    .p_callback          = Modbus_timer_callback,
    .p_context           = NULL,
    .p_extend            = NULL,
    .cycle_end_ipl       = (20),
#if defined(VECTOR_NUMBER_CMT2_CMI)
    .cycle_end_irq       = VECTOR_NUMBER_CMT2_CMI,
#else
    .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
};
/* Instance structure to use this module. */
const timer_instance_t g_timer2_modbus =
{
    .p_ctrl        = &g_timer2_modbus_ctrl,
    .p_cfg         = &g_timer2_modbus_cfg,
    .p_api         = &g_timer_on_cmt
};
sci_uart_instance_ctrl_t     g_uart0_ASCII_ctrl;

            baud_setting_t               g_uart0_ASCII_baud_setting =
            {
                /* Baud rate calculated with 0.006% error. */ .baudrate_bits_b.abcse = 0, .baudrate_bits_b.abcs = 0, .baudrate_bits_b.bgdm = 1, .baudrate_bits_b.cks = 0, .baudrate_bits_b.brr = 46, .baudrate_bits_b.mddr = (uint8_t) 231, .baudrate_bits_b.brme = true
            };

            /** UART extended configuration for UARTonSCI HAL driver */
            const sci_uart_extended_cfg_t g_uart0_ASCII_cfg_extend =
            {
                .clock                = SCI_UART_CLOCK_INT,
                .rx_edge_start          = SCI_UART_START_BIT_FALLING_EDGE,
                .noise_cancel         = SCI_UART_NOISE_CANCELLATION_ENABLE_FILTER_CKS_DIV_1,
                .rx_fifo_trigger        = SCI_UART_RX_FIFO_TRIGGER_1,
                .p_baud_setting         = &g_uart0_ASCII_baud_setting,
                .uart_mode              = UART_MODE_RS485_HD,
                .ctsrts_en              = SCI_UART_CTSRTS_RTS_OUTPUT,
#if 0
                .flow_control_pin       = BSP_IO_PORT_00_PIN_00,
#else
                .flow_control_pin       = (bsp_io_port_pin_t) (0xFFFFU),
#endif
                .sync_bypass            = SCI_UART_SYNCHRONIZER_NOT_BYPASS,
            };

            /** UART interface configuration */
            const uart_cfg_t g_uart0_ASCII_cfg =
            {
                .channel             = 3,
                .data_bits           = UART_DATA_BITS_8,
                .parity              = UART_PARITY_OFF,
                .stop_bits           = UART_STOP_BITS_1,
                .p_callback          = Modbus_uart_callback,
                .p_context           = NULL,
                .p_extend            = &g_uart0_ASCII_cfg_extend,
#define FSP_NOT_DEFINED (1)
#if (FSP_NOT_DEFINED == FSP_NOT_DEFINED)
                .p_transfer_tx       = NULL,
#else
                .p_transfer_tx       = &FSP_NOT_DEFINED,
#endif
#if (FSP_NOT_DEFINED == FSP_NOT_DEFINED)
                .p_transfer_rx       = NULL,
#else
                .p_transfer_rx       = &FSP_NOT_DEFINED,
#endif
#undef FSP_NOT_DEFINED
                .rxi_ipl             = (20),
                .txi_ipl             = (20),
                .tei_ipl             = (20),
                .eri_ipl             = (20),
#if defined(VECTOR_NUMBER_SCI3_RXI)
                .rxi_irq             = VECTOR_NUMBER_SCI3_RXI,
#else
                .rxi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI3_TXI)
                .txi_irq             = VECTOR_NUMBER_SCI3_TXI,
#else
                .txi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI3_TEI)
                .tei_irq             = VECTOR_NUMBER_SCI3_TEI,
#else
                .tei_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI3_ERI)
                .eri_irq             = VECTOR_NUMBER_SCI3_ERI,
#else
                .eri_irq             = FSP_INVALID_VECTOR,
#endif
            };

/* Instance structure to use this module. */
const uart_instance_t g_uart0_ASCII =
{
    .p_ctrl        = &g_uart0_ASCII_ctrl,
    .p_cfg         = &g_uart0_ASCII_cfg,
    .p_api         = &g_uart_on_sci
};
sci_uart_instance_ctrl_t     g_uart0_RTU_ctrl;

            baud_setting_t               g_uart0_RTU_baud_setting =
            {
                /* Baud rate calculated with 0.006% error. */ .baudrate_bits_b.abcse = 0, .baudrate_bits_b.abcs = 0, .baudrate_bits_b.bgdm = 1, .baudrate_bits_b.cks = 0, .baudrate_bits_b.brr = 46, .baudrate_bits_b.mddr = (uint8_t) 231, .baudrate_bits_b.brme = true
            };

            /** UART extended configuration for UARTonSCI HAL driver */
            const sci_uart_extended_cfg_t g_uart0_RTU_cfg_extend =
            {
                .clock                = SCI_UART_CLOCK_INT,
                .rx_edge_start          = SCI_UART_START_BIT_FALLING_EDGE,
                .noise_cancel         = SCI_UART_NOISE_CANCELLATION_ENABLE_FILTER_CKS_DIV_1,
                .rx_fifo_trigger        = SCI_UART_RX_FIFO_TRIGGER_1,
                .p_baud_setting         = &g_uart0_RTU_baud_setting,
                .uart_mode              = UART_MODE_RS485_HD,
                .ctsrts_en              = SCI_UART_CTSRTS_RTS_OUTPUT,
#if 0
                .flow_control_pin       = BSP_IO_PORT_00_PIN_00,
#else
                .flow_control_pin       = (bsp_io_port_pin_t) (0xFFFFU),
#endif
                .sync_bypass            = SCI_UART_SYNCHRONIZER_NOT_BYPASS,
            };

            /** UART interface configuration */
            const uart_cfg_t g_uart0_RTU_cfg =
            {
                .channel             = 3,
                .data_bits           = UART_DATA_BITS_8,
                .parity              = UART_PARITY_OFF,
                .stop_bits           = UART_STOP_BITS_1,
                .p_callback          = Modbus_uart_callback,
                .p_context           = NULL,
                .p_extend            = &g_uart0_RTU_cfg_extend,
#define FSP_NOT_DEFINED (1)
#if (FSP_NOT_DEFINED == FSP_NOT_DEFINED)
                .p_transfer_tx       = NULL,
#else
                .p_transfer_tx       = &FSP_NOT_DEFINED,
#endif
#if (FSP_NOT_DEFINED == FSP_NOT_DEFINED)
                .p_transfer_rx       = NULL,
#else
                .p_transfer_rx       = &FSP_NOT_DEFINED,
#endif
#undef FSP_NOT_DEFINED
                .rxi_ipl             = (20),
                .txi_ipl             = (20),
                .tei_ipl             = (20),
                .eri_ipl             = (20),
#if defined(VECTOR_NUMBER_SCI3_RXI)
                .rxi_irq             = VECTOR_NUMBER_SCI3_RXI,
#else
                .rxi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI3_TXI)
                .txi_irq             = VECTOR_NUMBER_SCI3_TXI,
#else
                .txi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI3_TEI)
                .tei_irq             = VECTOR_NUMBER_SCI3_TEI,
#else
                .tei_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SCI3_ERI)
                .eri_irq             = VECTOR_NUMBER_SCI3_ERI,
#else
                .eri_irq             = FSP_INVALID_VECTOR,
#endif
            };

/* Instance structure to use this module. */
const uart_instance_t g_uart0_RTU =
{
    .p_ctrl        = &g_uart0_RTU_ctrl,
    .p_cfg         = &g_uart0_RTU_cfg,
    .p_api         = &g_uart_on_sci
};
extern uint32_t g_fsp_common_thread_count;

                const rm_freertos_port_parameters_t setup_thread_parameters =
                {
                    .p_context = (void *) NULL,
                };

                void setup_thread_create (void)
                {
                    /* Increment count so we will know the number of threads created in the FSP Configuration editor. */
                    g_fsp_common_thread_count++;

                    /* Initialize each kernel object. */
                    

                    #if 1
                    setup_thread = xTaskCreateStatic(
                    #else
                    BaseType_t setup_thread_create_err = xTaskCreate(
                    #endif
                        setup_thread_func,
                        (const char *)"SetupThread",
                        0x1000/4, // In words, not bytes
                        (void *) &setup_thread_parameters, //pvParameters
                        3,
                        #if 1
                        (StackType_t *)&setup_thread_stack,
                        (StaticTask_t *)&setup_thread_memory
                        #else
                        & setup_thread
                        #endif
                    );

                    #if 1
                    if (NULL == setup_thread)
                    {
                        rtos_startup_err_callback(setup_thread, 0);
                    }
                    #else
                    if (pdPASS != setup_thread_create_err)
                    {
                        rtos_startup_err_callback(setup_thread, 0);
                    }
                    #endif
                }
                static void setup_thread_func (void * pvParameters)
                {
                    /* Initialize common components */
                    rtos_startup_common_init();

                    /* Initialize each module instance. */
                    

                    /* Enter user code for this thread. Pass task handle. */
                    setup_thread_entry(pvParameters);
                }
