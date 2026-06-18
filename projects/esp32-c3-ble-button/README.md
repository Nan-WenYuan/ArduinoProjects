# BluetoothVersion

这是当前推荐使用的 ESP32-C3 蓝牙键盘版本。

## 功能

- 蓝牙设备名：`CommandBlock`
- 使用 `HijelHID_BLEKeyboard` / NimBLE 作为 BLE HID 键盘实现。
- `GPIO4` 使用 `INPUT_PULLUP`，短接到 `GND` 表示按钮按下。
- 按住按钮：电脑端保持右 Alt 按下。
- 松开按钮：电脑端释放右 Alt。
- 快速双击按钮：发送一次 Enter。

## 灯光状态

- 红色：蓝牙未完成配对。
- 蓝色：已配对，按钮未按下。
- 绿色：按钮按下。
- 紫色：双击触发 Enter。

## 使用方法

1. 用 Arduino IDE 或 `arduino-cli` 选择 `ESP32C3 Dev Module`。
2. 烧录 `BluetoothVersion.ino`。
3. 在 Windows 蓝牙设置里搜索并配对 `CommandBlock`。
4. 将按钮接在 `GPIO4` 和 `GND` 之间。

## 依赖

- ESP32 Arduino Core 3.x
- `HijelHID_BLEKeyboard`
- `NimBLE-Arduino`
