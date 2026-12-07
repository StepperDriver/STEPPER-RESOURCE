# GMDD-556P5C-ASX01-EC

双轴 · 五相 · 闭环 · EtherCAT 步进驱动器，平台为先楫 HPM6E80（双核 RISC-V + 内置 ESC）。

项目说明文档 `docs/GMDD-556P5C-ASX01-EC-项目说明.md` **尚未创建**。

---

## 当前状态

| 项 | 状态 |
| --- | --- |
| 目标工程 `StepperDriver_HPM.emProject` | SES solution，含 `GMDD-0422-ECX01`（目标产品）与 `HPM6E00EVK_RevB`（EVK 验证）两个工程；rv32gc / ilp32d、J-Link、各工程自带 `HPM6E00_Flash.icf`；两工程 emBuild Debug 均 exit=0 |
| `main.c` 现状 | GMDD：GPTMR 1ms 时基 + 500ms LED 翻转 demo；EVK：按键换色 + RGB 呼吸灯 demo |
| Reference 代码 | **尚未引入**，template 内目前是 SDK + EVK 板级/演示代码 |
| 板级原理图 | **未拿到**，PWM / ADC 资源按 HPM6E80 通用资源先规划 |
| EtherCAT 从站 | Reference 内含 SSC + CiA402，但快照默认编译的是 `COMM_PUL_BUS`，ECAT 路径未验证 |

## 目标里程碑

| # | 里程碑 | 验收 |
| --- | --- | --- |
| M1 | **core0 骨架** | 两核都能启动、共享内存握手标志能翻转、1ms 定时器与 PWM/ADC 中断能进 |
| M2 | **五相单轴** | 10 路互补 PWM + 10 路相电流采样跑通，五相算法与 ASX 定点版对拍 |
| M3 | **双轴** | 算法双实例、中断内扫两轴、BSP 按轴配 PWM/ADC |
| M4 | **EtherCAT** | 打开 `COMM_ECAT_BUS`，CiA402 状态机 + PDO 与 core0 对象字典打通 |

## 移植路线（已定）

| # | 动作 | 产出 |
| --- | --- | --- |
| 1 | 把 `Platform`（hal_/drv_）+ `Misc` 引入 `template`，补 include 路径与文件组 | 能编译 |
| 2 | `main.c` 改造成骨架：`hal_device_init` → 1ms 定时器 → 三个空 ISR → 释放 core1 | 能烧 |
| 3 | 统一两侧共享内存定义与 icf 地址，跑通核间握手 | 握手通 |
| 4 | PWM/ADC 先按**三相原样**跑通波形与电流采样，再改五相 | 有波形可测 |

**策略：先原样搬、只改引脚相关的宏。** 不提前按五相重写 BSP —— 新板原理图未到，先拿到"能编、能烧、有波形"的基线，等板子回来只换热层。

## 从 TI 一期可直接照搬的代码

来源：`d:\odddouglas\ti\PROJECT\StepperDriver\GMSD-542C-ASX01`（五相闭环单轴，C28x 定点）。

| 层 | 文件 | 行数 | 硬件依赖 | 结论 |
| --- | --- | --- | --- | --- |
| `App/AlgKernel` | `svpwm` / `current_kernel` / `pid` / `motion_kernel` | 782 | 仅 1 处 `epwm_set_cmp()`（`current_kernel.c`） | 几乎可直接搬，只换这一处出口 + 换数学库 |
| `App/DrvKernel` | `drv_task`（15 状态机 + 故障位） | 436 | 13 处 BSP 调用（LED/使能脚） | 状态机与故障定义照搬，IO 部分改 |
|  | `curve_program` | 550 | 0 | 纯算法，直接搬 |
|  | `motor_control` | 551 | 1 处 | 基本可搬 |
| `Public` | `motor_para_table` / `gt_define` / `misc_ringbuffer` | 854 | 0 | 参数表、类型定义、环形缓冲直接可用 |
| `Ref/Tamagawa` | 多摩川编码器协议 | 362 | 0 | 无依赖，若沿用 ID3 帧可直接搬 |
| `Comm` | `modbus_*` / `tam_*` | 1653 | 12 处 | 优先用 Reference 侧的 Modbus 中间件 |
| `Bsp/*` | `epwm`/`adc`/`eqep`/`spi`/`i2c` | 1667 | 全 TI | **重写** |
| `C2000_Driver/*` | TI driverlib | — | — | 不用 |

注意：**算法层不是零硬件依赖** —— `svpwm.c` / `current_kernel.c` 都 include 了 `bsp_epwm.h`，其中有一句直接写比较寄存器。移植是"换一个出接口"，不是"一行不改"。

## 源码目录（M1，规划未建）

两核同源：协议与共享内存只有一份。

```
template/Source/
├── app_config.h            本核配置（轴数/相数/控制周期）
├── common/                 ★ 两核共用
│   ├── share_protocol.h    共享内存布局、四区地址、帧长度、握手标志
│   ├── app_core_com.h/.c   核间访问（core0 侧实现）
├── core0/                  伺服核
│   ├── main.c              启动顺序 + 三个中断（电流环/位置环/1ms）
│   ├── app/                轴对象（双轴×五相）、15 状态机
│   ├── board/              板级资源表（唯一放硬件细节的地方，全表 TODO-SCH）
│   ├── alg/                alg_port.h：IQ → 硬件浮点映射
│   ├── hal/                硬件抽象（待搬 Reference Platform/Device）
│   └── drv/                驱动实现（待搬 Reference Platform/Driver）
└── core1/                  通讯核（工程未建，目录占位）
    ├── app/  board/  hal/  drv/
```

> **注意：`template/Source/` 目录尚未创建**，上表是 M1 落地时的目标结构；当前 `GMDD-0422-ECX01` 工程里只有 SDK + `main.c` 时基 demo。

**约定**
1. 硬件细节只出现在 `core0/board/board_config.h`，其余代码引用宏；换板只改这一张表。
2. `common/` 的头文件两核必须引用同一份，禁止各自复制（Reference 的 P0-1 就是各写一份且地址不同）。
3. 分层方向单向：`app → alg → hal → drv → SDK`。
4. 新增源文件要同步加入 `StepperDriver_HPM.emProject`（template 根目录）的对应文件组
   （该 solution 含 `GMDD-0422-ECX01` 与 `HPM6E00EVK_RevB` 两个工程）。

**待填**：`app_board_init()`（IOMUX/看门狗）、`app_drv_init()`（PWM/ADC/定时器）、`app_task_current_loop()`（算法接入点）。

## 已知风险（P0，动手前必须先处理）

1. **共享内存两核地址不一致**：core0 的 icf 用 `0x0023_8000`，core1 用 `0x011F_8000`，两侧镜像各读各的，握手不可能通。
2. **SDO 写路径未实现**：`drv_core_com.c` 里 `memcpy` 被注释掉，改成往 `data-4` 写长度，SDO 下载实际不通。
3. **共享内存头部是"字节拼盘"**：`drv_core_param_t` 字段声明成 `uint32_t` 却填字节偏移（+2/+4/+8），`fault_notice0/1` 实际重叠，且全程没有 `volatile` / 内存屏障。

其余 P1/P2（三相硬编码、`axis_id` 写死为 0、平台层两核两份拷贝等）见评审结论。

## 目录

| 路径 | 说明 |
| --- | --- |
| `StepperDriver_HPM.emProject` / `.emSession` | SES solution（两工程）与 IDE 会话状态 |
| `GMDD-0422-ECX01/` | 目标产品工程：HPM6E80，`main.c` = GPTMR 1ms 时基 + LED 翻转 demo |
| `HPM6E00EVK_RevB/` | EVK 验证工程：App/Bsp/Comm/Public/Test 分层，按键 + RGB LED demo |
| `_pinmap.txt` | EVK 各外设引脚占用速查 |
| Reference 快照（Dynamikwell / DynamikwellComm / DoConfig）、`docs/`、根目录 `*.pdf` | **不在本目录**，尚未迁入 |

## 工具链

- SEGGER Embedded Studio + J-Link
- `rv32gc` / `ilp32d`（硬件浮点），链接脚本为各工程内 `HPM6E00_Flash.icf`（SEGGER Linker）
- 五相算法来源：ASX（TI C28x 定点），移植时 IQ 定点 → 硬件浮点，**必须做精度对拍**
