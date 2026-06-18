# ButtonWeb

这是 WiFi 版按钮状态监控程序，运行在 ESP32-C3 上。

## 功能

- 连接代码中配置的 WiFi。
- 使用 `GPIO4` 作为按钮输入，`LOW` 表示按下，`HIGH` 表示松开。
- 在 80 端口启动 HTTP 服务。
- 浏览器打开 ESP32-C3 的 IP 地址后，可以看到按钮状态网页。
- 提供 `/state` JSON 接口，供电脑端程序轮询。

## `/state` 接口

返回内容包含：

- `pin`：按钮引脚。
- `value`：GPIO 原始电平。
- `pressed`：是否按下。
- `uptime`：开发板运行秒数。
- `millis`：开发板运行毫秒数。

## 适用场景

这个版本适合需要通过 WiFi 查看或读取按钮状态的场景。后来已经发展出 `BluetoothVersion`，如果只是为了控制电脑按键，优先使用蓝牙版本。
