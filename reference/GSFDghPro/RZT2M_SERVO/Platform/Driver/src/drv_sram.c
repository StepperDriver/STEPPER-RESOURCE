#include "drv_sram.h"
#include "hal_data.h"






int16_t drv_sram_init(void)
{

    R_BSC_Open(&fpga_sram_ctrl,&fpga_sram_cfg);
    return SERVO_OK;

}
