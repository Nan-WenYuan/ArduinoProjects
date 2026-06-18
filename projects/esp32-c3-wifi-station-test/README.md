# WiFiStation

这是 ESP32-C3 的 WiFi Station 模式测试程序。

## 功能

- 连接代码中配置的 WiFi。
- 在 80 端口启动 HTTP 服务。
- 浏览器打开开发板 IP 后，显示开发板和网络信息。

## 页面显示内容

- WiFi 连接状态。
- SSID。
- IP 地址。
- MAC 地址。
- WiFi 信号强度。
- 芯片型号和版本。
- CPU 频率。
- Flash 大小。
- 可用内存。
- 运行时间。

## 用途

主要用于验证 ESP32-C3 能否正常连接局域网，并确认开发板 IP、芯片信息和 HTTP 服务是否工作。
