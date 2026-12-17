#include "freertos_kernel/include/FreeRTOS.h"
#include "sa_freertos.h"

// #include "iardef_attr.h"

#include "su_mutex.h"
#include "su_panic.h"

// // 轻量原子操作封装
// static inline void atomic_add(volatile uint32_t *p_var, uint32_t val)
// {
//     taskENTER_CRITICAL();  // 进入FreeRTOS临界区
//     *p_var += val;
//     taskEXIT_CRITICAL();   // 退出FreeRTOS临界区
// }

// static inline void atomic_sub(volatile uint32_t *p_var, uint32_t val)
// {
//     taskENTER_CRITICAL();
//     *p_var -= val;
//     taskEXIT_CRITICAL();
// }

// static inline uint32_t atomic_get(volatile uint32_t *p_var)
// {
//     uint32_t val;
//     taskENTER_CRITICAL();
//     val = *p_var;
//     taskEXIT_CRITICAL();
//     return val;
// }


void _mtx_init() 
{
    
}

/**
 * @brief  初始化互斥量
 * @param  mutex: 互斥量结构体指针
 * @param  name:  互斥量名称（可为空）
 * @param  type: 互斥量类型
 * @param  yield_ref_num: 启动退让机制的累计释放互斥量的次数（0=不开启）
 * @retval true: 初始化成功，false: 初始化失败
 */
bool mtx_init(struct mtx *mutex, const int8_t *name, mtx_type_t type, uint16_t yield_ref_num)
{    
    if (mutex == NULL) 
    {
        return false;
    }

    // 初始化信号量
    if (type == MUTEX_TYPE_RECURSIVE)
    {
        mutex->sem = xSemaphoreCreateRecursiveMutex();
        if (mutex->sem) 
        {
            xSemaphoreGiveRecursive(mutex->sem);
        }
    }
    else if (type == MUTEX_TYPE_NORMAL)
    {
        mutex->sem = xSemaphoreCreateMutex();
        if (mutex->sem) 
        {
            xSemaphoreGive(mutex->sem); 
        }
    }
    else if (type == MUTEX_TYPE_BINARY)
    {
        mutex->sem = xSemaphoreCreateBinary();
        if (mutex->sem) 
        {
            xSemaphoreGive(mutex->sem); 
        }
    }
    else
    {
        return false;
    }

    if (mutex->sem == NULL) 
    {
        return false;
    }

    // 设置名称
    if (name != NULL) 
    {
        strncpy(mutex->name, name, MUTEX_NAME_LEN_MAX - 1);
        mutex->name[MUTEX_NAME_LEN_MAX - 1] = '\0';
    } 
    else 
    {
        mutex->name[0] = '\0';
    }

    mutex->type = type;
    mutex->yield_ref_num = yield_ref_num;
    mutex->give_count = 0;
    mutex->req_count = 0;

    return true;
}

/**
 * @brief  阻塞获取互斥量
 * @param  mutex: 互斥量结构体指针
 * @retval void
 */
void MA_IRAM mtx_lock(struct mtx *mutex) 
{    
    // if (mutex == NULL || mutex->sem == NULL) 
    // {
    //     return;
    // }

    if (mutex->yield_ref_num)
    {
        taskENTER_CRITICAL();
        mutex->req_count += 1;
        taskEXIT_CRITICAL();
    }

    if (mutex->type == MUTEX_TYPE_RECURSIVE)
    {
        xSemaphoreTakeRecursive(mutex->sem, portMAX_DELAY);
    }
    else
    {
        xSemaphoreTake(mutex->sem, portMAX_DELAY);
    }
}

/**
 * @brief  非阻塞尝试获取互斥量
 * @param  mutex: 互斥量结构体指针
 * @retval true: 获取成功，false: 获取失败
 */
bool mtx_trylock(struct mtx *mutex) 
{
    BaseType_t rtn;

    // if (mutex == NULL || mutex->sem == NULL) 
    // {
    //     return false;
    // }

    if (mutex->yield_ref_num)
    {
        taskENTER_CRITICAL();
        mutex->req_count += 1;
        taskEXIT_CRITICAL();
    }

    if (mutex->type == MUTEX_TYPE_RECURSIVE)
    {
        rtn = xSemaphoreTakeRecursive(mutex->sem, 0);
    }
    else
    {
        rtn = xSemaphoreTake(mutex->sem, 0);
    }

    if (rtn != pdTRUE) 
    {
        if (mutex->yield_ref_num)
        {
            taskENTER_CRITICAL();
            mutex->req_count -= 1;
            taskEXIT_CRITICAL();
        }
        return false;
    }
    else
    {
        return true;
    }
}

/**
 * @brief  释放互斥量
 * @param  mutex: 互斥量结构体指针
 * @retval void
 */
void MA_IRAM mtx_unlock(struct mtx *mutex) 
{
    // if (mutex == NULL || mutex->sem == NULL) 
    // {
    //     return;
    // }

    if (mutex->type == MUTEX_TYPE_RECURSIVE)
    {
        xSemaphoreGiveRecursive(mutex->sem);  
    }
    else
    {
        xSemaphoreGive(mutex->sem);  
    }

    if (mutex->yield_ref_num)
    {
        bool yield = false;

        taskENTER_CRITICAL();
        mutex->req_count -= 1;
        mutex->give_count += 1;
        if (mutex->req_count > 0 && mutex->give_count >= mutex->yield_ref_num) 
        {
            mutex->give_count = 0;
            yield = true;
        }
        taskEXIT_CRITICAL();

        if (yield)
        {
            vTaskDelay(0);  // 主动让出CPU，优先调度等待线程
        }
    }
}

/**
 * @brief  销毁互斥量
 * @param  mutex: 互斥量结构体指针
 * @retval void
 */
void mtx_destroy(struct	mtx *mutex) 
{
    if (mutex == NULL || mutex->sem == NULL) 
    {
        return;
    }
    
    mtx_unlock(mutex);

    // 删除FreeRTOS互斥量
    vSemaphoreDelete(mutex->sem);
    mutex->sem = NULL;
    mutex->name[0] = '\0';
    mutex->yield_ref_num = 0;
    mutex->give_count = 0;
    mutex->req_count = 0;
}
