# 位置比较输出（Position Compare Output）模块

参照 `probe_touch`（捕获模块）的分层与代码风格实现：

| 文件 | 对应捕获模块文件 | 说明 |
| --- | --- | --- |
| `inc/fpga_poscmp_reg_if.h` | `fpga_probe_reg_if.h` | FPGA 总线地址定义（Base 0xA00，通道步长 0x20） |
| `inc/poscmp_reg_out.h` | `probe_reg_touch_probe.h` | 寄存器地址模型、位域联合体、状态机接口 |
| `inc/poscmp_reg_out_cfg.h` | `probe_reg_touch_probe_cfg.h` | 0x20AD/0x20AE 对象绑定宏 |
| `inc/poscmp_reg_out_port.h` / `src/poscmp/poscmp_reg_out_port.c` | `probe_reg_touch_probe_port.*` | 端口层，未定义宏时给安全桩 |
| `src/poscmp/poscmp_reg_out.c` | `probe_reg_touch_probe.c` | 状态机主体 |

## 一、对象位 → FPGA 寄存器映射

0x20AD（Un16，低 8 位为第一路、高 8 位为第二路）：

| 0x20AD | 含义 | 落到 FPGA |
| --- | --- | --- |
| Bit0 / Bit8 | 0 关闭比较，1 开启比较 | `reg_ctrl D[15] cmp_on`（必须同时写 `D[14] cmp_on_mask=1`） |
| Bit1 / Bit9 | 0 绝对比较，1 增量比较 | `reg_ctrl D[4] enc_type`（**取反**：绝对比较→enc_type=1） |
| Bit3 / Bit11 | 0 脉冲输出，1 取反输出 | `reg_ctrl D[7:6] out_mode`（0 脉冲 / 1 电平翻转） |

0x20AE（只读，低 8 位第一路、高 8 位第二路）：

| 0x20AE | 来源 |
| --- | --- |
| Bit0 / Bit8 | 回读 `reg_ctrl D[15] cmp_on`，即 `cmp_on_is_set()` |
| Bit6 / Bit14 | 软件维护的比较点计数变化 toggle（沿用捕获模块 60B9 bit6/bit14 的做法，如不需要可忽略） |

## 二、状态机

与 `Probe_ControlState_t` 一一对应：

```
IDLE ──enable──► OFF ──(同周期)──► CONFIGURE ──配置成功──► RUN
                 ▲                    │                    │
                 └────── !enable ─────┴──── !enable ───────┘
                                      └── 配置失败 ──► FAULT ──!enable──► IDLE
```

- `OFF`：先 `cmp_on=0` 关闭，复位 runtime，清 0x20AE；
- `CONFIGURE`：只在 0→1 使能沿应用一次 0x20AD + `point_cfg`，写 `pulse_ctrl`、`cmp_pos_start`/位置表 RAM、`pos_init`、`cmp_pos_num`，再写 `reg_ctrl`（`config_mask=1`），最后单独用 `cmp_on_mask` 置 `cmp_on=1`（此时 FPGA 会把增量位置装载为 `pos_init`）；
- `RUN`：运行中忽略 0x20AD 的配置变化（只认使能位），读 `cmp_pos_num` 得到当前比较点计数，变化时翻转 toggle 并置 `changed`。

## 三、接入方式

1. `gs_device_manager.h` 的 `gs_device_t` 增加成员：

```c
#include "poscmp_reg_out.h"
...
    PosCmp_Handle_t dev_poscmp[DEVICE_AXIS_NUM];
```

2. `gs_device_manager.c` 里静态绑定寄存器指针（与 `dev_probe` 写法一致）：

```c
#include "fpga_poscmp_reg_if.h"

gs_device_t g_devices = {
  .dev_poscmp[0] = {
    .axis = 0,
    .Reg = {
        .Cmp_Ctrl[0]       = (PosCmp_Ctrl_t *)pFPGA_POSCMP_1_CTRL_REG,
        .Cmp_Ctrl[1]       = (PosCmp_Ctrl_t *)pFPGA_POSCMP_2_CTRL_REG,
        .Cmp_Ctrl_Ext[0]   = (uint16_t *)pFPGA_POSCMP_1_CTRL_EXT_REG,
        .Cmp_Ctrl_Ext[1]   = (uint16_t *)pFPGA_POSCMP_2_CTRL_EXT_REG,
        .Cmp_Pos_Num[0]    = (uint16_t *)pFPGA_POSCMP_1_POS_NUM_REG,
        .Cmp_Pos_Num[1]    = (uint16_t *)pFPGA_POSCMP_2_POS_NUM_REG,
        .Cmp_Pulse_Ctrl[0] = (PosCmp_PulseCtrl_t *)pFPGA_POSCMP_1_PULSE_CTRL_REG,
        .Cmp_Pulse_Ctrl[1] = (PosCmp_PulseCtrl_t *)pFPGA_POSCMP_2_PULSE_CTRL_REG,
        .Cmp_Pos_Start[0]  = (uint16_t *)pFPGA_POSCMP_1_POS_START_L_REG,
        .Cmp_Pos_Start[1]  = (uint16_t *)pFPGA_POSCMP_2_POS_START_L_REG,
        .Cmp_Pos_Init[0]   = (uint16_t *)pFPGA_POSCMP_1_POS_INIT_L_REG,
        .Cmp_Pos_Init[1]   = (uint16_t *)pFPGA_POSCMP_2_POS_INIT_L_REG,
        .Cmp_Ram_Addr[0]   = (uint16_t *)pFPGA_POSCMP_1_RAM_ADDR_REG,
        .Cmp_Ram_Addr[1]   = (uint16_t *)pFPGA_POSCMP_2_RAM_ADDR_REG,
        .Cmp_Ram_Data[0]   = (uint16_t *)pFPGA_POSCMP_1_RAM_DATA_REG,
        .Cmp_Ram_Data[1]   = (uint16_t *)pFPGA_POSCMP_2_RAM_DATA_REG,
    },
  },
  /* .dev_poscmp[1] = { .axis = 1, .Reg = { ... } }, */
};
```

3. `gs_device_manager_init()` 里初始化（与 `Probe_Handle_Init` 并列）：

```c
for (int16_t i = 0; i < DEVICE_AXIS_NUM; i++)
{
    shm_read_u16(i, SHM_F_ENC_SEL_CFG, &cur_enc_out_channel);
    Probe_Handle_Init(&g_devices.dev_probe[i], i, cur_enc_out_channel);
    PosCmp_Handle_Init(&g_devices.dev_poscmp[i], i, cur_enc_out_channel);
}
```

4. `ethercat_user.c` 周期任务里，紧跟 `Probe_Service_PollAll();` 之后调用：

```c
PosCmp_Service_PollAll();
```

5. 比较点通过 `PosCmp_Channel_SetPoints()` 下发（下一次使能沿生效）：

```c
static const int32_t table_ch1[] = { 1000, 2000, 3000, 4000 };
PosCmp_PointCfg_t pc = {
    .pos_num       = 4u,
    .cmp_pos_start = 1000,     /* 等间距模式起始位置 */
    .pos_init      = 0,        /* 增量位置模式初值   */
    .pos_table     = table_ch1,
    .pos_table_len = 4u,
};
PosCmp_Channel_SetPoints(&g_devices.dev_poscmp[0], POSCMP_CHANNEL_1, &pc);
```

## 四、需要与 FPGA/协议栈确认的点

1. **0x20AD Bit1~2 / Bit9~10**：文档写的是两位跨度但只列了 `0:绝对比较 / 1:增量比较`，当前只用 Bit1/Bit9 解码，若确实是 2 位编码，改 `bus_enc_type()` 即可。
2. **等间距的“间距”寄存器**：图 2 中 0xA10~0xA1A 是空白，`cmp_pos_start` 只给了起点，间距值寄存器地址需补充；等间距模式当前只写起点和点数。
3. **位置表 RAM 存储格式**：图 2 备注“存储格式见下表”未给出，当前按“每点 32 位 = 连续两个 16 位单元，低字在前”实现（`write_pos_table()`），格式确认后改这一个函数即可。
4. **`reg_ctrl` 读回语义**：假定 `D[15] cmp_on` 可回读、且比较点跑完后由 FPGA 清零（0x20AE 据此产生）。若不可回读，把 `cmp_on_is_set()` 改成返回 `runtime->applied_20ad` 推导的软件状态。
5. **0x20AD/0x20AE 对象绑定**：这两个对象在 `cia402appl.h` 中是 `VALUE_PTR_REMOTE_MEMORY`，`CiA402Objects` 里还没有对应成员，需按 `poscmp_reg_out_cfg.h` 顶部注释补两个成员，或把宏改到 remote memory / shm 的存取函数上。
