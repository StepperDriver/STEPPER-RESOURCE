# 需求记录

> 用途：产品/驱动需求与背景记录，按日期成节，最新在上。

---

## 2026-12-17 EtherCAT 对象字新增 0x203E / 0x2032 / 0x2039（闭环力控映射）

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

### 改动方案（待实施，全部落在 hpm_comm/Middleware/Ethercat/SSC/Src/cia402appl.h）

1. **L2509**：0x2032 `gl_obj_map` `0x20320020` → `0x31030D20`（int32 不变）
2. **L2593~L2602**：0x2039 `DEFTYPE_INTEGER32/0x20` → `DEFTYPE_INTEGER16/0x10`，`gl_obj_map` `0x31040220` → `0x31030C10`
3. **L2676 后**新增 0x203E 三件套：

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

4. **L6913 后**（OD 注册表）新增：

```c
    /* Object 0x203E */
   {NULL,NULL, 0x203E, {DEFTYPE_INTEGER32 , 0 | (OBJCODE_VAR << 8)}, &sEntryDesc0x203E, aName0x203E, NULL, NULL, NULL, 0x0000 },
```

5. cia402appl.c 不动（0x2039 无 switch case 的先例，远端对象不需要本地绑定）；servo 侧不动；150 工程不动

### 备注

- `reference/GSFDghPro/` 下文件为公司 TSD 透明加密密文（`%TSD-Header` 头）：VS Code 白名单进程看明文，git/编译器读密文；该目录不进 git，目录内新文件会被后台扫描器秒级回写加密
- 需要进 git 的需求/文档放 `manual/` 下（本文件即此约定）
- AI 读 GSFDghPro 代码的通道：白名单 rg 解密导出到 TEMP 后阅读
