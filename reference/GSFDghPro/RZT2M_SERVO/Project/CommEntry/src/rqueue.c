/*********************
 *      INCLUDES
 *********************/
#include "rqueue.h"
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>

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
static void rqueue_inc_cnt(uint16_t *cnt, uint16_t num, uint16_t max_num)
{
    *cnt = (*cnt + num) % max_num;
}

static void nonfixed_element_wr_cpy(int8_t **dst, int8_t **src, uint16_t **len_field, uint32_t dst_offs, uint16_t **fill_len, int16_t cpy_num)
{
    uint16_t ele_fill_len; // 元素填充长度
    int16_t  i;

    for (i = 0; i < cpy_num; i++)
    {
        if (*fill_len == NULL || **fill_len == 0 || **fill_len > dst_offs)
        {
            ele_fill_len = dst_offs; // 元素填充长度为目标元素空间长度
        }
        else
        {
            ele_fill_len = **fill_len; // 元素填充长度为指定长度
        }

        memcpy(*dst, *src, ele_fill_len);
        **len_field = ele_fill_len; // 记录实际填充长度

        *dst += dst_offs;
        *src += ele_fill_len;
        (*len_field)++;
        if (*fill_len != NULL)
        {
            (*fill_len)++;
        }
    }
}

static void nonfixed_element_rd_cpy(int8_t **dst, int8_t **src, uint16_t **len_field, uint32_t src_offs, uint16_t **fill_len, int16_t cpy_num)
{
    uint16_t ele_fill_len; // 元素填充长度
    int16_t  i;

    for (i = 0; i < cpy_num; i++)
    {
        ele_fill_len = **len_field; // 元素填充长度为指定长度

        memcpy(*dst, *src, ele_fill_len);
        if (*fill_len != NULL)
        {
            **fill_len = ele_fill_len; // 记录实际填充长度
        }

        *dst += src_offs;
        *src += ele_fill_len;
        (*len_field)++;
        if (*fill_len != NULL)
        {
            (*fill_len)++;
        }
    }
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
rqueue_header_t *rqueue_init(rqueue_header_t **header, uint16_t ele_space_size, uint16_t ele_num, rqueue_header_type_t type, void *spec_addr)
{
    if ((*header) != NULL)
    {
        free(*header);
    }
    if (spec_addr != NULL)
    {
        (*header) = (rqueue_header_t *)spec_addr;
    }
    else
    {
        uint16_t size = sizeof(rqueue_header_t) + ele_space_size * ele_num;
        if (type == RQUEUE_TYPE_NON_FIXED_LEN)
        {
            size += RQUEUE_LEN_FIELD_SIZE * ele_num;
        }
        (*header) = (rqueue_header_t *)malloc(size);
    }

    if (*header != NULL)
    {
        (*header)->ele_space_size     = ele_space_size;
        (*header)->ele_num            = ele_num;
        (*header)->wr_idx             = 0;
        (*header)->rd_idx             = 0;
        (*header)->flag.all           = 0;
        (*header)->flag.bit.init_comp = RQUEUE_INIT_MARK;
        (*header)->flag.bit.type      = type;
    }

    return *header;
}

void rqueue_free(rqueue_header_t **header)
{
    if ((*header) != NULL)
    {
        (*header)->flag.all = 0;
        free(*header);
        *header = NULL;
    }
}

// 已填充数据单元个数
uint16_t rqueue_filled_num(rqueue_header_t *header)
{
    uint16_t num;

    if (header->wr_idx == header->rd_idx)
    {
        if (header->flag.bit.set_full != header->flag.bit.clear_full)
        {
            num = header->ele_num;
        }
        else
        {
            num = 0;
        }
    }
    else if (header->wr_idx > header->rd_idx)
    {
        num = header->wr_idx - header->rd_idx;
    }
    else
    {
        num = header->ele_num - (header->rd_idx - header->wr_idx);
    }

    return num;
}

// 剩余数据单元个数
uint16_t rqueue_remain_num(rqueue_header_t *header)
{
    return header->ele_num - rqueue_filled_num(header);
}

int16_t rqueue_has_dat(rqueue_header_t *header)
{
    if (header->flag.bit.init_comp != RQUEUE_INIT_MARK)
    {
        return false;
    }
    if (rqueue_filled_num(header))
    {
        return true;
    }
    else
    {
        return false;
    }
}

int16_t rqueue_is_full(rqueue_header_t *header)
{
    if (header->flag.bit.init_comp != RQUEUE_INIT_MARK)
    {
        return true;
    }
    if (rqueue_remain_num(header))
    {
        return false;
    }
    else
    {
        return true;
    }
}

uint16_t rqueue_get_rddata_len(rqueue_header_t *header)
{
    if (header->flag.bit.init_comp != RQUEUE_INIT_MARK)
    {
        return 0;
    }
    if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    {
        uint16_t *len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t) + header->rd_idx * RQUEUE_LEN_FIELD_SIZE);
        return *len_field_addr;
    }
    else
    {
        return header->ele_space_size;
    }
}

///////////////////////////////////////////////////Pre Operation//////////////////////////////////////////////////////////
int16_t rqueue_pre_wr_dat(rqueue_header_t *header, void *src, uint16_t num, uint16_t *fill_len)
{
    uint16_t  remain_num     = rqueue_remain_num(header);
    uint16_t  cur_fills_num  = (remain_num > num) ? num : remain_num;                                                  // 本次填充数据单元个数
    uint16_t  end_remain_num = header->ele_num - header->wr_idx;                                                       // 到数据末尾剩余可填充数据单元个数
    int8_t   *dst_addr       = (int8_t *)header + sizeof(rqueue_header_t) + (header->wr_idx * header->ele_space_size); // 填充首个数据单元的地址
    int8_t   *src_addr       = (int8_t *)src;
    uint16_t *len_field_addr;
    uint16_t *fill_len_p = fill_len;

    if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    {
        dst_addr += RQUEUE_LEN_FIELD_SIZE * header->ele_num;
        len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t) + header->wr_idx * RQUEUE_LEN_FIELD_SIZE);
    }

    if (cur_fills_num != 0 && header->flag.bit.init_comp == RQUEUE_INIT_MARK)
    {
        if (header->wr_idx + cur_fills_num > header->ele_num)
        {
            // 非固定长度类型
            if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
            {
                nonfixed_element_wr_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, end_remain_num);
                dst_addr       = (int8_t *)header + sizeof(rqueue_header_t) + RQUEUE_LEN_FIELD_SIZE * header->ele_num;
                len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t));
                nonfixed_element_wr_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_fills_num - end_remain_num);
            }
            else
            {
                memcpy(dst_addr, src_addr, header->ele_space_size * end_remain_num);
                dst_addr = (int8_t *)header + sizeof(rqueue_header_t);
                src_addr += header->ele_space_size * end_remain_num;
                memcpy(dst_addr, src_addr, header->ele_space_size * (cur_fills_num - end_remain_num));
            }
        }
        else
        {
            // 非固定长度类型
            if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
            {
                nonfixed_element_wr_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_fills_num);
            }
            else
            {
                memcpy(dst_addr, src_addr, header->ele_space_size * cur_fills_num);
            }
        }

        return cur_fills_num;
    }

    return 0;
}

int16_t rqueue_pre_wr_dat_comp(rqueue_header_t *header, uint16_t num)
{
    if (num != 0 && header->flag.bit.init_comp == RQUEUE_INIT_MARK)
    {
        // 更新写入计数值
        rqueue_inc_cnt(&header->wr_idx, num, header->ele_num);

        // 更新数据区满标志位
        if (header->wr_idx == header->rd_idx)
        {
            if (header->flag.bit.set_full == header->flag.bit.clear_full)
            {
                header->flag.bit.set_full = ~header->flag.bit.set_full;
            }
        }

        return num;
    }

    return 0;
}

int16_t rqueue_pre_rd_dat(rqueue_header_t *header, void *dst, uint16_t num, uint16_t *fill_len)
{
    uint16_t  fills_num  = rqueue_filled_num(header);
    uint16_t  cur_rd_num = (fills_num > num) ? num : fills_num; // 本次读取数据单元个数
    uint16_t  end_rd_num = header->ele_num - header->rd_idx;    // 到数据末尾剩余可读取数据单元个数
    int8_t   *dst_addr   = dst;
    int8_t   *src_addr   = (int8_t *)header + sizeof(rqueue_header_t) + (header->rd_idx * header->ele_space_size); // 读取首个数据单元的地址
    uint16_t *len_field_addr;
    uint16_t *fill_len_p = fill_len;

    if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    {
        src_addr += RQUEUE_LEN_FIELD_SIZE * header->ele_num;
        len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t) + header->rd_idx * RQUEUE_LEN_FIELD_SIZE);
    }

    if (cur_rd_num != 0 && header->flag.bit.init_comp == RQUEUE_INIT_MARK)
    {
        if (header->rd_idx + cur_rd_num > header->ele_num)
        {
            // 非固定长度类型
            if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
            {
                nonfixed_element_rd_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, end_rd_num);
                src_addr       = (int8_t *)header + sizeof(rqueue_header_t) + RQUEUE_LEN_FIELD_SIZE * header->ele_num;
                len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t));
                nonfixed_element_rd_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_rd_num - end_rd_num);
            }
            else
            {
                memcpy(dst_addr, src_addr, header->ele_space_size * end_rd_num);
                dst_addr += header->ele_space_size * end_rd_num;
                src_addr = (int8_t *)header + sizeof(rqueue_header_t);
                memcpy(dst_addr, src_addr, header->ele_space_size * (cur_rd_num - end_rd_num));
            }
        }
        else
        {
            // 非固定长度类型
            if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
            {
                nonfixed_element_rd_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_rd_num);
            }
            else
            {
                memcpy(dst_addr, src_addr, header->ele_space_size * cur_rd_num);
            }
        }

        return cur_rd_num;
    }

    return 0;
}

int16_t rqueue_pre_rd_dat_comp(rqueue_header_t *header, uint16_t num)
{
    if (num != 0 && header->flag.bit.init_comp == RQUEUE_INIT_MARK)
    {
        // 更新数据区满标志位
        if (header->wr_idx == header->rd_idx)
        {
            if (header->flag.bit.set_full != header->flag.bit.clear_full)
            {
                header->flag.bit.clear_full = header->flag.bit.set_full;
            }
        }

        // 更新读取计数值
        rqueue_inc_cnt(&header->rd_idx, num, header->ele_num);

        return num;
    }

    return 0;
}

///////////////////////////////////////////////////Whole Operation//////////////////////////////////////////////////////////
int16_t rqueue_wr_dat(rqueue_header_t *header, void *src, uint16_t num, uint16_t *fill_len)
{
    // uint16_t remain_num = rqueue_remain_num(header);
    // uint16_t cur_fills_num = (remain_num > num)? num : remain_num; //本次填充数据单元个数
    // uint16_t end_remain_num = header->ele_num - header->wr_idx; //到数据末尾剩余可填充数据单元个数
    // int8_t *dst_addr = (int8_t *)header + sizeof(rqueue_header_t) + (header->wr_idx * header->ele_space_size); //填充首个数据单元的地址
    // int8_t *src_addr = (int8_t *)src;
    // uint16_t *len_field_addr;
    // uint16_t *fill_len_p = fill_len;

    // if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    // {
    //     dst_addr += RQUEUE_LEN_FIELD_SIZE * header->ele_num;
    //     len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t) + header->wr_idx * RQUEUE_LEN_FIELD_SIZE);
    // }

    // if (cur_fills_num != 0 && header->flag.bit.init_comp == RQUEUE_INIT_MARK)
    // {
    //     if (header->wr_idx + cur_fills_num > header->ele_num)
    //     {
    //         //非固定长度类型
    //         if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    //         {
    //             nonfixed_element_wr_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, end_remain_num);
    //             dst_addr = (int8_t *)header + sizeof(rqueue_header_t) + RQUEUE_LEN_FIELD_SIZE * header->ele_num;
    //             len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t));
    //             nonfixed_element_wr_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_fills_num - end_remain_num);
    //         }
    //         else
    //         {
    //             memcpy(dst_addr, src_addr, header->ele_space_size * end_remain_num);
    //             dst_addr = (int8_t *)header + sizeof(rqueue_header_t);
    //             src_addr += header->ele_space_size * end_remain_num;
    //             memcpy(dst_addr, src_addr, header->ele_space_size * (cur_fills_num - end_remain_num));
    //         }
    //     }
    //     else
    //     {
    //         //非固定长度类型
    //         if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    //         {
    //             nonfixed_element_wr_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_fills_num);
    //         }
    //         else
    //         {
    //             memcpy(dst_addr, src_addr, header->ele_space_size * cur_fills_num);
    //         }
    //     }
    //     //更新写入计数值
    //     rqueue_inc_cnt(&header->wr_idx, cur_fills_num, header->ele_num);

    //     //更新数据区满标志位
    //     if (header->wr_idx == header->rd_idx)
    //     {
    //         if (header->flag.bit.set_full == header->flag.bit.clear_full)
    //         {
    //             header->flag.bit.set_full = ~header->flag.bit.set_full;
    //         }
    //     }

    //     return cur_fills_num;
    // }

    // return 0;

    int16_t rwr_num = rqueue_pre_wr_dat(header, src, num, fill_len);
    if (rwr_num != 0)
    {
        rqueue_pre_wr_dat_comp(header, rwr_num);
    }

    return rwr_num;
}

int16_t rqueue_rd_dat(rqueue_header_t *header, void *dst, uint16_t num, uint16_t *fill_len)
{
    // uint16_t fills_num = rqueue_filled_num(header);
    // uint16_t cur_rd_num = (fills_num > num)? num : fills_num; //本次读取数据单元个数
    // uint16_t end_rd_num = header->ele_num - header->rd_idx; //到数据末尾剩余可读取数据单元个数
    // int8_t *dst_addr = dst;
    // int8_t *src_addr = (int8_t *)header + sizeof(rqueue_header_t) + (header->rd_idx * header->ele_space_size); //读取首个数据单元的地址
    // uint16_t *len_field_addr;
    // uint16_t *fill_len_p = fill_len;

    // if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    // {
    //     src_addr += RQUEUE_LEN_FIELD_SIZE * header->ele_num;
    //     len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t) + header->rd_idx * RQUEUE_LEN_FIELD_SIZE);
    // }

    // if (cur_rd_num != 0 && header->flag.bit.init_comp == RQUEUE_INIT_MARK)
    // {
    //     if (header->rd_idx + cur_rd_num > header->ele_num)
    //     {
    //         //非固定长度类型
    //         if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    //         {
    //             nonfixed_element_rd_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, end_rd_num);
    //             src_addr = (int8_t *)header + sizeof(rqueue_header_t) + RQUEUE_LEN_FIELD_SIZE * header->ele_num;
    //             len_field_addr = (uint16_t *)((int8_t *)header + sizeof(rqueue_header_t));
    //             nonfixed_element_rd_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_rd_num - end_rd_num);
    //         }
    //         else
    //         {
    //             memcpy(dst_addr, src_addr, header->ele_space_size * end_rd_num);
    //             dst_addr += header->ele_space_size * end_rd_num;
    //             src_addr = (int8_t *)header + sizeof(rqueue_header_t);
    //             memcpy(dst_addr, src_addr, header->ele_space_size * (cur_rd_num - end_rd_num));
    //         }
    //     }
    //     else
    //     {
    //         //非固定长度类型
    //         if (header->flag.bit.type == RQUEUE_TYPE_NON_FIXED_LEN)
    //         {
    //             nonfixed_element_rd_cpy(&dst_addr, &src_addr, &len_field_addr, header->ele_space_size, &fill_len_p, cur_rd_num);
    //         }
    //         else
    //         {
    //             memcpy(dst_addr, src_addr, header->ele_space_size * cur_rd_num);
    //         }
    //     }

    //     //更新数据区满标志位
    //     if (header->wr_idx == header->rd_idx)
    //     {
    //         if (header->flag.bit.set_full != header->flag.bit.clear_full)
    //         {
    //             header->flag.bit.clear_full = header->flag.bit.set_full;
    //         }
    //     }

    //     //更新读取计数值
    //     rqueue_inc_cnt(&header->rd_idx, cur_rd_num, header->ele_num);

    //     return cur_rd_num;
    // }

    // return 0;

    int16_t rrd_num = rqueue_pre_rd_dat(header, dst, num, fill_len);
    if (rrd_num != 0)
    {
        rqueue_pre_rd_dat_comp(header, rrd_num);
    }

    return rrd_num;
}
