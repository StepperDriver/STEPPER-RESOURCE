#ifndef __SU_LIST_H__
#define	__SU_LIST_H__

#include "common.h"
#include <stdint.h>
#include "su_mutex.h"

struct list {
    struct mtx mutex;
    struct list_index *index;
    struct list_index *free;
    uint8_t indexes;
    uint8_t first_index;
};

struct list_index {
    void *item;
    uint8_t index;
    uint8_t deleted;
    struct list_index *next;
};

void list_init(struct list *list, int first_index);
int list_add(struct list *list, void *item, int *item_index);
int list_get(struct list *list, int index, void **item);
int list_remove(struct list *list, int index, int destroy);
int list_first(struct list *list);
int list_next(struct list *list, int index);
void list_destroy(struct list *list, int items);

#endif /* !__SU_LIST_H__ */

