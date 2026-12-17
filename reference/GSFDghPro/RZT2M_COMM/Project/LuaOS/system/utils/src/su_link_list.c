/*********************
 *      INCLUDES
 *********************/
#include "su_errno.h"
#include <string.h>
#include <stdlib.h>
#include "su_link_list.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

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
// 创建链表
link_list_t* link_list_create(link_list_free_cb free_cb) 
{
    link_list_t *list = (link_list_t *)malloc(sizeof(link_list_t));
    if (list == NULL)
    {
        return NULL;
    }

    mtx_init(&list->mutex, NULL, MUTEX_TYPE_BINARY, 0);

    list->head = list->tail = list->current = NULL;
    list->length = 0;
    list->free_cb = free_cb;

    return list;
}

// 销毁链表
void link_list_destroy(link_list_t *list) 
{ 
    mtx_lock(&list->mutex);

    link_node_t *current = list->head;
    while (current) 
    {
        link_node_t *next = current->next;
        if (list->free_cb) 
        {
            list->free_cb(current->data);
        }
        free(current);
        current = next;
    }
    
    mtx_unlock(&list->mutex); 
    mtx_destroy(&list->mutex);

    free(list);
}

// 清空链表所有节点
void link_list_clear(link_list_t *list)
{ 
    mtx_lock(&list->mutex);

    link_node_t *current = list->head;
    while (current) 
    {
        link_node_t *next = current->next;
        if (list->free_cb) 
        {
            list->free_cb(current->data);
        }
        free(current);
        current = next;
    }
    list->length = 0;
    list->head = list->tail = list->current = NULL;
    
    mtx_unlock(&list->mutex); 
}

// 获取节点个数
int16_t link_list_get_length(link_list_t *list)
{
    return list->length;
}

// 追加节点
int16_t link_list_append(link_list_t *list, void *data) 
{
    mtx_lock(&list->mutex);

    link_node_t *node = (link_node_t *)malloc(sizeof(link_node_t));
    if (node == NULL)
    {
        mtx_unlock(&list->mutex);
        return ENOMEM;
    }
    node->data = data;
    node->next = NULL;

    if (list->head == NULL) 
    {
        list->head = node;
    } 
    else 
    {
        list->tail->next = node;
    }
    list->tail = node;
    list->length++;

    mtx_unlock(&list->mutex); 

    return 0;
}

// 插入节点，在index位置之前插入节点
int16_t link_list_insert(link_list_t *list, int16_t index, void *data) 
{
    mtx_lock(&list->mutex);

    if (index > list->length) 
    {
        mtx_unlock(&list->mutex); 
        return EINVAL;
    }

    link_node_t *node = (link_node_t *)malloc(sizeof(link_node_t));
    if (node == NULL)
    {
        mtx_unlock(&list->mutex);
        return ENOMEM;
    }
    node->data = data;
    
    // 头部插入
    if (index == 0) 
    {
        node->next = list->head;
        list->head = node;
        if (list->tail == NULL) 
        {
            list->tail = node;
        }
    } 
    // 尾部插入
    else if (index == list->length) 
    {       
        list->tail->next = node;
        node->next = NULL;
        list->tail = node;
    }
    // 中间插入
    else
    {
        link_node_t *prev = list->head;
        for (int16_t i = 0; i < index-1; ++i)
        {
            prev = prev->next;
        }
        node->next = prev->next;
        prev->next = node;
    }
    list->length++;

    mtx_unlock(&list->mutex); 

    return 0;
}

// 按索引删除
int16_t link_list_remove(link_list_t *list, int16_t index) 
{
    mtx_lock(&list->mutex);

    if (index >= list->length) 
    {
        mtx_unlock(&list->mutex); 
        return EINVAL;
    }

    link_node_t *prev = NULL;
    link_node_t *current = list->head;
    
    // 定位到目标节点
    for (int16_t i = 0; i < index; ++i) 
    {
        prev = current;
        current = current->next;
    }

    // 调整链表指针
    if (prev != NULL) 
    {
        prev->next = current->next;
    } 
    else 
    {
        list->head = current->next;
    }
    
    // 维护尾部指针
    if (current->next == NULL) 
    {
        list->tail = prev;
    }

    // 当前遍历节点为删除节点，需要更新current指针
    if (list->current == current)
    {
        list->current = current->next;
    }

    // 释放资源
    if (list->free_cb) 
    {
        list->free_cb(current->data);
    }
    free(current);
    list->length--;

    mtx_unlock(&list->mutex); 

    return 0;
}

// 条件删除
int16_t link_list_remove_match(link_list_t *list, link_list_match_cb match_cb, void *context) 
{
    mtx_lock(&list->mutex);

    link_node_t *prev = NULL;
    link_node_t *current = list->head;
    int16_t removed = EINVAL;

    while (current) 
    {
        if (match_cb(current->data, context) == true) 
        {
            // 调整指针连接
            if (prev != NULL) 
            {
                prev->next = current->next;
            } 
            else 
            {
                list->head = current->next;
            }
            
            // 维护尾部指针
            if (current->next == NULL) 
            {
                list->tail = prev;
            }

            // 当前遍历节点为删除节点，需要更新current指针
            if (list->current == current)
            {
                list->current = current->next;
            }

            // 释放资源，继续遍历
            link_node_t *to_delete = current;
            current = current->next;
            
            if (list->free_cb) 
            {
                list->free_cb(to_delete->data);
            }
            free(to_delete);
            list->length--;
            removed = 0;
        } 
        else 
        {
            prev = current;
            current = current->next;
        }
    }

    mtx_unlock(&list->mutex); 

    return removed;
}

// 获取节点数据
int16_t link_list_get(link_list_t *list, int16_t index, void **data) 
{   
    mtx_lock(&list->mutex);

    if (index >= list->length) 
    {   
        mtx_unlock(&list->mutex); 
        return EINVAL;
    }

    link_node_t *current = list->head;
    for (int16_t i = 0; i < index; ++i)
    {
        current = current->next;
    }
    
    *data = current->data;

    mtx_unlock(&list->mutex); 

    return 0;
}

// 获取首个节点数据
int16_t link_list_get_first(link_list_t *list, void **data)
{
    mtx_lock(&list->mutex);

    if (list->length == 0)
    {
        mtx_unlock(&list->mutex);
        return EINVAL;
    }

    // 更新current指针
    list->current = list->head;
    *data = list->current->data;

    mtx_unlock(&list->mutex);

    return 0; 
}

// 获取下一个节点数据
int16_t link_list_get_next(link_list_t *list, void **data)
{
    mtx_lock(&list->mutex);

    if (list->current == NULL) 
    {
        mtx_unlock(&list->mutex);
        return EINVAL; 
    }
    list->current = list->current->next;
    if (list->current == NULL)
    {
        mtx_unlock(&list->mutex);
        return EINVAL;
    }

    *data = list->current->data;

    mtx_unlock(&list->mutex);

    return 0;
}

// 以回调函数方式遍历链表
void link_list_foreach(link_list_t *list, link_list_iterator_cb iterator_cb, void *context) 
{
    mtx_lock(&list->mutex);

    link_node_t *current = list->head;
    while (current) 
    {
        if (iterator_cb(current->data, context) == false)
        {
            break; 
        }
        current = current->next;
    }
    
    mtx_unlock(&list->mutex); 
}
