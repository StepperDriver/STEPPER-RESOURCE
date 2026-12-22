# hbin烧写定义说明

## 简介

"表1"描述了hbin固件头数据基本结构，第一个字段文件头类型（iHType）的值不同决定着该字段之后的数据区以不同的结构来定义。"表1"为总表，其余表均由该表延伸出来的子表。

各表层级关系：

- 结构定义（按 iHType 逐层展开）
  - [表1  HeaderDef 总表](#tbl-1)
    - [表1-1  StructDefType1（Type1 结构，FPGA 固件）](#tbl-1-1)
      - [表1-1-1  FlagType1 位定义](#tbl-1-1-1)
    - [表1-2  StructDefType2（Type2 结构，MCU/DSP 固件）](#tbl-1-2)
      - [表1-2-1  FlagType2 位定义](#tbl-1-2-1)
      - [表1-2-2  文件内容子类型（iDSubtype）取值](#tbl-1-2-2)
      - [表1-2-3  设备校验码（devCheckCode）组成](#tbl-1-2-3)
- 设备对照（独立）
  - [表2  各设备固件 ↔ 文件头结构关系](#tbl-2)

> 注意：备注栏中若未标注为小端，则表示该字段以大端方式存储

### 表1  HeaderDef 结构定义<a id="tbl-1"></a>

| 字段 | 符号 | 长度 | 描述 |
| --- | --- | --- | --- |
| 文件头类型 | iHType<br>(fileHeadType) | 16 bit | 使用文件头类型字段来区分不同文件头结构定义，以便后续扩展及改进文件头结构。**当前仅定义 Type1 / Type2**，出现其余类型时相关工具（转换脚本、烧写库）需更新后方可处理 |
| 文件头结构定义 | structDef | 不定长，由不同结构定义来确定长度 | 根据文件头类型定义不同文件头结构：<br>iHType == 1 时，structDef 定义为 StructDefType1 结构，详情请查看[表1-1](#tbl-1-1)，该结构仅适用于合成FPGA固件；<br>iHType == 2 时，structDef 定义为 StructDefType2 结构，详情请查看[表1-2](#tbl-1-2)，该结构扩展合成MCU（DSP）固件；<br>各设备固件与之对应转换的文件头结构关系，详情请查看[表2](#tbl-2) |

### 表1-1  StructDefType1 结构定义<a id="tbl-1-1"></a>

| 字段 | 符号 | 长度 | 描述 | 备注 |
| --- | --- | --- | --- | --- |
| 标志信息 | flag<br>(fileMarkMessage) | 16 bit | 定义文件下载方式、使能位及其他重要属性，位定义为FlagType1结构，详情请查看[表1-1-1](#tbl-1-1-1) |  |
| 设备校验码 | devCheckCode<br>(deviceCheckCode) | 32 bit | 下载时用于辨别目标设备是否与文件相对应<br>高16位为usDeviceMesg，低16位为usAddInfA |  |
| 分布地址 | storageAddr<br>(saveAdress) | 32 bit | 分布在flash中地址，即下载地址 |  |
| 文件内容长度 | iDLen<br>(fileDataSize) | 32 bit | 文件内容数据长度，单位为byte |  |
| 文件内容校验码 | iDCheckCode<br>(fileDataCheckCode) | 16 bit | 对文件内容数据校验，采用16位CRC校验 | 小端存储 |
| 备注信息 | remarkInfo<br>(remarkMessage) | 8 bit * 128 | 备注重要数据 |  |
| 文件头校验码 | iHCheckCode<br>(fileHeadCheckCode) | 16 bit | 对文件头数据校验，采用16位CRC校验 | 小端存储 |

### 表1-1-1  FlagType1 结构定义<a id="tbl-1-1-1"></a>

| 位名 | 符号 | 位 | 描述 | 备注 |
| --- | --- | --- | --- | --- |
| 下载通道 | dChn | b1-b0 | 选择通讯通道，将下载数据交由该通道接收端硬件处理<br>00：数据发至FPGA通道<br>01：数据发至MCU（DSP）通道<br>11-10：未设定 |  |
| 保留 | rsv | b15-b2 |  |  |

### 表1-2  StructDefType2 结构定义<a id="tbl-1-2"></a>

| 字段 | 符号 | 长度 | 描述 | 备注 |
| --- | --- | --- | --- | --- |
| 标志信息 | flag<br>(fileMarkMessage) | 16 bit | 定义文件下载方式、使能位及其他重要属性，位定义为FlagType2结构，详情请查看[表1-2-1](#tbl-1-2-1) |  |
| 文件内容类型 | iDType<br>(cFileIdType) | 16 bit | 表明文件内容属于特定文件类型，以了解文件作用范围<br>0x0000：FPGA固件<br>0x0001：MCU（DSP）固件<br>0x0002-0xFFFF：未定义 |  |
| 文件内容子类型 | iDSubtype<br>(cFileIdSubType) | 16 bit | 对文件内容类型进行补充，以至于更为细致划分，取值定义详情请查看[表1-2-2](#tbl-1-2-2) |  |
| 文件内容长度 | iDLen<br>(fileDataSize) | 32 bit | 文件内容数据长度，单位为byte |  |
| 创建时间戳 | createTimeStamp<br>(cFileCreatTimeStamp) | 32 bit | 记录文件创建时间，unix时间戳 |  |
| 设备校验码 | devCheckCode<br>(deviceCheckCode) | 32 bit | 用于辨别目标设备是否与文件相对应，否则下载失败，详情请查看[表1-2-3](#tbl-1-2-3) |  |
| 擦除块单元长度 | eraseBUnitSize<br>(cEraseBUnitSize) | 32 bit | 最小擦除块单元长度，单位为byte<br>目前仅烧写华大HCF4A0相关固件时擦除大小为8k，其余的皆为4k |  |
| 分布地址 | storageAddr<br>(saveAdress) | 32 bit | 分布在flash中地址，及下载地址 |  |
| 加载地址 | loadAddr<br>(cLoadAddr) | 32 bit | iDType为MCU（DSP）时启用，在运行程序前将程序加载至新的地址空间 |  |
| 入口地址 | entryAddr<br>(cEntryAddr) | 32 bit | iDType为MCU（DSP）时启用，boot完成后程序的入口地址 |  |
| 下载完成标记信息 | dCompMarkData<br>(cDownloadCompMarkData) | 64 bit | 下载文件内容成功后，标记信息 |  |
| 下载完成标记地址 | dCompMarkAddr<br>(cDownloadCompMarkAddr) | 32 bit | 将标记信息写入该地址 |  |
| 文件内容校验码 | iDCheckCode<br>(fileDataCheckCode) | 16 bit | 对文件内容数据校验，采用16位CRC校验 | 小端存储 |
| 备注信息 | remarkInfo<br>(remarkMessage) | 8 bit * 128 | 备注重要数据 |  |
| 文件头校验码 | iHCheckCode<br>(fileHeadCheckCode) | 16 bit | 对文件头数据校验，采用16位CRC校验 | 小端存储 |

### 表1-2-1  FlagType2 结构定义<a id="tbl-1-2-1"></a>

| 位名 | 符号 | 位 | 描述 | 备注 |
| --- | --- | --- | --- | --- |
| 下载通道 | dChn | b1-b0 | 选择通讯通道，将下载数据交由该通道接收端硬件处理<br>00：数据发至FPGA通道<br>01：数据发至MCU（DSP）通道<br>11-10：未设定 |  |
| 下载完成标记使能位 | dCompMark | b2 | 0：下载完成后，不标记已下载完成信息<br>1：下载完成后，标记已下载完成信息 |  |
| 下载文件头使能位 | dHeader | b3 | 0：不下载文件头<br>1：将文件头一并下载 |  |
| 载入文件内容长度值到标记信息后使能位 | dDLen | b4 | 0：不载入<br>1：在dCompMark使能前提下，将载入文件内容长度值 | 为兼容旧烧写代码 |
| 硬件版本代数 | hwVer | b10-b5 | 镜像所适配的目标硬件代数（0~63），标识镜像面向哪一代硬件（如 0=旧代硬件、1=带看门狗功能的新代硬件）；判断条件：烧写时将镜像 hwVer 与目标固件的硬件代数比对，镜像 hwVer ≥ 固件硬件代数才允许烧写，低于则拒绝 | 2026-11 新增定义 |
| 指令类型 | dCmdType | b12-b11 | 伺服驱动器设备烧写数据所用的指令类型：<br>0x0：servo 指令<br>0x1：CO 指令<br>0x2~0x3：未定义，烧写工具应拒绝 | 2026-11 新增定义 |
| 保留 | rsv | b15-b13 |  |  |

### 表1-2-2  文件内容子类型（iDSubtype）取值定义<a id="tbl-1-2-2"></a>

当文件内容类型（iDType）为 FPGA 固件（0x0000）时：

| 子类型值 | 含义 |
| --- | --- |
| 0x0000 | 未划分类别 |
| 0x0001 | 主板固件 |
| 0x0002 | 子板1固件 |
| 0x0003 | 子板2固件 |
| 0x0004~0xFFFF | 未定义 |

当文件内容类型（iDType）为 MCU（DSP）固件（0x0001）时：

| 子类型值 | 含义 |
| --- | --- |
| 0x0000 | 未划分类别 |
| 0x0001 | CycloneV Preloader |
| 0x0002 | CycloneV Core0 |
| 0x0003 | CycloneV Core1 |
| 0x0004 | CycloneV Core1 Reset Boot |
| 0x0005 | HC32F4A0 Bootloader |
| 0x0006 | HC32F4A0 Backup |
| 0x0007 | HC32F4A0 Official |
| 0x0008 | RZT1 Dual Core |
| 0x0009 | Reserve |
| 0x000A | RZT2 Bootloader |
| 0x000B | RZT2 Core0 Backup |
| 0x000C | RZT2 Core0 Official |
| 0x000D | RZT2 Core1 Backup |
| 0x000E | RZT2 Core1 Official |
| 0x000F | Reserve |
| 0x0010 | Bootloader |
| 0x0011 | Core0 Backup |
| 0x0012 | Core0 Official |
| 0x0013 | Core1 Backup |
| 0x0014 | Core1 Official |
| 0x0015 | Core2 Backup |
| 0x0016 | Core2 Official |
| 0x0017 | Core3 Backup |
| 0x0018 | Core3 Official |
| 0x0019~0x001F | Reserve |
| 0x0020 | Aux Bootloader |
| 0x0021 | Aux Core0 Backup |
| 0x0022 | Aux Core0 Official |
| 0x0023 | Aux Core1 Backup |
| 0x0024 | Aux Core1 Official |
| 0x0025 | Aux Core2 Backup |
| 0x0026 | Aux Core2 Official |
| 0x0027 | Aux Core3 Backup |
| 0x0028 | Aux Core3 Official |
| 0x0029~0x002F | Reserve |
| 0x0030~0xFFFF | 未定义 |

### 表1-2-3  设备校验码<a id="tbl-1-2-3"></a>

| 固件类型（iDType） | 高16位数据 | 低16位数据 | 备注 |
| --- | --- | --- | --- |
| fpga固件，即iDType = 0x00 | fpga设备信息中usDeviceMesg字段 | fpga设备信息中usAddInfA字段 |  |
| MCU（DSP）固件，即iDType = 0x01 | 值0x0000：伺服驱动器设备<br>值0x0001：手持面板设备 | 主版本信息，如：145、150 |  |

> 注意：设备校验码的低16位"主版本"用于**目标机型识别**，与 flag 中的 hwVer（**硬件代数**）是两个不同的概念。

### 表2 各设备固件与之对应转换的文件头结构关系<a id="tbl-2"></a>

| 设备 | 条件 | 固件 | 校验码 | 文件头结构 |
| --- | --- | --- | --- | --- |
| GHSD | Efinity芯片 | FPGA | 0x81300001 / 0x81300002 / 0x81310002 | 采用StructDefType1结构 |
| WJSC11_C020 | Efinity芯片 | FPGA | 0x81410001 | 采用StructDefType1结构 |
| WJSD21_C024 | Efinity芯片 | FPGA | 0x81410001 | 采用StructDefType1结构 |
| JZ_018 | Efinity芯片 | FPGA | 0x81420001 | 采用StructDefType1结构 |
| TFKCD20 | — | FPGA | 0x8F000001 | 采用StructDefType1结构 |
| GTSD44 | 功率25kW | Preloader | 145 | 采用StructDefType2结构 |
| GTSD44 | 功率25kW | Core0 | 145 | 采用StructDefType2结构 |
| GTSD44 | 功率25kW | Core1 | 145 | 采用StructDefType2结构 |
| GTSD44 | 功率25kW | FPGA | 0x84040002 | 采用StructDefType2结构 |
| TFKCD20 | 2023-07-25之后版本 | DualCore | 148 | 采用StructDefType2结构 |
| GTSD64 | 2023-07-25之后版本 | DualCore | 148 | 采用StructDefType2结构 |
| TFKCD214 | — | FPGA | 0x32000002 | 采用StructDefType2结构 |
| TFKCD214 | — | Preloader/Core0/Core1/Core0bt | 145 | 采用StructDefType2结构 |
| GSVD | — | Bootload | 150 | 采用StructDefType2结构 |
| GSVD | — | Core0 Backup | 150 | 采用StructDefType2结构 |
| GSVD | — | Core0 Official | 150 | 采用StructDefType2结构 |
| GSVD | — | Core1 Backup | 150 | 采用StructDefType2结构 |
| GSVD | — | Core1 Official | 150 | 采用StructDefType2结构 |
| GSVD | — | FPGA | 0x81320002 | 采用StructDefType2结构 |
| GSLD | — | Bootload | 151 | 采用StructDefType2结构 |
| GSLD | — | Backup | 151 | 采用StructDefType2结构 |
| GSLD | — | Official | 151 | 采用StructDefType2结构 |
| GSVD（RZT2M） | V150 | Bootload | 150 | 采用StructDefType2结构 |
| GSVD（RZT2M） | V150 | Core0 Official | 150 | 采用StructDefType2结构 |
| GSVD（RZT2M） | V150 | Core1 Official | 150 | 采用StructDefType2结构 |
