/*
 * Copyright (c) 2021-2024 HPMicro
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ICCRISCV__
#include <sys/stat.h>
#endif
#include "hpm_debug_console.h"
#include "hal_device.h"
#include "hal_usb.h"
#include "misc_assert.h"
#include "misc_config.h"
#include "misc_export.h"
#include "board.h"

static hal_device_t *p_console_usb = NULL;
#define DEBUG_MAX_RETRY (100)

//MISC_DEFINE_THIS_MODULE("DEBUG_CONSOLE")

int16_t app_console_init(void)
{
	
	p_console_usb = hal_device_find(DEV_NAME_USB);

	return SERVO_OK;

}
MISC_INIT_APP_EXPORT(app_console_init);


#ifdef __SEGGER_RTL_VERSION
#include <stdio.h>
#include "__SEGGER_RTL_Int.h"
static int _stdin_ungot  = EOF;
struct __SEGGER_RTL_FILE_impl { /* NOTE: Provides implementation for FILE */
    int stub; /* only needed so impl has size != 0. */
};

static FILE __SEGGER_RTL_stdin_file  = { 0 };  /* stdin reads from UART */
static FILE __SEGGER_RTL_stdout_file = { 0 };  /* stdout writes to UART */
static FILE __SEGGER_RTL_stderr_file = { 0 };  /* stderr writes to UART */

FILE *stdin  = &__SEGGER_RTL_stdin_file;  /* NOTE: Provide implementation of stdin for RTL. */
FILE *stdout = &__SEGGER_RTL_stdout_file; /* NOTE: Provide implementation of stdout for RTL. */
FILE *stderr = &__SEGGER_RTL_stderr_file; /* NOTE: Provide implementation of stderr for RTL. */



int __SEGGER_RTL_X_file_write(__SEGGER_RTL_FILE *file, const char *data, unsigned int size)
{

    (void)file;
	uint8_t retry = 0;
	if(p_console_usb != NULL)
	{
		while (retry < DEBUG_MAX_RETRY) 
		{
			if(hal_usb_write_frame(p_console_usb,(uint8_t*)data,size,HAL_USB_BUF_TYPE_DEBUG) == SERVO_OK)
			{
				break;
			}
			else 
			{
				retry++;
			}
		}
		retry = 0;
		//hal_usb_write_frame(p_console_usb,(uint8_t*)data,size,HAL_USB_BUF_TYPE_DEBUG);
		while (hal_usb_get_write_status(p_console_usb)) 
		{
			board_delay_us(1);
			retry++;
			if(retry > DEBUG_MAX_RETRY)
			{
				break;
			}
		}
	}


    return size;

}

int __SEGGER_RTL_X_file_read(__SEGGER_RTL_FILE *file, char *s, unsigned int size)
{
    (void)file;
	(void)size;
    uint32_t len;
	uint8_t *data;
    //while (status_success != uart_receive_byte(g_console_uart, (uint8_t *)s)) {
    //}
	if(p_console_usb != NULL)
	{
		while (!hal_usb_data_is_ready(p_console_usb)) 
		{
		
		}
		hal_usb_read_data_ptr(p_console_usb, &data, &len);
	    memcpy(s, data,len);
	}
	return len;
}

int __SEGGER_RTL_X_file_stat(__SEGGER_RTL_FILE *stream)
{
    (void) stream;
    return 0;
}

int __SEGGER_RTL_X_file_bufsize(__SEGGER_RTL_FILE *stream)
{
    (void) stream;
    return 1;
}

int __SEGGER_RTL_X_file_unget(__SEGGER_RTL_FILE *stream, int c)
{
    if (stream == stdin) {
        if (c != EOF && _stdin_ungot == EOF) {
            _stdin_ungot = c;
        } else {
            c = EOF;
        }
    } else {
        c = EOF;
    }
    return c;
}

int  __SEGGER_RTL_X_file_flush(__SEGGER_RTL_FILE *__stream)
{
    (void) __stream;
    return 1;
}

#endif

int _write(int file, char *data, int size)
{
    //int count;
    (void)file;
	if(p_console_usb != NULL)
	{
		hal_usb_write_data(p_console_usb,(uint8_t*)data,size);
		while (hal_usb_get_write_status(p_console_usb)) 
		{
			;
		}
	}

    return size;
}

int _read(int file, char *s, int size)
{
    (void)file;
	(void)size;
    uint32_t len;
	uint8_t *data;
	if(p_console_usb != NULL)
	{
		while (!hal_usb_data_is_ready(p_console_usb)) 
		{
		
		}
		hal_usb_read_data_ptr(p_console_usb, &data, &len);
	    memcpy(s, data,len);
	}
	return len;
}

#ifndef __ICCRISCV__
int _fstat(int file, struct stat *s)
{
    (void) file;
    s->st_mode = S_IFCHR;
    return 0;
}
#else

#ifndef _DLIB_FILE_DESCRIPTOR
#define _DLIB_FILE_DESCRIPTOR 0
#endif

int __write(int file, char *data, int size)
{
    return _write(file, data, size);
}

int __read(int file, char *s, int size)
{
    return _read(file, s, size);
}
#endif
