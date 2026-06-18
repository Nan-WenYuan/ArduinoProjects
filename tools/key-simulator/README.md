# key-simulator

这是早期的 Windows 端按键模拟脚本，用于配合 `ButtonWeb` WiFi 版单片机程序。

## 功能

- 在 Windows 上运行 PowerShell 脚本。
- 定时轮询 ESP32-C3 的按钮状态接口，例如 `http://192.168.31.153/state`。
- 当 JSON 字段 `pressed` 为 `true` 时，按住右 Alt。
- 当 `pressed` 变为 `false` 或请求失败时，释放右 Alt。

## 文件说明

- `Start-ButtonRightAlt.ps1`：主脚本。
- `Start-ButtonRightAlt.bat`：双击启动用的批处理入口。

## 运行方式

```powershell
powershell -ExecutionPolicy Bypass -File .\Start-ButtonRightAlt.ps1
```

也可以指定状态接口和轮询间隔：

```powershell
powershell -ExecutionPolicy Bypass -File .\Start-ButtonRightAlt.ps1 -StateUrl "http://192.168.31.153/state" -PollIntervalMs 80
```

## 当前状态

这个方案依赖 WiFi 和电脑端脚本。现在更推荐使用 `BluetoothVersion`，由 ESP32-C3 直接模拟蓝牙键盘。
