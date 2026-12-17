#ifndef __FILE_UTILS_H__
#define __FILE_UTILS_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "file_retarget.h"

FRESULT fs_create_dir_recursive(const char *path);
FRESULT fs_delete_dir_recursive(const char* path);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
