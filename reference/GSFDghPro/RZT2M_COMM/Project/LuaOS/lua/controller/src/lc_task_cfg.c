/*********************
 *      INCLUDES
 *********************/
#include "lc_task_cfg.h"
#include "lc_task.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
static lc_task_cfg_header_t s_task_header;
static lc_task_cfg_t s_task_configs[CFG_TASK_MAX_NUM];

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/
// 计算任务配置在文件中的偏移
static int32_t task_config_offset(uint16_t task_id) 
{
    return LC_TASK_CFG_HEADER_LEN + task_id * LC_TASK_CFG_LEN;
}

// 读取整个配置文件到内存
static int32_t read_config_file(void)
{
    FILE* file = fopen(CFG_TASK_CONFIG_FILE_PATH, "rb");
    if (!file)
    {
        return RSLT_ERR_FILE_OPEN_FAIL;
    }
    
    // 读取头部信息
    int32_t read_bytes = fread(&s_task_header, 1, LC_TASK_CFG_HEADER_LEN, file);
    if (read_bytes != LC_TASK_CFG_HEADER_LEN)
    {
        fclose(file);
        return RSLT_ERR_FILE_READ_FAIL;
    }
    
    // 验证文件标识和版本
    if (memcmp(s_task_header.magic, LC_TASK_CFG_MAGIC, LC_TASK_CFG_MAGIC_LEN) != 0 || 
        s_task_header.version != LC_TASK_CONFIG_VERSION)
    {
        fclose(file);
        return RSLT_ERR_FILE_FORMAT_ERR;
    }
    
    // 读取任务配置到缓存
    for (int32_t i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        // 定位到任务配置位置
        if (fseek(file, task_config_offset(i), SEEK_SET) != 0)
        {
            fclose(file);
            return RSLT_ERR_FILE_CONT_SIZE_ILLEGAL;
        }
        
        // 读取配置
        read_bytes = fread(&s_task_configs[i], 1, LC_TASK_CFG_LEN, file);
        if (read_bytes != LC_TASK_CFG_LEN)
        {
            fclose(file);
            return RSLT_ERR_FILE_READ_FAIL;
        }
    }
    
    fclose(file);

    return RSLT_SUCCESS;
}

// 创建新的配置文件
static int32_t create_new_config_file(void)
{
    FILE* file = fopen(CFG_TASK_CONFIG_FILE_PATH, "wb");
    if (!file)
    {
        return RSLT_ERR_FILE_OPEN_FAIL;
    }
    
    // 初始化头部信息
    memset(&s_task_header, 0, LC_TASK_CFG_HEADER_LEN);
    memcpy(s_task_header.magic, LC_TASK_CFG_MAGIC, LC_TASK_CFG_MAGIC_LEN);
    s_task_header.version = LC_TASK_CONFIG_VERSION;
    
    // 写入头部
    if (fwrite(&s_task_header, 1, LC_TASK_CFG_HEADER_LEN, file) != LC_TASK_CFG_HEADER_LEN)
    {
        fclose(file);
        return RSLT_ERR_FILE_WRITE_FAIL;
    }
    
    // 初始化所有任务配置
    for (int32_t i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        memset(&s_task_configs[i], 0, LC_TASK_CFG_LEN);
        if (fwrite(&s_task_configs[i], 1, LC_TASK_CFG_LEN, file) != LC_TASK_CFG_LEN)
        {
            fclose(file);
            return RSLT_ERR_FILE_WRITE_FAIL;
        }
    }
    
    fclose(file);

    return RSLT_SUCCESS;
}


/**********************
 *  GLOBAL FUNCTIONS
 **********************/
// 初始化配置文件
int32_t lc_task_cfg_init(struct lc_task_handle *task_handle_p)
{
    int16_t rtn;

    // 关联配置信息到任务管理结构体
    for (int16_t i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        task_handle_p->task[i].task_cfg = &s_task_configs[i];
    }

    // 尝试读取配置文件
    rtn = read_config_file();
    if (rtn != RSLT_SUCCESS)
    {
        // 读取失败，创建新文件
        rtn = create_new_config_file();
    }
    
    return rtn;
}

// 同步缓存到Flash
int32_t lc_task_cfg_sync_to_flash()
{    
    FILE* file = fopen(CFG_TASK_CONFIG_FILE_PATH, "rb+");
    if (!file)
    {
        return RSLT_ERR_FILE_OPEN_FAIL;
    }
    
    // 定位到任务配置位置
    if (fseek(file, task_config_offset(0), SEEK_SET) != 0)
    {
        fclose(file);
        return RSLT_ERR_FILE_CONT_SIZE_ILLEGAL;
    }

    // 写入所有被修改的任务配置
    for (int32_t i = 0; i < CFG_TASK_MAX_NUM; i++)
    {
        // 写入配置
        if (fwrite(&s_task_configs[i], 1, LC_TASK_CFG_LEN, file) != LC_TASK_CFG_LEN)
        {
            fclose(file);
            return RSLT_ERR_FILE_WRITE_FAIL;
        }
    }
    
    fclose(file);

    return RSLT_SUCCESS;
}


