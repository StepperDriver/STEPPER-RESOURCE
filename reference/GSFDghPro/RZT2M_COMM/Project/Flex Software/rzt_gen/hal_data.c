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
void g_hal_init(void) {
g_common_init();
}
