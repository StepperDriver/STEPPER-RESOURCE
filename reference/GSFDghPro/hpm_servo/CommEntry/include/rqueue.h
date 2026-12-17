#ifndef __RQUEUE_H__
#define __RQUEUE_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stdbool.h>

/*********************
 *      DEFINES
 *********************/
#define RQUEUE_INIT_MARK      0x5A
#define RQUEUE_LEN_FIELD_SIZE sizeof(uint16_t)

/**********************
 *      TYPEDEFS
 **********************/
typedef enum
{
    RQUEUE_TYPE_FIXED_LEN = 0, // 数据元素没有长度信息
    RQUEUE_TYPE_NON_FIXED_LEN
} rqueue_header_type_t;

typedef struct
{
    uint32_t set_full   : 1; // 为区别wr_idx与rd_idx相等时两种含义，当set_full与clear_full不相等时表示数据区已写满
    uint32_t clear_full : 1;
    uint32_t init_comp  : 8; // 当赋值为0x5A则表示初始化完成
    uint32_t type       : 2;
    uint32_t rsvd       : 20;
} rqueue_header_flag_bit_t;

typedef union
{
    rqueue_header_flag_bit_t bit;
    uint32_t                 all;
} rqueue_header_flag_t;

typedef struct
{
    uint16_t             ele_space_size;
    uint16_t             ele_num;
    uint16_t             wr_idx;
    uint16_t             rd_idx;
    rqueue_header_flag_t flag;
} rqueue_header_t;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
rqueue_header_t *rqueue_init(rqueue_header_t **header, uint16_t ele_space_size, uint16_t ele_num, rqueue_header_type_t type, void *spec_addr);
void             rqueue_free(rqueue_header_t **header);
uint16_t         rqueue_filled_num(rqueue_header_t *header);
uint16_t         rqueue_remain_num(rqueue_header_t *header);
int16_t          rqueue_has_dat(rqueue_header_t *header);
int16_t          rqueue_is_full(rqueue_header_t *header);
uint16_t         rqueue_get_rddata_len(rqueue_header_t *header);

///////////////////////////////////////////////////Pre Operation//////////////////////////////////////////////////////////
int16_t rqueue_pre_wr_dat(rqueue_header_t *header, void *src, uint16_t num, uint16_t *fill_len);
int16_t rqueue_pre_wr_dat_comp(rqueue_header_t *header, uint16_t num);
int16_t rqueue_pre_rd_dat(rqueue_header_t *header, void *dst, uint16_t num, uint16_t *fill_len);
int16_t rqueue_pre_rd_dat_comp(rqueue_header_t *header, uint16_t num);

///////////////////////////////////////////////////Whole Operation//////////////////////////////////////////////////////////
int16_t rqueue_wr_dat(rqueue_header_t *header, void *src, uint16_t num, uint16_t *fill_len);
int16_t rqueue_rd_dat(rqueue_header_t *header, void *dst, uint16_t num, uint16_t *fill_len);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
