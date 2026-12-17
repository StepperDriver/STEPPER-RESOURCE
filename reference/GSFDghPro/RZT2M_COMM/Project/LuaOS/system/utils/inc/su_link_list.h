#ifndef __SU_LINK_LIST_H__
#define __SU_LINK_LIST_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
 #include <stdint.h>
 #include "su_mutex.h"


/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef void (*link_list_free_cb)(void*);
typedef bool (*link_list_match_cb)(void*, void*);
typedef bool (*link_list_iterator_cb)(void*, void*);

typedef struct link_node 
{
    void *data;
    struct link_node *next;
} link_node_t;

typedef struct link_list 
{
    struct mtx mutex;
    link_node_t *head;
    link_node_t *tail;        // 尾部指针加速插入
    int16_t length;           // 节点计数器
    link_list_free_cb free_cb;// 数据释放函数
    link_node_t *current;     // 当前节点指针，用于遍历
} link_list_t;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
link_list_t* link_list_create(link_list_free_cb free_cb);
void link_list_destroy(link_list_t *list);
void link_list_clear(link_list_t *list);
int16_t link_list_get_length(link_list_t *list);
int16_t link_list_append(link_list_t *list, void *data);
int16_t link_list_insert(link_list_t *list, int16_t index, void *data);
int16_t link_list_remove(link_list_t *list, int16_t index);
int16_t link_list_remove_match(link_list_t *list, link_list_match_cb match_cb, void *context);
int16_t link_list_get(link_list_t *list, int16_t index, void **data);
int16_t link_list_get_first(link_list_t *list, void **data);
int16_t link_list_get_next(link_list_t *list, void **data);
void link_list_foreach(link_list_t *list, link_list_iterator_cb iterator_cb, void *context);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* !__SU_LINK_LIST_H__ */
