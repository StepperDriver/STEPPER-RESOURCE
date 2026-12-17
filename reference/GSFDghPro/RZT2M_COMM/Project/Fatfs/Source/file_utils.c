#include "file_utils.h"
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

// 递归创建目录
FRESULT fs_create_dir_recursive(const char *path)
{
    FRESULT res = FR_OK;
    char temp_path[256];
    char *p = NULL;
    size_t len = 0;
    
    // 检查路径是否为空
    if (path == NULL) 
    {
        return FR_INVALID_PARAMETER;
    }
    if (*path == '\0')
    {
        return FR_OK;
    }
    
    // 复制路径到临时缓冲区
    strncpy(temp_path, path, sizeof(temp_path) - 1);
    temp_path[sizeof(temp_path) - 1] = '\0';
    len = strlen(temp_path);
    
    // 处理结尾的斜杠
    if (len > 0 && temp_path[len - 1] == '/') 
    {
        temp_path[len-1] = '\0';
    }
    
    // 跳过第一个'/'
    p = strchr(temp_path, '/') + 1;
    
    // 逐级创建目录
    while (*p != '\0') 
    {
        if (*p == '/') 
        {
            *p = '\0'; // 临时截断路径
            
            // 尝试创建当前路径段
            res = f_mkdir(temp_path);
            if (res != FR_OK && res != FR_EXIST) 
            {
                return res;
            }
            
            *p = '/'; // 恢复斜杠
        }
        p++;
    }
    
    // 创建完整路径
    return f_mkdir(temp_path);
}

// 递归删除目录及其内容
FRESULT fs_delete_dir_recursive(const char* path) 
{
    static int s_level = 0;
    bool is_root = false;
    FRESULT res;
    DIR dir;
    FILINFO fno;
    char full_path[256]; // 递归时层级越多栈消耗越快

    s_level++;

    if (s_level == 1) 
    {
        size_t len = strlen(path);
        
        if (len == 1 && path[0] == '/') 
        {
            is_root = true;
        } 
        else if (len >= 3) 
        {
            const char* p = path;
            while (isdigit((unsigned char)*p)) 
            {
                p++;
            }
            if (p > path && *p == ':' && *(p + 1) == '/' && (p + 2) - path == len) 
            {
                is_root = true;
            }
        }
    }
    
    // 打开目录
    if ((res = f_opendir(&dir, path)) != FR_OK) 
    {
        s_level--;
        return res;
    }
    
    // 遍历目录内容
    while (1) 
    {
        res = f_readdir(&dir, &fno);
        if (res != FR_OK || fno.fname[0] == '\0')
            break;
        
        // 跳过特殊目录项
        if (fno.fname[0] == '.' && (fno.fname[1] == '\0' || \
            (fno.fname[1] == '.' && fno.fname[2] == '\0'))) 
            continue;
        
        // 构建完整路径
        snprintf(full_path, sizeof(full_path), "%s/%s", path, fno.fname);
        
        // 处理目录或文件
        if (fno.fattrib & AM_DIR) 
        {
            // 递归删除子目录
            res = fs_delete_dir_recursive(full_path);
            if (res != FR_OK) 
                break;
        } 
        else 
        {
            // 删除文件
            res = f_unlink(full_path);
            if (res != FR_OK) 
                break;
        }
    }
    
    // 关闭目录
    f_closedir(&dir);
    
    // 删除空目录
    if (res == FR_OK && !is_root) 
    {
        res = f_unlink(path);
    }
    
    s_level--;
    return res;
}







