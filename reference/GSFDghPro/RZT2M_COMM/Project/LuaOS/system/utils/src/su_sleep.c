#include "freertos_kernel/include/FreeRTOS.h"
#include "freertos_kernel/include/task.h"

#include "sp_pthread.h"
#include "su_sleep.h"

#if NEWLIB_HAVE_SLEEP == 0
unsigned sleep(unsigned int secs)
{
    // vTaskDelay( (secs * 1000) / ((TickType_t) 1000 / configTICK_RATE_HZ));
    _pthread_sleepms(secs * 1000);

    return 0;
}
#endif

#if NEWLIB_HAVE_USLEEP == 0
int usleep(unsigned int usec)
{
	// vTaskDelay(usec / ((TickType_t) 1000000 / configTICK_RATE_HZ));
    _pthread_sleepms(usec / 1000);

	return 0;
}
#endif
