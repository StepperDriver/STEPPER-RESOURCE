#include "driver_bsc.h"
#include "hal_data.h"

void bsc_init(void);





void bsc_init(void)
{
    
    R_BSC_Open(&fpga_sram_ctrl,&fpga_sram_cfg);
  
  
}
