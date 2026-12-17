/*
 * app_modbus_data.c
 * Modbus 业务数据字典与寄存器映射
 */
#include "agile_modbus.h"
#include "agile_modbus_slave_util.h"
#include <stddef.h>

/* ==================================================================== */
/* 业务数据区 (你的实际业务变量)                                        */
/* ==================================================================== */
static uint16_t _tab_registers[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

/* ==================================================================== */
/* 保持寄存器 (Holding Registers) 回调映射                              */
/* ==================================================================== */
static int get_map_buf(void *buf, int bufsz)
{
    (void)bufsz;
    uint16_t *ptr = (uint16_t *)buf;
    for (uint32_t i = 0; i < sizeof(_tab_registers) / sizeof(_tab_registers[0]); i++) {
        ptr[i] = _tab_registers[i];
    }
    return 0;
}

static int set_map_buf(int index, int len, void *buf, int bufsz)
{
    (void)bufsz;
    uint16_t *ptr = (uint16_t *)buf;
    for (int i = 0; i < len; i++) {
        _tab_registers[index + i] = ptr[index + i];
    }
    return 0;
}

/* ====================================================================
 * 临时兼容层
 *
 * 正统方案：Modbus 地址 = EtherCAT OD 索引，0x2000 以上由
 * mb_decode_ecat_addr() 的越界分支直通（index = addr, sub = 0），
 * 不经过本表。
 *
 * 本表仅为兼容旧主站的低地址协议而存在。由于
 * agile_modbus_slave_util.c 的 get_map_by_addr() / mb_decode_ecat_addr()
 * 都是【拿 Modbus 地址直接当数组下标】，本表必须是从 0 开始的稠密数组，
 * 长度 = 需要兼容的最大地址 + 1。
 *
 * 未显式初始化的表项全为 0，md_sum == 0 会走 mb_decode_ecat_addr() 的
 * else 分支、cur_obj_sum 保持 0 返回，pIndex 仍是入口处赋的 addr ——
 * 与抬高分界线之前的越界直通行为完全一致，不会有行为变化。
 *
 * 旧设备退网后：删除 MB_LEGACY_COMPAT_ENC 相关表项，
 * 并把 MB_COMPAT_MAP_SIZE 改回 1 即可。
 * ==================================================================== */
#define MB_LEGACY_COMPAT_ENC        1       /* 旧协议：0x008C 读编码器位置 */
#define MB_COMPAT_MAP_SIZE          0x90    /* 稠密表长度，需 > 最大兼容地址 */

static const agile_modbus_slave_util_map_t hold_register_maps[MB_COMPAT_MAP_SIZE] = {

    [0x00] = {.md_start_addr=0x00, .md_sum=0x02, .md_size={0x01,0x01},
              .index={0x5400,0x5400}, .subindex={01,02},
              .get=get_map_buf, .set=set_map_buf},

#if MB_LEGACY_COMPAT_ENC
    /* ----------------------------------------------------------------
     * 0x008C ~ 0x008F：编码器位置，共 4 个保持寄存器
     *
     *   0x008C-0x008D  单圈值 U32  <- OD 0x2006 "Encoder Singleturn Value"
     *   0x008E-0x008F  多圈值 U32  <- OD 0x2000 "Encoder Multiturn Value"
     *
     * 请求： 01 03 00 8C 00 04 85 E2
     * 应答： 01 03 08 <单圈低字><单圈高字><多圈低字><多圈高字> CRC
     *
     * md_sum   = 2 : 本项由 2 个 OD 对象拼成
     * md_size  = {2,2} : 每个对象占 2 个字（U32）
     *
     * md_keep_order = 1 : 老主站期望的字序是固定的，不能被本机的
     *   SHM_F_MODBUS_INV_DATA 参数带跑。ecatReadObj 对 U32 是整体
     *   写入，小端下天然就是 [低字, 高字]，正是旧协议要的顺序，
     *   直接照搬即可，不做任何反转。
     *
     * 注意：本项只对"从 0x008C 起读 4 个字"成立。若主站从 0x008E
     * 起单独读多圈，会落到未初始化表项、退化成直通 OD 0x008E 而失败——
     * 这是地址即下标的设计使然，如有需要须另加表项。
     * ---------------------------------------------------------------- */
    [0x8C] = {.md_start_addr=0x008C, .md_sum=0x02, .md_size={0x02,0x02},
              .index={0x2006,0x2000}, .subindex={0x00,0x00},
              .md_keep_order=1,
              .get=NULL, .set=NULL},
#endif /* MB_LEGACY_COMPAT_ENC */

};

/* ==================================================================== */
/* 寻址校验与其他特殊功能                                               */
/* ==================================================================== */
static int addr_check(agile_modbus_t *ctx, struct agile_modbus_slave_info *slave_info)
{
    int slave = slave_info->sft->slave;
    // 允许精准匹配、广播(0) 或 255 (特殊测试用)
    if ((slave != ctx->slave) && (slave != AGILE_MODBUS_BROADCAST_ADDRESS) && (slave != 0xFF)) {
        return -AGILE_MODBUS_EXCEPTION_UNKNOW;
    }
    return 0;
}

/* ==================================================================== */
/* 导出给协议适配层的最终工具对象                                       */
/* ==================================================================== */
const agile_modbus_slave_util_t slave_util = {
    .tab_bits             = NULL,
    .nb_bits              = 0,
    .tab_input_bits       = NULL,
    .nb_input_bits        = 0,
    .tab_registers        = hold_register_maps,
    .nb_registers         = sizeof(hold_register_maps) / sizeof(hold_register_maps[0]),
    .tab_input_registers  = NULL,
    .nb_input_registers   = 0,
    .addr_check           = addr_check,
    .special_function     = NULL,
    .done                 = NULL
};
