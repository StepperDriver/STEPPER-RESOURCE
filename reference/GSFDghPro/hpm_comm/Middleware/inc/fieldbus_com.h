#ifndef _FIELDBUS_H_
#define _FIELDBUS_H_

#include "d_bsp_api.h"
#include "d_shm_struct.h"
#include "fieldbus_cfg.h"

DRIVER_HEADER

/*=============================================================================
 * 1. 总线类型
 *
 *    仅用于诊断上报 / 日志 / 面板显示。
 *    严禁在业务代码里写 if (type == FIELDBUS_TYPE_ECAT) 这类分支，
 *    一旦出现就说明抽象没做对。
 *===========================================================================*/
typedef enum en_fieldbus_type
{
    FIELDBUS_TYPE_NONE = 0,
    FIELDBUS_TYPE_ECAT,
    FIELDBUS_TYPE_CANOPEN,
    FIELDBUS_TYPE_PROFINET,
    FIELDBUS_TYPE_MODBUS,
    FIELDBUS_TYPE_MAX
} fieldbus_type_en;

/*=============================================================================
 * 2. 与总线无关的统一故障码
 *
 *    上层只认这一套编码。各总线的原始码（EtherCAT AL Status Code、
 *    CANopen EMCY Code ...）通过 fieldbus_get_err_raw() 单独取，
 *    映射表放在各自的实现层，不出现在公共层。
 *===========================================================================*/
typedef enum en_fieldbus_err
{
    FB_ERR_NONE = 0,
    FB_ERR_PDO_MAP_NOT_READY,   /* 原 ERR_PDO_INN_MAP_NO_READY */
    FB_ERR_SYNC_LOST,           /* 原 ERR_PDO_DC_NOSYNC，CANopen SYNC 超时也归此 */
    FB_ERR_WATCHDOG,            /* 原 ERR_WATCHDOG_SM */
    FB_ERR_STATE_DOWNGRADE,     /* 原 ERR_OP_TO_OTHER */
    FB_ERR_LINK_LOST,
    FB_ERR_CFG_INVALID,
    FB_ERR_MAX
} fieldbus_err_en;

/*=============================================================================
 * 3. 链路状态（各总线语义统一后的抽象）
 *===========================================================================*/
typedef enum en_fieldbus_link
{
    FB_LINK_DOWN = 0,   /* 物理断开 */
    FB_LINK_UP,         /* 已连接，未进入过程数据交换 */
    FB_LINK_RUNNING     /* 过程数据交换中：ECAT OP / PN RUN / CANopen Operational */
} fieldbus_link_en;

/*=============================================================================
 * 4. 通用运行态
 *
 *    所有总线共有的数据都放这里。读接口直接访问这些字段，
 *    不经过任何函数指针，可在中断 / 伺服周期内调用。
 *
 *    约定（非常重要）：
 *      每种总线的私有 ctl 结构，第一个成员必须是 fieldbus_ctl_t，
 *      例如 ecat_ctl_t { fieldbus_ctl_t comm_ctl; ... };
 *      这样 &xxx_ctl 可安全地当作 fieldbus_ctl_t * 使用。
 *===========================================================================*/
typedef struct st_fieldbus_ctl
{
    uint16_t all_save_flash_flag;   /* 参数是否需要落 flash */
    uint16_t fieldbus_sts;          /* 统一故障码 fieldbus_err_en，字段名保持不变 */
    uint16_t err_raw;               /* 总线原始码，由实现层填 */
    uint16_t err_cnt;               /* 故障累计次数，便于现场诊断 */
    uint16_t link_state;            /* fieldbus_link_en */
} fieldbus_ctl_t;

struct st_fieldbus_instance;

/*=============================================================================
 * 5. 能力表
 *
 *    只放"各总线做法确实不同"的动作。
 *    凡是能靠 fieldbus_ctl_t 里的统一数据解决的，一律不进这张表。
 *    所有成员都允许为 NULL，公共层会做空指针保护。
 *===========================================================================*/
typedef struct st_fieldbus_api
{
    int16_t (*init) (struct st_fieldbus_instance *p_inst);
    int16_t (*start)(struct st_fieldbus_instance *p_inst);
    int16_t (*stop) (struct st_fieldbus_instance *p_inst);

    /* 周期任务，取代原来直接调用的 EcatSevMachine() */
    int16_t (*poll) (struct st_fieldbus_instance *p_inst);

    /* 故障上报的总线侧副作用：
     *   EtherCAT -> 写 AL Status Code / 0x603F Error Code
     *   CANopen  -> 发 EMCY 报文
     *   Modbus   -> 写状态寄存器
     * code 为统一码，raw 为调用方给出的原始码（0 表示由实现层自行映射） */
    void    (*err_notify)(struct st_fieldbus_instance *p_inst,
                          uint16_t code, uint16_t raw);

    /* 对象访问：ECAT/CANopen 走 SDO，Modbus 走寄存器，PN 走 Record */
    int16_t (*read_obj) (struct st_fieldbus_instance *p_inst,
                         uint16_t idx, uint8_t sub, void *p_buf, uint16_t len);
    int16_t (*write_obj)(struct st_fieldbus_instance *p_inst,
                         uint16_t idx, uint8_t sub, const void *p_buf, uint16_t len);
} fieldbus_api_t;

/*=============================================================================
 * 6. 实例
 *
 *    p_ctl  —— 公共运行态，公共层直接读写，任何人都可以访问
 *    p_impl —— 具体总线实例（如 &g_ecat_instance），只有对应实现层可以 cast
 *
 *    这两个字段过去混在一个 void *ctl 里，是之前语义混乱的根源。
 *===========================================================================*/
typedef struct st_fieldbus_instance
{
    res_device_t          com_dev;
    fieldbus_type_en      type;
    fieldbus_ctl_t       *p_ctl;
    void                 *p_impl;
    const fieldbus_api_t *p_api;
} fieldbus_instance_t;

/*=============================================================================
 * 7. 上层唯一入口
 *
 *    以下函数是业务代码访问现场总线的全部途径，
 *    调用者永远不需要知道当前跑的是哪种总线。
 *===========================================================================*/

/* 绑定 / 初始化 */
void     fieldbus_bind(fieldbus_instance_t *p_inst);
void     fieldbus_init(fieldbus_instance_t *p_inst);
int16_t  fieldbus_start(void);
int16_t  fieldbus_stop(void);
int16_t  fieldbus_poll(void);

/* 故障码：读走公共字段（零分发），写才经过实现层 */
void     fieldbus_set_err(uint16_t code, uint16_t raw);
void     fieldbus_clr_err(void);
uint16_t fieldbus_get_err(void);
uint16_t fieldbus_get_err_raw(void);
uint16_t fieldbus_get_err_cnt(void);

/* 其它通用状态 */
uint16_t fieldbus_get_link_state(void);
void     fieldbus_set_link_state(uint16_t state);
uint16_t fieldbus_get_save_flash_flag(void);
void     fieldbus_set_save_flash_flag(uint16_t flag);

/* 对象访问 */
int16_t  fieldbus_read_obj (uint16_t idx, uint8_t sub, void *p_buf, uint16_t len);
int16_t  fieldbus_write_obj(uint16_t idx, uint8_t sub, const void *p_buf, uint16_t len);

/* 把当前总线状态发布到共享内存供其它核读取。
   已在 fieldbus_poll() 末尾自动调用，一般不需要手动调。
   只在内容变化时才真正写入，心跳除外。 */
void fieldbus_shm_publish(void);

/* 仅供诊断 / 显示使用 */
fieldbus_type_en     fieldbus_get_type(void);
fieldbus_instance_t *fieldbus_get_instance(void);

DRIVER_FOOTER

#endif
