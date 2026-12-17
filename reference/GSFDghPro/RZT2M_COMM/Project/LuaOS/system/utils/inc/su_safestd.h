#ifndef __SU_SAFESTD_H__
#define __SU_SAFESTD_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

/*********************
 *      DEFINES
 *********************/
#define SAFESTD_MEM_RECORD 1

/**********************
 *      TYPEDEFS
 **********************/
#if SAFESTD_MEM_RECORD
typedef struct memory_block 
{
    void* address;
    size_t size;
    const char* file;
    int line;
    struct memory_block* next;
} memory_block_t;
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
void safestd_init();
int safestd_add_specfd(FILE *stream);
int safestd_remove_specfd(FILE *stream);
size_t safestd_fread(void *ptr, size_t size, size_t nmemb, FILE *stream);
size_t safestd_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream);
size_t safestd_fflush(FILE *stream);
int safestd_vfprintf(FILE *stream, const char *format, va_list arg);
int safestd_fprintf(FILE *stream, const char *format, ...);
int safestd_vprintf(const char *format, va_list arg);
int safestd_printf(const char *format, ...);
int safestd_fputc(int c, FILE *stream);
int safestd_fputs(const char *str, FILE *stream);
int safestd_putc(int c, FILE *stream);
int safestd_puts(const char *str);

#if SAFESTD_MEM_RECORD
void* safestd_malloc_r(size_t size, const char* file, int line);
void safestd_free_r(void *ptr);
void *safestd_calloc_r(size_t nitems, size_t size, const char* file, int line);
void *safestd_realloc_r(void *ptr, size_t size, const char* file, int line);
#else
void *safestd_malloc(size_t size);
void safestd_free(void *ptr);
void *safestd_calloc(size_t nitems, size_t size);
void *safestd_realloc(void *ptr, size_t size);
#endif
char *safestd_strdup(const char *str);
char *safestd_strndup(const char *str, size_t len);

// #define safestd_fwrite fwrite
// #define safestd_fprintf fprintf
// #define safestd_vprintf vprintf
// #define safestd_printf printf
// #define safestd_fputc fputc
// #define safestd_fputs fputs
// #define safestd_putc putc
// #define safestd_puts puts

// #define safestd_malloc  malloc
// #define safestd_free    free
// #define safestd_calloc  calloc
// #define safestd_realloc realloc

void test_io_low(int32_t io_idx);
void test_io_high(int32_t io_idx);
void test_io_toggle(int32_t io_idx);

#define TEST_IO_ENABLE 1

#if TEST_IO_ENABLE
#define TEST_IO_LOW(io_idx) test_io_low(io_idx)
#define TEST_IO_HIGH(io_idx) test_io_high(io_idx)
#define TEST_IO_TOGGLE(io_idx) test_io_toggle(io_idx)
#else
#define TEST_IO_LOW(io_idx)
#define TEST_IO_HIGH(io_idx)
#define TEST_IO_TOGGLE(io_idx)
#endif

/**********************
 *      MACROS
 **********************/
#if SAFESTD_MEM_RECORD
#undef malloc
#define malloc(s) safestd_malloc_r(s, __FILE__, __LINE__)
#undef free
#define free(p) safestd_free_r(p)
#undef calloc
#define calloc(n, s) safestd_calloc_r(n, s, __FILE__, __LINE__)
#undef realloc
#define realloc(p, s) safestd_realloc_r(p, s, __FILE__, __LINE__)
#else
#undef malloc
#define malloc safestd_malloc
#undef free
#define free safestd_free
#undef calloc
#define calloc safestd_calloc
#undef realloc
#define realloc safestd_realloc
#endif


#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /* !__SU_SAFESTD_H__ */
