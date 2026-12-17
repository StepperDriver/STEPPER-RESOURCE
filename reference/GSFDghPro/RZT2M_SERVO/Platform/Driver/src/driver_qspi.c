#include "driver_qspi.h"

void qspi_init(void);


void qspi_init(void)
{
    
    //open qspi device
    R_XSPI_QSPI_Open(&spi_flash_ctrl,&spi_flash_cfg);
    
  
}
