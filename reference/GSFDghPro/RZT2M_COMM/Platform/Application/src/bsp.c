#include "bsp.h"
//#include "software_reset.h"
//#include "drv_core_com.h"
//#include "inter_slave.h"

#define CFG_OPERATING_CORE_MODE         (DUAL_CORE)
#define SINGLE_CORE                     (1U)
#define DUAL_CORE                       (2U)

void gt_bsp_init(void);
void led_on(void);
void led_off(void);

void EI_RZT2M(void);
void DI_RZT2M(void);

int16_t enable_irq(void);
int16_t disable_irq(void);

void gt_bsp_init(void)
{
//    /*init fpga bus*/
//    R_BSC_Open(&fpga_sram_ctrl,&fpga_sram_cfg);
//    
//    /*init spi*/
//    MR25_Init();

    /*init qspi flash*/
    qspi_flash_init();
    
//    //init core communcation
//    drv_core_com_init();
//    
//    //slaves
//    inter_slaves_init();
//
//    /*core1 operation*/
//#if (CFG_OPERATING_CORE_MODE == DUAL_CORE)
//    
//    /*release Core1 from reset status*/
//    release_core1();
//    
//#endif
    
}


int16_t enable_irq(void)
{
  
//    //config external irq & Enable interrupt. */
//    R_ICU_ExternalIrqOpen(&g_external_irq8_ctrl,&g_external_irq8_cfg);
//    R_ICU_ExternalIrqOpen(&g_external_irq1_ctrl,&g_external_irq1_cfg);
//    R_CMT_Open(&g_timer0_ctrl, &g_timer0_cfg);
//    
//    /* Enable the external interrupt. */
//    /* Enable not required when used with ELC or DMAC. */
//    R_ICU_ExternalIrqEnable(&g_external_irq8_ctrl);
//    R_ICU_ExternalIrqEnable(&g_external_irq1_ctrl);
//  
//    /* Start the timer. */
//    (void) R_CMT_Start(&g_timer0_ctrl);
//    
//    __enable_irq();
//    
//    __asm volatile ("cpsie i");
//    __asm volatile ("isb");
//    
    return 0;
  
}

int16_t disable_irq(void)
{
//    R_ICU_ExternalIrqClose(&g_external_irq8_ctrl);
//    R_ICU_ExternalIrqClose(&g_external_irq1_ctrl);
//    
//    R_CMT_Close(&g_timer0_ctrl);
//    
//    R_ICU_ExternalIrqDisable(&g_external_irq8_ctrl);
//    R_ICU_ExternalIrqDisable(&g_external_irq1_ctrl);
//    
//    R_CMT_Stop(&g_timer0_ctrl);
//    
//    
//    __disable_irq();
//    
//    __asm volatile ("cpsid i");
//    __asm volatile ("isb");
    
    return 0;
}


void EI_RZT2M(void)
{
    __asm volatile ("cpsie i");
    __asm volatile ("isb");
}


void DI_RZT2M(void)
{
    __asm volatile ("cpsid i");
    __asm volatile ("isb"); 
  
}
    
