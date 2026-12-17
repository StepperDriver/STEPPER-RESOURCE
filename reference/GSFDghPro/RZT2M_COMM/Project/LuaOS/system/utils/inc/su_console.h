#ifndef __SU_CONSOLE_H__
#define	__SU_CONSOLE_H__

void console_clear();
void console_size(int *rows, int *cols);
void console_gotoxy(int col, int line);
void console_statusline(const char *text1, const char *text2);
void console_clearstatusline();
void console_erase_eol();
void console_erase_sol();
void console_erase_l();
void console_hide_cursor();
void console_show_cursor();

#endif /* !__SU_CONSOLE_H__ */

