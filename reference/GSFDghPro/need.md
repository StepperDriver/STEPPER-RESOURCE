# 需求记录

> 用途：产品/驱动需求与背景记录，按日期成节，最新在上。

---

## 2026-12-21 150 工程新增 gl 端 SDO（FPGA `0x830` 第二路编码器虚拟反馈选择）

### 通俗理解（这个新需求到底是什么）

- **目标工程**：**150 工程**（`RZT2M_COMM` + `RZT2M_SERVO`，瑞萨 RZ/T2M 双核工程；与前一条 154 先楫工程无关）。
- **硬件背景（需求图片）**：FPGA 编码器扩展寄存器（基址 `0x0800`，挂载在 `FPGA_AMB1_ADRR_BASE = 0x50000000`）新增了一个 2 字节读写开关：
  - **偏移地址**：`0x830~0x831`（即 `((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x830))`）
  - **功能**：`ENC2 Virtual Feedback Select`（第二路编码器虚拟反馈选择）
  - **取值**：`0` = 反馈来自实际第二路编码器（默认）；`1` = 反馈来自第一路编码器 + 齿轮比（虚拟反馈）
  - **类型 / 权限**：`uint16_t`（2 字节），`R/W`，初始值 `0`
- **“加一个 gl 端 SDO，外部可以配置”是什么意思**：
  - **gl 端 SDO** = `RZT2M_SERVO`（控制核）的内部对象字典（`inter_table.c` + `inter_opfunction.c`），供调试软件 / gLink / comm 核访问。
  - 当前代码里 `HalHardResRZT2M.h` 尚未定义 `0x830` 寄存器宏，`inter_table.c` 也还没有对应对象字。
  - 本需求就是在 **150 工程控制核** 新增一个 SDO 对象字及其回调，去直接读写 FPGA `0x830` 寄存器（写 0/1）；若还需 EtherCAT 主站配置，则同步在 `RZT2M_COMM`（`cia402appl.h` + `cia402appl.c`）加一个映射对象字即可。

### 改动记录（已实施 gl 端 `0x2024:0B`，待 IAR 编译验证）

1. **`RZT2M_SERVO/Project/BSP/include/HalHardResRZT2M.h`**：已新增 `#define pFPGA_ENC2_FB_SEL ((vUint16 *)(FPGA_AMB1_ADRR_BASE + 0x830))`。
2. **`RZT2M_SERVO/Project/CommEntry/SdoConfig/Source/inter_table.c`**：已在 `SDO_2024`（编码器数据）下新增子索引 **`0x0B`**（`enc2 virtual feedback select`，`DTYPE_UNSIGNED16` / `16bit` / `ATYPE_RW`，范围 `0~1`，暂未配 FRAM；保留 `0x09/0x0A` 给两路总线原始累积反馈，已核验 `inter_access.c` `_find_subindex` 跳号查找安全），并同步将 `SDO_2024[0]` 更新为 `0x0B`、`SDO_2020[0]` 恢复为 `0x0B`。
3. **`RZT2M_SERVO/Project/CommEntry/SdoConfig/Include/inter_opfunction.h` & `Source/inter_opfunction.c`**：已声明并实现 `sdo_2024_0B_callback`（写时校验 `0/1` 并写 `*pFPGA_ENC2_FB_SEL`，读时直接回读该寄存器）。
4. **`manual/techdocs/新对象字定义说明.md`**：已同步将 `0x0B` 录入 `0x2024 编码器数据` 表。
5. **`RZT2M_COMM/Platform/Driver/ethercat/cia402appl.h` & `cia402appl.c`**（待确认）：若后续还需 EtherCAT 主站配置，再新增对外映射对象字（`gl_obj_map = 0x20240B10`）并补绑 `pVarPtr`。

### 待向对方确认的点

1. **对象字编号确认**：gl 端按《新对象字定义说明》挂在 `0x2024`（编码器数据）下 **`0x2024:0B`**（跳过已占用的 `0x09/0x0A`），是否确认？
2. **“外部配置”范围**：只需要 gl 端（调试软件 / gLink）能配，还是 EtherCAT（`RZT2M_COMM`）也要同步加一个对象字（若是，外部号定多少）？
3. **是否需要掉电保存**：FPGA 寄存器掉电复零，要不要存 FRAM 并在上电初始化时自动写回 `0x830`？
4. **单/双轴规则**：`0x830~0x831` 是整板共用这一个开关（直接写 `0`/`1`），还是按 bit 区分 Axis1 / Axis2？

---

## 2026-12-17 EtherCAT 对象字新增 0x203E / 0x2032 / 0x2039（闭环力控映射）

### 通俗理解（为什么客户要改、到底在改什么）

- **业务场景**：客户将驱动器用于**闭环力控（压力控制）**设备，PLC 通过 EtherCAT 网线按《GSHD_EC总线入门手册0.0.52.docx》读写 3 个力控参数（目标压力偏置 `0x203E`、反馈偏置 `0x2032`、停止压力阈值 `0x2039`）。
- **双核分工**：驱动器内部分为两个核——`hpm_servo`（控制核，后台）早就做好了这 3 个参数并放在内部组 `0x3103`（`0x06`/`0x0D`/`0x0C`）；`hpm_comm`（通信核，前台）负责接 EtherCAT 主站请求，再按 `cia402appl.h` 里的转接编号（`gl_obj_map`）转发给 `hpm_servo`。
- **当前 Bug 本质**：154 工程控制核本身没缺功能，问题出在通信核 `cia402appl.h` 的转接表：
  1. `0x203E` **漏登记**（主站访问直接报对象不存在）；
  2. `0x2032` **指错目标**（指去了电流环参数 `0x2032:00`，没指去 `0x3103:0D`）；
  3. `0x2039` **指错目标且位宽不匹配**（指去了 `0x3104:02`，且通信核按 32 位读写，而控制核实际是 16 位）。
- **改动原则**：`hpm_servo` 原则上不改（但需关注除零与掉电保存限制）、150 工程不改；`hpm_comm` 需**同时改 `cia402appl.h` 和 `cia402appl.c`**（仅改 `.h` 会导致 `0x2039`/`0x203E` 踩空指针）。

### 需求

154 工程（hpm_comm，HPM6E80）comm 核 EtherCAT 对象字典添加/修正三个对象，映射到 servo 对象字 `0x3103`（闭环力控组）的三个子项：

| EtherCAT 索引 | 手册语义 | servo 目标 | 图片中文 | 类型 |
|---|---|---|---|---|
| **0x203E**（新增） | Closed-loop Pressure Cmd Offset | `0x3103:06` pres_offset | 闭环力控目标压力偏置 | int32 RW |
| **0x2032**（改映射） | Closed-loop Pressure FeedBack Offset | `0x3103:0D` ana_offset | 模拟量反馈偏置 | int32 RW |
| **0x2039**（改映射） | Closed-loop Pressure Error limit in place | `0x3103:0C` p_stop_l | 判断停止压力阈值 | int16 RW |

依据：手册《GSHD_EC总线入门手册0.0.52.docx》（203x 力位控制对象族定义）+ 需求图片（servo 侧 0x3103 表红框 0x06/0x0C/0x0D）。

### 背景

- 参考工程在 `reference/GSFDghPro/` 下，两对双核即两个项目编号：
  - **150** = RZT2M_COMM + RZT2M_SERVO（RZ/T2M，IAR，`SD_150_*`）——servo 对象字最全（SevObjDictTbl 651+ 项），作参考基准
  - **154** = hpm_comm + hpm_servo（HPM6E80，SES/CMake，`SD_154_*`，`SERVO_DRV_SOFTWARE_VERSION = 154`）——本需求改动落点
- 两对工程同构：comm 核跑 EtherCAT 从站（SSC），servo 核跑伺服控制

### comm 核 → servo 核对象字访问链路

1. comm 核 OD 描述符带固高扩展位域：`core_share_method = VALUE_PTR_REMOTE_MEMORY`（真身在对方核）+ `gl_obj_map = (servo索引 << 16) | (子索引 << 8) | 位宽`
2. 主站 SDO → SSC → `ecat_sdo_read_func / ecat_sdo_write_func` → `ecatReadObj / ecatWriteObj`
3. `ptr_remote == 0` 读本地 `pVarPtr`；`== 1` 解 `gl_obj_map` → `inter_master_read/write_bytes(&ginter_master, ...)` 发核间协议帧（`INTER_OPCODE_SDO_RAM/FRAM`）
4. servo 核 `inter_slave` 收帧 → `inter_sdo_process` → `inter_access` 查描述符 → SevObjDictTbl 地址表 → 读写 `gSevDrv` 实体变量
5. 应答沿原路返回

### 现状核对（154 工程）

| 索引 | comm 侧现状 | 问题 | servo 侧现状 |
|---|---|---|---|
| 0x2032 | 已有，`gl_obj_map=0x20320020` 直通 servo 0x2032 | servo 0x2032 = OC_DUTY（电流环参数），语义错位 | 0x3103:0D `ana_offset` 已存在（inter_table.c L2440） |
| 0x2039 | 已有，`gl_obj_map=0x31040220` 指 0x3104:02，int32 | 图片要求 0x3103:0C 且 int16 | 0x3103:0C `p_stop_l` 已存在 |
| 0x203E | 不存在（OD 表 0x203D 行后直接是 0x203F 行） | 需新增三件套 + 注册行 | 0x3103:06 `pres_offset` 已存在 |

servo 侧三个目标全部已有，**servo 零改动**。

### 改动方案（待实施，落点：`cia402appl.h` + `cia402appl.c`）

1. **`cia402appl.h` L2508~L2509**：`0x2032` 的 `gl_obj_map` `0x20320020` → `0x31030D20`（int32 不变），同时 `.local_pdo` `OBJECT_PDO_MAP_LOCAL` → `OBJECT_PDO_MAP_REMOTE`
2. **`cia402appl.h` L2593~L2602 & L6901**：`0x2039` `DEFTYPE_INTEGER32/0x20` → `DEFTYPE_INTEGER16/0x10`，`gl_obj_map` `0x31040220` → `0x31030C10`；同时下方 OD 注册表 **L6901** 的 `0x2039` 行同步改为 `DEFTYPE_INTEGER16`（⚠️ 实施前需先确认下方风险 #2）
3. **`cia402appl.h` L2676 后**新增 `0x203E` 三件套：

```c
/** \brief Object 0x203E */
OBJCONST UCHAR OBJMEM aName0x203E[] = "Closed-loop Pressure Cmd Offset(torque control)";

/** \brief Object 0x203E (Closed-loop Pressure Cmd Offset)*/
OBJCONST TSDOINFOENTRYDESC    OBJMEM sEntryDesc0x203E = {
  .DataType=DEFTYPE_INTEGER32,
  .BitLength=0x20,
  .ObjAccess=ACCESS_READWRITE,

  .core_share_method.all=VALUE_PTR_REMOTE_MEMORY,
  .effect_method=OBJECT_EFFECT_METHOD_RW_NOW,
  .operaton_method=OBJECT_OPERATION_METHOD_A,
  .memory_method.all=OBJECT_MEMORY_METHOD_RAM,
  .local_pdo=OBJECT_PDO_MAP_REMOTE,
  .gl_obj_map=0x31030620,
};
```

4. **`cia402appl.h` L6913 后**（OD 注册表）新增：

```c
    /* Object 0x203E */
   {NULL,NULL, 0x203E, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203E, aName0x203E, NULL, NULL, NULL, 0x0000 },
```

5. **`cia402appl.c` L518~L535（`CiA402_Init`）必须补绑 `pVarPtr`**（推翻原“不动 `cia402appl.c`”结论）：

```c
            case 0x2039:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
            case 0x203E:
                 pDiCEntry->pVarPtr = &rsv_remote_var[0];
                 break;
```

6. `hpm_servo` 侧暂不动（但需告知现场除零与掉电不保存约束）；150 工程不动

### 2026-12-18 复核与烧录风险清单（实测代码核验）

| 级别 | 问题 | 代码依据 | 实际烧录/联调后果 | 对策 |
|---|---|---|---|---|
| **致命** | `cia402appl.c` 未给 `0x2039`/`0x203E` 绑 `pVarPtr` | `cia402appl.c` L500~L544 缺 `case 0x2039/0x203E` 且无 `default`；`EcatObjTrans.c` L564 判 `pVarPtr==NULL` 直接退回不发核间帧；`objdef.c` L1152/L1672 直接解引用 `pVarPtr[0]` | 主站读不到/写不进 servo，且 SSC 直接读写地址 `0x00000000`，大概率触发异常导致通信核死机重启 | **必须**在 `cia402appl.c` 补 `case 0x2039:` 与 `case 0x203E:` 绑定 `&rsv_remote_var[0]` |
| **高危** | `0x2039` 语义错位且与 `0x2042` 抢同一变量 | `aName0x2039` 为“压力到位误差限制”（servo 对应 `0x3103:04` `pre_reach_lim` int32）；而 `0x3103:0C` 与 `0x2042`（`0x3103:10`）共用 `pre_rise_lim`，且前者按万分比（`sdo_3103_0A_callback`）、后者按 `pre_max` 换算 | 同时用 `0x2039` 和 `0x2042` 会互相覆盖且量纲错乱 | 实施前与客户/手册二次确认 `0x2039` 目标是 `0x3103:04` 还是 `0x3103:0C` |
| **中危** | `0x203E` 与 `0x203D` 映射重叠 | `cia402appl.h` L2672 已有 `0x203D` → `0x31030620` | 客户分别配置开环偏置（`0x203D`）与闭环偏置（`0x203E`）时会互相覆盖 | 与客户确认是否刻意共用，或只使用其一 |
| **中危** | servo 回调无除零保护 + `0x2032` 掉电不保存 | `inter_opfunction.c` L2463/L2837 直接除以 `pre_max`/`kpre`/`k_g_to_tqr`；`inter_table.c` L2442 `0x3103:0D` 的 `fram_addr=0` 且回调无写 FRAM 逻辑 | PLC 若在 `pre_max`/`kpre`/`k_g_to_tqr` 为 0 时先写偏置会触发除零；`0x2032` 写入后掉电必丢 | 约定 PLC 先配比例/最大压力再写偏置，且每次上电重下发 `0x2032`（若客户要求掉电保存则需改 servo） |
| **低/工程** | `0x2032` 残留 `OBJECT_PDO_MAP_LOCAL`；原 `OC_DUTY` 被覆盖 | `cia402appl.h` L2508；`cia402Interface.c` L86~L90 | 后续若放开 PDO 映射会误分配共享内存；依赖 `0x2032` 调电流环的旧工具失效 | 同步改为 `OBJECT_PDO_MAP_REMOTE`；确认无旧工具依赖 |
| **联调** | ESI XML 未同步 & 双核版本/TSD 编译 | 工程 ESI 未含 `0x2032`/`0x2039`/`0x203E`；`0x2039` 由 32 位变 16 位 | PLC 若按旧 32 位写 `0x2039` 会报 SDO 长度不匹配（`0x06070010`/`0x06070012`）；非白名单编译器读到 TSD 密文编译失败 | 通知客户同步 PLC 位宽/ESI；确认现场 servo 固件含 `0x3103:06/0C/0D`；在白名单 IDE（SES）内编译 |

### 备注

- `reference/GSFDghPro/` 下文件为公司 TSD 透明加密密文（`%TSD-Header` 头）：VS Code 白名单进程看明文，git/编译器读密文；该目录不进 git，目录内新文件会被后台扫描器秒级回写加密
- 需要进 git 的需求/文档放 `manual/` 下（本文件即此约定）
- AI 读 GSFDghPro 代码的通道：白名单 rg 解密导出到 TEMP 后阅读
