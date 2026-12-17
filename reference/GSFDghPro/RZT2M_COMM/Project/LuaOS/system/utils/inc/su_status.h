#ifndef __SU_STATUS_H__
#define __SU_STATUS_H__

// #include "iardef_attr.h"

#include "freertos_kernel/include/FreeRTOS.h"
#include "freertos_kernel/include/task.h"
#include "sa_freertos.h"

#include <stdint.h>

#define NETWORK_AVAILABLE() (status_get(STATUS_WIFI_CONNECTED) || status_get(STATUS_SPI_ETH_CONNECTED))

#define STATUS_SYSCALLS_INITED	       0x0000
#define STATUS_LUA_RUNNING			   0x0001
#define STATUS_LUA_INTERPRETER  	   0x0002
#define STATUS_LUA_ABORT_BOOT_SCRIPTS  0x0003
#define STATUS_LUA_HISTORY			   0x0004
#define STATUS_LUA_SHELL			   0x0005
#define STATUS_TCPIP_INITED            0x0006
#define STATUS_WIFI_INITED             0x0007
#define STATUS_WIFI_SETUP              0x0008
#define STATUS_WIFI_STARTED            0x0009
#define STATUS_WIFI_CONNECTED          0x000a
#define STATUS_NEED_RTC_SLOW_MEM       0x000b
#define STATUS_ISR_SERVICE_INSTALLED   0x000c
#define STATUS_SPI_ETH_SETUP           0x000d
#define STATUS_SPI_ETH_STARTED         0x000e
#define STATUS_SPI_ETH_CONNECTED       0x000f

extern uint32_t LuaRTOS_status[];

void MA_IRAM status_set(uint16_t flag);
void MA_IRAM status_clear(uint16_t flag);
int  MA_IRAM status_get(uint16_t flag);

#endif /* !__SU_STATUS_H__ */
