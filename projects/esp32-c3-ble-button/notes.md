# 记录

## 状态

- 当前推荐方案：用实体按钮控制 Windows 按键。
- 使用 BLE HID，不需要 WiFi 轮询，也不需要电脑端辅助程序。

## 验证

- 编译并烧录 `firmware/BluetoothVersion/BluetoothVersion.ino`。
- 在 Windows 蓝牙设置中配对设备。
- 测试按下、松开和双击行为。
