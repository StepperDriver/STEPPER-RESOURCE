# Driver_HPM6E70_RS485_fix

用于和原 `Driver.zip` 直接对比的修改版 Driver 工程。

## 本包只做 3 组确定修改

### 1. `Source/drv_serival.c`
修正 UART 中断注册：

- 原：`IRQn_UART4 / uart4_isr`
- 改：`IRQn_UART13 / uart13_isr`

当前实例本身已经是 `HPM_UART13 + IRQn_UART13`，board 的
`board_init_uart(HPM_UART13)` 也会把：
- PF23 -> UART13_TXD
- PF22 -> UART13_RXD

所以 ISR 也必须对应 UART13。

### 2. `Source/drv_adc.c` + `Include/drv_adc.h`
修正母线电压 UDC 与 RS485-DE 的引脚冲突：

原工程：
- UDC analog mux = PF21
- VDC channel = ADC3_IN02

按 FDgh1DMCU-EC-VA 原理图：
- UDC -> PF20 / BGA196 N6
- PF21 / BGA196 L6 -> CF_RS485DE

按 HPM6E00 数据手册：
- PF20 支持 ADC3_IN03
- PF21 支持 ADC3_IN02，同时也是 UART13_DE / GPIO_F21

因此改为：
- UDC analog mux = PF20
- `HALL_VDC_CH = 3U`

### 3. `Source/drv_cdc_acm.c`
防止 USB CDC 初始化覆盖 UART13 的 PF22/PF23。

原代码把：
- PF22 -> USB0_ID
- PF23 -> USB0_OC
- PF19 -> USB0_PWR

而当前板 RS485 使用：
- PF22 -> UART13_RXD
- PF23 -> UART13_TXD

修改后默认：
`DRV_USB_USE_OTG_HOST_CTRL_PINS = 0`

即 CDC Device 初始化不再改 PF22/PF23。
如果以后在另一块硬件上确实使用 USB OTG Host 控制脚，可在编译参数里设：
`-DDRV_USB_USE_OTG_HOST_CTRL_PINS=1`

## 没有修改的部分

- `board_init_uart(HPM_UART13)`：保持原样，因为 board 实现本身是对的。
- `hpm_comm.yaml`：仍然是 HPM6E80 target。本包没有冒险只改 YAML，因为完整
  HPM6E70 SoC target 需要 SDK 内对应 device/soc/linker/debug 配套，单改 YAML 不完整。
- 老的 `drv_modbus.c`：仍是 UART5/PC21~23 方案。不要与新的 `drv_serival.c`
  同时初始化同一 RS485 业务；当前板硬件 485 应以 UART13/PF21~23 为准。

## 建议对比顺序

1. 看 `PATCHES/Driver_HPM6E70_RS485_fix.patch`
2. 对比 `Source/drv_serival.c`
3. 对比 `Source/drv_adc.c` 和 `Include/drv_adc.h`
4. 对比 `Source/drv_cdc_acm.c`
5. 看 `REFERENCE/hpm_comm_uart13_reference.txt` 确认 board UART13 初始化链

## 上板后建议测量

- PF21：待机/接收应低，发送期间应拉高（RS485 DE）
- PF23：发送 Modbus 时应看到 UART TX 波形
- PF22：外部 485 收到数据时应看到 UART RX 波形
- PF20：应保持 ADC 模拟输入用途，不再占 PF21
