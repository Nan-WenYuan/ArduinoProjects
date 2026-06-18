# Arduino 项目整理参考

## 目标

本仓库作为 Arduino / ESP32-C3 项目的长期归档库。整理目标是：项目容易查找、硬件信息可复现、代码能直接打开烧录、电脑端工具和固件分离。

## 顶层目录

```text
projects/   Arduino 项目，每个项目一个目录
tools/      电脑端工具、脚本、桌面程序
docs/       公共说明和整理规范
templates/ 复制用的新项目模板
archive/   停用方案、历史方案和实验记录
```

不要把新项目直接放在仓库根目录。根目录只保留仓库级文件，例如 `README.md`、`AGENTS.md`、`.gitignore`。

## Arduino 项目结构

推荐每个项目使用以下结构：

```text
projects/project-name/
├─ README.md
├─ hardware.md
├─ wiring.md
├─ notes.md
├─ assets/
└─ firmware/
   └─ SketchName/
      └─ SketchName.ino
```

`firmware/SketchName/SketchName.ino` 保持 Arduino IDE 兼容：sketch 文件夹名和 `.ino` 主文件名一致。外层项目目录使用小写短横线，例如 `esp32-c3-ble-button`；内部 Arduino sketch 名可以继续使用 Arduino 兼容命名，例如 `BluetoothVersion`。

## 文档要求

- `README.md`: 项目用途、当前状态、推荐板卡、依赖库、烧录入口。
- `hardware.md`: 开发板、模块、按钮、传感器、电源等硬件清单。
- `wiring.md`: 引脚连接表，至少包含 ESP32 引脚、外设引脚、说明。
- `notes.md`: 调试记录、已知问题、版本变化和后续计划。
- `assets/`: 接线图、截图、外壳照片等资料。

## 命名规则

项目目录使用英文小写和短横线：

```text
esp32-c3-ble-button
uno-servo-test
nano-oled-clock
```

工具目录也使用小写短横线。不要使用 `test1`、`new`、`final` 这类不可长期维护的名字。

## Git 工作流

`main` 保存所有稳定项目。开发某个功能时创建临时分支：

```powershell
git switch main
git switch -c dev/esp32-c3-ble-button/change-click-timing
```

完成后合并回 `main`。稳定版本用 tag 标记：

```powershell
git tag esp32-c3-ble-button-v1.0
```

不要把 `node_modules/`、`dist/`、`target/`、可执行文件和临时日志提交到仓库。

## 新项目流程

1. 复制 `templates/arduino-project/` 到 `projects/new-project-name/`。
2. 新建 `firmware/SketchName/SketchName.ino`。
3. 补齐 `README.md`、`hardware.md`、`wiring.md`、`notes.md`。
4. 编译通过后提交：

```powershell
git add projects/new-project-name
git commit -m "Add new-project-name project"
```
