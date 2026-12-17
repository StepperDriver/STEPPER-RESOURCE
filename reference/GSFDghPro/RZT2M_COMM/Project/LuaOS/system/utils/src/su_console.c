//#include "sdkconfig.h"

//#if CONFIG_LUA_RTOS_USE_CONSOLE

#include <stdio.h>
#include <stdlib.h>

#include "su_console.h"
//#include <drivers/uart.h>

#include "su_safestd.h"

void console_put(const char *c)
{
    while (*c)
    {
//        uart_write(CONSOLE_UART, *c++);
        fwrite(c,1,1,stdout);
        c++;
    }
}

void console_clear()
{
	console_put("\033[2J\033[1;1H");
}

void console_hide_cursor()
{
    safestd_printf("\033[25h");
}

void console_show_cursor()
{
    safestd_printf("\033[25l");
}

void console_size(int *rows, int *cols)
{
    char buf[6];
    char *cbuf;
    char c = 0;

    // Save cursor position
    console_put("\033[s");

    // Set cursor out of the screen
    console_put("\033[999;999H");

    // Get cursor position
    console_put("\033[6n");

    // Return to saved cursor position
    console_put("\033[u");

    // Skip scape sequence
//    while (uart_read(CONSOLE_UART, &c, 100) && (c != '\033'))
//  {
//	}
    do {
        fread(&c, 1, 1, stdin);
    } while ( c != '\033');

//    while (uart_read(CONSOLE_UART, &c, 100) && (c != '['))
//  {
//	}
    do {
        fread(&c, 1, 1, stdin);
    } while ( c != '[');

    // Read rows
    c = '\0';
    cbuf = buf;
//    while (uart_read(CONSOLE_UART, &c, 100) && (c != ';'))
//  {
//	    *cbuf++ = c;
//	}
    while (fread(&c, 1, 1, stdin) != 1)
    {
    }
    while (c != ';')
    {
		*cbuf++ = c;
        while (fread(&c, 1, 1, stdin) != 1)
        {
        }
	}
    
    *cbuf = '\0';

    if (*buf != '\0')
    {
        *rows = atoi(buf);
    }

    // Read cols
    c = '\0';
    cbuf = buf;
//    while (uart_read(CONSOLE_UART, &c, 100) && (c != 'R'))
//  {
//		*cbuf++ = c;
//	}
    while (fread(&c, 1, 1, stdin) != 1)
    {
    }
    while (c != 'R')
    {
		*cbuf++ = c;
        while (fread(&c, 1, 1, stdin) != 1)
        {
        }
	}
    
    *cbuf = '\0';

    if (*buf != '\0')
    {
        *cols = atoi(buf);
    }
}

void console_gotoxy(int col, int line)
{
    safestd_printf("\033[%d;%dH", line + 1, col + 1);
}

void console_statusline(const char *text1, const char *text2)
{
    int rows = 0;
    int cols = 0;

    console_size(&rows, &cols);

    console_gotoxy(0, rows);
    safestd_printf("\033[1m\033[7m%s%s\033[K\033[0m", text1, text2);
}

void console_clearstatusline()
{
    int rows = 0;
    int cols = 0;

    console_size(&rows, &cols);

    console_gotoxy(0, rows);
    safestd_printf("\033[K\033[0m");
}

void console_erase_eol()
{
    console_put("\033[K");
}

void console_erase_sol()
{
    console_put("\033[1K");
}

void console_erase_l()
{
    console_put("\033[2K");
}

//#endif
