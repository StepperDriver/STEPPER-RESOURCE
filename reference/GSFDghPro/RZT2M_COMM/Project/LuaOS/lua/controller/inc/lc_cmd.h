#ifndef __LC_CMD_H__
#define __LC_CMD_H__

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lc_common.h"
#include "relay_packet.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "su_list.h"


/*********************
 *      DEFINES
 *********************/
#define LC_CMD_FRAG_DAT_MAX_LEN         128
#define LC_CMD_UNKNOWN_FRAME_NUM   0
#define LC_CMD_UNLIMITED_FRAME_NUM 0xFFFF


/**********************
 *      TYPEDEFS
 **********************/
typedef enum
{
    LC_CMD_FRAG_RW_READ  = 0,
    LC_CMD_FRAG_RW_WRITE = 1,
} lc_cmd_frag_rw_t;

typedef struct
{
    uint16_t message_id : 8; // 消息序号
    uint16_t rw         : 1; // 读写使能
    uint16_t rsvd       : 7;
    uint16_t frame_num;
    uint16_t frame_idx;
    uint16_t total_len;
    uint16_t cur_len;
    uint16_t offset;
} lc_cmd_frag_header_t;

typedef struct
{
    lc_cmd_frag_header_t header;
    int8_t dat[LC_CMD_FRAG_DAT_MAX_LEN];
} lc_cmd_frag_t;

typedef enum
{
    LC_CMD_ID_ATTRIBUTE         = 0,
    LC_CMD_ID_RTOS_RESOURCE     = 1,
    LC_CMD_ID_TASK_RESOURCE     = 2,

    LC_CMD_ID_FILESYS_INFO      = 5,
    LC_CMD_ID_FILESYS_FORMAT    = 6,
    LC_CMD_ID_DIR_LIST          = 7,
    LC_CMD_ID_FILE_ATTRIBUTE    = 8,
    LC_CMD_ID_CREATE_DIR        = 9,
    LC_CMD_ID_DEL_DIR           = 10,
    LC_CMD_ID_CHECK_FILE        = 11,
    LC_CMD_ID_OPEN_FILE         = 12,
    LC_CMD_ID_CLOSE_FILE        = 13,
    LC_CMD_ID_RW_FILE           = 14,
    LC_CMD_ID_DEL_FILE          = 15,

    LC_CMD_ID_ENTRY             = 20,
    LC_CMD_ID_START_MODE        = 21,
    LC_CMD_ID_SYN_DATA          = 22,
    LC_CMD_ID_STATUS            = 23,
    LC_CMD_ID_RESET             = 24,
    LC_CMD_ID_START             = 25,
    LC_CMD_ID_INPUT_STREAM      = 26,
    LC_CMD_ID_OUTPUT_STREAM     = 27,
    LC_CMD_ID_ERROR_STREAM      = 28,
    LC_CMD_ID_APPOUT_STREAM     = 29,
    LC_CMD_ID_GLOBAL_VAR        = 30,
    LC_CMD_ID_LOG_EN            = 31,
    // LC_CMD_ID_STATUS_ALL        = 32,

    LC_CMD_ID_OPTIMIZE          = 50,
    LC_CMD_ID_DEBUG_STATUS      = 51,
    LC_CMD_ID_APPEND_BP         = 52,
    LC_CMD_ID_REMOVE_BP         = 53,
    LC_CMD_ID_UPDATE_BP         = 54,
    LC_CMD_ID_GET_BP            = 55,
    LC_CMD_ID_CLEAR_BP          = 56,
    LC_CMD_ID_CONTINUE          = 57,
    LC_CMD_ID_STOP              = 58,
    LC_CMD_ID_STEP_IN           = 59,
    LC_CMD_ID_STEP_OUT          = 60,
    LC_CMD_ID_STEP_OVER         = 61,
    LC_CMD_ID_STACK_INFO        = 62,
    LC_CMD_ID_VAR               = 63,
    LC_CMD_ID_WATCH_VAR         = 64,


    LC_CMD_ID_MAX
} lc_cmd_id_def_t;

#define LC_CMD_DEBUG_ID_START   LC_CMD_ID_APPEND_BP
#define LC_CMD_DEBUG_ID_END     LC_CMD_ID_WATCH_VAR

typedef enum
{
    LC_CMD_RW_READ  = 0,
    LC_CMD_RW_WRITE = 1,
} lc_cmd_rw_t;

typedef enum
{
    LC_CMD_PACKET_TYPE_STATUS = 0, // 读取指令的状态，若为异步指令可携带返回响应的数据
    LC_CMD_PACKET_TYPE_DATA   = 1, // 指令请求类型，携带请求数据
} lc_cmd_packet_type_t;

typedef enum
{
    LC_CMD_STATUS_IDLE    = 0,
    LC_CMD_STATUS_BUSY    = 1,
    LC_CMD_STATUS_SUCCESS = 2,
    LC_CMD_STATUS_FAIL    = 3,
} lc_cmd_status_t;


typedef struct
{
    uint16_t cmd_id         : 10; // 值取之于 lc_cmd_id_def_t 中的定义
    uint16_t task_id        : 5;  // 任务ID
    uint16_t rw             : 1; // 值取之于 lc_cmd_rw_t 中的定义 // 在分片中此字段无效
    uint16_t dat_len;
    // uint16_t frag_en        : 1;
    uint16_t packet_type    : 2; // 值取之于 lc_cmd_packet_type_t 中的定义
    uint16_t status         : 2; // 值取之于 lc_cmd_status_t 中的定义
    uint16_t progress       : 7; // 进度值，0~100
    uint16_t rsvd           : 5;
    int16_t  result;
} lc_cmd_packet_header_t;

// typedef enum
// {
//     LC_CMD_SUPPORT_FRAG_NONE = 0, // 不支持分片的数据包
//     LC_CMD_SUPPORT_FRAG_ONLY = 1, // 仅支持分片的数据包
//     LC_CMD_SUPPORT_FRAG_ALL = 2, // 全支持
// } lc_cmd_support_frag_t;

// #define LC_CMD_FRAG_HEADER_LEN 10

// typedef struct
// {
//     uint16_t frame_num;
//     uint16_t frame_idx;
//     uint16_t total_len;
//     uint16_t cur_len;
//     uint16_t offset;
//     int8_t dat[LC_CMD_DAT_MAX_LEN - LC_CMD_FRAG_HEADER_LEN];
// } lc_cmd_frag_t;

// typedef struct
// {
//     lc_cmd_packet_header_t header;
//     union
//     {
//         lc_cmd_frag_t frag;
//         int8_t dat[LC_CMD_DAT_MAX_LEN];
//     } body;
// } lc_cmd_frame_t;

typedef struct
{
    uint16_t message_id; // 消息序号
    uint16_t frame_num;
    uint16_t prev_idx;
    uint16_t total_len;
    // bool is_completed; // 分片是否完成
} lc_cmd_frag_info_t;

typedef struct
{
    // struct
    // {
    //     int8_t *file_path;
    // } task[CFG_TASK_MAX_NUM];

    QueueHandle_t       acmd_queue; // 异步指令队列，用于启动异步指令的处理

    // FILE               *cur_fp;
    struct list fd_list;

    bool                is_free_packet; // 当前指令数据是否立即释放

    // lc_cmd_frag_info_t frag_info[LC_CMD_ID_MAX];
} lc_cmd_interm_t;

typedef int16_t (*cmd_handler_cb_t)(int8_t *, lc_cmd_interm_t *, void *, int8_t **);
typedef int16_t (*acmd_handler_cb_t)(lc_cmd_packet_header_t *, void *, lc_cmd_interm_t *);

typedef struct
{
    // lc_cmd_frame_t    frame;                          // 指令数据帧
    // uint16_t          frame_len;                      // 帧长度

    lc_cmd_frag_info_t frag_info;                     // 记录分片信息
    // int8_t *resp_packet;
    // int8_t packet_len;

    lc_cmd_interm_t   interm;                         // 中间数据
    cmd_handler_cb_t  handler_cb[LC_CMD_ID_MAX];      // 指令处理函数
    acmd_handler_cb_t acmd_handler_cb[LC_CMD_ID_MAX]; // 异步指令处理函数
    void             *acmd_arg[LC_CMD_ID_MAX];        // 异步指令处理函数的参数
    // lc_cmd_support_frag_t sup_frag[LC_CMD_ID_MAX];    // 分片支持

} lc_cmd_t;


#define LC_CMD_FRAG_HEADER_LEN sizeof(lc_cmd_frag_header_t)
#define LC_CMD_FRAG_LEN sizeof(lc_cmd_frag_t)
#define LC_CMD_PACKET_HEADER_LEN sizeof(lc_cmd_packet_header_t)
// #define LC_CMD_FRAME_STCLEN        sizeof(lc_cmd_frame_t)
#define LC_CMD_STCLEN              sizeof(lc_cmd_t)

#define ACMD_EXEC_RESULT_DEF       volatile int16_t result; uint16_t progress;

typedef enum
{
    LC_CMD_ATTR_TYPE_BASE = 0,
} lc_cmd_attribute_type_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int8_t *resp_packet;
    uint16_t resp_len;
} lc_acmd_rtos_resource_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int8_t *resp_packet;
    uint16_t resp_len;
} lc_acmd_task_resource_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    uint16_t fs_drive_id;
    int8_t volume_label[12];
    uint32_t serial_num;
    uint8_t fs_type;
    uint32_t total_size;
    uint32_t free_size;
} lc_acmd_filesys_info_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int8_t *dir_path;
    uint16_t item_num;
    int8_t *resp_packet;
    uint16_t resp_len;
} lc_acmd_dir_list_t;

typedef enum
{
    LC_CMD_DIR_MODE_NORMAL      = 0,
    LC_CMD_DIR_MODE_RECURSIVE   = 1,
} lc_cmd_dir_mode_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    uint8_t mode;
    int8_t *dir_path;
} lc_acmd_create_dir_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    uint8_t mode;
    int8_t *dir_path;
} lc_acmd_del_dir_t;

#define LC_CMD_CHECK_FILE_DAT_LEN 512

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int8_t *file_path;
    uint8_t md5_hash[16];
    uint8_t read_data[LC_CMD_CHECK_FILE_DAT_LEN];
} lc_acmd_check_file_t;

typedef enum
{
    LC_CMD_OPEN_FILE_MODE_READ        = 0,
    LC_CMD_OPEN_FILE_MODE_WRITE       = 1,
    LC_CMD_OPEN_FILE_MODE_RW          = 2,
    LC_CMD_OPEN_FILE_MODE_WR          = 3,
    LC_CMD_OPEN_FILE_MODE_APPEND      = 4,
    LC_CMD_OPEN_FILE_MODE_APPEND_PLUS = 5,

    LC_CMD_OPEN_FILE_MODE_MAX,
} lc_cmd_open_file_mode_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    uint8_t  mode; // 值取之于 lc_cmd_open_file_mode_t 中的定义
    int8_t  *file_path;
    uint32_t file_size;
    int32_t fd_idx;
} lc_acmd_open_file_t;

#define LC_CMD_CLOSE_ALL_FILES_FD 0xFFFFFFFF // 当关闭文件传入的句柄为该值时，关闭所有已打开的文件

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int32_t fd_idx;
} lc_acmd_close_file_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int32_t fd_idx;
    int8_t   *dat;
    uint32_t offs;
    uint32_t len;
} lc_acmd_rw_file_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int8_t  *file_path;
} lc_acmd_del_file_t;

typedef enum
{
    LC_SYN_TYPE_TASK_CFG = 1,
} lc_syn_data_type_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    uint16_t  type;
} lc_acmd_syn_data_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
} lc_acmd_exec_result_t;

typedef enum
{
    LC_CMD_TASK_OPER_SINGLE = 0,
    LC_CMD_TASK_OPER_ALL    = 1,
} lc_cmd_task_oper_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    uint16_t oper_mode;
} lc_acmd_task_oper_t;

typedef enum
{
    LC_CMD_GLOBAL_VAR_TYPE_INT = 0,
    LC_CMD_GLOBAL_VAR_TYPE_REAL = 1,
} lc_cmd_global_var_type_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    uint8_t optimize;
} lc_acmd_optimize_t;

// typedef struct
// {
//     uint16_t len;
//     uint16_t cmd_id : 10;
//     uint16_t rw     : 1; // 此字段暂时无效，可删除
//     uint16_t rsvd   : 5;
//     int16_t result;

// } lc_debug_com_header_t;

typedef struct
{
    ACMD_EXEC_RESULT_DEF
    int8_t *cmd_req;
    int8_t *cmd_resp;
} lc_acmd_debug_cmd_t;

/**********************
 *  GLOBAL VARIABLES
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/
int16_t lc_cmd_init(struct lc_task_handle *task_handle_p);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
