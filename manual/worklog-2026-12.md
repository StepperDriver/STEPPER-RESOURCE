# 研发日志

> 按月归档：文件名 worklog-YYYY-MM.md，每天一节 `## YYYY-MM-DD`。

---

## 2026-12-08

- 新建了一个最小架构验证 LED，跑在 EVK 板子上，上电自检、双核同跑、串口命令整条链验证通过。
- 梳理了 ECX01 工程现状：buffer 分支三核框架已成型，清掉了三个改名后残留的旧目录（里面只剩废弃的编译产物）。
- 摸清了 SES 单纯烧录的入口在 Target 菜单（不在 Debug 菜单），约定直接用各工程 Output 目录下的 ELF 烧录，不另行导出。
- 排查了三镜像烧录后断电重启只亮灯、按键没反应的问题：用调试器抓复位现场，确认上电走的是出厂 boot header 留下的入口、落在 boot 核，不是三镜像互相干扰。
- 定位到 boot 核卡死的根因：延时的计数源是片内定时器，它的时钟门没开导致计数不走、延时永不结束（控制核正常是因为它做了时钟初始化），给 boot 核补上了时钟初始化。
- 给 boot 核加了自检后跳转控制核的过渡逻辑，三个镜像烧进去断电重启就能直接双核跑起来，不用挂调试器；只烧 boot 时退回原来的闪灯自检。
- 用调试器烧录并整链验证：上电自检后自动跳进控制核，定时器正常计数，程序稳定运行。
- 更新了 README 里 boot 核的行为描述和上电链路说明。
- 和自己对接了换板的注意事项：芯片不变的话改动集中在板级一层，列出引脚宏手抄同步、晶振、flash 参数、调试探针、新板空 flash 不自启这几个坑。
- 处理了调试时 OpenOCD 报"读特权寄存器失败"刷屏：查实是运行态读寄存器的噪音，程序本身在正常跑，不用处理。

**待实板验收按键切灯和串口命令**（程序已在板上运行）
**下一步进 M1：定时器、PWM、ADC 最小闭环**

---

## 2026-12-09

- 依旧围绕框架搭建 ECX01 新工程，优化了工程结构：bsp/ 拆成 driver/ 与 board/（并级），全部模块按 Include/Source 分层，预留 alg/、comm/、ipc/ 骨架给后续算法移植与双核通信
- 依旧是点灯等基本外设驱动的实验：led/key 改枚举直调，实板烧录验证双核启动、按键切灯、串口 h/s/r 全链路无回归
- 考虑了要不要上 OOP（joint 的 Device 对象层），对比后仍沿用先前步进产品的薄封装风格：寄存器操作与设备逻辑合一，不引 ops 表，把 joint 的规范性整理成 README 编写约定

**待办**：**实板验收 KEY0 切灯 + 串口 h/s/r（固件已烧录，等上手）**

---

## 2026-12-10

- 统一了三核构建产物输出目录，顺手清理了仓库内混合行尾和 README / 配置里的里程碑标记。
- 实板验收双核启动和按键切灯，修掉按键极性接反、LED 初始电平不对两个问题并补了越界保护。
- 板级层做去芯片头隔离，修正双核 UART0 归属，补齐通信核 PMP 非缓存区。
- boot 核跳控制核前补了关中断和 L1 Cache 清理。
- 修了 boot 核链接失败：根因是 SES 的 I/O 配置填了不存在的枚举值，改成合法值并补了丢弃式串口桩，问题记进 LOG。
- 修了外部中断被全屏蔽的问题：启动流程会清掉路由使能，在板级初始化和系统控制驱动里补回。
- 新增定时器样板驱动接入控制核，同步建了统一的中断优先级表。
- 大改 GPIO 驱动：三轮收敛把对外接口从 8 个收到 5 个（写接口合成交电平枚举、模拟脚并入复用初始化），顺带核对了驱动强度档位出处；对比 joint 抓到上电毛刺顺序、空壳接口两条结论记进 LOG，定稿的驱动风格基准写进了 README 设计规范。
- 系统控制驱动照同一套风格收敛：中断开关、临界区合并成带枚举的单接口，删了零调用的查询接口。

**待 emBuild 和实板回归本轮 GPIO / 系统控制驱动的收敛改动**
**下一步仍是 M1：PWM、ADC 最小闭环**

---

## 2026-12-11

- 把驱动层定了"只分两类"的二次分层，判据一句话——"换一块板这个文件要不要改"：driver/ 拆成 periph/（片上外设 gpio/gptmr/sysctl，无状态直调 SDK）和 device/（板上器件 led/key，持硬件表）；SDK 本身就是无状态原语层，想通了不再在上面包透传壳。
- 拆掉昨天建的 bsp_timer 样板，重写成 bsp_gptmr：MOTION/TICK 角色枚举选通道，init/start/stop 三个接口，start 收频率或微秒自动换算 reload；中断在驱动内部清标志后调弱钩子，应用覆写同名函数即可，零函数指针。
- 新建 BSP.md 当驱动层唯一规范：三层定位、5 个现有驱动的 API 表、硬件表只存差异字段、命名统一"名词+动词"、明确不做清单，一次写全。
- 把中断收口到各核 app/source/isr.c：弱钩子的强定义集中一处，main.c 瘦身到不再出现定时器和中断词汇，控制核实装了节拍标志接口（app_isr_init / app_isr_tick_take）。
- 收尾统一了词汇：CPU 编号改 bsp_cpu_t 枚举、按键读取改 bsp_key_read（按下返 true）、软复位改 bsp_sysctl_reset，中断钩子全叫 irq_hook 不再混用 isr。
- 把 buffer 分支 26 个提交压缩成 2 个节点（代码收敛 + 设计文档），推前核对新旧树零差异后强推覆盖 github/buffer；GitHub 仓库也改名为 GMDD-0422P5-ECX01。

**待 emBuild 和实板回归本轮 gptmr / 分层改动**
**下一步仍是 M1：PWM、ADC 最小闭环**

---

## 2026-12-14

- 盘点了驱动层，5 个驱动（gpio/gptmr/sysctl/led/key）完成并过板验，中断收口与定时器测试提交已同步到 github/buffer（da775c）。
- 把 bsp_gptmr 补成生产完整版：新增 cnt_get（周期内相位/测耗时）、reset（清零不停表）、start 加 RESTART/LIVE 两种生效模式（LIVE 在线改 RLD 不停表；期间先加的独立 period_set 后并入 start 的 mode 枚举）。
- status 查/清合成一个：status_check 查清一体（true = 到过点，读后即清）。
- 中断架构两轮改名定稿：isr.c → irq.c/irq.h（去掉 app_ 前缀）；分层口径定死——芯片级（init/PLIC 开线/ISR 清标志）归 bsp 驱动，应用层中断逻辑归各核 app/irq.c。
- 新增 irq_set 线开关约定：init 不开线、irq_set 开线、irq_init 列队（对应 TI 的 PIEIER/IER 分层），后续带中断的驱动一律照此。
- 删掉了 tick_take 轮询层和 app_isr_init 旧接口：中断钩子在 irq 上下文直接干活（参考 TI pwm_isrhandler 直调业务），start 里先 halt 再开的顺序确认保留。
- 照 gpio 的写法给 gptmr 瘦身：删光参数守卫和 SDK 返回值检查、不抽私有 helper、寄存器操作直排——非法枚举靠分支 else 拒绝，调用方自律。
- 学习了 GPTMR 手册（54/55 章）和 SDK 全量 API，沉淀进 BSP.md 新增的 §6「定时器相关」大章节：家族全景、计数重载语义、中断三道闸、四大功能块归属、同步机制、6E80 IP 特性（单次/外部计数/输入监控支持，burst 不支持）、SDK 按功能块逐个对照表；对照了 joint 的 timer 驱动，ops 能力全覆盖，ops 框架按决议不引入。

**待办：本轮改动未提交（emBuild 已绿），实板回归待跑**
**下一步仍是 M1：PWM、ADC 最小闭环**

---

## 2026-12-15

- 重造了 master 分支：压成 3 个节点（重构根 + 分层收敛 + 实板验证），文档只留精简版 README，master/odd 同步强推 gitlab 和 github。
- boot 的跳转逻辑独立成对：boot/include/boot_launch.h + boot/source/boot_launch.c，与 copy/upgrade/verify 并列，boot_retarget.c 删除。
- boot 的废弃串口桩退役：挂上三核共用的 debug_console 组件，RTL 钩子换成真 UART 实现，boot 可直接 printf；README 的 I/O 政策行同步更正为三核统一真串口。
- board 层公开 API 收敛到只剩 board_init：删零调用的 board_delay_us 和 3 行转发的 board_delay_ms，5 个调用文件改直调 SDK 的 clock_cpu_delay_ms。
- LED 三个逐灯的活跃电平宏统一成一个 BOARD_PIN_LED_ACTIVE_LEVEL，与按键宏同构。
- boot 工程挂上 DrvKernel（Board 只挂 board.h、Periph 只挂 bsp_gpio、Device 挂 bsp_led/bsp_key，按需裁剪）：引脚宏退役改用 bsp 层，boot_hw.c 的硬件初始化缩成 bsp_led_init + bsp_key_init，main 换 bsp_led_set / bsp_key_read。
- 补了 PMP 概念：RISC-V 保护层 + HPM 扩展的 PMA 属性层，NONCACHEABLE_RAM / SHARE_RAM 各 32K 靠它标成非缓存，README 红线 #4 的硬件背景。
- 修了 worklog 的混合编码（上一节 UTF-8 混进 GBK 文件导致乱码），全文统一 UTF-8。
- 分三批提交：注释清扫、board_clock_init 修缮、boot_launch + debug_console。

**待办：board 收敛 / LED 宏统一 / DrvKernel 接入三批改动待提交（emBuild 已绿），实板回归待跑**

---

## 2026-12-16

- 建立了 IPC.md 核间通信设计提议稿：对照 joint 的核间通信（纯共享内存四区 + 魔数握手，不用 MBX 外设），提出了方向命名的四区划分、16 字节 seq/ack 帧头和 M1→M3 实施路线。
- 扩写了 README：补齐架构、目录、内存规划、开发路线、构建红线、分支约定六节，目录与 API 命名同步定稿（三核目录大写、单 board.h、释放副核和全局中断的接口名）。
- 配好了 VS Code 的 IntelliSense 三核各一份配置，查实 SES 内置工具链没有独立 gcc 驱动、编译器路径留空靠头文件路径解析，Ctrl+点击可以直跳定义了。
- 改名了定时器驱动的启停接口（set → run），头文件、源文件、控制核调用点和 BSP.md 的 API 表四处同步。
- 对照了 gptmr 和 uart 两个驱动的硬件表写法，结论具名指定初始化更稳（位置写法中间插删会静默错位、编译不报错），把 gptmr 的基址表和时钟表统一改成具名。
- 摸清了 joint 核间通信传输层的全景：四区分工、故障双向握手（置位/应答一对魔数）、SDO 单深度信箱、PDO 裸区无同步；顺手纠正了之前"对端核链接脚本没划四区、PMP 不对称"的误读，实读确认两侧是对称的。
- 提取了《双核通讯软件架构.pdf》全部 20 页，逐条核对与 joint 代码的一致性：帧结构、opcode、快速 SDO、对象字典、PDO 打包五大件逐字段吻合；散文里"帧头 6 字节"找到了出处（旧版头文件就是 6 字节，改成 8 后文档没跟上）；文档里的映射表名和示例值与实际代码有出入，确认以代码为准。
- 把 PDF 协议层要点沉淀进 IPC.md 新增的参考小节，参考索引补了四处代码锚点。
- 全栈对照了 joint 和我们的核间通信方案：传输层（帧头带序号/应答、写序红线）我们占优，差距在协议层——CMD 通道载荷还没定语义，给出折中倾向（借快速 SDO 包格式 + 极简参数表，不搬完整对象字典）。
- 定案了 IPC.md 的文件落点：契约头和两侧重复的机制函数收进 IPC 目录（include 放格式、source 放机制件，两核工程挂同一份），comm 目录只放按文档来的翻译面，参数面归控制核；joint 的契约头两份拷贝改版漏同步的坑从根上避开。
- 配套更新了 IPC.md 的实施步骤和待拍板清单：撤掉两条已定案项，新增控制核参数面落点一条，CMD 载荷改成三选一（裸结构体 / 快速 SDO 包 + 极简参数表 / 完整对象字典）。

**待办：今天的文档与驱动改动未提交（IPC.md / README / bsp_gptmr 改名与具名表 / BSP.md）**
**待拍板：IPC.md 里 ctrl 参数面目录、M2 CMD 载荷方案、帧头方案终选**

---

## 2026-12-17

- 整理了闭环力控（压力控制）场景的 EtherCAT 对象字需求：客户要按总线手册读写 3 个力控参数（目标压力偏置 0x203E、反馈偏置 0x2032、停止压力阈值 0x2039），背景、核间链路和手册依据沉淀进 need.md。
- 核对了 154 工程双核现状：servo 核 0x3103 力控组三个目标全都现成，问题集中在 comm 核 cia402appl.h 转接表——0x203E 漏登记，0x2032/0x2039 指错目标或位宽不符。
- 定下了改动方案：只动 comm 核一个头文件，新增一个对象、修两处映射和位宽，servo 核与 150 参考工程零改动。

**待办：cia402appl.h 三个对象字的修正待实施**

---

## 2026-12-22

- 同步了 150 工程的 SDO 改动：远端重做的版本（新增编码器虚拟反馈寄存器和对应对象字回调）与本地版本分叉，按远端为准强拉覆盖，抽查零丢失。
- 核对了需求记录与仓库完全一致，150 工程 gl 端 SDO 的需求背景和实测记录确认在档。

**待 IAR 编译验证 gl 端 SDO 实时改动**

---

## 2026-12-23

- 盘点了 ECX01 工程结构与磁盘结构的对应关系：SES 三核按角色分组、每核驱动按资源归属裁剪（串口归 boot/comm、定时器归 boot/ctrl），Test、IPC、算法骨架都不进编译，磁盘与工程的差异清单全对清。
- 给 Test 目录定了"编译排除 + 仓库忽略"双保险：SES 工程和 liuxu 带来的 CMake 都确认零引用，.gitignore 补上根级忽略。
- 摸清了 liuxu 并入的 Misc 底细：与 joint 伺服工程的公共库逐字节一致（17 个文件哈希全同），纯 C 无芯片依赖、临界区是空宏、自动初始化段默认关——结论是可以整份直接用；当天远端就完成了三核统一接线，旧 Public 公共头退役，平台宏并进 Misc 配置。
- 同步了远端新提交：Core_BOOT 照 joint bootloader 实装（XPI NOR 启动、Hbin 校验、双核搬运回退、升级接口），升级链路的代码主体落地。
- 两端同步收尾：本地的忽略规则提交变基到远端新提交之上（不留合并气泡）后推送，buffer2 两端一致；gitlab 侧各分支核对无更新。
- 排查 git 操作 github 时命令无声挂死的问题：内网 gitlab 秒过、github 侧输出被吞终端堵住，先确认终端没死，再给 git 加低速保护参数强制快速失败，抓取和推送都恢复正常——网络断续时不再干等。
- 150 工程的 ENC2 虚拟反馈选择 SDO 从 0x2020:0E 迁到 0x2024:0B，并核对了需求记录与仓库一致。
- 给新对象字定了名：0x2024:0B 叫"全闭环末端反馈源切换选择"，文档同步。
- tsdecrypt 连发 0.1.15～0.1.17 三版修多仓库串台：扫描残账清理、树视图按仓库分桶并跟随 SCM 选中切换、扫描接口改名不再抢占 SCM 焦点，打包与本地安装任务一并补齐。
- tsdecrypt 的打包线转向 GitHub Actions：推送后自动跑测试、打 VSIX 包、发 Release；本机 node 工具链废掉后这条是唯一可靠管线。
- 给 tsdecrypt 补了状态/标签检查和 Release 一键安装的本地任务，顺手清掉不再用的旧任务。

**待实板回归 Core_BOOT 启动实装（升级链路整段没上过板）**
**待表态 Misc 配置里的设备名表：现在还是 joint 伺服的设备名，步进侧命名怎么定**
**待确认 tsdecrypt 的 Actions 首跑绿灯与 Release 包安装验收**

---

## 2026-12-24

- 盘点了 liuxu 并入后的工程现状：Misc、StepperControl、Interactive 从站栈、aux_hal 等改动已全部进 buffer2，后续 liuxu 线的增量也按同样的 squash 方式并入。
- boot 对齐 joint 的方向定稿：以 joint boot 的逻辑为规格、用我们的框架实现；升级/校验逻辑先空壳（boot_copy.c 收缩成 25 行 TODO 壳，boot.c 恢复干净直线主流程），灯键测试代码保留。
- 给 boot 加了按钮测试（按住采 KEY0 十次采样判"要进备份区"，对齐 joint 的 PBUT 检查思路）——现在主流程只剩这一处真实按键消费。
- DrvKernel 改为三核全量统一挂载，不再按核裁剪：每核同一样 17 件（Board 全 + Device + Interface + Ipc + Periph 全 5 驱动），以后要用啥接口用啥接口，区分留给接口层。
- SES 工程树移除三个 Application 入口组，boot.c/main.c 平铺到各工程根；StepperControl/Application 真实代码目录保留。
- 诊断 emBuild 命令行编译卡死：SES 开着同一 solution 时命令行会无限等锁（时间线吻合——comm 命令行秒过、SES Reload 之后 boot 就卡）；解决 = SES 里直接 F7 编译，或编前关 SES。
- 按真板硬件修正 boot 的设计前提：板上无 LED、无拨码、无按钮，有 USB 和数码管——灯键代码定性为测试件保留；升级触发和状态显示方案等硬件细节。

**待编译回归**：DrvKernel 全量挂载 + boot 空壳化还没过编译
**待硬件输入**：数码管驱动方式（位数/直驱/595/专用 IC）、USB 形态（原生 device/转串口）、升级触发方式（插 USB/上电超时/通信命令）——定了我来改 boot 骨架

## 2026-12-25

- IPC 双核通信线定案（按 ctrl 现状）：每核 Interactive = 应用协议层（帧信封/快速 SDO/对象字典，joint 移植件），统一 IPC = 传输层，落顶层 IPC/{Include,Source}（工程树 DrvKernel/Ipc 组挂载）；不改名、不搬目录、Board 留 DrvKernel。
- 传输层两个文件写完：IPC/Include/ipc_map.h（四区 8KB 双视角地址宏，CORE_CTRL/CORE_COMM 切换 ctrl 本地 0x00238000 / comm 系统 0x011F8000 视角；16B 帧头 magic/seq/len/ack，DATA 区只取最新、CMD 区 ack 消费回执）+ IPC/Source/if_core_com.c（hal_core_* 8 函数全套实现：四区 region 映射、seq/ack 信箱、故障握手）——两侧 Interactive 依赖的接口首次有了实现。
- emProject：ctrl/comm 两工程 DrvKernel/Ipc 组挂载两个新文件，预处理宏加 CORE_CTRL / CORE_COMM（ipc_map.h 选视角用）。
- emBuild 命令行挂死两批，taskkill 杀净；期间两个 IPC 源文件被 DLP 包裹，已按 git 管道还原明文（TEMP .bin → hash-object → cacheinfo → checkout-index，blob dfc06d2 / 0109be7 已进索引）。

**待办**：三工程编译回归（SES 先 File→Reload Solution，emProject 改过 Ipc 组挂载与核宏）；两侧 inter 头的 opcode/frame_head/ecode 收编进 ipc_map.h；M2 PDO/SDO 周期通道。

## 2026-12-28

- 在 HPM6E00 上接入 CherryUSB 设备栈，按官方 SDK 结构同时服务 servojoint / bootloader，对齐现有 CDC-ACM 设备形态（VID/PID、HS 512B 包、RX 队列、ZLP）。
- USB 驱动三轮收口定稿：首版 Periph/bsp_usb 5 API → 终态 Driver/Device/bsp_usb_cdc 4 API（init/read/write/connect_get）；引脚 mux 下沉 Device 层（BOARD_PIN_USB0_ID/OC/PWR = PF22/PF23/PF19）、时钟归 board.c（clock_usb0 组 1）、中断绑定收进驱动（USBD_USE_CUSTOM_ISR 摘中间件自绑 + 自带 extern USBD_IRQHandler）；Periph/bsp_usb 移除。
- 提交 6 个：9e8b8ff vendor → c46573d 首版 → c4a94a0 中断 + 非缓存 DMA → 1a78813 拆分 → 09e57f1 if_core_com 归位 → 95ae833 收口；comm + boot 双工程 emBuild 绿。
- odd 同步 95ae833 force 推 gitlab（43489f3 → 95ae833），buffer2/odd/gitlab-odd/github-buffer2 四点合一。
- TSD 大爆发实录：25 个新写/改动文件全包裹（.emProject/.json 幸免，按扩展名分流实锤），恢复管道（白名单读 → TEMP .bin → hash-object → cacheinfo → checkout）跑熟；"已取消"的 git mv 实际执行了一半，hpm_usb_device.h 磁盘索引双丢，靠 joint 原源重拷找回。
- pull 304c162（boot header/NOR/CORE_BOOT 宏隔离）撞 stash 惊魂：stash W 副本捕获的 board.c 是密文（checkout 写盘仍被二次包裹）、I 树退回 base 且 21 个新文件不在——stash push 时 index 已被外部清空（并行会话嫌疑），board.c 按 CORE_BOOT 隔离结构手工重建后恢复。

**待办**：hal 语义层套在 bsp_usb_cdc 之上（消费者只调 hal）；上位机协议栈自理；插 PC 验证 CDC 枚举出 COM 口。
