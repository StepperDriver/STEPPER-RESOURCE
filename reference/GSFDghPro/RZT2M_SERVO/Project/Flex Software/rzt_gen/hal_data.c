/* generated HAL source file - do not edit */
#include "hal_data.h"

xspi_qspi_instance_ctrl_t spi_flash_ctrl;

static const spi_flash_erase_command_t spi_flash_erase_command_list[] =
{
#if 4096 > 0
    {.command = 0x20,     .size = 4096 },
#endif
#if 32768 > 0
    {.command = 0x52, .size = 32768 },
#endif
#if 65536 > 0
    {.command = 0xD8,      .size = 65536 },
#endif
#if 0xC7 > 0
    {.command = 0xC7,       .size  = SPI_FLASH_ERASE_SIZE_CHIP_ERASE         },
#endif
};

static xspi_qspi_timing_setting_t spi_flash_timing_settings =
{
    .command_to_command_interval = XSPI_QSPI_COMMAND_INTERVAL_CLOCKS_7,
    .cs_pullup_lag               = XSPI_QSPI_CS_PULLUP_CLOCKS_NO_EXTENSION,
    .cs_pulldown_lead            = XSPI_QSPI_CS_PULLDOWN_CLOCKS_NO_EXTENSION
};

static const xspi_qspi_extended_cfg_t spi_flash_extended_cfg =
{
    .unit              = 0,
    .chip_select       = XSPI_QSPI_CHIP_SELECT_0,
    .memory_size       = XSPI_QSPI_MEMORY_SIZE_4MB,
    .p_timing_settings = &spi_flash_timing_settings,
    .prefetch_en       = XSPI_QSPI_PREFETCH_FUNCTION_DISABLE,
};
const spi_flash_cfg_t spi_flash_cfg =
{
    .spi_protocol        = SPI_FLASH_PROTOCOL_1S_1S_1S,
    .address_bytes       = SPI_FLASH_ADDRESS_BYTES_3,
    .dummy_clocks        = SPI_FLASH_DUMMY_CLOCKS_6,
    .read_command        = 0xEB,
    .page_program_command = 0x02,
    .write_enable_command = 0x06,
    .status_command = 0x05,
    .write_status_bit    = 0,
    .xip_enter_command   = 0x20,
    .xip_exit_command    = 0xFF,
    .p_erase_command_list = &spi_flash_erase_command_list[0],
    .erase_command_list_length = sizeof(spi_flash_erase_command_list) / sizeof(spi_flash_erase_command_list[0]),
    .p_extend            = &spi_flash_extended_cfg,
};
/** This structure encompasses everything that is needed to use an instance of this interface. */
const spi_flash_instance_t spi_flash =
{
    .p_ctrl = &spi_flash_ctrl,
    .p_cfg =  &spi_flash_cfg,
    .p_api =  &g_spi_flash_on_xspi_qspi,
};
cmt_instance_ctrl_t g_timer0_ctrl;
const timer_cfg_t g_timer0_cfg =
{
    .mode                = TIMER_MODE_PERIODIC,
    /* Actual period: 0.001 seconds. */ .period_counts = (uint32_t) 0x186a, .source_div = (timer_source_div_t)3,
    .channel             = 0,
    .p_callback          = task2_callback,
    .p_context           = NULL,
    .p_extend            = NULL,
    .cycle_end_ipl       = (2),
#if defined(VECTOR_NUMBER_CMT0_CMI)
    .cycle_end_irq       = VECTOR_NUMBER_CMT0_CMI,
#else
    .cycle_end_irq = FSP_INVALID_VECTOR,
#endif
};
/* Instance structure to use this module. */
const timer_instance_t g_timer0 =
{
    .p_ctrl        = &g_timer0_ctrl,
    .p_cfg         = &g_timer0_cfg,
    .p_api         = &g_timer_on_cmt
};
spi_instance_ctrl_t g_spi3_ctrl;

/** SPI extended configuration for SPI HAL driver */
const spi_extended_cfg_t g_spi3_ext_cfg =
{
    .spi_clksyn              = SPI_SSL_MODE_SPI,
    .spi_comm                = SPI_COMMUNICATION_FULL_DUPLEX,
    .ssl_polarity            = SPI_SSLP_LOW,
    .ssl_select              = SPI_SSL_SELECT_SSL0,
    .mosi_idle               = SPI_MOSI_IDLE_VALUE_FIXING_DISABLE,
    .parity                  = SPI_PARITY_MODE_DISABLE,
    .byte_swap               = SPI_BYTE_SWAP_DISABLE,
    .spck_div                = {
        /* Actual calculated bitrate: 24000000. */ .spbr = 1, .brdv = 0
    },
    .spck_delay              = SPI_DELAY_COUNT_1,
    .ssl_negation_delay      = SPI_DELAY_COUNT_1,
    .next_access_delay       = SPI_DELAY_COUNT_1,
    .transmit_fifo_threshold = 0,
    .receive_fifo_threshold  = 0,
    .receive_data_ready_detect_adjustment  = 0,
    .sync_bypass             = SPI_SYNCHRONIZER_NOT_BYPASS
 };

/** SPI configuration for SPI HAL driver */
const spi_cfg_t g_spi3_cfg =
{
    .channel             = 3,

#if defined(VECTOR_NUMBER_SPI3_SPRI)
    .rxi_irq             = VECTOR_NUMBER_SPI3_SPRI,
#else
    .rxi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SPI3_SPTI)
    .txi_irq             = VECTOR_NUMBER_SPI3_SPTI,
#else
    .txi_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SPI3_SPCEND)
    .tei_irq             = VECTOR_NUMBER_SPI3_SPCEND,
#else
    .tei_irq             = FSP_INVALID_VECTOR,
#endif
#if defined(VECTOR_NUMBER_SPI3_SPEI)
    .eri_irq             = VECTOR_NUMBER_SPI3_SPEI,
#else
    .eri_irq             = FSP_INVALID_VECTOR,
#endif

    .rxi_ipl             = (30),
    .txi_ipl             = (30),
    .tei_ipl             = (30),
    .eri_ipl             = (30),

    .operating_mode      = SPI_MODE_MASTER,

    .clk_phase           = SPI_CLK_PHASE_EDGE_ODD,
    .clk_polarity        = SPI_CLK_POLARITY_LOW,

    .mode_fault          = SPI_MODE_FAULT_ERROR_DISABLE,
    .bit_order           = SPI_BIT_ORDER_MSB_FIRST,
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
    .p_callback          = NULL,

    .p_context           = NULL,
    .p_extend            = (void *)&g_spi3_ext_cfg,
};

/* Instance structure to use this module. */
const spi_instance_t g_spi3 =
{
    .p_ctrl        = &g_spi3_ctrl,
    .p_cfg         = &g_spi3_cfg,
    .p_api         = &g_spi_on_spi
};
bsc_instance_ctrl_t fpga_sram_ctrl;
const bsc_extended_cfg_t fpga_sram_extend =
{
    .memory_type = BSC_MEMORY_TYPE_SRAM,

    .r_r_same_space_idle_cycle      = BSC_IDLE_CYCLE_4,
    .r_r_different_space_idle_cycle = BSC_IDLE_CYCLE_4,
    .r_w_same_space_idle_cycle      = BSC_IDLE_CYCLE_4,
    .r_w_different_space_idle_cycle = BSC_IDLE_CYCLE_4,
    .w_r_w_w_idle_cycle             = BSC_IDLE_CYCLE_4,
    .read_access_wait_cycle         = BSC_ACCESS_WAIT_CYCLE_14,
    .write_access_wait_cycle        = BSC_ACCESS_WAIT_CYCLE_SAME_AS_READ_ACCESS,

    .cs_pullup_lag    = BSC_CS_WAIT_CYCLE_0_5,
    .cs_pulldown_lead = BSC_CS_WAIT_CYCLE_0_5,

    .external_wait_timeout_enable = BSC_EXTERNAL_WAIT_TIMEOUT_DISABLE,
    .external_wait_timeout_counts = 65536,

    .p_callback = NULL,
    .p_context  = NULL,
};

const external_bus_cfg_t fpga_sram_cfg =
{
    .chip_select      = EXTERNAL_BUS_CHIP_SELECT_0,
    .data_width       = EXTERNAL_BUS_DATA_BUS_WIDTH_16BIT,
    .external_wait_en = EXTERNAL_BUS_EXTERNAL_WAIT_DISABLE,
    .p_extend         = &fpga_sram_extend,
};

/** This structure encompasses everything that is needed to use an instance of this interface. */
const external_bus_instance_t fpga_sram =
{
    .p_ctrl = &fpga_sram_ctrl,
    .p_cfg =  &fpga_sram_cfg,
    .p_api =  &g_external_bus_on_bsc,
};
void g_hal_init(void) {
g_common_init();
}
