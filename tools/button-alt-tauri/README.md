# button-alt-tauri

这是 Windows 桌面端按钮转按键程序，使用 Tauri + Vue 实现。

## 功能

- 轮询 ESP32-C3 WiFi 版按钮接口，例如 `http://192.168.31.153/state`。
- 读取接口中的 `pressed` 状态。
- 根据按钮状态在 Windows 上模拟键盘输入。
- 界面显示连接状态、GPIO 值、运行时间、错误信息和日志。
- 支持开机自启动配置。

## 目录说明

- `src`：前端 Vue 界面。
- `src-tauri`：Tauri/Rust 后端，负责 HTTP 轮询、Windows 按键模拟、日志和自启动。
- `dist`：前端构建产物。
- `node_modules`：npm 依赖。

## 当前状态

这是 WiFi 方案的电脑端工具。现在如果目标只是用实体按钮控制电脑按键，推荐改用 `BluetoothVersion`，因为蓝牙版本不需要这个桌面端程序。
