/*********************
 *      INCLUDES
 *********************/
#include "lc_cmd.h"
#include "lm_thread.h"
#include "lc_task.h"
#include "lc_com.h"

#include "file_utils.h"

#include "su_safestd.h"
#include "auxiliary.h"

#include "lm_global_var.h"

/*********************
 *      DEFINES
 *********************/

// 设置响应数据包的长度，当resp_header为空时，返回的响应数据包即为请求数据包，直接设置请求数据包的长度
#define WRITE_RESP_DAT_LEN(len) \
    if (resp_header != NULL) \
        resp_header->dat_len = len; \
    else \
        req_header->dat_len = len;

//==============================================同步指令=================================================//
// 同步指令在访问状态时固定返回空闲状态
#define SCMD_CHECK_STATUS()                \
    req_header->status = LC_CMD_STATUS_IDLE;    \
    req_header->progress = 0;   \
    return RSLT_SUCCESS;

// 同步指令立即执行设置响应状态为成功
#define SCMD_RET_STATUS()                   \
    req_header->status = LC_CMD_STATUS_SUCCESS;   \
    req_header->progress = 100;

//===============================================异步指令=================================================//
// 注意acmd_p->result在两个线程中修改，此处宏定义未添加互斥信号量，使用过程中需注意
#define ACMD_CHECK_STATUS()                     \
    switch (acmd_p->result)                         \
    {                                               \
        case RSLT_ERR_CMD_IDLE:                       \
            req_header->status = LC_CMD_STATUS_IDLE;    \
            req_header->progress = 0;               \
            return RSLT_SUCCESS;                      \
        case RSLT_ERR_CMD_BUSY:                       \
            req_header->status = LC_CMD_STATUS_BUSY;    \
            req_header->progress = acmd_p->progress;   \
            return RSLT_SUCCESS;                      \
        case RSLT_SUCCESS:                            \
            req_header->status = LC_CMD_STATUS_SUCCESS;   \
            req_header->progress = 100;             \
            break;                                  \
        default:                                    \
            req_header->status = LC_CMD_STATUS_FAIL;    \
            req_header->progress = acmd_p->progress;   \
            return acmd_p->result;                  \
    }

#define ACMD_IS_BUSY()                  \
    if (acmd_p->result == RSLT_ERR_CMD_BUSY) \
    {   \
        req_header->progress = acmd_p->progress; \
        return RSLT_ERR_CMD_BUSY; \
    }   \
    else \
        acmd_p->result = RSLT_ERR_CMD_IDLE;

// 其中约定异步指令的请求包最终用作响应包，此处相当于给与响应包赋值为忙碌状态
#define ACMD_START_EXEC()             \
    acmd_p->result = RSLT_ERR_CMD_BUSY; \
    acmd_p->progress = 0; \
    req_header->status = LC_CMD_STATUS_BUSY; \
    xQueueSend(interm->acmd_queue, (void *)req_header, 0);

//======================================================================================================//


// 分配响应数据包的内存并初始化头字段与相关的变量
// 请求数据包的内存空间不满足用作响应数据包的需求时使用，通常与FREE_REQ_PACKTE配合使用
#define MALLOC_RESP_PACKTE(len) \
    *resp_packet = malloc(LC_CMD_PACKET_HEADER_LEN + len); \
    if (*resp_packet == NULL) \
        return RSLT_ERR_MALLOC_MEM; \
    resp_header = (lc_cmd_packet_header_t *)*resp_packet; \
    resp_dat_p = *resp_packet + LC_CMD_PACKET_HEADER_LEN; \
    memcpy(resp_header, req_header, LC_CMD_PACKET_HEADER_LEN); \
    resp_header->dat_len = len;

// 在异步指令函数中分配响应数据包的内存
// 在异步指令函数中组响应数据包情况下使用，通常与RET_ACMD_RESP_PACKET配合使用
#define MALLOC_ACMD_RESP_PACKTE(len) \
    acmd_p->resp_packet = malloc(LC_CMD_PACKET_HEADER_LEN + len); \
    if (acmd_p->resp_packet == NULL) \
        return RSLT_ERR_MALLOC_MEM; \
    acmd_p->resp_len = LC_CMD_PACKET_HEADER_LEN + len; \
    resp_dat_p = acmd_p->resp_packet + LC_CMD_PACKET_HEADER_LEN;

// 初始化头字段与相关的变量，并发送异步指令函数合成的响应数据包
#define RET_ACMD_RESP_PACKET() \
    *resp_packet = acmd_p->resp_packet; \
    if (*resp_packet == NULL) \
        return RSLT_ERR_MALLOC_MEM; \
    resp_header = (lc_cmd_packet_header_t *)*resp_packet; \
    resp_dat_p = *resp_packet + LC_CMD_PACKET_HEADER_LEN; \
    memcpy(resp_header, req_header, LC_CMD_PACKET_HEADER_LEN); \
    resp_header->dat_len = acmd_p->resp_len - LC_CMD_PACKET_HEADER_LEN; \
    acmd_p->resp_packet = NULL; \
    free(req_packet);

// 释放请求包的内存
#define FREE_REQ_PACKTE() \
    free(req_packet);

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/
static lc_task_manager_t *s_task_mgr_p = NULL;
static lc_cmd_t s_cmd;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  STATIC FUNCTIONS
 **********************/
// static void write_dword(void **dat, void *src)
// {
//     int32_t **data_p = (int32_t **)dat;
//     int32_t  *temp_p = (int32_t *)src;
//     **data_p         = *temp_p;
//     ++(*data_p);
// }

// static void write_word(void **dat, void *src)
// {
//     int16_t **data_p = (int16_t **)dat;
//     int16_t  *temp_p = (int16_t *)src;
//     **data_p         = *temp_p;
//     ++(*data_p);
// }

// static void write_bytes(void **dat, const void *src, int32_t len)
// {
//     int8_t **data_p = (int8_t **)dat;
//     memcpy(*data_p, src, len);
//     *data_p += len;
// }

// static void read_dword(void **dat, void *dst)
// {
//     int32_t **data_p = (int32_t **)(dat);
//     int32_t  *temp_p = (int32_t *)dst;
//     *temp_p          = **data_p;
//     (*data_p)++;
// }

// static void read_word(void **dat, void *dst)
// {
//     int16_t **data_p = (int16_t **)(dat);
//     int16_t  *temp_p = (int16_t *)dst;
//     *temp_p          = **data_p;
//     (*data_p)++;
// }

// static void read_bytes(void **dat, void *dst, int32_t len)
// {
//     int8_t **data_p = (int8_t **)(dat);
//     memcpy(dst, *data_p, len);
//     *data_p += len;
// }

static int32_t get_file_size_by_pointer(FILE *fp)
{
    int32_t file_size = 0;

    if (fp != NULL)
    {
        fseek(fp, 0, SEEK_END);
        file_size = ftell(fp);
        fseek(fp, 0, SEEK_SET);
    }

    return file_size;
}

// static int8_t *get_data_from_frame(lc_cmd_frame_t *frame)
// {
//     if (frame->header.frag_en)
//     {
//         return frame->body.frag.dat;
//     }
//     else
//     {
//         return frame->body.dat;
//     }
// }

/***************************************指令id对应处理函数***************************************/
static int16_t cmd_func_attribute(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    uint8_t                 type;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            stream_read_data(&req_dat_p, &type, sizeof(uint8_t));
            if (type == LC_CMD_ATTR_TYPE_BASE)
            {
                uint16_t version_major = CFG_VERSION_MAJOR;
                uint16_t version_minor = CFG_VERSION_MINOR;
                uint16_t version_patch = CFG_VERSION_PATCH;
                uint16_t task_num      = CFG_TASK_MAX_NUM;
                uint16_t var_num       = CFG_GLOBAL_VAR_MAX_NUM;
                uint16_t kernel_version = LUAC_VERSION;
                uint16_t compiler_type = CFG_COMPILER_TYPE;
                // uint32_t file_max_size = CFG_FILE_CONT_MAX_SIZE;

                MALLOC_RESP_PACKTE(14);
                stream_write_data(&resp_dat_p, &version_major, sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &version_minor, sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &version_patch, sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &task_num, sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &var_num, sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &kernel_version, sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &compiler_type, sizeof(uint16_t));
                // stream_write_data(&resp_dat_p, &file_max_size, sizeof(uint32_t));
                FREE_REQ_PACKTE();
            }
            else
            {
                return RSLT_ERR_INVALID_PARAM;
            }
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_rtos_resource(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    // int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    // lc_cmd_packet_header_t *resp_header = NULL;
    // int8_t                *resp_dat_p = NULL;
    // lc_acmd_rtos_resource_t *acmd_p   = (lc_acmd_rtos_resource_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    // case LC_CMD_PACKET_TYPE_STATUS:
    //     ACMD_CHECK_STATUS();
    //     break;

    // case LC_CMD_PACKET_TYPE_DATA:
    //     ACMD_IS_BUSY();
    //     if (req_header->rw == LC_CMD_RW_READ)
    //     {
    //         return RSLT_ERR_CMD_NOT_SUPPORT;
    //     }
    //     else
    //     {
    //         return RSLT_ERR_CMD_NOT_SUPPORT;
    //     }
    //     ACMD_START_EXEC();
    //     break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    // return RSLT_SUCCESS;
}
static int16_t acmd_func_rtos_resource(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
//    lc_acmd_rtos_resource_t *acmd_p   = (lc_acmd_rtos_resource_t *)acmd_arg;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
}

static int16_t cmd_func_task_resource(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
//    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_acmd_task_resource_t *acmd_p   = (lc_acmd_task_resource_t *)acmd_arg;
    UNUSED(resp_dat_p);

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        RET_ACMD_RESP_PACKET();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            if (acmd_p->resp_packet != NULL)
            {
                free(acmd_p->resp_packet);
                acmd_p->resp_packet = NULL;
            }
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static void write_resource_to_stream(int8_t **resp_dat_p, lua_State *L)
{
    int32_t task_cur_used = 0;
    int32_t task_max_used = 0;

    if (L != NULL)
    {
        task_cur_used = ((luaL_Memstate *)L->l_G->ud)->task_cur_used;
        task_max_used = ((luaL_Memstate *)L->l_G->ud)->task_max_used;
    }

    stream_write_data(resp_dat_p, &task_cur_used, sizeof(int32_t));
    stream_write_data(resp_dat_p, &task_max_used, sizeof(int32_t));
}

static int16_t acmd_func_task_resource(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_task_resource_t *acmd_p   = (lc_acmd_task_resource_t *)acmd_arg;
    int8_t *resp_dat_p = NULL;

    if (header->rw == LC_CMD_RW_READ)
    {
        int32_t total_mem, cur_used, max_used;
        uint16_t total_task_num = CFG_TASK_MAX_NUM + 2;
        uint16_t dat_len = 3 * sizeof(int32_t) + sizeof(uint16_t) + total_task_num * 2 * sizeof(int32_t);
        MALLOC_ACMD_RESP_PACKTE(dat_len);

        luaL_get_mem(&total_mem, &cur_used, &max_used);
        stream_write_data(&resp_dat_p, &total_mem, sizeof(int32_t));
        stream_write_data(&resp_dat_p, &cur_used, sizeof(int32_t));
        stream_write_data(&resp_dat_p, &max_used, sizeof(int32_t));
        stream_write_data(&resp_dat_p, &total_task_num, sizeof(uint16_t));

        write_resource_to_stream(&resp_dat_p, s_task_mgr_p->term_L);
        write_resource_to_stream(&resp_dat_p, s_task_mgr_p->mgr_L);

        for (int16_t i = 0; i < CFG_TASK_MAX_NUM; i++)
        {
            // if (s_task_mgr_p->task[i].status == LC_TASK_STATE_RUN || s_task_mgr_p->task[i].status == LC_TASK_STATE_BLOCK)
            if (s_task_mgr_p->task[i].status == LC_TASK_STATE_RUN)
            {
                write_resource_to_stream(&resp_dat_p, s_task_mgr_p->task[i].thread->L);
            }
            else
            {
                write_resource_to_stream(&resp_dat_p, NULL);
            }
        }

        return RSLT_SUCCESS;
    }
    else
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
}

static int16_t cmd_func_filesys_info(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_acmd_filesys_info_t *acmd_p   = (lc_acmd_filesys_info_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        MALLOC_RESP_PACKTE(STREAM_STR_SIZE(acmd_p->volume_label) + 13);
        stream_write_string(&resp_dat_p, acmd_p->volume_label);
        stream_write_data(&resp_dat_p, &acmd_p->serial_num, sizeof(uint32_t));
        stream_write_data(&resp_dat_p, &acmd_p->fs_type, sizeof(uint8_t));
        stream_write_data(&resp_dat_p, &acmd_p->total_size, sizeof(uint32_t));
        stream_write_data(&resp_dat_p, &acmd_p->free_size, sizeof(uint32_t));
        FREE_REQ_PACKTE();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            stream_read_data(&req_dat_p, &acmd_p->fs_drive_id, sizeof(uint16_t));
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_filesys_info(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_filesys_info_t *acmd_p   = (lc_acmd_filesys_info_t *)acmd_arg;
    FATFS *fs;
    uint32_t fre_clust;
    int8_t drive_path[8];

    if (header->rw == LC_CMD_RW_READ)
    {
        snprintf(drive_path, 10, "%d:", acmd_p->fs_drive_id);
        if (f_getlabel(drive_path, acmd_p->volume_label, &acmd_p->serial_num) != FR_OK || \
            f_getfree(drive_path, &fre_clust, &fs) != FR_OK)
        {
            return RSLT_ERR_FILE_GET_INFO_FAIL;
        }
        acmd_p->fs_type = fs->fs_type;
        acmd_p->total_size = (fs->n_fatent - 2) * fs->csize * fs->ssize;
        acmd_p->free_size = fre_clust * fs->csize * fs->ssize;

        return RSLT_SUCCESS;
    }
    else
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
}

static int16_t cmd_func_filesys_format(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    uint16_t fs_drive_id;


    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            // 任务正在运行中不允许格式化
            for (int16_t i = 0; i < CFG_TASK_MAX_NUM; i++)
            {
                // if (s_task_mgr_p->task[i].status == LC_TASK_STATE_RUN || s_task_mgr_p->task[i].status == LC_TASK_STATE_BLOCK)
                if (s_task_mgr_p->task[i].status == LC_TASK_STATE_RUN)
                {
                    return RSLT_ERR_TASK_RUNNING;
                }
            }

            stream_read_data(&req_dat_p, &fs_drive_id, sizeof(uint16_t));
            // 函数内部执行格式化后立即复位芯片
            fatfs_format(fs_drive_id);
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_dir_list(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_acmd_dir_list_t *acmd_p   = (lc_acmd_dir_list_t *)acmd_arg;
    UNUSED(resp_dat_p);

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        RET_ACMD_RESP_PACKET();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            if (acmd_p->dir_path != NULL)
            {
                free(acmd_p->dir_path);
                acmd_p->dir_path = NULL;
            }
            if (acmd_p->resp_packet != NULL)
            {
                free(acmd_p->resp_packet);
                acmd_p->resp_packet = NULL;
            }

            stream_read_string(&req_dat_p, &acmd_p->dir_path);
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_dir_list(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_dir_list_t *acmd_p   = (lc_acmd_dir_list_t *)acmd_arg;
    int8_t *resp_dat_p;
    acmd_p->item_num = 0;
    uint16_t dat_len = sizeof(uint16_t);
    DIR dir;
    FILINFO fno;

    if (header->rw == LC_CMD_RW_READ)
    {
        // 计算文件与目录的数量与响应包所需内存
        if (f_opendir(&dir, acmd_p->dir_path) != FR_OK)
        {
            return RSLT_ERR_FILE_OPEN_FAIL;
        }
        while (1)
        {
            if ((f_readdir(&dir, &fno)) != FR_OK || fno.fname[0] == '\0')
            {
                break;
            }
            if (fno.fname[0] == '.' && (fno.fname[1] == '\0' ||
                 (fno.fname[1] == '.' && fno.fname[2] == '\0')))
            {
                continue;
            }

            acmd_p->item_num++;
            dat_len += 9 + STREAM_STR_SIZE(fno.fname);
        }
        f_closedir(&dir);

        // 分配响应包内存
        MALLOC_ACMD_RESP_PACKTE(dat_len);
        stream_write_data(&resp_dat_p, &acmd_p->item_num, sizeof(uint16_t));

        // 组响应数据包
        if (f_opendir(&dir, acmd_p->dir_path) != FR_OK)
        {
            return RSLT_ERR_FILE_OPEN_FAIL;
        }
        while (acmd_p->item_num)
        {
            if (f_readdir(&dir, &fno) != FR_OK || fno.fname[0] == '\0')
            {
                break;
            }
            if (fno.fname[0] == '.' && (fno.fname[1] == '\0' ||
                 (fno.fname[1] == '.' && fno.fname[2] == '\0')))
            {
                continue;
            }

            stream_write_data(&resp_dat_p, &fno.fsize, sizeof(uint32_t));
            stream_write_data(&resp_dat_p, &fno.fdate, sizeof(uint16_t));
            stream_write_data(&resp_dat_p, &fno.ftime, sizeof(uint16_t));
            stream_write_data(&resp_dat_p, &fno.fattrib, sizeof(uint8_t));
            stream_write_string(&resp_dat_p, fno.fname);
        }
        f_closedir(&dir);

        return RSLT_SUCCESS;
    }
    else
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
}

static int16_t cmd_func_file_attribute(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    int8_t *file_path;
    FILINFO fno = {0};
    uint8_t is_exist;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            stream_read_string(&req_dat_p, &file_path);
            if (f_stat(file_path, &fno) != FR_OK)
            {
                is_exist = 0;
            }
            else
            {
                is_exist = 1;
            }

            MALLOC_RESP_PACKTE(STREAM_STR_SIZE(fno.fname) + 10);
            stream_write_data(&resp_dat_p, &is_exist, sizeof(uint8_t));
            stream_write_data(&resp_dat_p, &fno.fsize, sizeof(uint32_t));
            stream_write_data(&resp_dat_p, &fno.fdate, sizeof(uint16_t));
            stream_write_data(&resp_dat_p, &fno.ftime, sizeof(uint16_t));
            stream_write_data(&resp_dat_p, &fno.fattrib, sizeof(uint8_t));
            stream_write_string(&resp_dat_p, fno.fname);
            FREE_REQ_PACKTE();

            free(file_path);
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_create_dir(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_create_dir_t *acmd_p   = (lc_acmd_create_dir_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            if (acmd_p->dir_path == NULL)
            {
                free(acmd_p->dir_path);
                acmd_p->dir_path = NULL;
            }

            stream_read_data(&req_dat_p, &acmd_p->mode, sizeof(uint8_t));
            stream_read_string(&req_dat_p, &acmd_p->dir_path);
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_create_dir(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_create_dir_t *acmd_p   = (lc_acmd_create_dir_t *)acmd_arg;
    FRESULT frtn;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        if (acmd_p->mode == LC_CMD_DIR_MODE_NORMAL)
        {
            frtn = f_mkdir(acmd_p->dir_path);
        }
        else if (acmd_p->mode == LC_CMD_DIR_MODE_RECURSIVE)
        {
            frtn = fs_create_dir_recursive(acmd_p->dir_path);
        }
        else
        {
            return RSLT_ERR_OUT_OF_RANGE;
        }

        if (frtn != FR_OK && frtn != FR_EXIST)
        {
            return RSLT_ERR_FILE_OP_DIR_FAIL;
        }

        return RSLT_SUCCESS;
    }
}

static int16_t cmd_func_del_dir(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_del_dir_t *acmd_p   = (lc_acmd_del_dir_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            if (acmd_p->dir_path == NULL)
            {
                free(acmd_p->dir_path);
                acmd_p->dir_path = NULL;
            }

            stream_read_data(&req_dat_p, &acmd_p->mode, sizeof(uint8_t));
            stream_read_string(&req_dat_p, &acmd_p->dir_path);
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_del_dir(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_del_dir_t *acmd_p   = (lc_acmd_del_dir_t *)acmd_arg;
    FRESULT frtn;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        if (acmd_p->mode == LC_CMD_DIR_MODE_NORMAL)
        {
            frtn = f_unlink(acmd_p->dir_path);
        }
        else if (acmd_p->mode == LC_CMD_DIR_MODE_RECURSIVE)
        {
            frtn = fs_delete_dir_recursive(acmd_p->dir_path);
        }
        else
        {
            return RSLT_ERR_OUT_OF_RANGE;
        }

        if (frtn != FR_OK && frtn != FR_NO_FILE && frtn != FR_NO_PATH)
        {
            return RSLT_ERR_FILE_OP_DIR_FAIL;
        }

        return RSLT_SUCCESS;
    }
}

static int16_t cmd_func_check_file(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_check_file_t *acmd_p   = (lc_acmd_check_file_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            if (acmd_p->file_path != NULL)
            {
                free(acmd_p->file_path);
                acmd_p->file_path = NULL;
            }
            stream_read_string(&req_dat_p, &acmd_p->file_path);

            // 读取MD5值
            for (int16_t i = 0; i < 16; i++)
            {
                stream_read_data(&req_dat_p, &acmd_p->md5_hash[i], sizeof(uint8_t));
            }
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_check_file(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_check_file_t *acmd_p   = (lc_acmd_check_file_t *)acmd_arg;
    FILE *fp;
    md5_ctx_t ctx;
    uint8_t md5_hash[16];
    // int32_t file_size;
    // int32_t count = 0;

    if (header->rw == LC_CMD_RW_READ)
    {
        // 计算文件的MD5值
        fp = fopen(acmd_p->file_path, "rb");
        if (fp == NULL)
        {
            return RSLT_ERR_FILE_OPEN_FAIL;
        }

        // 获取文件大小
        // file_size = get_file_size_by_pointer(fp);
        // SET_PROGRESS(&acmd_p->progress, 10);

        md5_init(&ctx);
        while (1)
        {
            uint32_t rd_len = fread(acmd_p->read_data, 1, LC_CMD_CHECK_FILE_DAT_LEN, fp);
            if (rd_len == 0)
            {
                break;
            }
            md5_update(&ctx, acmd_p->read_data, rd_len);

            // count += rd_len;
            // SET_PROGRESS(&acmd_p->progress, 10 + 80 * count / file_size);
        }
        md5_final(&ctx, md5_hash);
        fclose(fp);

        // 比较MD5值
        if (memcmp(acmd_p->md5_hash, md5_hash, 16) != 0)
        {
            return RSLT_ERR_CHECK;
        }

        // SET_PROGRESS(&acmd_p->progress, 100);
        return RSLT_SUCCESS;
    }
    else
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
}

static int16_t cmd_func_open_file(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_acmd_open_file_t   *acmd_p = (lc_acmd_open_file_t *)acmd_arg;
//    int16_t                name_len;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            MALLOC_RESP_PACKTE(sizeof(int32_t) + sizeof(uint32_t));
            stream_write_data(&resp_dat_p, &acmd_p->fd_idx, sizeof(int32_t));
            stream_write_data(&resp_dat_p, &acmd_p->file_size, sizeof(uint32_t));
            FREE_REQ_PACKTE();
        }
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            stream_read_data(&req_dat_p, &acmd_p->mode, sizeof(uint8_t));
            if (acmd_p->file_path != NULL)
            {
                free(acmd_p->file_path);
                acmd_p->file_path = NULL;
            }
            stream_read_string(&req_dat_p, &acmd_p->file_path); // 文件名称

        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_open_file(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_open_file_t *acmd_p   = (lc_acmd_open_file_t *)acmd_arg;
    int8_t              *mode_str = NULL;
    FILE *fp;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        //        int k = 200000;
        //        while (k--)
        //        {
        //          k = k + 2;
        //          k = k - 2;
        //        }
        // // 关闭上个文件
        // if (interm->cur_fp != NULL)
        // {
        //     fclose(interm->cur_fp);
        // }

        switch (acmd_p->mode)
        {
            case LC_CMD_OPEN_FILE_MODE_READ:
                mode_str = "rb";
                break;
            case LC_CMD_OPEN_FILE_MODE_WRITE:
                mode_str = "wb";
                break;
            case LC_CMD_OPEN_FILE_MODE_RW:
                mode_str = "r+b";
                break;
            case LC_CMD_OPEN_FILE_MODE_WR:
                mode_str = "w+b";
                break;
            case LC_CMD_OPEN_FILE_MODE_APPEND:
                mode_str = "ab";
                break;
            case LC_CMD_OPEN_FILE_MODE_APPEND_PLUS:
                mode_str = "a+b";
                break;
            default:
                return RSLT_ERR_OUT_OF_RANGE;
        }

        fp = fopen(acmd_p->file_path, mode_str);
        if (fp == NULL)
        {
            return RSLT_ERR_FILE_OPEN_FAIL;
        }

        // 获取文件大小
        acmd_p->file_size = get_file_size_by_pointer(fp);
        list_add(&s_cmd.interm.fd_list, fp, &acmd_p->fd_idx);

        return RSLT_SUCCESS;
    }
}

static int16_t cmd_func_close_file(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_close_file_t *acmd_p  = (lc_acmd_close_file_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            stream_read_data(&req_dat_p, &acmd_p->fd_idx, sizeof(int32_t));
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_close_file(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_close_file_t *acmd_p = (lc_acmd_close_file_t *)acmd_arg;
    FILE *fp;
    int32_t idx;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        // 关闭文件
        // if (interm->cur_fp != NULL)
        // {
        //     fclose(interm->cur_fp);
        //     interm->cur_fp = NULL;
        // }

        if (LC_CMD_CLOSE_ALL_FILES_FD == acmd_p->fd_idx)
        {
            while (0 <= (idx = list_first(&s_cmd.interm.fd_list)))
            {
                list_get(&s_cmd.interm.fd_list, idx, (void **)&fp);
                fclose(fp);
                list_remove(&s_cmd.interm.fd_list, idx, 0);
            }
        }
        else
        {
            if (list_get(&s_cmd.interm.fd_list, acmd_p->fd_idx, (void **)&fp) == 0)
            {
                fclose(fp);
                list_remove(&s_cmd.interm.fd_list, acmd_p->fd_idx, 0);
            }
        }

        return RSLT_SUCCESS;
    }
}

static int16_t cmd_func_rw_file(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_acmd_rw_file_t     *acmd_p = (lc_acmd_rw_file_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            MALLOC_RESP_PACKTE(acmd_p->len + sizeof(uint32_t) + sizeof(uint16_t));
            stream_write_data(&resp_dat_p, &acmd_p->offs, sizeof(uint32_t));
            stream_write_data(&resp_dat_p, &acmd_p->len, sizeof(uint16_t));
            stream_write_data(&resp_dat_p, acmd_p->dat, acmd_p->len);
            FREE_REQ_PACKTE();
        }
        else
        {
        }
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (acmd_p->dat != NULL)
        {
            free(acmd_p->dat);
            acmd_p->dat = NULL;
        }
        stream_read_data(&req_dat_p, &acmd_p->fd_idx, sizeof(int32_t));
        stream_read_data(&req_dat_p, &acmd_p->offs, sizeof(uint32_t));
        stream_read_data(&req_dat_p, &acmd_p->len, sizeof(uint16_t));
        acmd_p->dat = malloc(acmd_p->len);

        if (req_header->rw == LC_CMD_RW_READ)
        {
        }
        else
        {
            stream_read_data(&req_dat_p, acmd_p->dat, acmd_p->len);
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_rw_file(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_rw_file_t *acmd_p = (lc_acmd_rw_file_t *)acmd_arg;
    FILE *fp;

    // if (interm->cur_fp == NULL)
    // {
    //     return RSLT_ERR_FILE_NOT_OPEN;
    // }
    if (list_get(&s_cmd.interm.fd_list, acmd_p->fd_idx, (void **)&fp) != 0)
    {
        return RSLT_ERR_FILE_NOT_OPEN;
    }
    fseek(fp, acmd_p->offs, SEEK_SET);

    if (header->rw == LC_CMD_RW_READ)
    {
        if (fread(acmd_p->dat, acmd_p->len, 1, fp) != 1)
        {
            return RSLT_ERR_FILE_READ_FAIL;
        }
        else
        {
            return RSLT_SUCCESS;
        }
    }
    else
    {
        if (fwrite(acmd_p->dat, acmd_p->len, 1, fp) != 1)
        {
            return RSLT_ERR_FILE_WRITE_FAIL;
        }
        else
        {
            return RSLT_SUCCESS;
        }
    }
}

static int16_t cmd_func_del_file(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_del_file_t *acmd_p = (lc_acmd_del_file_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            stream_read_string(&req_dat_p, &acmd_p->file_path);
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_del_file(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_del_file_t *acmd_p = (lc_acmd_del_file_t *)acmd_arg;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        if (remove(acmd_p->file_path) == -1)
        {
            return RSLT_ERR_FILE_REMOVE_FAIL;
        }

        return RSLT_SUCCESS;
    }
}

static int16_t cmd_func_entry(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    int8_t                *file_path = s_task_mgr_p->task[req_header->task_id].task_cfg->file_path;
    // int8_t                *default_file;
    int8_t                *temp_path;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            // if (*file_path != NULL)
            // {
            //     MALLOC_RESP_PACKTE(STREAM_STR_SIZE(*file_path));
            //     stream_write_string(&resp_dat_p, *file_path);
            //     FREE_REQ_PACKTE();
            // }
            // else
            // {
            //     default_file = default_execfile_path(req_header->task_id);
            //     // 若用default_file为空，返回空字符串
            //     if (default_file == NULL)
            //     {
            //         default_file = SPACE_STR;
            //     }

            //     MALLOC_RESP_PACKTE(STREAM_STR_SIZE(default_file));
            //     stream_write_string(&resp_dat_p, default_file);
            //     FREE_REQ_PACKTE();
            // }
            MALLOC_RESP_PACKTE(STREAM_STR_SIZE(file_path));
            stream_write_string(&resp_dat_p, file_path);
            FREE_REQ_PACKTE();
        }
        else
        {
            // if (*file_path != NULL)
            // {
            //     free(*file_path);
            //     *file_path = NULL;
            // }
            // stream_read_string(&req_dat_p, file_path);
            stream_read_string(&req_dat_p, &temp_path);
            if (temp_path != NULL)
            {
                strncpy(file_path, temp_path, CFG_PATH_MAX_LEN - 1);
                file_path[CFG_PATH_MAX_LEN - 1] = '\0';
                free(temp_path);
            }
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_start_mode(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_task_cfg_t         *task_cfg = s_task_mgr_p->task[req_header->task_id].task_cfg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            MALLOC_RESP_PACKTE(sizeof(uint8_t) + sizeof(uint32_t));
            stream_write_data(&resp_dat_p, &task_cfg->start_mode, sizeof(uint8_t));
            stream_write_data(&resp_dat_p, &task_cfg->delay_time, sizeof(uint32_t));
            FREE_REQ_PACKTE();
        }
        else
        {
            stream_read_data(&req_dat_p, &task_cfg->start_mode, sizeof(uint8_t));
            stream_read_data(&req_dat_p, &task_cfg->delay_time, sizeof(uint32_t));
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_syn_data(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_syn_data_t   *acmd_p = (lc_acmd_syn_data_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            stream_read_data(&req_dat_p, &acmd_p->type, sizeof(uint16_t));
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_syn_data(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
//    int16_t              rtn;
    lc_acmd_syn_data_t *acmd_p = (lc_acmd_syn_data_t *)acmd_arg;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        if (acmd_p->type == LC_SYN_TYPE_TASK_CFG)
        {
            return lc_task_cfg_sync_to_flash();
        }
        else
        {
            return RSLT_ERR_INVALID_PARAM;
        }
    }
}

static int16_t cmd_func_status(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    // lc_task_context_t     *task_ctx = &s_task_mgr_p->task[req_header->task_id];
    // uint16_t                status;
    uint16_t                num;
    uint16_t                oper_mode;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            // lc_task_refresh_status(req_header->task_id);

            stream_read_data(&req_dat_p, &oper_mode, sizeof(uint16_t));
            if (oper_mode == LC_CMD_TASK_OPER_SINGLE)
            {
                // 获取指定任务的状态
                MALLOC_RESP_PACKTE(sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &s_task_mgr_p->task[req_header->task_id].status, sizeof(uint16_t));
            }
            else
            {
                // 获取所有任务的状态
                num = CFG_TASK_MAX_NUM;
                MALLOC_RESP_PACKTE(sizeof(uint16_t) + num * sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &num, sizeof(uint16_t));
                for (int16_t i = 0; i < num; i++)
                {
                    stream_write_data(&resp_dat_p, &s_task_mgr_p->task[i].status, sizeof(uint16_t));
                }
            }
            FREE_REQ_PACKTE();

            // // 测试释放已终止的线程的内存
            // prvCheckTasksWaitingTermination();
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

// static int16_t cmd_func_status_all(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
// {
//     lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
//     lc_cmd_packet_header_t *resp_header = NULL;
//     int8_t                *resp_dat_p = NULL;
//     lc_task_context_t     *task_ctx;
//     uint16_t task_num = CFG_TASK_MAX_NUM;
//     uint16_t db_status;

//     switch (req_header->packet_type)
//     {
//     case LC_CMD_PACKET_TYPE_STATUS:
//         SCMD_CHECK_STATUS();
//         break;

//     case LC_CMD_PACKET_TYPE_DATA:
//         SCMD_RET_STATUS();
//         if (req_header->rw == LC_CMD_RW_READ)
//         {
//             // 响应数据: 任务数量(2字节) + [任务状态(2字节) + 优化类型(1字节) + 调试状态(2字节)] * N
//             MALLOC_RESP_PACKTE(sizeof(uint16_t) + task_num * (sizeof(uint16_t) + sizeof(uint8_t) + sizeof(uint16_t)));
//             stream_write_data(&resp_dat_p, &task_num, sizeof(uint16_t));
//             for (int16_t i = 0; i < task_num; i++)
//             {
//                 task_ctx = &s_task_mgr_p->task[i];
//                 stream_write_data(&resp_dat_p, &task_ctx->status, sizeof(uint16_t));
//                 stream_write_data(&resp_dat_p, task_ctx->optimize, sizeof(uint8_t));
//                 // release模式下调试状态无效
//                 if (*(task_ctx->optimize) == LC_OPTIMIZE_TYPE_DEBUG)
//                 {
//                     db_status = task_ctx->db_ctrl->status;
//                 }
//                 else
//                 {
//                     db_status = LC_DB_STATUS_INVALID;
//                 }
//                 stream_write_data(&resp_dat_p, &db_status, sizeof(uint16_t));
//             }
//             FREE_REQ_PACKTE();
//         }
//         else
//         {
//             return RSLT_ERR_CMD_NOT_SUPPORT;
//         }
//         break;

//     default:
//         return RSLT_ERR_CMD_NOT_SUPPORT;
//     }

//     return RSLT_SUCCESS;
// }

static int16_t cmd_func_reset(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_task_oper_t   *acmd_p = (lc_acmd_task_oper_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            stream_read_data(&req_dat_p, &acmd_p->oper_mode, sizeof(uint16_t));
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_reset(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
//    int16_t              rtn;
    lc_acmd_task_oper_t *acmd_p = (lc_acmd_task_oper_t *)acmd_arg;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        if (acmd_p->oper_mode == LC_CMD_TASK_OPER_SINGLE)
        {
            /*==============================Test==============================*/
            // TEST_IO_TOGGLE(3);
            /*============================Test end============================*/
            return lc_task_stop(header->task_id);
        }
        else
        {
            return lc_task_stop_all(&acmd_p->progress);
        }
    }
}

static int16_t cmd_func_start(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
//    lc_cmd_packet_header_t *resp_header = NULL;
//    int8_t                *resp_dat_p = NULL;
    lc_acmd_task_oper_t   *acmd_p = (lc_acmd_task_oper_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            stream_read_data(&req_dat_p, &acmd_p->oper_mode, sizeof(uint16_t));
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_start(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    int16_t              rtn;
    lc_acmd_task_oper_t *acmd_p = (lc_acmd_task_oper_t *)acmd_arg;
    int8_t              *exec_path_arr[CFG_TASK_MAX_NUM];
    int16_t              i;

    if (header->rw == LC_CMD_RW_READ)
    {
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }
    else
    {
        if (acmd_p->oper_mode == LC_CMD_TASK_OPER_SINGLE)
        {
            // rtn = lc_task_create(header->task_id, interm->task[header->task_id].file_path);
            /*==============================Test==============================*/
            // TEST_IO_TOGGLE(2);
            /*============================Test end============================*/
            rtn = lc_task_create(header->task_id, s_task_mgr_p->task[header->task_id].task_cfg->file_path, LC_TASK_CREATE_STATUS_RUN);
            // if (rtn != RSLT_SUCCESS)
            // {
            //     return rtn;
            // }
            // rtn = lc_task_start(header->task_id);
        }
        else
        {
            for (i = 0; i < CFG_TASK_MAX_NUM; i++)
            {
                // exec_path_arr[i] = interm->task[i].file_path;
                exec_path_arr[i] = s_task_mgr_p->task[i].task_cfg->file_path;
            }
            rtn = lc_task_create_start_all(exec_path_arr, &acmd_p->progress);
        }
        return rtn;
    }
}

static int16_t cmd_func_input_stream(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *resp_dat_p = req_packet + LC_CMD_PACKET_HEADER_LEN;
    int16_t                wr_num;
    uint16_t               actl_wr_num;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        else
        {
            stream_read_data(&req_dat_p, &wr_num, sizeof(uint16_t));
            // actl_wr_num = fwrite(req_dat_p, 1, wr_num, stdin);
            actl_wr_num = write_dat_to_stdin(req_dat_p, wr_num); // 将请求包中数据写入stdin
            stream_write_data(&resp_dat_p, &actl_wr_num, sizeof(int16_t));
            WRITE_RESP_DAT_LEN(sizeof(int16_t));
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_output_stream(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    uint16_t                rd_num;
    uint16_t                actl_rd_num;


    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            stream_read_data(&req_dat_p, &rd_num, sizeof(uint16_t));

            MALLOC_RESP_PACKTE(sizeof(uint16_t) + rd_num);
            // actl_rd_num = fread(resp_dat_p + sizeof(uint16_t), 1, rd_num, stdout);
            actl_rd_num = read_dat_from_stdout(resp_dat_p + sizeof(uint16_t), rd_num); // 将stdout中数据写入响应包
            stream_write_data(&resp_dat_p, &actl_rd_num, sizeof(uint16_t));
            FREE_REQ_PACKTE();
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_error_stream(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    uint16_t                rd_num;
    uint16_t                actl_rd_num;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            stream_read_data(&req_dat_p, &rd_num, sizeof(uint16_t));

            MALLOC_RESP_PACKTE(sizeof(uint16_t) + rd_num);
            // actl_rd_num = fread(resp_dat_p + sizeof(uint16_t), 1, rd_num, stderr);
            actl_rd_num = read_dat_from_stderr(resp_dat_p + sizeof(uint16_t), rd_num); // 将stderr中数据写入响应包
            stream_write_data(&resp_dat_p, &actl_rd_num, sizeof(uint16_t));
            FREE_REQ_PACKTE();
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_appout_stream(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    uint16_t                rd_num;
    uint16_t                actl_rd_num;


    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            stream_read_data(&req_dat_p, &rd_num, sizeof(uint16_t));

            MALLOC_RESP_PACKTE(sizeof(uint16_t) + rd_num);
            // actl_rd_num = fread(resp_dat_p + sizeof(uint16_t), 1, rd_num, s_task_mgr_p->task[req_header->task_id].out_fp);
            // int fret = ferror(s_task_mgr_p->task[req_header->task_id].out_fp); // 问题：使用文件方式只能成功读取缓冲区所有数据一次，后续读取返回0个数据
            actl_rd_num = read_dat_from_appout(req_header->task_id, resp_dat_p + sizeof(uint16_t), rd_num); // 将appout中数据写入响应包
            stream_write_data(&resp_dat_p, &actl_rd_num, sizeof(uint16_t));
            FREE_REQ_PACKTE();
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_global_var(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    uint8_t                 var_type;
    uint16_t                var_id;
    uint16_t                rd_num;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        stream_read_data(&req_dat_p, &var_type, sizeof(uint8_t));
        stream_read_data(&req_dat_p, &var_id, sizeof(uint16_t));
        stream_read_data(&req_dat_p, &rd_num, sizeof(uint16_t));
        if (var_type != LC_CMD_GLOBAL_VAR_TYPE_INT && var_type != LC_CMD_GLOBAL_VAR_TYPE_REAL)
        {
            return RSLT_ERR_INVALID_PARAM;
        }
        if (var_id + rd_num > CFG_GLOBAL_VAR_MAX_NUM)
        {
            return RSLT_ERR_OUT_OF_RANGE;
        }

        if (req_header->rw == LC_CMD_RW_READ)
        {
            if (var_type == LC_CMD_GLOBAL_VAR_TYPE_INT)
            {
                MALLOC_RESP_PACKTE(rd_num * sizeof(int32_t));
                stream_write_data(&resp_dat_p, &global_var_int[var_id], rd_num * sizeof(int32_t));
            }
            else
            {
                MALLOC_RESP_PACKTE(rd_num * sizeof(double));
                stream_write_data(&resp_dat_p, &global_var_real[var_id], rd_num * sizeof(double));
            }
            FREE_REQ_PACKTE();
        }
        else
        {
            if (var_type == LC_CMD_GLOBAL_VAR_TYPE_INT)
            {
                stream_read_data(&req_dat_p, &global_var_int[var_id], rd_num * sizeof(int32_t));
            }
            else
            {
                stream_read_data(&req_dat_p, &global_var_real[var_id], rd_num * sizeof(double));
            }
            WRITE_RESP_DAT_LEN(0);
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_log_en(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    uint8_t                log_en;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            MALLOC_RESP_PACKTE(sizeof(uint8_t));
            log_en = get_log_en();
            stream_write_data(&resp_dat_p, &log_en, sizeof(uint8_t));
            FREE_REQ_PACKTE();
        }
        else
        {
            stream_read_data(&req_dat_p, &log_en, sizeof(uint8_t));
            set_log_en(log_en);
            WRITE_RESP_DAT_LEN(0);
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}


static int16_t cmd_func_optimize(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_acmd_optimize_t    *acmd_p = (lc_acmd_optimize_t *)acmd_arg;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            MALLOC_RESP_PACKTE(sizeof(uint8_t));
            stream_write_data(&resp_dat_p, &acmd_p->optimize, sizeof(uint8_t));
            FREE_REQ_PACKTE();
        }
        else
        {
        }

        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();
        if (req_header->rw == LC_CMD_RW_READ)
        {
        }
        else
        {
            stream_read_data(&req_dat_p, &acmd_p->optimize, sizeof(uint8_t));
        }
        ACMD_START_EXEC();
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_optimize(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    // int16_t              rtn;
    lc_acmd_optimize_t *acmd_p = (lc_acmd_optimize_t *)acmd_arg;

    if (header->rw == LC_CMD_RW_READ)
    {
        acmd_p->optimize = *(s_task_mgr_p->task[0].optimize);
    }
    else
    {
        if (acmd_p->optimize == LC_OPTIMIZE_TYPE_DEBUG)
        {
            lc_task_set_optimize_debug();
        }
        else
        {
            lc_task_set_optimize_release();
        }
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_debug_status(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    uint16_t              num;
    uint16_t              oper_mode;
    lc_task_context_t     *task_ctx;

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        SCMD_CHECK_STATUS();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        SCMD_RET_STATUS();
        if (req_header->rw == LC_CMD_RW_READ)
        {
            stream_read_data(&req_dat_p, &oper_mode, sizeof(uint16_t));
            if (oper_mode == LC_CMD_TASK_OPER_SINGLE)
            {
                // 获取指定任务的调试状态
                task_ctx = &s_task_mgr_p->task[req_header->task_id];
                MALLOC_RESP_PACKTE(sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &task_ctx->db_ctrl->status, sizeof(uint16_t));
            }
            else
            {
                // 获取所有任务的调试状态
                num = CFG_TASK_MAX_NUM;
                MALLOC_RESP_PACKTE(sizeof(uint16_t) + num * sizeof(uint16_t));
                stream_write_data(&resp_dat_p, &num, sizeof(uint16_t));
                for (int16_t i = 0; i < num; i++)
                {
                    stream_write_data(&resp_dat_p, &s_task_mgr_p->task[i].db_ctrl->status, sizeof(uint16_t));
                }
            }
            FREE_REQ_PACKTE();
        }
        else
        {
            return RSLT_ERR_CMD_NOT_SUPPORT;
        }
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t cmd_func_debug_cmd(int8_t *req_packet, lc_cmd_interm_t *interm, void *acmd_arg, int8_t **resp_packet)
{
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;
//    int8_t                *req_dat_p  = req_packet + LC_CMD_PACKET_HEADER_LEN;
    lc_cmd_packet_header_t *resp_header = NULL;
    int8_t                *resp_dat_p = NULL;
    lc_acmd_debug_cmd_t   *acmd_p = (lc_acmd_debug_cmd_t *)acmd_arg;
    lc_task_context_t     *task_ctx = &s_task_mgr_p->task[req_header->task_id];
    uint16_t len;
    UNUSED(resp_dat_p);

    switch (req_header->packet_type)
    {
    case LC_CMD_PACKET_TYPE_STATUS:
        ACMD_CHECK_STATUS();

        *resp_packet = acmd_p->cmd_resp;
        acmd_p->cmd_resp = NULL;
        resp_header = (lc_cmd_packet_header_t *)*resp_packet;
        // 复制请求数据包的头信息，但保留响应数据包的长度
        len = resp_header->dat_len;
        memcpy(resp_header, req_header, LC_CMD_PACKET_HEADER_LEN);
        WRITE_RESP_DAT_LEN(len);

        FREE_REQ_PACKTE();
        break;

    case LC_CMD_PACKET_TYPE_DATA:
        ACMD_IS_BUSY();

        // // 刷新任务状态，检查任务是否被阻塞
        // lc_task_refresh_status(req_header->task_id);
        // if (task_ctx->status == LC_TASK_STATE_BLOCK)
        // {
        //     // 任务被阻塞，立即返回
        //     return RSLT_ERR_TASK_BLOCKED;
        // }
        // else if (task_ctx->status != LC_TASK_STATE_RUN)
        if (task_ctx->status != LC_TASK_STATE_RUN)
        {
            // 任务未运行，不处理调试命令
            return RSLT_ERR_TASK_NOT_RUNNING;
        }

        // 任务优化等级非Debug，不处理调试命令
        if (*(task_ctx->optimize) != LC_OPTIMIZE_TYPE_DEBUG)
        {
            return RSLT_ERR_TASK_NO_DEBUG_INFO;
        }

        // 直接将数据包转移至debug模块解析，不进行内存管理
        acmd_p->cmd_req = req_packet;

        ACMD_START_EXEC();

        MALLOC_RESP_PACKTE(0);
        break;

    default:
        return RSLT_ERR_CMD_NOT_SUPPORT;
    }

    return RSLT_SUCCESS;
}

static int16_t acmd_func_debug_cmd(lc_cmd_packet_header_t *header, void *acmd_arg, lc_cmd_interm_t *interm)
{
    lc_acmd_debug_cmd_t *acmd_p = (lc_acmd_debug_cmd_t *)acmd_arg;
    lc_task_context_t   *task_ctx = &s_task_mgr_p->task[header->task_id];

    do // 释放上次响应数据包的内存与清除队列中已有响应数据包
    {
        if (acmd_p->cmd_resp != NULL)
        {
            free(acmd_p->cmd_resp);
            acmd_p->cmd_resp = NULL;
        }
    }
    while (lc_db_rece_from_resp(header->task_id, &acmd_p->cmd_resp, 0) == pdPASS);

    // 将数据传入指定任务的请求指令队列
    if (lc_db_send_to_req(header->task_id, &acmd_p->cmd_req, 0) == pdPASS)
    {
        int16_t k = 10;
        while (k--)
        {
            // // 设置钩子模块为全模式，以便尽快处理请求指令
            // lc_task_set_hook_immediate(task_ctx);

            // 从指定任务的响应指令队列中获取数据
            if (lc_db_rece_from_resp(header->task_id, &acmd_p->cmd_resp, pdMS_TO_TICKS(10)) == pdPASS)
            {
                if (acmd_p->cmd_resp != NULL)
                {
                    // 校验命令ID不一致则释放内存并继续循环
                    if (((lc_cmd_packet_header_t *)acmd_p->cmd_resp)->cmd_id != header->cmd_id)
                    {
                        free(acmd_p->cmd_resp);
                        acmd_p->cmd_resp = NULL;
                        continue;
                    }
                    else
                    {
                        int16_t rtn = ((lc_cmd_packet_header_t *)acmd_p->cmd_resp)->result;
                        if (rtn != RSLT_SUCCESS)
                        {
                            free(acmd_p->cmd_resp);
                            acmd_p->cmd_resp = NULL;
                        }
                        return rtn;
                    }
                }
                else
                {
                    return RSLT_ERR_MALLOC_MEM;
                }
            }
            else
            {
                // // 刷新任务状态，检查任务是否被异步
                // lc_task_refresh_status(header->task_id);
                // if (task_ctx->status == LC_TASK_STATE_BLOCK)
                // {
                //     // 任务被异步，直接返回，避免线程长时间等待
                //     return RSLT_ERR_TASK_BLOCKED;
                // }
                // else if (task_ctx->status != LC_TASK_STATE_RUN)
                // {
                //     // 任务已停止
                //     return RSLT_ERR_TASK_NOT_RUNNING;
                // }
                if (task_ctx->status != LC_TASK_STATE_RUN)
                {
                    // 任务已停止
                    return RSLT_ERR_TASK_NOT_RUNNING;
                }

                // // 超时则返回
                // return RSLT_ERR_TIMEOUT;
            }
        }
        return RSLT_ERR_TIMEOUT;
    }
    else
    {
        // 无法加入请求队列则释放内存
        free(acmd_p->cmd_req);
        acmd_p->cmd_req = NULL;

        return RSLT_ERR_NO_SPACE;
    }
}

/**********************************************************************************************/


static void init_cmd_structure()
{
    lc_com_init();
    memset(&s_cmd, 0, LC_CMD_STCLEN);

    s_cmd.handler_cb[LC_CMD_ID_ATTRIBUTE]                   = cmd_func_attribute;
    s_cmd.acmd_handler_cb[LC_CMD_ID_ATTRIBUTE]              = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_ATTRIBUTE]                     = NULL;

    s_cmd.handler_cb[LC_CMD_ID_RTOS_RESOURCE]               = cmd_func_rtos_resource;
    s_cmd.acmd_handler_cb[LC_CMD_ID_RTOS_RESOURCE]          = acmd_func_rtos_resource;
    s_cmd.acmd_arg[LC_CMD_ID_RTOS_RESOURCE]                 = calloc(1, sizeof(lc_acmd_rtos_resource_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_RTOS_RESOURCE])   = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_TASK_RESOURCE]               = cmd_func_task_resource;
    s_cmd.acmd_handler_cb[LC_CMD_ID_TASK_RESOURCE]          = acmd_func_task_resource;
    s_cmd.acmd_arg[LC_CMD_ID_TASK_RESOURCE]                 = calloc(1, sizeof(lc_acmd_task_resource_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_TASK_RESOURCE])   = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_FILESYS_INFO]                = cmd_func_filesys_info;
    s_cmd.acmd_handler_cb[LC_CMD_ID_FILESYS_INFO]           = acmd_func_filesys_info;
    s_cmd.acmd_arg[LC_CMD_ID_FILESYS_INFO]                  = calloc(1, sizeof(lc_acmd_filesys_info_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_FILESYS_INFO])    = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_FILESYS_FORMAT]              = cmd_func_filesys_format;
    s_cmd.acmd_handler_cb[LC_CMD_ID_FILESYS_FORMAT]         = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_FILESYS_FORMAT]                = NULL;

    s_cmd.handler_cb[LC_CMD_ID_DIR_LIST]                    = cmd_func_dir_list;
    s_cmd.acmd_handler_cb[LC_CMD_ID_DIR_LIST]               = acmd_func_dir_list;
    s_cmd.acmd_arg[LC_CMD_ID_DIR_LIST]                      = calloc(1, sizeof(lc_acmd_dir_list_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_DIR_LIST])        = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_FILE_ATTRIBUTE]              = cmd_func_file_attribute;
    s_cmd.acmd_handler_cb[LC_CMD_ID_FILE_ATTRIBUTE]         = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_FILE_ATTRIBUTE]                = NULL;

    s_cmd.handler_cb[LC_CMD_ID_CREATE_DIR]                  = cmd_func_create_dir;
    s_cmd.acmd_handler_cb[LC_CMD_ID_CREATE_DIR]             = acmd_func_create_dir;
    s_cmd.acmd_arg[LC_CMD_ID_CREATE_DIR]                    = calloc(1, sizeof(lc_acmd_create_dir_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_CREATE_DIR])      = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_DEL_DIR]                     = cmd_func_del_dir;
    s_cmd.acmd_handler_cb[LC_CMD_ID_DEL_DIR]                = acmd_func_del_dir;
    s_cmd.acmd_arg[LC_CMD_ID_DEL_DIR]                       = calloc(1, sizeof(lc_acmd_del_dir_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_DEL_DIR])         = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_CHECK_FILE]                  = cmd_func_check_file;
    s_cmd.acmd_handler_cb[LC_CMD_ID_CHECK_FILE]             = acmd_func_check_file;
    s_cmd.acmd_arg[LC_CMD_ID_CHECK_FILE]                    = calloc(1, sizeof(lc_acmd_check_file_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_CHECK_FILE])      = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_OPEN_FILE]                   = cmd_func_open_file;
    s_cmd.acmd_handler_cb[LC_CMD_ID_OPEN_FILE]              = acmd_func_open_file;
    s_cmd.acmd_arg[LC_CMD_ID_OPEN_FILE]                     = calloc(1, sizeof(lc_acmd_open_file_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_OPEN_FILE])       = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_CLOSE_FILE]                  = cmd_func_close_file;
    s_cmd.acmd_handler_cb[LC_CMD_ID_CLOSE_FILE]             = acmd_func_close_file;
    s_cmd.acmd_arg[LC_CMD_ID_CLOSE_FILE]                    = calloc(1, sizeof(lc_acmd_close_file_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_CLOSE_FILE])      = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_RW_FILE]                     = cmd_func_rw_file;
    s_cmd.acmd_handler_cb[LC_CMD_ID_RW_FILE]                = acmd_func_rw_file;
    s_cmd.acmd_arg[LC_CMD_ID_RW_FILE]                       = calloc(1, sizeof(lc_acmd_rw_file_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_RW_FILE])         = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_DEL_FILE]                    = cmd_func_del_file;
    s_cmd.acmd_handler_cb[LC_CMD_ID_DEL_FILE]               = acmd_func_del_file;
    s_cmd.acmd_arg[LC_CMD_ID_DEL_FILE]                      = calloc(1, sizeof(lc_acmd_del_file_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_DEL_FILE])        = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_ENTRY]                       = cmd_func_entry;
    s_cmd.acmd_handler_cb[LC_CMD_ID_ENTRY]                  = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_ENTRY]                         = NULL;

    s_cmd.handler_cb[LC_CMD_ID_START_MODE]                  = cmd_func_start_mode;
    s_cmd.acmd_handler_cb[LC_CMD_ID_START_MODE]             = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_START_MODE]                    = NULL;

    s_cmd.handler_cb[LC_CMD_ID_SYN_DATA]                    = cmd_func_syn_data;
    s_cmd.acmd_handler_cb[LC_CMD_ID_SYN_DATA]               = acmd_func_syn_data;
    s_cmd.acmd_arg[LC_CMD_ID_SYN_DATA]                      = calloc(1, sizeof(lc_acmd_syn_data_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_SYN_DATA])        = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_STATUS]                      = cmd_func_status;
    s_cmd.acmd_handler_cb[LC_CMD_ID_STATUS]                 = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_STATUS]                        = NULL;

    s_cmd.handler_cb[LC_CMD_ID_RESET]                       = cmd_func_reset;
    s_cmd.acmd_handler_cb[LC_CMD_ID_RESET]                  = acmd_func_reset;
    s_cmd.acmd_arg[LC_CMD_ID_RESET]                         = calloc(1, sizeof(lc_acmd_task_oper_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_RESET])           = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_START]                       = cmd_func_start;
    s_cmd.acmd_handler_cb[LC_CMD_ID_START]                  = acmd_func_start;
    s_cmd.acmd_arg[LC_CMD_ID_START]                         = calloc(1, sizeof(lc_acmd_task_oper_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_START])           = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_INPUT_STREAM]                = cmd_func_input_stream;
    s_cmd.acmd_handler_cb[LC_CMD_ID_INPUT_STREAM]           = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_INPUT_STREAM]                  = NULL;

    s_cmd.handler_cb[LC_CMD_ID_OUTPUT_STREAM]               = cmd_func_output_stream;
    s_cmd.acmd_handler_cb[LC_CMD_ID_OUTPUT_STREAM]          = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_OUTPUT_STREAM]                 = NULL;

    s_cmd.handler_cb[LC_CMD_ID_ERROR_STREAM]                = cmd_func_error_stream;
    s_cmd.acmd_handler_cb[LC_CMD_ID_ERROR_STREAM]           = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_ERROR_STREAM]                  = NULL;

    s_cmd.handler_cb[LC_CMD_ID_APPOUT_STREAM]               = cmd_func_appout_stream;
    s_cmd.acmd_handler_cb[LC_CMD_ID_APPOUT_STREAM]          = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_APPOUT_STREAM]                 = NULL;

    s_cmd.handler_cb[LC_CMD_ID_GLOBAL_VAR]                  = cmd_func_global_var;
    s_cmd.acmd_handler_cb[LC_CMD_ID_GLOBAL_VAR]             = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_GLOBAL_VAR]                    = NULL;

    s_cmd.handler_cb[LC_CMD_ID_LOG_EN]                      = cmd_func_log_en;
    s_cmd.acmd_handler_cb[LC_CMD_ID_LOG_EN]                 = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_LOG_EN]                        = NULL;

    // s_cmd.handler_cb[LC_CMD_ID_STATUS_ALL]                  = cmd_func_status_all;
    // s_cmd.acmd_handler_cb[LC_CMD_ID_STATUS_ALL]             = NULL;
    // s_cmd.acmd_arg[LC_CMD_ID_STATUS_ALL]                    = NULL;

    s_cmd.handler_cb[LC_CMD_ID_OPTIMIZE]                    = cmd_func_optimize;
    s_cmd.acmd_handler_cb[LC_CMD_ID_OPTIMIZE]               = acmd_func_optimize;
    s_cmd.acmd_arg[LC_CMD_ID_OPTIMIZE]                      = calloc(1, sizeof(lc_acmd_optimize_t));
    *(int16_t *)(s_cmd.acmd_arg[LC_CMD_ID_OPTIMIZE])        = RSLT_ERR_CMD_IDLE;

    s_cmd.handler_cb[LC_CMD_ID_DEBUG_STATUS]                = cmd_func_debug_status;
    s_cmd.acmd_handler_cb[LC_CMD_ID_DEBUG_STATUS]           = NULL;
    s_cmd.acmd_arg[LC_CMD_ID_DEBUG_STATUS]                  = NULL;

    for (int16_t i = LC_CMD_DEBUG_ID_START; i <= LC_CMD_DEBUG_ID_END; i++)
    {
        s_cmd.handler_cb[i]                  = cmd_func_debug_cmd;
        s_cmd.acmd_handler_cb[i]             = acmd_func_debug_cmd;
        s_cmd.acmd_arg[i]                    = calloc(1, sizeof(lc_acmd_debug_cmd_t));
        *(int16_t *)(s_cmd.acmd_arg[i])      = RSLT_ERR_CMD_IDLE;
    }

    list_init(&s_cmd.interm.fd_list, 3);

    s_cmd.interm.acmd_queue                            = xQueueCreate(20, sizeof(lc_cmd_packet_header_t));
}

// static uint16_t check_sum_calc(uint16_t *dat, uint16_t len)
// {
//     uint16_t check_sum = 0;

//     for (i = 0; i < len; i++)
//     {
//         check_sum += *dat_p;
//         dat++;
//     }

//     return check_sum;
// }

// static int16_t cmd_frame_valid(lc_cmd_frame_t *frame, uint16_t len)
// {
//     //    uint16_t check_sum;
//     //    uint16_t calc_check_sum;
//     lc_cmd_packet_header_t *header = &frame->header;
//     //    int16_t i;

//     if (header->frag_en)
//     {
//         if (LC_CMD_PACKET_HEADER_LEN + LC_CMD_FRAG_HEADER_LEN + header->dat_len > len)
//         {
//             return RSLT_ERR_DATA_SIZE_ILLEGAL;
//         }
//     }
//     else
//     {
//         if (LC_CMD_PACKET_HEADER_LEN + header->dat_len > len)
//         {
//             return RSLT_ERR_DATA_SIZE_ILLEGAL;
//         }
//     }

//     // check_sum = header->check_sum;
//     // header->check_sum = 0;
//     // calc_check_sum = check_sum_calc((uint16_t *)frame, len);
//     // if (calc_check_sum == check_sum)
//     // {
//     //     return RSLT_SUCCESS;
//     // }
//     // else
//     // {
//     //     return RSLT_ERR_CHECK;
//     // }

//     return RSLT_SUCCESS;
// }

static int16_t cmd_handler_inner(lc_cmd_t *cmd, int8_t *req_packet, uint16_t req_len, int8_t **resp_packet)
{
//    int16_t rtn = RSLT_SUCCESS;
    lc_cmd_packet_header_t *req_header = (lc_cmd_packet_header_t *)req_packet;;

    if (req_len < LC_CMD_PACKET_HEADER_LEN || req_len < LC_CMD_PACKET_HEADER_LEN + req_header->dat_len)
    {
        return RSLT_ERR_DATA_SIZE_ILLEGAL;
    }
    if (req_header->cmd_id >= LC_CMD_ID_MAX || cmd->handler_cb[req_header->cmd_id] == NULL)
    {
        return RSLT_ERR_CMD_NOT_EXIST;
    }
    if (req_header->task_id >= CFG_TASK_MAX_NUM)
    {
        return RSLT_ERR_CMD_TASK_NOT_EXIST;
    }
    if (req_header->rsvd != 0)
    {
        return RSLT_ERR_DATA_INCORRECT;
    }

    return cmd->handler_cb[req_header->cmd_id](req_packet, &cmd->interm, cmd->acmd_arg[req_header->cmd_id], resp_packet);
}

static int16_t cmd_handler(lc_cmd_t *cmd, int8_t *req_packet, uint16_t req_len, int8_t **resp_packet)
{
    int16_t rtn;

    // 约定若 *resp_packet 未分配内存，那在cmd_handler_inner处理中req_packet不被释放
    // 为避免多次内存申请以及内存拷贝，resp_packet延用req_packet的内存来返回响应数据包
    rtn = cmd_handler_inner(cmd, req_packet, req_len, resp_packet);
    if (*resp_packet == NULL)
    {
        // 若resp_packet为NULL, 则将req_packet用作resp_packet来返回响应数据包
        *resp_packet = req_packet;
    }
    if (rtn != RSLT_SUCCESS)
    {
        ((lc_cmd_packet_header_t *)(*resp_packet))->dat_len = 0;
    }
    ((lc_cmd_packet_header_t *)(*resp_packet))->result = rtn;

    return rtn;
}

static void frag_handler(lc_cmd_t *cmd)
{
    int16_t                rtn;
    // lc_cmd_frame_t        *frame     = &cmd->frame;
    // lc_cmd_packet_header_t *header    = &frame->header;
    // uint16_t              *frame_len = &cmd->frame_len;

    static lc_cmd_frag_info_t s_frag_info = {0};
    static int8_t *s_req_packet = NULL;
    static int8_t *s_resp_packet = NULL;
    lc_cmd_frag_t frag = {0};
    uint16_t frag_len = 0;
    lc_cmd_frag_header_t *header = &frag.header;
    uint16_t packet_len;

    DEBUG_READ_BUFF_CHAR(s_req_packet_w, s_req_packet, 100);
    DEBUG_READ_BUFF_CHAR(s_resp_packet_w, s_resp_packet, 100);

    // 监听分片数据包
    while (1)
    {
        rtn = lc_com_rece((int8_t *)&frag, LC_CMD_FRAG_LEN, &frag_len);
        if (rtn == RSLT_SUCCESS)
        {
            break;
        }

        // 获取不到请求数据包时让出CPU，避免占用过多CPU资源
        _pthread_sleepms(1);
    }

    // 检查分片数据长度
    if (frag_len < LC_CMD_FRAG_HEADER_LEN || header->cur_len > LC_CMD_FRAG_DAT_MAX_LEN || \
    (header->rw == LC_CMD_FRAG_RW_WRITE && frag_len < LC_CMD_FRAG_HEADER_LEN + header->cur_len))
    {
        return ;
    }

    if (header->rsvd != 0)
    {
        return ;
    }

    if (header->frame_idx == 0)
    {
        if (header->offset != 0)
        {
            return ;
        }
        s_frag_info.message_id = header->message_id;
        s_frag_info.frame_num = header->frame_num;
        s_frag_info.prev_idx = 0;
        s_frag_info.total_len = header->total_len;
    }
    else
    {
        // 检查信息id是否一致
        if (s_frag_info.message_id != header->message_id)
        {
            return ;
        }
        // 读取分片数据时首帧无法明确帧总数，需从响应第二帧获取帧总数
        if (s_frag_info.frame_num == LC_CMD_UNKNOWN_FRAME_NUM && header->frame_idx == 1)
        {
            s_frag_info.frame_num = header->frame_num;
        }
        // 检查帧号合法性
        if (((s_frag_info.prev_idx != header->frame_idx) && (s_frag_info.prev_idx + 1 != header->frame_idx)) || \
        (s_frag_info.frame_num != LC_CMD_UNLIMITED_FRAME_NUM && s_frag_info.frame_num <= header->frame_idx))
        {
            return ;
        }
    }

    // 检查数据总长度
    if (header->offset + header->cur_len > s_frag_info.total_len)
    {
        return ;
    }

    if (header->rw == LC_CMD_FRAG_RW_WRITE)
    {

        if (header->frame_idx == 0)
        {
            if (s_req_packet != NULL)
            {
                // 上次分片数据包未接收完成，直接丢弃
                free(s_req_packet);
                s_req_packet = NULL;
            }

            // 分配空间存放新的数据包
            s_req_packet = malloc(header->total_len);
        }

        if (s_req_packet == NULL)
        {
            return ;
        }

        memcpy(s_req_packet + header->offset, &frag.dat, header->cur_len);

        // 发送应答分片数据包
        while (1)
        {
            rtn = lc_com_send((int8_t *)&frag, LC_CMD_FRAG_HEADER_LEN);
            if (rtn == RSLT_SUCCESS)
            {
                break;
            }
        }

        // 判断数据完整
        if (s_frag_info.frame_num - 1 == header->frame_idx && s_frag_info.total_len == header->offset + header->cur_len)
        {
            if (s_resp_packet != NULL)
            {
                // 若上次响应数据未发送完，强势释放内存
                free(s_resp_packet);
                s_resp_packet = NULL;
            }
            cmd_handler(cmd, s_req_packet, s_frag_info.total_len, &s_resp_packet);
            // 内存释放由指令处理来释放
            s_req_packet = NULL;
        }
    }
    else
    {
        // 检查是否存在响应数据
        if (s_resp_packet == NULL)
        {
            return ;
        }

        packet_len = ((lc_cmd_packet_header_t *)s_resp_packet)->dat_len + LC_CMD_PACKET_HEADER_LEN;

        if (header->frame_idx == 0)
        {
            // 返回实际数据长度
            s_frag_info.total_len = header->total_len = packet_len;
            if (header->cur_len > packet_len)
            {
                header->cur_len = packet_len;
            }
            if (header->cur_len > LC_CMD_FRAG_DAT_MAX_LEN)
            {
                header->cur_len = LC_CMD_FRAG_DAT_MAX_LEN;
            }
        }

        memcpy(&frag.dat, s_resp_packet + header->offset, header->cur_len);

        // 发送应答分片数据包
        while (1)
        {
            rtn = lc_com_send((int8_t *)&frag, LC_CMD_FRAG_HEADER_LEN + header->cur_len);
            if (rtn == RSLT_SUCCESS)
            {
                break;
            }
        }

        // 检查响应数据完成发送
        // if (s_frag_info.frame_num - 1 == header->frame_idx && s_frag_info.total_len == header->offset + header->cur_len)
        if (s_frag_info.total_len == header->offset + header->cur_len)
        {
            // 释放响应数据的内存
            free(s_resp_packet);
            s_resp_packet = NULL;
        }
    }

    // 更新帧号
    s_frag_info.prev_idx = header->frame_idx;

}


static void *async_cmd_thread_start(void *arg);

uint32_t     t1_index  = 0;
uint32_t     t2_index  = 0;

//static bool  s_send_en = 0;

static void *cmd_thread_start(void *arg)
{
    lc_cmd_t *cmd = (lc_cmd_t *)arg;

    while (1)
    {
        t1_index++;
        // /*==============================Test==============================*/
        // TEST_IO_HIGH(3);
        // /*============================Test end============================*/
        frag_handler(cmd);
        // /*==============================Test==============================*/
        // TEST_IO_LOW(3);
        // /*============================Test end============================*/
    }
}

static void *async_cmd_thread_start(void *arg)
{
    int16_t               rtn;
    lc_cmd_t             *cmd = (lc_cmd_t *)arg;
    lc_cmd_packet_header_t header;

    while (1)
    {
        t2_index++;
        if (xQueueReceive(cmd->interm.acmd_queue, &header, portMAX_DELAY) == pdPASS)
        {
            // /*==============================Test==============================*/
            // TEST_IO_HIGH(3);
            // /*============================Test end============================*/
            uint16_t cmd_id = header.cmd_id;
            if (cmd->acmd_handler_cb[cmd_id] != NULL && cmd->acmd_arg[cmd_id] != NULL)
            {
                rtn                                                        = cmd->acmd_handler_cb[cmd_id](&header, cmd->acmd_arg[cmd_id], &cmd->interm); // 执行对应的异步指令处理函数
                ((lc_acmd_exec_result_t *)(cmd->acmd_arg[cmd_id]))->result = rtn;
            }
            // /*==============================Test==============================*/
            // TEST_IO_LOW(3);
            // /*============================Test end============================*/
        }
    }
}

/**********************
 *  GLOBAL FUNCTIONS
 **********************/
int16_t lc_cmd_init(struct lc_task_handle *task_handle_p)
{
    int16_t        rtn;
    pthread_t      cmd_pth_id;
    pthread_t      acmd_pth_id;
    pthread_attr_t attr;

    s_task_mgr_p = task_handle_p;

    init_cmd_structure();

    // Init thread attributes
    pthread_attr_init(&attr);

    // Create cmd thread
    pthread_attr_setname(&attr, "CmdThread");
    rtn = pthread_create(&cmd_pth_id, &attr, cmd_thread_start, &s_cmd);
    if (rtn)
    {
        rtn = RSLT_ERR_CMD_TASK_CREATE_FAIL;
    }

    // Create block cmd thread
    pthread_attr_setname(&attr, "ACmdThread");
    rtn = pthread_create(&acmd_pth_id, &attr, async_cmd_thread_start, &s_cmd);
    if (rtn)
    {
        rtn = RSLT_ERR_CMD_TASK_CREATE_FAIL;
    }

    return RSLT_SUCCESS;
}
