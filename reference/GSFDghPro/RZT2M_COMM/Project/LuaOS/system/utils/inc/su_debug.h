#ifndef __SU_DEBUG_H__
#define __SU_DEBUG_H__

#include "freertos_kernel/include/FreeRTOS.h"
#include "freertos_kernel/include/task.h"

#define DEBUG_FREE_MEM 1

#if DEBUG_FREE_MEM
#define debug_used_stack() safestd_printf("remaining stak %d bytes\r\n", uxTaskGetStackHighWaterMark(NULL) * 4)

#define debug_free_mem_begin(var) \
int elapsed_begin_##var = xPortGetFreeHeapSize(); 

#define debug_free_mem_end(var,msg) \
int elapsed_end_##var = xPortGetFreeHeapSize(); \
const char *elapsed_end_##var_msg = msg; \
if (elapsed_end_##var_msg) { \
	safestd_printf("%s (%s) comsumption %d bytes (%d bytes free)\n", (char *)#var, elapsed_end_##var_msg, elapsed_begin_##var - elapsed_end_##var, xPortGetFreeHeapSize()); \
} else { \
	safestd_printf("%s comsumption %d bytes (%d bytes free)\n", (char *)#var, elapsed_begin_##var - elapsed_end_##var, xPortGetFreeHeapSize());	\
}
#else
#define debug_free_mem_begin(var)
#define debug_free_mem_end(var, msg)
#define debug_used_stack()
#endif

#endif /* !__SU_DEBUG_H__ */



