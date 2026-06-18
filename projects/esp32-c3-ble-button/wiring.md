# 接线

| 开发板引脚 | 连接到 | 用途 | 备注 |
| --- | --- | --- | --- |
| 固件中配置的按钮 GPIO | 按钮信号脚 | 按键输入 | 接线前先确认 `firmware/BluetoothVersion/BluetoothVersion.ino` 中的实际 GPIO |
| GND | 按钮地线 | 参考地 | 与固件中的上拉/下拉输入方式保持一致 |
