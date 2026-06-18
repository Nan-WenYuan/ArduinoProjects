#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use chrono::Local;
use reqwest::blocking::Client;
use serde::{Deserialize, Serialize};
use std::{
    fs::{self, OpenOptions},
    io::Write,
    path::PathBuf,
    sync::{Arc, Mutex},
    thread,
    time::{Duration, Instant},
};
use tauri::{AppHandle, Emitter, Manager, State};
use windows::Win32::UI::Input::KeyboardAndMouse::{
    keybd_event, KEYBD_EVENT_FLAGS, KEYEVENTF_KEYUP, VK_RETURN, VK_RMENU,
};
use winreg::{enums::HKEY_CURRENT_USER, RegKey};

#[derive(Debug, Clone, Serialize)]
struct MonitorSnapshot {
    running: bool,
    url: String,
    connected: bool,
    pressed: bool,
    right_alt_down: bool,
    last_error: Option<String>,
    last_update: Option<String>,
    uptime: u64,
    value: i32,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
struct LogEntry {
    time: String,
    event: String,
    detail: String,
}

#[derive(Debug, Deserialize)]
struct EspState {
    value: i32,
    pressed: bool,
    uptime: Option<u64>,
}

#[derive(Debug)]
struct MonitorInner {
    snapshot: MonitorSnapshot,
    stop: bool,
}

#[derive(Clone)]
struct AppState {
    inner: Arc<Mutex<MonitorInner>>,
    logs: Arc<Mutex<Vec<LogEntry>>>,
}

fn now_text() -> String {
    Local::now().format("%Y-%m-%d %H:%M:%S").to_string()
}

fn default_snapshot() -> MonitorSnapshot {
    MonitorSnapshot {
        running: false,
        url: "http://192.168.31.153/state".to_string(),
        connected: false,
        pressed: false,
        right_alt_down: false,
        last_error: None,
        last_update: None,
        uptime: 0,
        value: 1,
    }
}

fn log_path(app: &AppHandle) -> PathBuf {
    app.path()
        .app_log_dir()
        .unwrap_or_else(|_| std::env::current_dir().unwrap_or_else(|_| PathBuf::from(".")))
        .join("button-alt.log")
}

fn add_log(app: &AppHandle, state: &AppState, event: &str, detail: &str) {
    let entry = LogEntry {
        time: now_text(),
        event: event.to_string(),
        detail: detail.to_string(),
    };

    if let Ok(mut logs) = state.logs.lock() {
        logs.insert(0, entry.clone());
        logs.truncate(500);
    }

    let path = log_path(app);
    if let Some(parent) = path.parent() {
        let _ = fs::create_dir_all(parent);
    }
    if let Ok(mut file) = OpenOptions::new().create(true).append(true).open(path) {
        let _ = writeln!(file, "{}\t{}\t{}", entry.time, entry.event, entry.detail);
    }

    let _ = app.emit("monitor://log", entry);
}

fn emit_snapshot(app: &AppHandle, state: &AppState) {
    if let Ok(inner) = state.inner.lock() {
        let _ = app.emit("monitor://state", inner.snapshot.clone());
    }
}

fn set_right_alt(down: bool) {
    unsafe {
        if down {
            keybd_event(VK_RMENU.0 as u8, 0, KEYBD_EVENT_FLAGS(0), 0);
        } else {
            keybd_event(VK_RMENU.0 as u8, 0, KEYEVENTF_KEYUP, 0);
        }
    }
}

fn tap_key(vk: u8) {
    unsafe {
        keybd_event(vk, 0, KEYBD_EVENT_FLAGS(0), 0);
        thread::sleep(Duration::from_millis(35));
        keybd_event(vk, 0, KEYEVENTF_KEYUP, 0);
    }
}

fn tap_right_alt() {
    tap_key(VK_RMENU.0 as u8);
}

fn tap_enter() {
    tap_key(VK_RETURN.0 as u8);
}

fn release_right_alt_if_needed(app: &AppHandle, state: &AppState) {
    let should_release = {
        let mut inner = state.inner.lock().expect("monitor state poisoned");
        if inner.snapshot.right_alt_down {
            inner.snapshot.right_alt_down = false;
            true
        } else {
            false
        }
    };

    if should_release {
        set_right_alt(false);
        add_log(app, state, "右Alt松开", "读取失败或停止监听");
        emit_snapshot(app, state);
    }
}

fn normalize_state_url(url: &str) -> String {
    let trimmed = url.trim();
    if trimmed.ends_with("/state") {
        trimmed.to_string()
    } else if trimmed.ends_with('/') {
        format!("{}state", trimmed)
    } else {
        format!("{}/state", trimmed)
    }
}

fn load_log_file(app: &AppHandle) -> Vec<LogEntry> {
    let path = log_path(app);
    let Ok(text) = fs::read_to_string(path) else {
        return Vec::new();
    };

    text.lines()
        .rev()
        .take(500)
        .filter_map(|line| {
            let mut parts = line.splitn(3, '\t');
            Some(LogEntry {
                time: parts.next()?.to_string(),
                event: parts.next()?.to_string(),
                detail: parts.next().unwrap_or_default().to_string(),
            })
        })
        .collect()
}

#[tauri::command]
fn get_status(state: State<'_, AppState>) -> MonitorSnapshot {
    state.inner.lock().expect("monitor state poisoned").snapshot.clone()
}

#[tauri::command]
fn get_logs(app: AppHandle, state: State<'_, AppState>, limit: usize) -> Vec<LogEntry> {
    let mut logs = state.logs.lock().expect("log state poisoned");
    if logs.is_empty() {
        *logs = load_log_file(&app);
    }
    logs.iter().take(limit).cloned().collect()
}

#[tauri::command]
fn clear_logs(app: AppHandle, state: State<'_, AppState>) -> Result<(), String> {
    state.logs.lock().map_err(|e| e.to_string())?.clear();
    let path = log_path(&app);
    if path.exists() {
        fs::remove_file(path).map_err(|e| e.to_string())?;
    }
    Ok(())
}

#[tauri::command]
fn stop_monitor(app: AppHandle, state: State<'_, AppState>) -> Result<(), String> {
    {
        let mut inner = state.inner.lock().map_err(|e| e.to_string())?;
        inner.stop = true;
        inner.snapshot.running = false;
        inner.snapshot.connected = false;
    }
    release_right_alt_if_needed(&app, &state);
    add_log(&app, &state, "监听停止", "手动停止");
    emit_snapshot(&app, &state);
    Ok(())
}

#[tauri::command]
fn start_monitor(app: AppHandle, state: State<'_, AppState>, url: String, poll_ms: u64) -> Result<(), String> {
    let url = normalize_state_url(&url);

    {
        let mut inner = state.inner.lock().map_err(|e| e.to_string())?;
        if inner.snapshot.running {
            inner.snapshot.url = url.clone();
            return Ok(());
        }
        inner.stop = false;
        inner.snapshot.running = true;
        inner.snapshot.url = url.clone();
        inner.snapshot.last_error = None;
    }

    add_log(&app, &state, "监听启动", &url);
    emit_snapshot(&app, &state);

    let app_for_thread = app.clone();
    let state_for_thread = state.inner().clone();
    thread::spawn(move || {
        let client = Client::builder()
            .timeout(Duration::from_secs(2))
            .build()
            .expect("failed to build http client");

        let mut last_pressed = false;
        let mut pending_single_press: Option<Instant> = None;
        let double_press_window = Duration::from_millis(450);

        loop {
            {
                let inner = state_for_thread.inner.lock().expect("monitor state poisoned");
                if inner.stop {
                    break;
                }
            }

            match client.get(&url).send().and_then(|resp| resp.error_for_status()).and_then(|resp| resp.json::<EspState>()) {
                Ok(esp) => {
                    let mut button_pressed_edge = false;
                    {
                        let mut inner = state_for_thread.inner.lock().expect("monitor state poisoned");
                        inner.snapshot.connected = true;
                        inner.snapshot.pressed = esp.pressed;
                        inner.snapshot.value = esp.value;
                        inner.snapshot.uptime = esp.uptime.unwrap_or(0);
                        inner.snapshot.last_update = Some(now_text());
                        inner.snapshot.last_error = None;

                        if esp.pressed && !last_pressed {
                            button_pressed_edge = true;
                        }
                        inner.snapshot.right_alt_down = false;
                    }

                    if button_pressed_edge {
                        let now = Instant::now();
                        if pending_single_press
                            .map(|last| now.duration_since(last) <= double_press_window)
                            .unwrap_or(false)
                        {
                            pending_single_press = None;
                            tap_enter();
                            add_log(&app_for_thread, &state_for_thread, "回车", "按钮双击");
                        } else {
                            pending_single_press = Some(now);
                            add_log(&app_for_thread, &state_for_thread, "按钮按下", "等待是否双击");
                        }
                    }

                    if !esp.pressed && last_pressed {
                        add_log(&app_for_thread, &state_for_thread, "按钮松开", "ESP32 pressed=false");
                    }

                    if let Some(press_time) = pending_single_press {
                        if Instant::now().duration_since(press_time) > double_press_window {
                            pending_single_press = None;
                            tap_right_alt();
                            add_log(&app_for_thread, &state_for_thread, "右Alt", "按钮单击");
                        }
                    }
                    last_pressed = esp.pressed;
                    emit_snapshot(&app_for_thread, &state_for_thread);
                }
                Err(err) => {
                    {
                        let mut inner = state_for_thread.inner.lock().expect("monitor state poisoned");
                        inner.snapshot.connected = false;
                        inner.snapshot.last_error = Some(err.to_string());
                        inner.snapshot.last_update = Some(now_text());
                    }
                    release_right_alt_if_needed(&app_for_thread, &state_for_thread);
                    emit_snapshot(&app_for_thread, &state_for_thread);
                }
            }

            thread::sleep(Duration::from_millis(poll_ms.max(30)));

            if let Some(press_time) = pending_single_press {
                if Instant::now().duration_since(press_time) > double_press_window {
                    pending_single_press = None;
                    tap_right_alt();
                    add_log(&app_for_thread, &state_for_thread, "右Alt", "按钮单击");
                }
            }
        }

        release_right_alt_if_needed(&app_for_thread, &state_for_thread);
        {
            let mut inner = state_for_thread.inner.lock().expect("monitor state poisoned");
            inner.snapshot.running = false;
            inner.snapshot.connected = false;
        }
        emit_snapshot(&app_for_thread, &state_for_thread);
    });

    Ok(())
}

fn run_key_path() -> Result<PathBuf, String> {
    let exe = std::env::current_exe().map_err(|e| e.to_string())?;
    Ok(exe)
}

#[tauri::command]
fn get_autostart() -> Result<bool, String> {
    let hkcu = RegKey::predef(HKEY_CURRENT_USER);
    let run = hkcu.open_subkey("Software\\Microsoft\\Windows\\CurrentVersion\\Run").map_err(|e| e.to_string())?;
    let value: Result<String, _> = run.get_value("ButtonRightAlt");
    Ok(value.is_ok())
}

#[tauri::command]
fn set_autostart(enabled: bool) -> Result<bool, String> {
    let hkcu = RegKey::predef(HKEY_CURRENT_USER);
    let (run, _) = hkcu
        .create_subkey("Software\\Microsoft\\Windows\\CurrentVersion\\Run")
        .map_err(|e| e.to_string())?;

    if enabled {
        let exe = run_key_path()?;
        run.set_value("ButtonRightAlt", &format!("\"{}\"", exe.display()))
            .map_err(|e| e.to_string())?;
    } else {
        let _ = run.delete_value("ButtonRightAlt");
    }

    Ok(enabled)
}

pub fn run() {
    let state = AppState {
        inner: Arc::new(Mutex::new(MonitorInner {
            snapshot: default_snapshot(),
            stop: false,
        })),
        logs: Arc::new(Mutex::new(Vec::new())),
    };

    tauri::Builder::default()
        .manage(state)
        .invoke_handler(tauri::generate_handler![
            get_status,
            get_logs,
            clear_logs,
            start_monitor,
            stop_monitor,
            get_autostart,
            set_autostart
        ])
        .run(tauri::generate_context!())
        .expect("error while running tauri application");
}

fn main() {
    run();
}
