/*********************
 *      INCLUDES
 *********************/
#include "sa_iar_sys.h"

#include "freertos_kernel/include/FreeRTOS.h"
#include "freertos_kernel/include/task.h"
#include "freertos_kernel/include/semphr.h"

/*********************
 *      DEFINES
 *********************/
#define TLS_THREAD_LOCAL_INDEX 0

/**********************
 *      TYPEDEFS
 **********************/
typedef SemaphoreHandle_t Mtx;
typedef SemaphoreHandle_t FileMtx;

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
extern void __iar_Initlocks(void);
extern void __iar_tls_init(void *);
extern size_t __iar_tls_size(void);


void iar_sys_init(void)
{
#if __IAR_SYS_THREAD_SUPPORT__
    __iar_Initlocks();
#endif
}

void iar_tls_thread_init(void *xTask)
{
#if __IAR_SYS_THREAD_SUPPORT__
    // 1. 分配TLS内存
    size_t xTLSSize = __iar_tls_size();
    void *pvTLSArea = pvPortMalloc(xTLSSize);
    
    // 2. 初始化TLS区域
    if (pvTLSArea != NULL)
    {
        __iar_tls_init(pvTLSArea);
    }

    vTaskSetThreadLocalStoragePointer(xTask, TLS_THREAD_LOCAL_INDEX, pvTLSArea);
#endif
}

void iar_tls_thread_destroy(void *xTask)
{
#if __IAR_SYS_THREAD_SUPPORT__
    // 1. 若使用C++，调用TLS中对象的析构函数
    #ifdef __cplusplus
    __call_thread_dtors();
    #endif
    
    // 2. 释放TLS内存
    void *pvTLSArea = pvTaskGetThreadLocalStoragePointer(xTask, TLS_THREAD_LOCAL_INDEX);
    if (pvTLSArea != NULL)
    {
        vPortFree(pvTLSArea);
        vTaskSetThreadLocalStoragePointer(xTask, TLS_THREAD_LOCAL_INDEX, NULL);
    }
#endif
}


#if __IAR_SYS_THREAD_SUPPORT__

// 初始化互斥锁
void __iar_system_Mtxinit(Mtx *mtx) 
{
    *mtx = xSemaphoreCreateRecursiveMutex();
    if (*mtx == NULL) 
    {
        while(1); 
    }
}

// 锁定互斥锁
void __iar_system_Mtxlock(Mtx *mtx) 
{
    BaseType_t result = xSemaphoreTakeRecursive(*mtx, portMAX_DELAY);
    if (result != pdPASS) 
    {
        while(1); 
    }
}

// 解锁互斥锁
void __iar_system_Mtxunlock(Mtx *mtx) 
{
    BaseType_t result = xSemaphoreGiveRecursive(*mtx);
    if (result != pdPASS) 
    {
        while(1); 
    }
}

// 销毁系统互斥锁
void __iar_system_Mtxdst(Mtx *mtx) 
{
    vSemaphoreDelete(*mtx);
    *mtx = NULL;
}

// 初始化文件互斥锁
void __iar_file_Mtxinit(FileMtx *mtx) 
{
    *mtx = xSemaphoreCreateRecursiveMutex();
    if (*mtx == NULL) 
    {
        while(1); 
    }
}

// 锁定文件互斥锁
void __iar_file_Mtxlock(FileMtx *mtx) 
{
    BaseType_t result = xSemaphoreTakeRecursive(*mtx, portMAX_DELAY);
    if (result != pdPASS) 
    {
        while(1); 
    }
}

// 解锁文件互斥锁
void __iar_file_Mtxunlock(FileMtx *mtx) 
{
    BaseType_t result = xSemaphoreGiveRecursive(*mtx);
    if (result != pdPASS) 
    {
        while(1); 
    }
}

// 销毁文件互斥锁
void __iar_file_Mtxdst(Mtx *mtx) 
{
    vSemaphoreDelete(*mtx);
    *mtx = NULL;
}

#pragma section="__iar_tls$$DATA"  // 绑定IAR的TLS数据段

void* __aeabi_read_tp(void) 
{
    TaskHandle_t pxTCB = (TaskHandle_t)xTaskGetCurrentTaskHandle();
    
    if (pxTCB == NULL)
    {
        return __section_begin("__iar_tls$$DATA");
    }
    else
    {
        // 并不是所有线程都有TLS，目前只有通过pthread.c创建的线程才有，由于现仅在pthread.c调用iar_tls_thread_init(void *xTask)，后续需要考虑修改
        // 因此如果pvTaskGetThreadLocalStoragePointer返回NULL，则使用__section_begin("__iar_tls$$DATA")，问题就是多个线程共用该区域内存
        void *tls = pvTaskGetThreadLocalStoragePointer(NULL, TLS_THREAD_LOCAL_INDEX);
        if (tls == NULL)
        {
            tls = __section_begin("__iar_tls$$DATA");
        }
        return tls;
    }
}

#endif
