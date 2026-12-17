#include "setup_thread.h"

#include "bsp.h"

#include "sa_iar_sys.h"
#include "qspi_flash.h"
#include "sa_sys_init.h"
#include "sp_pthread.h"
#include "lc_setup.h"
#include "panel_led.h"
#include "modbus.h"
#include "gs_device_manager.h"


int FreeRTOSRunTimeTicks = 0;
int malloc_failed_time = 0;
int stack_overflow_time = 0;

static void plat_sys_setup()
{
    gt_bsp_init();

    iar_sys_init();

    _sys_init();

}

// 后台任务
static void *background_thread_handler(void *arg)
{
    while(1)
    {
        // 刷新日志数据
        flush_log();

        _pthread_sleepms(1);
    }
}

static int16_t background_thread_init()
{
    pthread_t      pth_id;
    pthread_attr_t attr;

    // Init thread attributes
    pthread_attr_init(&attr);
    pthread_attr_setname(&attr, "BackgroundThread");
    struct sched_param sched;
    sched.sched_priority = 1; // 后台任务优先级较低
    pthread_attr_setschedparam(&attr, &sched);

    // Create thread
    return pthread_create(&pth_id, &attr, background_thread_handler, NULL);
}


/* SetupThread entry function */
/* pvParameters contains TaskHandle_t */
void setup_thread_entry(void * pvParameters)
{
    FSP_PARAMETER_NOT_USED(pvParameters);

    plat_sys_setup();

    gs_device_manager_init(gs_device_root());

    // lc_setup();
    panel_led_thread_init();
    modbus_init();
    background_thread_init();

   _pthread_stop(pthread_self());

    // /* TODO: add your own code here */
    // while(1)
    // {
    //     // vTaskDelay(1);
    //     _pthread_sleepms(1);

    //     // Suspend thread
    //     // vTaskSuspend(NULL);
    //     // _pthread_suspend(pthread_self());
    //     // _pthread_stop(pthread_self());
    // }
}


//void freertos_run_timer_cb(timer_callback_args_t * p_args)
void freertos_run_timer_cb(void * p_args)
{
//    EI_RZT2M();

    FreeRTOSRunTimeTicks++;
//    static bsp_io_level_t pin_level = BSP_IO_LEVEL_LOW;
//
//    if (BSP_IO_LEVEL_LOW == pin_level)
//        pin_level = BSP_IO_LEVEL_HIGH;
//    else
//        pin_level = BSP_IO_LEVEL_LOW;
//
//    R_BSP_PinWrite(BSP_IO_PORT_14_PIN_5 ,pin_level);

//    DI_RZT2M();
}

void vApplicationMallocFailedHook( void )
{
    malloc_failed_time++;
}
void vApplicationStackOverflowHook( void )
{
    stack_overflow_time++;
}
