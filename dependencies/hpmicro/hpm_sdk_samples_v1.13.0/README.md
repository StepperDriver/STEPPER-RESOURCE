# hpm_sdk 示例摘录：multicore（v1.13.0）

**这不是 SDK 本体**，只是 `samples/multicore/` 的摘录，用来查双核（S4 核间握手）怎么写。
不能 cmake 编译（缺 `drivers/ soc/ arch/`），也不要放进 `sdk_env/`。

- 来源：`hpmicro/hpm_sdk` tag `v1.13.0`，路径 `samples/multicore/`
- 抓取日期：2026-12-02；2026-12-04 改为示例专用目录，删掉冒充 SDK 的顶层文件（`CHANGELOG.md`、`CMakeLists.txt`、`env.*`、`README*.md`、`.gitignore`、`hpm_sdk_version.h.in`）
- 保留的 SDK 元数据只有 `VERSION`（版本溯源）和 `LICENSE`

## 内容（21 个文件，约 0.3 MB）

| 路径 | 用途 |
| --- | --- |
| `samples/multicore/common/` | `multicore_release_cpu()`：用 SDP-DMA 把 core1 image 拷到 ILM，设入口地址后释放 core1 |
| `samples/multicore/hello/` | 最小双核示例：core0 释放 core1，core1 点灯运行 |
| `samples/multicore/mbx/` | 硬件 mailbox（IPI）核间中断示例，仅取 `src/mbx.c` 与 README |
| `samples/multicore/doc/Multicore_Memory.png` | 双核内存划分示意图 |
| `samples/multicore/*.rst` | 原 SDK 文档，未改动 |

## 关键结论

- 系统只从 core0 启动，core1 不能自启动；core0 初始化时钟/内存后释放 core1。
- core1 代码不烧进 Flash：编译成 bin → `bin2c.py` → `sec_core_img.c` 放进 core0 的 `.rodata` → 运行时拷到 core1 ILM。
- 共享内存走 AXI_SRAM 的非缓存区，跨核变量需 `ATTR_PLACE_AT_NONCACHEABLE` 或手动 flush D-Cache。

## 与完整 SDK 的关系

- `samples/multicore/**` 与原 SDK **逐字节一致**（MD5 比对通过），只差换行符 LF→CRLF。
- 缺 `arch/`、`cmake/`、`components/`、`drivers/`、`soc/`、`scripts/`、`utils/`、`boards/`、`middleware/`、`docs/`，
  所以**不能在这个目录直接 cmake 编译**，只能读代码/对文档。
- 与工作区 `HPM/<工程>/HPM6E00/`（编译用的设备包）**文件零重叠**：那边是驱动/SoC 头，这里是示例。

## 需要完整 SDK 时

- 本机完整包：`D:/odddouglas/StepperDriver/PREFIX/sdk_env_v1.13.0/hpm_sdk`
  （由同目录 `sdk_env_v1.13.0.zip` 解压，36401 个文件 / 约 2.4 GB，无 .git，不入库）
- 或 `git clone -b v1.13.0 https://github.com/hpmicro/hpm_sdk`
- 本工程实际参与编译的是 `HPM/<工程>/HPM6E00/` 下的 SDK 快照（`Device/Include`、`Device/Source`）。
