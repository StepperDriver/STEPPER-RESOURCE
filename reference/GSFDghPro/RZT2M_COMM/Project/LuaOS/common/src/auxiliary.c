/*********************
 *      INCLUDES
 *********************/
#include "auxiliary.h"
#include "su_safestd.h"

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
/**
 * @brief 将指定长度的数据从源缓冲区写入到数据流中，并移动数据流指针
 * @param dat 数据流指针的二级指针（指向数据流当前位置，写入后指针后移len字节）
 * @param src 源数据缓冲区指针（需包含至少len字节有效数据）
 * @param len 要写入的数据长度（非负整数）
 */
void stream_write_data(int8_t **dat, const void *src, int32_t len)
{
    int8_t **data_p = (int8_t **)dat;

    memcpy(*data_p, src, len);
    *data_p += len;
}

/**
 * @brief 从数据流中读取指定长度的数据到目标缓冲区，并移动数据流指针
 * @param dat 数据流指针的二级指针（指向数据流当前位置，读取后指针后移len字节）
 * @param dst 目标数据缓冲区指针（需有至少len字节可用空间）
 * @param len 要读取的数据长度（非负整数）
 */
void stream_read_data(int8_t **dat, void *dst, int32_t len)
{
    int8_t **data_p = (int8_t **)(dat);

    memcpy(dst, *data_p, len);
    *data_p += len;
}

/**
 * @brief 从数据流中读取指针位置，并移动数据流指针
 * @param dat 数据流指针的二级指针（指向数据流当前位置，读取后指针后移len字节）
 * @param dst 存储读取到的指针的二级指针（不可为NULL）
 * @param len 指针对应的字节长度（用于移动数据流指针，非负整数）
 */
void stream_read_pointer(int8_t **dat, void **dst, int32_t len)
{
    int8_t **data_p = (int8_t **)(dat);

    *dst = *data_p;
    *data_p += len; 
}

/**
 * @brief 将字符串写入数据流（先写长度，再写字节数据），并移动数据流指针
 * @param dat 数据流指针的二级指针（指向数据流当前位置，写入后指针后移）
 * @param src 要写入的字符串指针（NULL时仅写入长度0）
 * @return 写入的字符串字节长度（不含终止符'\0'）
 */
int32_t stream_write_string(int8_t **dat, const int8_t *src)
{
    uint16_t len = 0;

    if (src != NULL)
    {
        len = strlen((const char*)src);
    }

    stream_write_data(dat, &len, sizeof(uint16_t));
    if (len != 0)
    {
        stream_write_data(dat, src, len);
    }

    return len;
}
 
/**
 * @brief 从数据流中读取字符串（先读长度，再分配内存读数据并补'\0'），并移动数据流指针
 * @param dat 数据流指针的二级指针（指向数据流当前位置，读取后指针后移）
 * @param dst 存储字符串指针的二级指针（内部malloc分配内存，需调用者free）
 * @return 
 *      - 成功：读取的字符串字节长度（不含终止符'\0'）；
 *      - 失败：0（内存分配失败）
 */
int32_t stream_read_string(int8_t **dat, int8_t **dst)
{
    uint16_t len;

    stream_read_data(dat, &len, sizeof(uint16_t));
    *dst = malloc(len + 1);
    if (*dst == NULL) 
    {
        return 0;
    }
    stream_read_data(dat, *dst, len);
    (*dst)[len] = '\0';

    return len;
}

// /**
//  * @brief 计算整数转换为十进制字符串后的长度
//  * @param num 要计算的整数（支持正负）
//  * @return 转换后的字符串长度（含负号，不含终止符'\0'）
//  */
// int16_t int_to_string_len(int32_t num)
// {
//     int16_t len = 0;

//     if (num < 0)
//     {
//         len++;
//         num = -num;
//     }
//     do
//     {
//         len++;
//         num /= 10;
//     } while (num != 0);

//     return len;
// }

/**
 * @brief 从字符串起始位置查找指定字符，返回匹配的第n个字符的指针
 * @param s 输入的字符串指针（不可为 NULL，需以'\0'结尾）
 * @param c 要查找的目标字符
 * @param n 要匹配的第n个字符（正整数有效，n=0返回NULL）
 * @return 
 *      - 成功：匹配到的第n个字符的指针（指向字符串中该字符的位置）
 *      - 失败：NULL（输入非法/字符串为空/匹配次数不足n次）
 */
const int8_t *string_findchar(const int8_t *s, int8_t c, int32_t n) 
{
    int32_t cnt = 0;

    if (s == NULL || n == 0) 
    {
        return NULL;
    }
    
    while (*s != '\0') 
    {
        if (*s == c) 
        {
            cnt++;
            if (cnt == n)
            {
                return s; // 第n次找到字符，返回指针
            }
        }
        s++;
    }
    
    return NULL; // 未找到
}

/**
 * @brief 从字符串末尾反向查找指定字符，返回匹配的第n个字符的指针
 * @param s 输入字符串指针（不可为NULL，需以'\0'结尾）
 * @param c 要查找的目标字符
 * @param n 要匹配的第n个字符（正整数有效，n=0返回NULL）
 * @return 
 *      - 成功：匹配到的第n个字符的指针（指向字符串中该字符的位置）
 *      - 失败：NULL（输入非法/字符串为空/匹配次数不足n次）
 */
const int8_t *string_revfindchar(const int8_t *s, int8_t c, int32_t n) 
{
    int32_t cnt = 0;
    const int8_t *end = s;

    // 检查输入合法性
    if (s == NULL || n == 0) 
    {
        return NULL;
    }
    
    // 先找到字符串的末尾（'\0'的位置）
    while (*end != '\0') 
    {
        end++;
    }
    
    // 从末尾向前搜索（不包括'\0'）
    while (end > s) 
    {
        end--; // 先移动到前一个字符
        
        if (*end == c) 
        {
            cnt++;
            if (cnt == n)
            {
                return end; // 第n次找到字符，返回指针
            }
        }
    }
    
    return NULL; // 未找到足够的匹配
}

/**
 * @brief 拼接字符串与整数
 * @param str 输入的基础字符串（不可为 NULL）
 * @param num 要拼接的整数（支持正负）
 * @return 拼接后的新字符串（需调用者手动 free 释放内存），失败返回 NULL
 */
int8_t *concat_str_int(const int8_t *str, int num)
{
    if (str == NULL) 
    {
        return NULL;
    }

    int32_t str_len = strlen(str);

    // 计算数字转为字符串的长度
    int num_str_len = snprintf(NULL, 0, "%d", num); // 传 NULL 仅计算长度
    if (num_str_len < 0) 
    {
        return NULL;
    }

    // 分配内存（原字符串 + 数字字符串 + 终止符 '\0'）
    int32_t total_len = str_len + num_str_len + 1;
    int8_t *result = (int8_t *)malloc(total_len);
    if (result == NULL)
    {
        return NULL;
    }

    snprintf(result, total_len, "%s%d", str, num);

    return result;
}
