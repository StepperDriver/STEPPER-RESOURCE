#ifndef __WAVE_RECORD_FLASH_H
#define __WAVE_RECORD_FLASH_H

#include "misc_fsm.h"
#include "SevObjMang.h"
#include "SevTaskSched.h"
#include "BackGround.h"
#include "ServoApp.h"
#include "app_virtual_memory.h"

#ifdef __cplusplus
extern "C"{
#endif


#define WAVE_RECORD_SYS_PARAM_MAX_NUM   (256)
#define WAVE_RECORD_FRAM_MAGIC          (0xA55A)
#define WAVE_RECORD_FRAM_VERSION        (3)
#define WAVE_RECORD_FRAM_COPY_SIZE      (14)   //每副本字节数(6×uint16 + crc16); 双副本共28字节

#pragma pack(1)         //just for iar

//SlotCtrl 位域: 与上位机 uint16 在线格式一致(小端, 位域 LSB 先), 不改变在线字节布局
typedef struct
{
    uint16_t max_groups   : 8;   // bit[7:0]  最大组数
    uint16_t overwrite_en : 1;   // bit[8]    0=写满停止, 1=环形覆写
    uint16_t auto_rearm   : 1;   // bit[9]    0=单发, 1=连续
    uint16_t rsvd         : 6;   // bit[15:10]保留
}slot_ctrl_bits_t;

typedef union
{
    uint16_t          all;
    slot_ctrl_bits_t  bit;
}slot_ctrl_t;

typedef struct WaveRecordInfoHead
{
    uint16_t Type;      //文件类型，用于标识不同的信息类型，目前可能用不到，防止以后使用

    uint16_t Len;       //文件长度信息，用于标识整个黑匣子配置信息的长度，以字节为单位，目前最大4K


    uint16_t Fingerprint; //配置身份指纹(随机非0, 上位机组包时生成; 非校验和——完整性由数据块CRC保证)

    slot_ctrl_t SlotCtrl;  // 槽配置(MaxGroups/OverwriteEn/AutoRearm, 见 slot_ctrl_t)
    uint16_t SlotSizeL; // 每槽空间低16位(字节)
    uint16_t SlotSizeH; // 每槽空间高16位(字节)
    uint16_t WriteLimit; // 写入次数上限(累计group_count到限置write_stopped冻结; 0=不限, 老配置保留字=0天然兼容); 非 FRAM 介质强制 [1, WAVE_RECORD_WRITE_LIMIT_MAX]
    uint16_t Rsvd4;     // 保留

}WaveRecordInfoHead_t;

typedef struct SysParamBit
{
    uint16_t NUM  : 8;  //参数个数上限255(实际受 sSysprm_buf scene 预算限制, 见 _wave_info_init)
    uint16_t Rsvd : 8;  //保留
}SysParamBit_t;

typedef union SysParam
{
    SysParamBit_t bit;  //位域
    uint16_t      all;  //全部信息
}SysParam_t;

typedef struct wave_record_head
{

    tWaveRecordCfg		    cfg;// wave buffer command information
    uint32_t                wave_buff_lth;  // length of wave buffer for use | unit[word]
    uint16_t                samp_div_num;   // sample interval | unit[TS]
    uint16_t                frame_max_num;  // total frame number
    uint16_t                frame_size;     // total frame size of memory
    uint16_t                delay_num;      // delay frame number after trigger

    tWaveRecordOperaCond    opera_cond;     // Operational conditions
    uint64_t                and_or_data;    // and or operational data
    int64_t                 opera_data;     // Operational target data
    uint16_t                wave_sel;       // the index of wave data for operational

}wave_record_head_t;

typedef struct WaveRecordInfo
{

    WaveRecordInfoHead_t Head;  //配置信息头

    SysParam_t           SysP;  //需要保存的系统参数

    wave_record_head_t   RecP;  //黑匣子保存曲线参数

}WaveRecordInfo_t;

//scene 固定系统参数(每槽固定头), 紧凑小端, 按 uint16 字拷进 sysbuf(scence_state ENTER)。
//拷贝字数统一走 WAVE_SCENE_FIXED_WORDS(): Type1 前 7 字, Type2 整个结构体。
typedef struct
{
    uint16_t seconds;        // FINISH 时刻 gTimHms 快照(gWaveRecord.fin_seconds; 不随写盘/pause 延后)
    uint16_t minutes;        // FINISH 时刻快照(gWaveRecord.fin_minutes)
    uint16_t hours_lo;       // FINISH 时刻快照 hours 低16
    uint16_t hours_hi;       // FINISH 时刻快照 hours 高16
    uint16_t fingerprint;    // 配置指纹(同 Head.Fingerprint, 上位机过滤 stale 槽)
    uint16_t trig_num;       // 触发帧号
    uint16_t stop_num;       // 停止帧号
    uint64_t total_frames;   // 自arm起绝对帧数(不随回绕清零, 判回绕/定位最旧帧)
    uint16_t group_id;       // 组序号(=group_count)
    uint64_t sys_time;       // FINISH 时刻系统绝对时间原始值(64位, 现读 FPGA; 格式由系统定义)
    uint16_t reserved[4];    // 预留
}wave_fixed_sysparam_t;

#define WAVE_FIXED_SYSPARAM_TYPE1_WORDS  (7U)   //Type1 = 前7字(sec..stop_num)
#define WAVE_FIXED_SYSPARAM_TYPE2_WORDS  (sizeof(wave_fixed_sysparam_t) / 2U)   //Type2 = 整个结构体
//Type→scene 固定头字数(scence 拷贝/槽预算开销同源)。超上限的 Type 在 _wave_info_init
//合法门即被拒, 不会走到本宏; 固件升级支持新 Type 时才需改这里与 scene 结构体。
#define WAVE_SCENE_FIXED_WORDS(type)     (((type) >= 2U) ? WAVE_FIXED_SYSPARAM_TYPE2_WORDS \
                                                         : WAVE_FIXED_SYSPARAM_TYPE1_WORDS)
#define WAVE_RECORD_MAX_INFO_TYPE        (2U)   //固件支持的 INFO Type 上限(上报 + 合法门同源)

//黑匣子数据存储介质类型(上报用, 上位机据此判断写入上限的意义):
//0=未知, 1=NOR Flash(块擦除有寿命, WriteLimit 上限有保护意义), 2=FRAM/NVRAM(字节写无磨损, 上限可选)。
//换存储介质只改 misc_config.h 的 WAVE_RECORD_STORAGE_TYPE 指向, 上报自动同源。
#define WAVE_RECORD_STORAGE_UNKNOWN      (0U)
#define WAVE_RECORD_STORAGE_NOR_FLASH    (1U)
#define WAVE_RECORD_STORAGE_FRAM_NVRAM   (2U)

//write_limit 介质保护(白名单式): 非 FRAM_NVRAM 介质一律强制 [1, 此上限](_wave_info_init 校验拒绝其余值),
//UNKNOWN/误配 TYPE 也不漏保护; 0=不限/过大=上位机错误配置可磨损介质。FRAM 无磨损免检(0 合法)。
#define WAVE_RECORD_WRITE_LIMIT_MAX     (100U)

typedef		struct	wave_flash_info
{

    uint16_t axis;      // 轴号信息，每一条曲线数据均需要一个轴号
	uint16_t bytes;		// variable storage bytes
	uint16_t ofst;		// variable storage offset
    uint16_t base;      // base addr choose 0：sev 1：aux

    uint16_t rsvd0;
    uint16_t rsvd1;
    uint16_t rsvd2;
    uint16_t rsvd3;
    uint16_t rsvd4;

}wave_flash_info_t;

// typedef struct TestWaveRecordInfo
// {
//     WaveRecordInfoHead_t Head;  //配置信息头
//     SysParam_t           SysP;  //需要保存的系统参数
//     wave_record_head_t   RecP;  //黑匣子保存曲线参数

//     wave_flash_info_t            Info0;  //这个长度是变化的，是根据 系统参数数量+曲线数量决定的，
//                                  //目前刚哥最大的记录曲线数量为16，系统参数最多为255。
//     wave_flash_info_t            Info1;
//     wave_flash_info_t            Info2;
//     wave_flash_info_t            Info3;

// }TestWaveRecordInfo_t;

#pragma pack()         //end pack


typedef struct wave_add_info
{

    uint16_t axis;
    uint16_t addr;

}wave_add_info_t;

typedef struct wave_record_flash_param
{
    uint16_t  num;                      //system number
    uint16_t  sum;                      //wave bytes
    WAVE_INFO inf[WAVE_RECORD_SYS_PARAM_MAX_NUM];	// wave plot variable information
    wave_add_info_t  add_info[WAVE_RECORD_SYS_PARAM_MAX_NUM];

}wave_record_flash_param_t;

enum
{
	SERVO_EVENT_1 = MISC_FSM_EVENT_USER + 0,
	SERVO_EVENT_2 = MISC_FSM_EVENT_USER + 1,
	SERVO_EVENT_3 = MISC_FSM_EVENT_USER + 2,
	SERVO_EVENT_4 = MISC_FSM_EVENT_USER + 3,
	SERVO_EVENT_5 = MISC_FSM_EVENT_USER + 4,
	SERVO_EVENT_6 = MISC_FSM_EVENT_USER + 5,
	SERVO_EVENT_7 = MISC_FSM_EVENT_USER + 6,
	SERVO_EVENT_8 = MISC_FSM_EVENT_USER + 7,
	SERVO_EVENT_9 = MISC_FSM_EVENT_USER + 8,

};




typedef struct wave_record_flash
{
    wave_record_flash_param_t param;

    //fsm
    misc_fsm_t			fsm;			//FSM
    misc_fsm_state_t	idle_state;		//idle
    misc_fsm_state_t	scence_state;	//save the system paramters
    misc_fsm_state_t	verify_state;   //generate crc
    misc_fsm_state_t	erase_state;    //erase
    misc_fsm_state_t	write_state;    //write

    flash_region_head_t wave_head;

    uint16_t Fingerprint;               //当前已装载配置的指纹(=INFO Head.Fingerprint)
    uint8_t flag;                       //整体解析完成标志

    uint8_t scence_flag;                //保存现场标志位
    uint16_t scence_cnt;                //保存现场计数

    uint8_t verify_flag;                //整体生成校验的标志位
    uint8_t verify_sys;                 //生成系统信息校验码标志位
    uint8_t verify_wave;                //生成曲线数据校验码标志位
    uint16_t verify_wave_cnt;           //
    uint16_t verify_wave_num;
    uint16_t verify_wave_rem;
    uint16_t verify_crc;                //校验码

    uint8_t erase_flag;                 //擦除Flash完成标志位
    uint16_t erase_num;
    uint16_t erase_cnt;
    uint32_t erase_block;               //擦除Flash的块大小
    uint32_t erase_addr;
    uint32_t erase_len;

    uint8_t write_flag;                 //写完成标志位
    uint8_t write_head_flag;
    uint8_t write_info_flag;            //写系统信息标志位
    uint8_t write_wave_flag;            //写曲线信息标志位
    uint32_t write_addr;
    uint16_t write_num;
    uint16_t write_rem;
    uint16_t write_cnt;
    uint32_t write_block;               //一次写入的块大小

    uint16_t *sysbuf_pointer;           //保存系统参数的指针

    // === 多组录制 ===
    uint16_t write_index;               // 当前写入槽位索引
    uint16_t group_count;               // 累计已写入组数
    uint16_t write_limit;               // 写入次数上限(=Head.WriteLimit, 0=不限; 到限走 write_stopped 冻结通道)
    uint16_t max_groups;                // 最大录制组数
    uint32_t slot_size;                 // 每槽空间(字节, 可达256KB故用uint32)
    uint8_t  overwrite_en;              // 0=写满停止, 1=环形覆写
    uint8_t  auto_rearm;                // 0=单发(写完不重扳,等外部arm), 1=连续(写完立即re-arm)
    uint8_t  info_type;                 // INFO区Head.Type: 1=7字scene, 2=20字scene(含total_frames/group_id/sys_time), 无Type0
    uint8_t  write_stopped;             // 写满停止标志
    uint8_t  paused;                    // 1=暂停FSM写入(冻结槽位供上位机安全读出), 0=正常
    uint8_t  data_ready;                // 1=上次arm/重启后有新组写完可读(单发"上次是否写完")
    uint16_t fram_last_fingerprint;     // FRAM中已保存的指纹副本(校验FRAM状态是否属当前配置)

    struct
    {
        int16_t (*fp_wave_record_flash_init)(struct wave_record_flash *m_rec);
        int16_t (*fp_wave_record_flash_reset)(struct wave_record_flash *m_rec);
        int16_t (*fp_wave_record_state_machine)(struct wave_record_flash *m_rec);


    }func;

}wave_record_flash_t;


extern wave_record_flash_t gRecFlash;

int16_t wave_record_flash_init(wave_record_flash_t *m_rec);
int16_t wave_record_flash_reset(wave_record_flash_t *m_rec);
int16_t wave_record_state_machine(wave_record_flash_t *m_rec);
int16_t wave_record_flash_arm(wave_record_flash_t *m_rec);

#ifdef __cplusplus
}
#endif

#endif
