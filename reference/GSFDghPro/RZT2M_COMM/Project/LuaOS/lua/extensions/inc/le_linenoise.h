#ifndef __LE_LINENOISE_H__
#define __LE_LINENOISE_H__

#ifdef __cplusplus
extern "C" {
#endif

int linenoise(char *buf, const char *prompt);
void linenoiseClearScreen(void);
void linenoiseSetMultiLine(int ml);
void linenoisePrintKeyCodes(void);

#ifdef __cplusplus
}
#endif

#endif /* __LINENOISE_H */
