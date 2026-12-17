/*********************
 *      INCLUDES
 *********************/
#include "md5.h"

/*********************
 *      DEFINES
 *********************/
// 4个非线性函数（F,G,H,I）
#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~z)))

// 循环左移函数（32位）
#define ROTL32(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
// MD5常量K（64个32位值，基于sin(i+1)的整数部分）
static const uint32_t K[64] = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
    0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
    0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
    0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
    0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
    0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
    0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
    0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
    0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391
};

// 每轮移位值
static const uint8_t s[64] = {
    7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
    5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20,
    4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
    6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21
};

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/

// 处理单个512位数据块（核心运算）
static void md5_process(md5_ctx_t *ctx, const uint8_t block[64]) 
{
    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t x[16];  // 16个32位字（从64字节块转换）

    // 将64字节块转换为16个32位字（小端字节序）
    for (int i = 0; i < 16; i++) 
    {
        x[i] = (uint32_t)block[4*i] | 
              ((uint32_t)block[4*i+1] << 8) | 
              ((uint32_t)block[4*i+2] << 16) | 
              ((uint32_t)block[4*i+3] << 24);
    }

    // 第1轮：使用F函数
    #define R1(a,b,c,d,k,s,i) \
        a = b + ROTL32(a + F(b,c,d) + x[k] + K[i], s)
    R1(a,b,c,d, 0, s[0], 0);  R1(d,a,b,c, 1, s[1], 1);
    R1(c,d,a,b, 2, s[2], 2);  R1(b,c,d,a, 3, s[3], 3);
    R1(a,b,c,d, 4, s[4], 4);  R1(d,a,b,c, 5, s[5], 5);
    R1(c,d,a,b, 6, s[6], 6);  R1(b,c,d,a, 7, s[7], 7);
    R1(a,b,c,d, 8, s[8], 8);  R1(d,a,b,c, 9, s[9], 9);
    R1(c,d,a,b,10, s[10],10); R1(b,c,d,a,11, s[11],11);
    R1(a,b,c,d,12, s[12],12); R1(d,a,b,c,13, s[13],13);
    R1(c,d,a,b,14, s[14],14); R1(b,c,d,a,15, s[15],15);

    // 第2轮：使用G函数
    #define R2(a,b,c,d,k,s,i) \
        a = b + ROTL32(a + G(b,c,d) + x[k] + K[i], s)
    R2(a,b,c,d, 1, s[16],16); R2(d,a,b,c, 6, s[17],17);
    R2(c,d,a,b,11, s[18],18); R2(b,c,d,a, 0, s[19],19);
    R2(a,b,c,d, 5, s[20],20); R2(d,a,b,c,10, s[21],21);
    R2(c,d,a,b,15, s[22],22); R2(b,c,d,a, 4, s[23],23);
    R2(a,b,c,d, 9, s[24],24); R2(d,a,b,c,14, s[25],25);
    R2(c,d,a,b, 3, s[26],26); R2(b,c,d,a, 8, s[27],27);
    R2(a,b,c,d,13, s[28],28); R2(d,a,b,c, 2, s[29],29);
    R2(c,d,a,b, 7, s[30],30); R2(b,c,d,a,12, s[31],31);

    // 第3轮：使用H函数
    #define R3(a,b,c,d,k,s,i) \
        a = b + ROTL32(a + H(b,c,d) + x[k] + K[i], s)
    R3(a,b,c,d, 5, s[32],32); R3(d,a,b,c, 8, s[33],33);
    R3(c,d,a,b,11, s[34],34); R3(b,c,d,a,14, s[35],35);
    R3(a,b,c,d, 1, s[36],36); R3(d,a,b,c, 4, s[37],37);
    R3(c,d,a,b, 7, s[38],38); R3(b,c,d,a,10, s[39],39);
    R3(a,b,c,d,13, s[40],40); R3(d,a,b,c, 0, s[41],41);
    R3(c,d,a,b, 3, s[42],42); R3(b,c,d,a, 6, s[43],43);
    R3(a,b,c,d, 9, s[44],44); R3(d,a,b,c,12, s[45],45);
    R3(c,d,a,b,15, s[46],46); R3(b,c,d,a, 2, s[47],47);

    // 第4轮：使用I函数
    #define R4(a,b,c,d,k,s,i) \
        a = b + ROTL32(a + I(b,c,d) + x[k] + K[i], s)
    R4(a,b,c,d, 0, s[48],48); R4(d,a,b,c, 7, s[49],49);
    R4(c,d,a,b,14, s[50],50); R4(b,c,d,a, 5, s[51],51);
    R4(a,b,c,d,12, s[52],52); R4(d,a,b,c, 3, s[53],53);
    R4(c,d,a,b,10, s[54],54); R4(b,c,d,a, 1, s[55],55);
    R4(a,b,c,d, 8, s[56],56); R4(d,a,b,c,15, s[57],57);
    R4(c,d,a,b, 6, s[58],58); R4(b,c,d,a,13, s[59],59);
    R4(a,b,c,d, 4, s[60],60); R4(d,a,b,c,11, s[61],61);
    R4(c,d,a,b, 2, s[62],62); R4(b,c,d,a, 9, s[63],63);

    // 更新寄存器状态
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
// 初始化MD5上下文（设置初始寄存器值）
void md5_init(md5_ctx_t *ctx) 
{
    // 标准MD5初始值
    ctx->state[0] = 0x67452301;  // A
    ctx->state[1] = 0xefcdab89;  // B
    ctx->state[2] = 0x98badcfe;  // C
    ctx->state[3] = 0x10325476;  // D
    ctx->count = 0;
}

// 分块处理输入数据（累计长度并填充缓冲区）
void md5_update(md5_ctx_t *ctx, const uint8_t *input, uint32_t len) 
{
    uint32_t i, fill;
    const uint8_t *p = input;
    
    // 1. 先计算当前缓冲区的位置（基于更新前的count）
    uint32_t current_pos = (uint32_t)((ctx->count >> 3) % 64);  // 当前已用字节数（0~63）
    fill = 64 - current_pos;  // 缓冲区剩余空间
    
    // 2. 处理输入数据
    if (len >= fill) 
    {
        // 填充缓冲区剩余空间并处理
        for (i = 0; i < fill; i++) 
        {
            ctx->buffer[current_pos + i] = *p++;  // 从当前位置开始填充
        }
        md5_process(ctx, ctx->buffer);
        len -= fill;
        
        // 处理完整的512位块
        while (len >= 64) 
        {
            md5_process(ctx, p);
            p += 64;
            len -= 64;
        }
        current_pos = 0;  // 剩余数据将从缓冲区起始位置开始存储
    }
    
    // 3. 存储剩余数据到缓冲区
    for (i = 0; i < len; i++) 
    {
        ctx->buffer[current_pos + i] = *p++;
    }
    
    // 4. 最后更新计数器（确保索引计算基于处理前的状态）
    ctx->count += (uint64_t)len << 3;
}

// 完成计算，填充数据并输出16字节MD5结果
void md5_final(md5_ctx_t *ctx, uint8_t digest[16]) 
{
    uint32_t i;
    uint8_t padding[64] = {0x80};  // 填充起始位0x80（二进制10000000）

    // 计算需填充的0的数量
    uint32_t pad_len = 64 - (ctx->count >> 3) % 64;
    if (pad_len < 9) pad_len += 64;  // 确保至少留8字节存储长度

    // 填充数据（0x80后跟0x00）
    md5_update(ctx, padding, pad_len - 8);

    // 存储原始长度
    uint8_t len_bits[8];
    len_bits[0] = (uint8_t)(ctx->count & 0xff);
    len_bits[1] = (uint8_t)((ctx->count >> 8) & 0xff);
    len_bits[2] = (uint8_t)((ctx->count >> 16) & 0xff);
    len_bits[3] = (uint8_t)((ctx->count >> 24) & 0xff);
    len_bits[4] = (uint8_t)((ctx->count >> 32) & 0xff);
    len_bits[5] = (uint8_t)((ctx->count >> 40) & 0xff);
    len_bits[6] = (uint8_t)((ctx->count >> 48) & 0xff);
    len_bits[7] = (uint8_t)((ctx->count >> 56) & 0xff);
    md5_update(ctx, len_bits, 8);

    // 将128位结果（4个32位寄存器）转换为16字节（小端序）
    for (i = 0; i < 4; i++) 
    {
        digest[4 * i] = (uint8_t)(ctx->state[i] & 0xff);
        digest[4 * i + 1] = (uint8_t)((ctx->state[i] >> 8) & 0xff);
        digest[4 * i + 2] = (uint8_t)((ctx->state[i] >> 16) & 0xff);
        digest[4 * i + 3] = (uint8_t)((ctx->state[i] >> 24) & 0xff);
    }
}


