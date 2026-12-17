#include "drv_sram.h"
#include "board.h"
#include "hpm_ppi.h"

#define SRAM_BASE_ADDR 0xF8000000U
#define SRAM_SIZE      0x4000

//static void init_sram_config(void)
//{
//    femc_sram_config_t sram_config = {0};
//    uint32_t femc_clk_in_hz = board_init_femc_clock();

//#ifndef INIT_EXT_RAM_FOR_DATA
//    femc_config_t config = {0};
//    femc_default_config(HPM_FEMC, &config);
//    femc_init(HPM_FEMC, &config);
//#endif

//    femc_get_typical_sram_config(HPM_FEMC, &sram_config);
//    sram_config.base_address = SRAM_BASE_ADDR;
//    sram_config.size_in_byte = SRAM_SIZE;
//    sram_config.cs_index = 0;
//    sram_config.port_size = FEMC_SRAM_PORT_SIZE_16_BITS;

//    {
//        sram_config.address_mode = FEMC_SRAM_AD_NONMUX_MODE;
//        sram_config.oeh_in_ns = 0;
//        sram_config.oel_in_ns = 80;
//        sram_config.weh_in_ns = 0;
//        sram_config.wel_in_ns = 50;
//        sram_config.ah_in_ns = 25;
//        sram_config.as_in_ns = 25;
//        sram_config.ceh_in_ns = 0;
//        sram_config.ces_in_ns = 0;
//    }
//    sram_config.adv_hold_state = 0;
//    sram_config.adv_polarity = 0;

//    femc_config_sram(HPM_FEMC, femc_clk_in_hz, &sram_config);
//}

static void init_sram_config(void)
{
    clock_add_to_group(clock_ppi0, 0);

    ppi_async_sram_config_t config;

    ppi_get_async_sram_defconfig(HPM_PPI, &config);
    config.base_address = SRAM_BASE_ADDR;
    config.size_in_byte = SRAM_SIZE;
    config.port_size = ppi_port_size_16bits;
    config.ad_mux_mode = false;
    config.cs_valid_polarity = false;
    config.dm_valid_polarity = false;
    config.addr_valid_polarity = true;
    config.adv_ctrl_pin = BOARD_PPI_ASYNC_SRAM_ADV_CTRL_PIN;
    config.rel_ctrl_pin = BOARD_PPI_ASYNC_SRAM_OE_CTRL_PIN;
    config.wel_ctrl_pin = BOARD_PPI_ASYNC_SRAM_WE_CTRL_PIN;
    config.as_in_ns = 0;
    config.ah_in_ns = 0;
    config.rel_in_ns = 70;
    config.reh_in_ns = 00;
    config.wel_in_ns = 50;
    config.weh_in_ns = 0;
    config.dq_sig_sel[0] = BOARD_PPI_ASYNC_SRAM_SIG_DQ0_7;
    config.dq_sig_sel[1] = BOARD_PPI_ASYNC_SRAM_SIG_DQ8_15;
    config.dq_sig_sel[2] = BOARD_PPI_ASYNC_SRAM_SIG_DQ16_23;
    config.dq_sig_sel[3] = BOARD_PPI_ASYNC_SRAM_SIG_DQ24_31;
    ppi_config_async_sram(HPM_PPI, BOARD_PPI_ASYNC_SRAM_CS_INDEX, 0, &config);

}


int16_t drv_sram_init(void)
{

    board_init_sdram_pins();

    init_sram_config();

    return SERVO_OK;

}
