# 记录

## 状态

- 基于 WiFi 的按钮状态采集项目。
- 提供网页和 `/state` JSON 接口供电脑端轮询。

## 验证

- 编译并烧录 `firmware/ButtonWeb/ButtonWeb.ino`。
- 确认开发板连接到目标 WiFi 网络。
- 在浏览器打开开发板 IP，并确认按下按钮时 `/state` 状态变化。
