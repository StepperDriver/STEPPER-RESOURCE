#include "software_reset.h"



void soft_reset_sys()
{
    /*Disable protect*/
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_LPC_RESET);
    __asm volatile ("isb");
    
    /*Reset CPU1*/
    R_BSP_CPUReset(BSP_RESET_CPU1);
    
    /*Reset CPU0 in Boot Mode*/
    R_BSP_SystemReset();
  
}


void release_core1(void)
{
    
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_LPC_RESET);
    __asm volatile ("isb");
    
    //TODO: Release core1 from Reset status
    R_BSP_CPUResetRelease(BSP_RESET_CPU1);
    
    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_LPC_RESET);
    __asm volatile ("isb");
    
}


