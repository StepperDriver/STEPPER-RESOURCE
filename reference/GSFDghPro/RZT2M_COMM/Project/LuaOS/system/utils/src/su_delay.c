#include "common.h"

#include "freertos_kernel/include/FreeRTOS.h"
// #include "iardef_attr.h"

#include "su_delay.h"
 
void MA_IRAM delay(unsigned int msec)
{
//    unsigned int tWait, tStart;
//    tWait = (CPU_HZ / (1000 * (CPU_HZ / CORE_TIMER_HZ))) * msec;
//    tStart = xthal_get_ccount();
//    while((xthal_get_ccount() - tStart) < tWait);
}

void MA_IRAM udelay(unsigned int usec)
{
//    unsigned int tWait, tStart;
//    tWait = (CPU_HZ / (1000000 * (CPU_HZ / CORE_TIMER_HZ))) * usec;
//    tStart = xthal_get_ccount();
//    while((xthal_get_ccount() - tStart) < tWait);
}
