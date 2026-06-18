# Arduino Projects

这个仓库用于长期归档和开发 Arduino / ESP32-C3 项目，以及配套的电脑端工具。

## 目录

- `projects/`: Arduino 项目归档。每个项目一个独立目录。
- `tools/`: 电脑端辅助工具、脚本和桌面程序。
- `docs/`: 仓库整理规范、开发流程和公共说明。
- `templates/`: 新项目模板。
- `archive/`: 停用或历史方案说明。

## 当前项目

- `projects/esp32-c3-ble-button/`: 推荐方案。ESP32-C3 通过 BLE HID 模拟键盘按键。
- `projects/esp32-c3-button-web/`: WiFi 按钮状态采集方案，提供网页和 `/state` JSON 接口。
- `projects/esp32-c3-wifi-station-test/`: ESP32-C3 连接路由器后的网页测试。
- `projects/esp32-c3-wifi-ap-test/`: ESP32-C3 热点模式测试。
- `projects/arduino-blink-test/`: 基础 LED 闪烁测试。
- `tools/button-alt-tauri/`: Windows 桌面端轮询工具。
- `tools/key-simulator/`: 早期 PowerShell 按键模拟脚本。

## 推荐使用

如果目标是用实体按钮控制电脑按键，优先使用：

```text
projects/esp32-c3-ble-button/firmware/BluetoothVersion/BluetoothVersion.ino
```

新项目请先参考 `docs/organization-guide.md`，再复制 `templates/arduino-project/` 建立目录。
