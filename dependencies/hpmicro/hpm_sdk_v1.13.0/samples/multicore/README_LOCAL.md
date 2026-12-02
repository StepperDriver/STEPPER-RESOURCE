# hpm_sdk 双核示例（本地裁剪版）

- 来源：`hpmicro/hpm_sdk` tag `v1.13.0`，路径 `samples/multicore/`
- 抓取日期：2026-12-02
- 只保留本项目 S4（核间握手）需要的部分，其余未取（编译需完整 SDK 的 drivers/arch/soc，本地快照不全）

## 已取内容

| 目录 | 用途 |
| --- | --- |
| `common/` | `multicore_release_cpu()`：用 SDP-DMA 把 core1 image 拷到 ILM，设入口地址后释放 core1 |
| `hello/` | 最小双核示例：core0 释放 core1，core1 点灯运行 |
| `mbx/` | 硬件 mailbox（IPI）核间中断示例，仅取 `src/mbx.c` 与 README |
| `doc/Multicore_Memory.png` | 双核内存划分示意图 |

## 关键结论

- 系统只从 core0 启动，core1 不能自启动；core0 初始化时钟/内存后释放 core1。
- core1 代码不烧进 Flash：编译成 bin → `bin2c.py` → `sec_core_img.c` 放进 core0 的 `.rodata` → 运行时拷到 core1 ILM。
- 共享内存走 AXI_SRAM 的非缓存区，跨核变量需 `ATTR_PLACE_AT_NONCACHEABLE` 或手动 flush D-Cache。
