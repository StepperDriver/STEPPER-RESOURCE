/* generated HAL header file - do not edit */
#ifndef HAL_DATA_H_
#define HAL_DATA_H_
#include <stdint.h>
#include "bsp_api.h"
#include "common_data.h"
#include "r_xspi_qspi.h"
            #include "r_spi_flash_api.h"
#include "r_cmt.h"
#include "r_timer_api.h"
#include "r_spi.h"
#include "r_bsc.h"
            #include "r_external_bus_api.h"
FSP_HEADER
extern const spi_flash_instance_t spi_flash;
            extern xspi_qspi_instance_ctrl_t spi_flash_ctrl;
            extern const spi_flash_cfg_t spi_flash_cfg;
/** Timer on CMT Instance. */
extern const timer_instance_t g_timer0;

/** Access the CMT instance using these structures when calling API functions directly (::p_api is not used). */
extern cmt_instance_ctrl_t g_timer0_ctrl;
extern const timer_cfg_t g_timer0_cfg;

#ifndef task2_callback
void task2_callback(timer_callback_args_t * p_args);
#endif
/** SPI on SPI Instance. */
extern const spi_instance_t g_spi3;

/** Access the SPI instance using these structures when calling API functions directly (::p_api is not used). */
extern spi_instance_ctrl_t g_spi3_ctrl;
extern const spi_cfg_t g_spi3_cfg;

/** Callback used by SPI Instance. */
#ifndef NULL
void NULL(spi_callback_args_t * p_args);
#endif
/** BSC Instance */
extern const external_bus_instance_t fpga_sram;

/** Access the BSC instance using these structures when calling API functions directly (::p_api is not used). */
extern bsc_instance_ctrl_t fpga_sram_ctrl;
extern const external_bus_cfg_t fpga_sram_cfg;

#ifndef NULL
void NULL(bsc_callback_args_t * p_args);
#endif
void hal_entry(void);
void g_hal_init(void);
FSP_FOOTER
#endif /* HAL_DATA_H_ */
