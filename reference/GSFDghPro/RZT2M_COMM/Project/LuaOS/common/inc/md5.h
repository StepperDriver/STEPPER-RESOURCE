#ifndef __MD5_H__
#define __MD5_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
// MD5上下文结构体：存储中间计算结果
typedef struct 
{
    uint32_t state[4];        // 4个32位寄存器(A,B,C,D)
    uint64_t count;        // 消息长度计数器
    uint8_t buffer[64];       // 512位数据块缓冲区（64字节）
} md5_ctx_t;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
void md5_init(md5_ctx_t *ctx);
void md5_update(md5_ctx_t *ctx, const uint8_t *input, uint32_t len);
void md5_final(md5_ctx_t *ctx, uint8_t digest[16]);


/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
