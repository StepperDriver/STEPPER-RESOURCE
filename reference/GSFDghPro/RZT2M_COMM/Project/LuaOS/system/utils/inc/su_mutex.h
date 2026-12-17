#ifndef __SU_MUTEX_H__
#define	__SU_MUTEX_H__

#include "freertos_kernel/include/FreeRTOS.h"
#include "freertos_kernel/include/semphr.h"

#define MUTEX_NAME_LEN_MAX 16

typedef enum
{
    MUTEX_TYPE_BINARY = 0, // 二值信号量，任意线程均可释放
    MUTEX_TYPE_NORMAL = 1, // 普通互斥量，支持优先级继承
    MUTEX_TYPE_RECURSIVE = 2, // 递归互斥量，支持优先级继承，允许同一个线程多次获取
} mtx_type_t;

#define MUTEX_INITIALIZER {.sem = 0, .name = {0}, .type = MUTEX_TYPE_BINARY, .yield_ref_num = 0, .give_count = 0, .req_count = 0}

struct mtx {
    SemaphoreHandle_t sem;
    int8_t name[MUTEX_NAME_LEN_MAX];
    mtx_type_t type; // 互斥量类型
    uint16_t yield_ref_num; // 启动退让机制的累计释放互斥量的次数，数值0不生效退让机制，当有线程等待互斥量时，进行任务调度使当前线程让出CPU控制权，避免因线程时间片耗尽时未释放互斥量而导致长时间占用CPU，但增加了线程切换的开销
    uint16_t give_count; // 记录当前互斥量累计释放的次数，当累计释放次数达到yield_ref_num时，启动退让机制
    uint32_t req_count; // 记录当前互斥量请求获取的次数，请求获取时加1，释放时减1，在释放时若不为0，则表示有其他线程正在等待互斥量，进行退让机制
};

bool mtx_init(struct mtx *mutex, const int8_t *name, mtx_type_t type, uint16_t yield_ref_num);
void mtx_lock(struct mtx *mutex);
bool mtx_trylock(struct	mtx *mutex);
void mtx_unlock(struct mtx *mutex);
void mtx_destroy(struct	mtx *mutex);

#endif /* !__SU_MUTEX_H__ */

