# dependencies

第三方依赖，按厂商分目录。每个目录名带版本，内部 README 记录抓取来源。

```
dependencies/
├── ti/
│   └── C2000_Driver.zip                   TI C2000 driverlib 源码（压缩）
└── hpmicro/
    └── hpm_sdk_samples_v1.13.0/           SDK 示例全量（不是 SDK 本体）
        ├── VERSION / LICENSE              版本与许可证
        └── samples/                       45 个示例族（motor_ctrl / drivers / ethercat / multicore …）
```

| 依赖 | 来源 | 用途 |
| --- | --- | --- |
| `ti/C2000_Driver.zip` | TI C2000Ware driverlib | 一期 C28x 工程的驱动源码备份，HPM 项目不用 |
| `hpmicro/hpm_sdk_samples_v1.13.0/` | `hpmicro/hpm_sdk` tag `v1.13.0` 的 `samples/`（裁掉音频/ML/USB/GUI 分组） | 示例代码索引：`motor_ctrl`（FOC）、`drivers`（外设）、`ethercat`、`multicore`（S4 双核） |

## 示例摘录 vs 完整 SDK

| 项 | `hpmicro/hpm_sdk_samples_v1.13.0/`（入库） | PREFIX 完整包（不入库） |
| --- | --- | --- |
| 内容 | 3155 个文件 / 约 70 MB（`samples/` 裁后 + `VERSION`/`LICENSE`/`README`） | 36401 个文件 / 约 2.4 GB，全量 |
| 目录 | `VERSION`、`LICENSE`、`samples/` | `arch boards cmake components docs drivers middleware samples scripts soc utils` |
| 可编译 | 否，缺 `drivers/ arch/ soc/ ...` | 是 |
| 位置 | 本仓库 | `D:/odddouglas/StepperDriver/PREFIX/sdk_env_v1.13.0/hpm_sdk` |

注意：这个目录**不是 SDK**，只有示例代码，既不能编译也不要放进 `sdk_env/`；
真正参与编译的是工作区 `HPM/<工程>/HPM6E00/` 下的设备包（驱动 + SoC 头）。
示例与原 SDK 逐字节一致（原包 LF 换行）。
