#ifndef __MEM_ATTR_H__
#define __MEM_ATTR_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/

//------------------------------------------------------------------------------
// 平台编译环境
//------------------------------------------------------------------------------
#if defined(__IAR_SYSTEMS_ICC__)
    #define COMPILER_IAR
#elif defined(__GNUC__)
    #define COMPILER_GCC
#elif defined(__ARMCC_VERSION)
    #define COMPILER_ARMCC
#endif

//------------------------------------------------------------------------------
// 字符串操作
//------------------------------------------------------------------------------
#define MA_PASTER(x, y) x##y
#define MA_EVALUATOR(x, y) MA_PASTER(x, y)
#define MA_CONCAT(x, y) MA_EVALUATOR(x, y)

#define MA_TOSTRING_PASTER(x) #x
#define MA_TOSTRING_EVALUATOR(x) MA_TOSTRING_PASTER(x)
#define MA_TOSTRING(x) MA_TOSTRING_EVALUATOR(x)

//------------------------------------------------------------------------------
// 内存段定义
//------------------------------------------------------------------------------
#if defined(COMPILER_IAR)
    #define MA_SECTION(sec_name) @ sec_name  // IAR使用@符号
    #define MA_SECTION_STR(sec_name) @ MA_TOSTRING(sec_name)
#elif defined(COMPILER_GCC) || defined(COMPILER_ARMCC)
    #define MA_SECTION(sec_name) __attribute__((section(sec_name)))  // GCC/ARMCC使用attribute
    #define MA_SECTION_STR(sec_name) __attribute__((section(MA_TOSTRING(sec_name))))
#endif

//------------------------------------------------------------------------------
// 编译指定内存段
//------------------------------------------------------------------------------
// 代码放入IRAM
#define MA_IRAM     //MA_SECTION(".iram1")

// 数据放入DRAM
#define MA_DRAM     //MA_SECTION(".dram1")

// 代码放入TCM
#define MA_TCM_IRAM //MA_SECTION(".tcm.text")

// 数据放入TCM
#define MA_TCM_DRAM //MA_SECTION(".tcm.data")

// 外部RAM的bss变量
#define MA_EXT_RAM  //MA_SECTION(".ext_ram.bss")

//------------------------------------------------------------------------------
// 内存对齐
//------------------------------------------------------------------------------
#define MA_WORD_ALIGNED __attribute__((aligned(4)))
#define MA_PACKED       __attribute__((packed))

//------------------------------------------------------------------------------
// 函数内联
//------------------------------------------------------------------------------
#if defined(COMPILER_IAR) || defined(COMPILER_ARMCC)
    #define MA_FORCE_INLINE static __forceinline
#elif defined(COMPILER_GCC)
    #define MA_FORCE_INLINE_ATTR static __inline__ __attribute__((always_inline))
#endif

//------------------------------------------------------------------------------
// 常用定义
//------------------------------------------------------------------------------
#define MA_PUT_IN_SECTION(sec) @ MA_TOSTRING(sec)

#define MA_SECTION_SYM_START(sec_base) MA_CONCAT(._, MA_CONCAT(sec_base, _0))
#define MA_SECTION_SYM_CONTENT(sec_base) MA_CONCAT(._, MA_CONCAT(sec_base, _1))
#define MA_SECTION_SYM_END(sec_base) MA_CONCAT(._, MA_CONCAT(sec_base, _2))

#define MA_VAR_NAME_START(sec_base) MA_CONCAT(sec_base, _start)
#define MA_VAR_NAME_CONTENT(sec_base, cst_name) MA_CONCAT(sec_base, MA_CONCAT(_, cst_name))
#define MA_VAR_NAME_END(sec_base) MA_CONCAT(sec_base, _end)


/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
