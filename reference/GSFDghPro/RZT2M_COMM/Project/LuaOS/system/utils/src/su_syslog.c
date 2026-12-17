/*
 * Copyright (c) 1983, 1988, 1993
 *	The Regents of the University of California.  All rights reserved.
 *
 * Copyright (C) 2015 - 2017
 * IBEROXARXA SERVICIOS INTEGRALES, S.L. & CSS IBÉRICA, S.L.
 * 
 * Author: Jaume Olivé (jolive@iberoxarxa.com / jolive@whitecatboard.org)
 * 
 * All rights reserved.
 *   
 * Some changes are made for convert this utility more suitable for embedded
 * systems (memory size restrictions, usually in stack size)
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#include "common.h"

// #if defined(LIBC_SCCS) && !defined(lint)
// static char sccsid[] = "@(#)syslog.c	8.5 (Berkeley) 4/29/95";
// #endif /* LIBC_SCCS and not lint */

// #include <system/utils/types.h>
#include "su_syslog.h"
// #include <system/utils/mount.h>


#include <stdlib.h>
#include "su_errno.h"
//#include <fcntl.h>
//#include <paths.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
//#include <unistd.h>

#include <stdarg.h>

#include "su_safestd.h"

#include "file_utils.h"

#include "freertos_kernel/include/FreeRTOS.h"
#include "freertos_kernel/include/task.h"
#include "freertos_kernel/include/queue.h"
#include "freertos_kernel/include/semphr.h"
#include "freertos_kernel/include/stream_buffer.h"

extern int pthread_self();
extern int pthread_self_taskid();

#define getpid() pthread_self()
#define gettaskid() pthread_self_taskid()
#define NO_ENOUGH_SPACE_PRINT   "The function(syslog) does not have enough space to run!"

#define SINGLE_WRITE_FILE_LEN  200  // 每次写入文件的最大长度
#define FLUSH_LOG_FILE_TIME    500  // 待刷新标志置位后，当计数达到此值刷新文件数据，目前后台程序每执行一次睡眠1ms，所以约FLUSH_LOG_FILE_TIMEms刷新一次文件数据

#define SEQ_OFFSET       0              // 序号在文件头部的偏移量
#define HEX_PREFIX       "0x"          // 16进制前缀
#define PREFIX_LEN       2             // "0x"长度
#define SEQ_LEN          10              // 序号10字节字符串
#define MARKER_OFFSET    SEQ_LEN        // 标记在文件头部的偏移量
#define MARKER           " LOG_MARKER\n"   // 文件有效性标记
#define MARKER_LEN       12

static FILE *s_log_file = NULL; 
static int 	 s_logfile_en = false;		/* 是否启用日志文件写入 */
static int	 s_log_stat = 0;		/* status bits, set by open_log() */
static const char *s_log_tag = NULL;	/* string to tag the entry with */
static int	s_log_facility = LOG_USER;	/* default facility code */
static int	s_log_mask = 0b11111111;		/* mask of priorities to be logged */
extern char	*__progname;		/* Program name, from crt0. */
// static char s_buff[LOG_MAX_BUFF + 10];

static bool s_is_loga_act = true;  // 当前活跃文件标记
static unsigned int s_current_seq = 0;     // 当前文件序号

static StreamBufferHandle_t s_log_stream = NULL;
static int s_log_file_space = 0;  // 当前文件剩余空间

void vsyslog(int pri, register const char *fmt, va_list app);


// 读取文件大小
static int get_file_size(const char* filename)
{
    FILE* fp = fopen(filename, "rb");  // 只读模式打开
    if (fp == NULL) 
    {
        return -1;  // 文件不存在或无法打开
    }

    // 移动到文件末尾
    fseek(fp, 0, SEEK_END);

    // 获取当前位置（即文件大小）
    int size = ftell(fp);
    fclose(fp);
    
    return size;
}

// 写入文件头部（序号+标记）
static bool write_file_header(const char* filename, unsigned int seq)
{
    char seq_str[SEQ_LEN + 1] = {0};

    FILE* fp = fopen(filename, "wb");  // 写模式打开，清空文件内容
    if (fp == NULL)
    {
        return false;
    }

    // 写入序号
    snprintf(seq_str, SEQ_LEN + 1, "%s%08x", HEX_PREFIX, seq);
    fseek(fp, SEQ_OFFSET, SEEK_SET);
    if (fwrite(seq_str, 1, SEQ_LEN, fp) != SEQ_LEN)
    {
        fclose(fp);
        return false;
    }

    // 写入标记
    fseek(fp, MARKER_OFFSET, SEEK_SET);
    if (fwrite(MARKER, 1, MARKER_LEN, fp) != MARKER_LEN)
    {
        fclose(fp);
        return false;
    }

    fflush(fp);          // 刷新用户态缓存
    fclose(fp);
    return true;
}

// 读取文件头部序号
static unsigned int read_file_sequence(const char* filename) 
{
    char marker[MARKER_LEN + 1] = {0};
    char seq_str[SEQ_LEN + 1] = {0};
    
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        // 文件不存在则创建
        write_file_header(filename, 0);
        return 0;
    }

    // 验证标记
    fseek(fp, MARKER_OFFSET, SEEK_SET);  // 跳过序号区
    if (fread(marker, 1, MARKER_LEN, fp) != MARKER_LEN || 
        strncmp(marker, MARKER, MARKER_LEN) != 0) 
    {
        fclose(fp);
        // 标记错误清空文件
        write_file_header(filename, 0);
        return 0;
    }

    // 读取序号
    unsigned int seq = 0;
    fseek(fp, SEQ_OFFSET, SEEK_SET);
    if (fread(seq_str, 1, SEQ_LEN, fp) == SEQ_LEN) 
    {
        // 若无效字符串会转换成数值0
        seq = strtoul(seq_str + PREFIX_LEN, NULL, 16);
    }

    fclose(fp);
    return seq;
}

// 判断最后写入的文件
static bool determine_last_active_file(unsigned int *out_seq)
{
    unsigned int seq_a = read_file_sequence(CFG_LOG_A_FILE_PATH);
    unsigned int seq_b = read_file_sequence(CFG_LOG_B_FILE_PATH);

    if (seq_a > seq_b)
    {
        *out_seq = seq_a;
        return true;  // A是最后写入的文件
    } 
    else if (seq_b > seq_a)
    {
        *out_seq = seq_b;
        return false; // B是最后写入的文件
    } 
    else 
    {
        *out_seq = seq_a;
        return true;  // 序号相同默认选A
    }
}

// 切换日志文件
static bool switch_log_file()
{
    // 关闭当前文件
    if (s_log_file != NULL)
    {
        // fflush(s_log_file);
        fclose(s_log_file);
        s_log_file = NULL;
    }

    // 切换到新文件，序号+1
    s_current_seq++;
    s_is_loga_act = !s_is_loga_act;
    const char* new_file = s_is_loga_act ? CFG_LOG_A_FILE_PATH : CFG_LOG_B_FILE_PATH;

    // 写入新文件头部
    if (!write_file_header(new_file, s_current_seq))
    {
        return false;
    }

    // 打开新文件
    s_log_file = fopen(new_file, "ab");

    // 提前计算出当前剩余空间，避免调用fseek强制触发刷新函数
    fseek(s_log_file, 0, SEEK_END);
    s_log_file_space = LOG_FILE_MAX_SIZE - ftell(s_log_file);

    return (s_log_file != NULL);
}

//// 检查是否需要切换文件
//static bool check_and_switch_if_needed()
//{
//    if (s_log_file == NULL) 
//    {
//        return false;
//    }
//    
//    fseek(s_log_file, 0, SEEK_END);
//    if (ftell(s_log_file) >= LOG_FILE_MAX_SIZE)
//    {
//        return switch_log_file();
//    }
//
//    return true;
//}
	
// 初始化日志系统
static bool log_init()
{
    // // 确保日志目录已创建
    // f_mkdir(CFG_LOG_FILES_DIR);

    // 确定最后写入的文件和序号
    unsigned int last_seq;
    s_is_loga_act = determine_last_active_file(&last_seq);
    const char* last_file = s_is_loga_act ? CFG_LOG_A_FILE_PATH : CFG_LOG_B_FILE_PATH;

    // 读取文件大小
    int file_size = get_file_size(last_file);

    s_current_seq = last_seq;
    if (file_size < LOG_FILE_MAX_SIZE)
    {
        // 继续使用当前文件
        s_log_file = fopen(last_file, "ab");
        // 提前计算出当前剩余空间，避免调用fseek强制触发刷新函数
        fseek(s_log_file, 0, SEEK_END);
        s_log_file_space = LOG_FILE_MAX_SIZE - ftell(s_log_file);
    } 
    else 
    {
        switch_log_file();
    }

    if (!s_log_file) 
    {
        return false;
    }

    // 创建日志流缓冲区
    s_log_stream = xStreamBufferCreate(LOG_STREAM_MAX_LEN, 1);

    return true;
}


static void vsyslog(int pri, const char *fmt, va_list ap)
{
	int cnt;
	char *p;
	// char *tbuf = s_buff;
    int size = LOG_MAX_BUFF;
//    int file_size;

	if (!fmt) return;

	/* Check for invalid bits. */
	if (pri & ~(LOG_PRIMASK|LOG_FACMASK)) 
    {
        pri &= LOG_PRIMASK|LOG_FACMASK;
	}

	/* Check priority against sets_log_mask values. */
	if (!(LOG_MASK(LOG_PRI(pri)) & s_log_mask))
    {
        return;
    }
	
    char *tbuf = malloc(LOG_MAX_BUFF + 10);
    if (tbuf == NULL)
    {
        if (s_log_stat & LOG_CONS)
        {
            fwrite(NO_ENOUGH_SPACE_PRINT, sizeof(NO_ENOUGH_SPACE_PRINT), 1, stdout);   
            fflush(stdout);     
        } 
        if (s_log_stat & LOG_PERROR)
        {
            fwrite(NO_ENOUGH_SPACE_PRINT, sizeof(NO_ENOUGH_SPACE_PRINT), 1, stderr);   
            fflush(stderr);
        }
        return;
    }

	/* Set default facility if none specified. */
	if ((pri & LOG_FACMASK) == 0)
    {
        pri |= s_log_facility;
    }
        
	p = tbuf + snprintf(tbuf, size, "{%d}", pri);
	if ((size = LOG_MAX_BUFF - (p - tbuf)) < 0) 
    {
        size = 0;
    }       
	if (s_log_stat & LOG_PID) 
    {
        p += snprintf(p, size, "[%d]", getpid());
        if ((size = LOG_MAX_BUFF - (p - tbuf)) < 0)
        {
            size = 0;
        }
    }  
    // lua task id
    int task_id = gettaskid();
    if (task_id >= 0)
    {
        p += snprintf(p, size, "<task%d>", task_id);
        if ((size = LOG_MAX_BUFF - (p - tbuf)) < 0)
        {
            size = 0;
        }
    }
	p += vsnprintf(p, size, fmt, ap);
    if ((size = LOG_MAX_BUFF - (p - tbuf)) < 0)
    {
        size = 0;
    }

    p = strchr(tbuf, '}') + 1;
    cnt = strlen(tbuf);
	if (s_log_stat & LOG_CONS) 
    {
        fwrite(p, cnt - (p - tbuf), 1, stdout);
        fflush(stdout);         
	}
    if (s_log_stat & LOG_PERROR)
    {
        fwrite(p, cnt - (p - tbuf), 1, stderr);
        fflush(stderr);
    }

    if (s_logfile_en && s_log_stream != NULL) 
    { 
        // // 立即写入数据比较耗时，一次写入约75ms
        // fwrite(tbuf, cnt, 1, s_log_file);
        // fflush(s_log_file);
        // s_connected = check_and_switch_if_needed();  

        taskENTER_CRITICAL();
        // 若日志数据空间不足，读出部分数据丢弃腾出空间以存放最新日志数据
        int space = xStreamBufferSpacesAvailable(s_log_stream);
        if (space < cnt)
        {
            char *dat_temp = malloc(cnt);
            xStreamBufferReceive(s_log_stream, dat_temp, space, 0);
            free(dat_temp);
        }
        xStreamBufferSend(s_log_stream, tbuf, cnt, 0);
        taskEXIT_CRITICAL();
    }

    free(tbuf);
}

/*
 * syslog, vsyslog --
 *	print message on log file; output is intended for syslogd(8).
 */
void syslog(int pri, const char *fmt, ...)
{
	va_list ap;

	if (!fmt) return;

	va_start(ap, fmt);
	vsyslog(pri, fmt, ap);
	va_end(ap);
}

// 刷新日志数据，由于syslog直接写入文件影响lua任务线程的执行效率，因此将日志数据写入流缓冲区，由后台线程刷新到文件中
// 这可能使得日志数据会丢失，由于其他线程优先级高于后台线程，缓存区的日志数据得不到及时保存到日志文件，缓存区可用空间最终会被耗尽
void flush_log()
{
    int read_len;
    char dat_temp[SINGLE_WRITE_FILE_LEN];
    static bool flush_flag = false; // 待刷新文件标志
    static int flush_count = 0; // 待刷新标志置为后，当计数值达到FLUSH_LOG_FILE_TIME次刷新文件数据，以解决频繁刷新文件导致存储器损坏


    // if (s_logfile_en && s_log_file != NULL && s_log_stream != NULL && xStreamBufferBytesAvailable(s_log_stream) > 0)
    if (s_log_file != NULL && s_log_stream != NULL && xStreamBufferBytesAvailable(s_log_stream) > 0) // 只要日志流缓冲区有数据则写入日志文件
    {
        do 
        {
            read_len = xStreamBufferReceive(s_log_stream, dat_temp, SINGLE_WRITE_FILE_LEN, 0);
            if (read_len == 0)
            {
                return ;
            }

            if (s_log_file_space >= read_len)
            {
                fwrite(dat_temp, read_len, 1, s_log_file);
                s_log_file_space -= read_len;
            }
            else
            {
                int pre_write_len = s_log_file_space;
                fwrite(dat_temp, pre_write_len, 1, s_log_file);

                // 切换日志文件后，写入剩余数据
                switch_log_file();

                fwrite(dat_temp + pre_write_len, read_len - pre_write_len, 1, s_log_file);
                s_log_file_space -= read_len - pre_write_len;
            }
        } while (read_len == SINGLE_WRITE_FILE_LEN);

        if (flush_flag == false)
        {
            flush_flag = true;
            flush_count = 0;
        }
    }

    if (flush_flag == true)
    {
        flush_count++;
        if (flush_count >= FLUSH_LOG_FILE_TIME)
        {
            fflush(s_log_file);
            flush_flag = false;
        }
    }

}


void open_log(const char *ident, int log_stat, int logfac)
{
    s_logfile_en = false;

    if (ident != NULL)
    {
        s_log_tag = ident;
        (void)s_log_tag; // 消除警告
    }
    
    s_log_stat = log_stat; 
    if (logfac != 0 && (logfac & ~LOG_FACMASK) == 0)
    {
        s_log_facility = logfac;
    }
    
    // 初始化日志系统，打开日志文件与日志流缓冲区
    log_init();

    syslog(LOG_INFO, "The system has started.\n");
}

// 设置是否启用日志文件写入
void set_log_en(bool en)
{
    if (s_logfile_en != en)
    {    
        s_logfile_en = en;
        syslog(LOG_INFO, "The log file writing is %s.\n", en ? "enabled" : "disabled");
    }
}

bool get_log_en()
{
    return s_logfile_en;
}


// void open_log(const char *ident, int log_stat, int logfac)
// {
//     // 打开两个日志文件syslog_a.log与syslog_b.log读取序列号
//     // 若两个文件都找不到合法的序列号，则选择syslog_a.log为当前日志文件，并写入序号0
//     // 若其中一个文件没有找到合法序列号，则判断合法序列号的文件的大小，未超出LOG_FILE_MAX_SIZE则作为当前日志文件，超出则选择另一个文件，并重新填写序列号与日志，序列号是在之前基础上加1
//     // 若两个文件都找到序列号，则比较序列号的大小，若大序号的文件大小未超出LOG_FILE_MAX_SIZE，则选择大的序号，否则选择小序号文件重新填写序列号与日志

//     if (ident != NULL)
//     {
//         s_log_tag = ident;
//         (void)s_log_tag; // 消除警告
//     }
    
//     s_log_stat = log_stat; 
//     if (logfac != 0 && (logfac & ~LOG_FACMASK) == 0)
//     {
//         s_log_facility = logfac;
//     }

//     if (s_connected) 
//     {
//         fclose(s_log_file);
//     }
    
//     s_log_file = fopen(LOG_FILE_PATH, "a+");
    
//     s_connected = (s_log_file != NULL);	
//     if (s_connected) 
//     {
//         fflush(s_log_file);
//     }
// }

// void closelog() 
// {
//     if (s_connected) 
//     {
//         fclose(s_log_file);
//     }
    
//     s_connected = 0;
// }


/* sets_log_mask -- set the log mask level */
int set_log_mask(int pmask) 
{
    int omask;

    omask = s_log_mask;
    if (pmask != 0)
        s_log_mask = pmask;
    
    return (omask);
}

int get_log_mask()
{
	return s_log_mask;
}

int get_log_stat()
{
	return s_log_stat;
}
