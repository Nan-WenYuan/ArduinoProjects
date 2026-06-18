# Repository Guidelines

## Project Structure & Module Organization

This repository archives Arduino / ESP32-C3 projects and related desktop tools. Active Arduino projects live under `projects/`, one directory per project. Each project keeps Arduino IDE compatibility by storing sketches as `firmware/SketchName/SketchName.ino`. Desktop helpers and scripts live under `tools/`. Shared workflow and organization notes live under `docs/`. New project scaffolds live under `templates/`, and retired material belongs in `archive/`.

Current project examples include `projects/esp32-c3-ble-button/`, `projects/esp32-c3-button-web/`, and `projects/arduino-blink-test/`. Current tools include `tools/button-alt-tauri/` and `tools/key-simulator/`.

Do not edit generated or dependency outputs such as `tools/button-alt-tauri/node_modules/`, `tools/button-alt-tauri/dist/`, `tools/button-alt-tauri/npm-cache/`, or `tools/button-alt-tauri/src-tauri/target/`.

## Build, Test, and Development Commands

Arduino sketches are built and uploaded with Arduino IDE or Arduino CLI after selecting the correct board and port. Example:

```powershell
arduino-cli compile --fqbn esp32:esp32:esp32c3 projects/esp32-c3-ble-button/firmware/BluetoothVersion
arduino-cli upload -p COM3 --fqbn esp32:esp32:esp32c3 projects/esp32-c3-ble-button/firmware/BluetoothVersion
```

For the Tauri app:

```powershell
cd tools/button-alt-tauri
npm install
npm run dev
npm run build
npm run tauri build
```

Run `npm run build` before committing frontend changes. Run `cargo check` from `tools/button-alt-tauri/src-tauri/` when Rust behavior changes.

## Coding Style & Naming Conventions

Use two-space indentation for Arduino, TypeScript, Vue, JSON, and TOML files. Project directories use lowercase kebab-case, for example `esp32-c3-ble-button`. Arduino sketch folders and primary `.ino` files must match, for example `BluetoothVersion/BluetoothVersion.ino`. Use descriptive constants for pins, timings, credentials, and device names. In TypeScript use camelCase; in Rust use standard `rustfmt` conventions.

## Documentation Language

Write user-facing documentation in Chinese, including root/project `README.md`, `docs/`, `archive/`, hardware notes, wiring notes, and templates meant for human project records. Keep AI-facing or automation-facing instructions in English, including this `AGENTS.md` file and machine-oriented comments where English is clearer.

## Testing Guidelines

There is no dedicated automated test suite yet. For firmware changes, compile the sketch and run a hardware smoke test covering button press, release, double-click, WiFi endpoint, or BLE pairing as applicable. Document board, port, libraries, and test result in the project `notes.md`.

## Commit & Pull Request Guidelines

Keep `main` as the stable archive branch. Use short-lived branches for work, for example `dev/esp32-c3-ble-button/change-click-timing`. Use concise imperative commits such as `Fix BLE double-click timing`.

Pull requests should describe changed directories, hardware tested, board/port assumptions, verification commands, and any required pairing, IP address, or credential setup. Include screenshots for UI changes under `tools/button-alt-tauri/`.

## Security & Configuration Tips

Do not commit real WiFi passwords, personal device names, local IPs, generated binaries, logs, or dependency folders. Use placeholders in sketches and document local configuration in the relevant project README.
