/*****************************************************************
File:        misc_ringbuffer.h
Summary:     ring buffer
Autor:       zhang.dechong
Date:        2024
Amendment record:
*****************************************************************/
#ifndef __RINGBUFFER_H
#define __RINGBUFFER_H

#include "misc_basic.h"


#ifdef __cplusplus
extern "C" {
#endif



/**
 * @brief Ring buffer structure for uint8_t.
 */
struct misc_ringbuf
{
    uint8_t *buffer;                                                /**< Buffer pool */
    uint16_t size;                                                  /**< Buffer pool size */
    uint16_t read_mirror: 1;                                        /**< Read mirror flag */
    uint16_t write_mirror: 1;                                       /**< Write mirror flag */
    uint16_t reserved: 14;                                          /**< Reserved */
    uint16_t read_index;                                            /**< Read index */
    uint16_t write_index;                                           /**< Write index */
};

void misc_ringbuf_init(struct misc_ringbuf *ringbuf, void *pool, size_t size);
//int misc_ringbuf_allocate(struct misc_ringbuf *ringbuf, size_t size);
//void misc_ringbuf_free(struct misc_ringbuf *ringbuf);
void misc_ringbuf_reset(struct misc_ringbuf *ringbuf);
size_t misc_ringbuf_get_data_size(struct misc_ringbuf *ringbuf);
size_t misc_ringbuf_get_space_size(struct misc_ringbuf *ringbuf);
size_t misc_ringbuf_get_bufsz(struct misc_ringbuf *ringbuf);
size_t misc_ringbuf_pop(struct misc_ringbuf *ringbuf, uint8_t *data);
size_t misc_ringbuf_read(struct misc_ringbuf *ringbuf, void *buffer, size_t size);
size_t misc_ringbuf_push(struct misc_ringbuf *ringbuf, uint8_t data);
size_t misc_ringbuf_push_force(struct misc_ringbuf *ringbuf, uint8_t data);
size_t misc_ringbuf_write(struct misc_ringbuf *ringbuf, const void *buffer, size_t size);
size_t misc_ringbuf_write_force(struct misc_ringbuf *ringbuf, const void *buffer, size_t size);

#ifdef __cplusplus
}
#endif


#endif
