# hpm_sdk 示例集合（v1.13.0，已裁剪）

**这不是 SDK 本体**：只有 `samples/`（示例代码 + 文档），没有 `drivers/ soc/ arch/ boards/`，
所以不能 cmake 编译，也不要放进 `sdk_env/`。
要看真正参与编译的驱动，去工作区 `HPM/<工程>/HPM6E00/`。

- 来源：`hpmicro/hpm_sdk` tag `v1.13.0` 的 `samples/`
- 抓取日期：2026-12-02 先只摘 `multicore/`；2026-12-04 补齐全量后裁掉与本项目无关的分组，现存 45 个示例族、3152 个文件、约 70 MB
- 已裁掉（原封存于完整 SDK）：`audio_codec`、`tflm`、`tinyengine`、`cherryusb`、`tinyusb`、`tinyuf2`、`trace_recorder`、`lvgl`、`vglite`
- 与上游逐字节一致（LF 换行），留下的文件未做任何修改
- 保留的 SDK 元数据只有 `VERSION`（版本溯源）和 `LICENSE`

## 分组（只看跟本项目有关的）

| 分组 | 文件数 | 体积 | 与本项目的关系 |
| --- | --- | --- | --- |
| `samples/motor_ctrl/` | 363 | 14.4 MB | **重点**：官方 FOC / 电机控制示例 |
| `samples/drivers/` | 943 | 29.7 MB | 各外设单独示例（`pwm` / `adc16` / `qeiv2` / `dma` / `can` / `uart` …） |
| `samples/ethercat/` | 236 | 9.6 MB | EtherCAT 从站示例（配 `hpm_esc_drv`） |
| `samples/multicore/` | 161 | 4.8 MB | 双核握手（S4 参考） |
| `samples/rtos/` | 413 | 1.3 MB | FreeRTOS / ThreadX / RT-Thread 移植 |
| 其余（`lwip`、`canopen`、`modbus`、`tsn`、`i2c_components`、`spi_*`、`segger_*` 等小分组） | — | — | 单个都不到 2 MB，留着备用 |

## multicore 关键结论

- 系统只从 core0 启动，core1 不能自启动；core0 初始化时钟/内存后释放 core1。
- core1 代码不烧进 Flash：编译成 bin → `bin2c.py` → `sec_core_img.c` 放进 core0 的 `.rodata` → 运行时拷到 core1 ILM。
- 共享内存走 AXI_SRAM 的非缓存区，跨核变量需 `ATTR_PLACE_AT_NONCACHEABLE` 或手动 flush D-Cache。

## 与完整 SDK 的关系

- `samples/**` 与原 SDK **逐字节一致**（原包 LF 换行），可直接和上游 diff。
- 缺 `arch/`、`cmake/`、`components/`、`drivers/`、`soc/`、`scripts/`、`utils/`、`boards/`、`middleware/`、`docs/`，
  所以**不能在这个目录直接 cmake 编译**，只能读代码/对文档。
- 与工作区 `HPM/<工程>/HPM6E00/`（编译用的设备包）**文件零重叠**：那边是驱动/SoC 头，这里是示例。

## 需要完整 SDK 时

- 本机完整包：`D:/odddouglas/StepperDriver/PREFIX/sdk_env_v1.13.0/hpm_sdk`
  （由同目录 `sdk_env_v1.13.0.zip` 解压，36401 个文件 / 约 2.4 GB，无 .git，不入库）
- 或 `git clone -b v1.13.0 https://github.com/hpmicro/hpm_sdk`
- 本工程实际参与编译的是 `HPM/<工程>/HPM6E00/` 下的 SDK 快照（`Device/Include`、`Device/Source`）。
