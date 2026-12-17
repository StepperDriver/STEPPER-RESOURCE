/*********************
 *      INCLUDES
 *********************/

#include "su_safestd.h"
#include "su_mutex.h"
#include "su_list.h"
#include "stdlib.h"

void *pvPortRealloc(void *pvSrc, size_t xNewSize);

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
static bool s_is_init = false;
static struct list s_specfd_list;
static struct mtx s_mtx_stdout;
static struct mtx s_mtx_stderr;
static struct mtx s_mtx_stdin;
static struct mtx s_mtx_specfd;

#if SAFESTD_MEM_RECORD
bool s_record_en = false; // 方便在debug调试使用，在需要监测时使能
memory_block_t *s_record_blocks = NULL;
static struct mtx s_mtx_mem;
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/
// ///////////////////test//////////////////////
// typedef struct {
//     unsigned int addr;
//     unsigned int size;
//     unsigned int malloc_index;
//     unsigned int free_index;
// } mem_log_t;
// #define LOG_MAX_LEN 4000
// mem_log_t g_mem_log[LOG_MAX_LEN] = {0};
// static unsigned int mem_index = 0;
// /////////////////////////////////////////////

// void mem_malloc_log(void *addr, unsigned int size)
// {
//     static int malloc_index = 0;
//     if (mem_index < LOG_MAX_LEN)
//     {
//         g_mem_log[mem_index].addr = (unsigned int)addr;
//         int rsize = *((int *)addr - 1) & 0x0FFFFFFF;
//         if (rsize < size)
//         {
//             rsize = 0xFFFFFFFF;
//         }
//         g_mem_log[mem_index].size = rsize;
//         g_mem_log[mem_index].malloc_index = malloc_index;
//         mem_index++;
//         malloc_index++;
//     }
// }

// void mem_free_log(void *addr, unsigned int size)
// {    
//     static int free_index = 0;
//     int i = 0;
//     for (i = mem_index; i >= 0; i--)
//     {
//         unsigned int iaddr = (unsigned int)addr;
//         if (g_mem_log[i].addr == iaddr && g_mem_log[i].size == size)
//         {
//             g_mem_log[i].size = (size | 0x80000000);
//             g_mem_log[i].free_index = free_index;
//             free_index++;
//             return ;
//         }
//     }
//     if (mem_index < LOG_MAX_LEN)
//     {
//         g_mem_log[mem_index].addr = (unsigned int)addr;
//         g_mem_log[mem_index].size = (size | 0xC0000000);
//         mem_index++;
//     }
//     else
//     {
//         g_mem_log[LOG_MAX_LEN - 1].addr = (unsigned int)addr;
//         g_mem_log[LOG_MAX_LEN - 1].size = (size | 0xC0000000);
//     }
// }

/**********************
 *  STATIC FUNCTIONS
 **********************/
static void stream_lock(FILE *stream)
{ 
    FILE *fp = NULL;
    int index;
    
    if (s_is_init != true)
    {
        return ;
    }

    if (stream == stdout)
    { 
        mtx_lock(&s_mtx_stdout);
    }
    else if (stream == stderr)
    {
        mtx_lock(&s_mtx_stderr);
    }
    else if (stream == stdin)
    {
        mtx_lock(&s_mtx_stdin);
    }
    else
    {
        index = list_first(&s_specfd_list);
        while (index >= 0) 
        {
            list_get(&s_specfd_list, index, (void **)&fp);
            if (fp == stream) 
            {
                mtx_lock(&s_mtx_specfd);
                return ;
            }
            
            index = list_next(&s_specfd_list, index);
        }
    }
}

static void stream_unlock(FILE *stream)
{ 
    FILE *fp = NULL;
    int index;
    
    if (s_is_init != true)
    {
        return ;
    }

    if (stream == stdout)
    { 
        mtx_unlock(&s_mtx_stdout);
    }
    else if (stream == stderr)
    {
        mtx_unlock(&s_mtx_stderr);
    }
    else if (stream == stdin)
    {
        mtx_unlock(&s_mtx_stdin);
    }
    else
    {
        index = list_first(&s_specfd_list);
        while (index >= 0) 
        {
            list_get(&s_specfd_list, index, (void **)&fp);
            if (fp == stream) 
            {
                mtx_unlock(&s_mtx_specfd);
                return ;
            }
            
            index = list_next(&s_specfd_list, index);
        }
    }
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
void safestd_init()
{
    list_init(&s_specfd_list, 1);
    mtx_init(&s_mtx_stdout, NULL, MUTEX_TYPE_BINARY, 0);
    mtx_init(&s_mtx_stderr, NULL, MUTEX_TYPE_BINARY, 0);
    mtx_init(&s_mtx_stdin, NULL, MUTEX_TYPE_BINARY, 0);
    mtx_init(&s_mtx_specfd, NULL, MUTEX_TYPE_BINARY, 0);
    
#if SAFESTD_MEM_RECORD
    mtx_init(&s_mtx_mem, NULL, MUTEX_TYPE_BINARY, 0);
#endif

    s_is_init = true;
}

int safestd_add_specfd(FILE *stream)
{
    int index;
    
    if (stream == NULL)
    {
        return -1;
    }

    return list_add(&s_specfd_list, stream, &index);
}

int safestd_remove_specfd(FILE *stream)
{
    FILE *fp;
    int index = list_first(&s_specfd_list);

    while (index >= 0) 
    {
        list_get(&s_specfd_list, index, (void **)&fp);
        if (fp == stream) 
        {
            return list_remove(&s_specfd_list, index, 0);
        }
        
        index = list_next(&s_specfd_list, index);
    }

    return 0;
}

size_t safestd_fread(void *ptr, size_t size, size_t nmemb, FILE *stream)
{
    size_t rtn_val;

    stream_lock(stream);
    fflush(stream);
    rtn_val = fread(ptr, size, nmemb, stream);
    stream_unlock(stream);

    return rtn_val;
}

size_t safestd_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream)
{
    size_t rtn_val;

    stream_lock(stream);
    rtn_val = fwrite(ptr, size, nmemb, stream);
    stream_unlock(stream);

    return rtn_val;
}

size_t safestd_fflush(FILE *stream)
{
    size_t rtn_val;

    stream_lock(stream);
    rtn_val = fflush(stream);
    stream_unlock(stream);

    return rtn_val;
}

int safestd_vfprintf(FILE *stream, const char *format, va_list arg)
{
    int rtn_val;

    stream_lock(stream);
    rtn_val = vfprintf(stream, format, arg);
    stream_unlock(stream);

    return rtn_val;
}

int safestd_fprintf(FILE *stream, const char *format, ...)
{
    size_t rtn_val;
    va_list ap;

	if (!format)
    {
        return -1;
    } 

	va_start(ap, format);
    rtn_val = safestd_vfprintf(stream, format, ap);
	va_end(ap);

    return rtn_val;
}

int safestd_vprintf(const char *format, va_list arg)
{
    return safestd_vfprintf(stdout, format, arg);
}

int safestd_printf(const char *format, ...)
{
    size_t rtn_val;
    va_list ap;

	if (!format)
    {
        return -1;
    } 

	va_start(ap, format);
    rtn_val = safestd_vprintf(format, ap);
	va_end(ap);

    return rtn_val;
}

int safestd_fputc(int c, FILE *stream)
{
    int rtn_val;

    stream_lock(stream);
    rtn_val = fputc(c, stream);
    stream_unlock(stream);

    return rtn_val;
}

int safestd_fputs(const char *str, FILE *stream)
{
    int rtn_val;

    stream_lock(stream);
    rtn_val = fputs(str, stream);
    stream_unlock(stream);

    return rtn_val;
}

int safestd_putc(int c, FILE *stream)
{
    int rtn_val;

    stream_lock(stream);
    rtn_val = putc(c, stream);
    stream_unlock(stream);

    return rtn_val;
}

int safestd_puts(const char *str)
{
    return safestd_fputs(str, stdout);
}

#if SAFESTD_MEM_RECORD

void* safestd_malloc_r(size_t size, const char* file, int line)
{
    void* ptr = pvPortMalloc(size);
    if (ptr != NULL && s_record_en)
    {
        mtx_lock(&s_mtx_mem);
        // 记录分配信息
        memory_block_t *block = (memory_block_t *)pvPortMalloc(sizeof(memory_block_t));
        block->address = ptr;
        block->size = size;
        block->file = file;
        block->line = line;
        block->next = s_record_blocks;
        s_record_blocks = block;
        mtx_unlock(&s_mtx_mem);
    }

    return ptr;
}

void safestd_free_r(void *ptr)
{
    memory_block_t* current = NULL;
    memory_block_t* previous = NULL;

    if (ptr == NULL) 
    {
        return ;
    }
    
    if (s_record_en)
    {
        mtx_lock(&s_mtx_mem);
        current = s_record_blocks;
        while (current) 
        {
            if (current->address == ptr) 
            {
                if (previous) 
                {
                    previous->next = current->next;
                } 
                else 
                {
                    s_record_blocks = current->next;
                }
                vPortFree(current);
                break;
            }
            previous = current;
            current = current->next;
        }
        mtx_unlock(&s_mtx_mem);
    }

    vPortFree(ptr);

    return ;
}

void *safestd_calloc_r(size_t nitems, size_t size, const char* file, int line)
{
    size_t total_size = nitems * size;
    void* ptr = pvPortMalloc(total_size);
    if (ptr != NULL) 
    {
        if (s_record_en)
        {
            mtx_lock(&s_mtx_mem);
            // 记录分配信息
            memory_block_t *block = (memory_block_t *)pvPortMalloc(sizeof(memory_block_t));
            block->address = ptr;
            block->size = total_size;
            block->file = file;
            block->line = line;
            block->next = s_record_blocks;
            s_record_blocks = block;
            mtx_unlock(&s_mtx_mem);
        }
        
        memset(ptr, 0, total_size);
    }

    return ptr;
}

void *safestd_realloc_r(void *ptr, size_t size, const char* file, int line)
{
    memory_block_t* current = NULL;
    memory_block_t* previous = NULL;

    void* new_ptr = pvPortRealloc(ptr, size);
    if (new_ptr != NULL && s_record_en)
    {
        mtx_lock(&s_mtx_mem);
        if (ptr != NULL)
        {
            current = s_record_blocks;
            while (current) 
            {
                if (current->address == ptr) 
                {
                    if (previous) 
                    {
                        previous->next = current->next;
                    } 
                    else 
                    {
                        s_record_blocks = current->next;
                    }
                    vPortFree(current);
                    break;
                }
                previous = current;
                current = current->next;
            }
        }

        // 记录分配信息
        memory_block_t *block = (memory_block_t *)pvPortMalloc(sizeof(memory_block_t));
        block->address = new_ptr;
        block->size = size;
        block->file = file;
        block->line = line;
        block->next = s_record_blocks;
        s_record_blocks = block;
        mtx_unlock(&s_mtx_mem);
    }

    return new_ptr;
}
#else
void *safestd_malloc(size_t size)
{
    return pvPortMalloc(size);
}

void safestd_free(void *ptr)
{
    vPortFree(ptr);
}

void *safestd_calloc(size_t nitems, size_t size)
{
    void *mem = NULL;
    size_t total_size = nitems * size;

    mem = pvPortMalloc(total_size);
    if (mem != NULL)
    {
        memset(mem, 0, total_size);
    }

    return mem;
}

void *safestd_realloc(void *ptr, size_t size)
{    
    return pvPortRealloc(ptr, size);
}
#endif

char *safestd_strdup(const char *str)
{
    char *new_str;

    if (str == NULL)
    {
        return NULL;
    }

    new_str = pvPortMalloc(strlen(str) + 1);
    if (new_str) 
    {
        strcpy(new_str, str);
    }

    return new_str;
} 

char *safestd_strndup(const char *str, size_t len)
{
    const char *p;
    char *new_str;

    if (str == NULL)
    {
        return NULL;
    }

    p = str;
    while (len > 0 && *p != '\0') 
    {
        p++;
        len--;
    }
    len = (p - str);
    new_str = pvPortMalloc(len + 1);
    if (new_str) 
    {
        strncpy(new_str, str, len);
        new_str[len] = 0;
    }

    return new_str;
} 
