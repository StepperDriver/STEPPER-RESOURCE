#include "driver_adc.h"

void adc_init(void);




void adc_init(void)
{
    
    (void)R_ADC_Open(&g_adc0_ctrl, &g_adc0_cfg);
    (void)R_ADC_ScanCfg(&g_adc0_ctrl, &g_adc0_channel_cfg);
    
    //enable dma
    R_DMAC_Open(&g_transfer0_ctrl, &g_transfer0_cfg);
    
  
}
