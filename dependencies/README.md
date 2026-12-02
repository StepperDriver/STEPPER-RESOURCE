# dependencies

第三方依赖，按厂商分目录。每个目录名带版本，内部 README 记录抓取来源。

```
dependencies/
├── ti/
│   └── C2000_Driver.zip              TI C2000 driverlib 源码（压缩）
└── hpmicro/
    └── hpm_sdk_v1.13.0/              先楫 HPM SDK（非完整包）
        ├── VERSION / CHANGELOG.md    SDK 版本元数据
        └── samples/multicore/        仅本项目需要的双核示例
```

| 依赖 | 来源 | 用途 |
| --- | --- | --- |
| `ti/C2000_Driver.zip` | TI C2000Ware driverlib | 一期 C28x 工程的驱动源码备份，HPM 项目不用 |
| `hpmicro/hpm_sdk_v1.13.0/samples/multicore/` | `hpmicro/hpm_sdk` tag `v1.13.0` | S4 双核握手参考（`common` / `hello` / `mbx`） |

注意：`hpm_sdk_v1.13.0` 不是完整 SDK，只有版本文件和裁剪过的示例，不能直接编译；
真正参与编译的 SDK 快照在 `HPM/<工程>/HPM6E00/` 下。
