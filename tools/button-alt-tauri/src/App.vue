<script setup lang="ts">
import { computed, onMounted, ref } from "vue";
import { invoke } from "@tauri-apps/api/core";
import { listen } from "@tauri-apps/api/event";

type MonitorSnapshot = {
  running: boolean;
  url: string;
  connected: boolean;
  pressed: boolean;
  right_alt_down: boolean;
  last_error: string | null;
  last_update: string | null;
  uptime: number;
  value: number;
};

type LogEntry = {
  time: string;
  event: string;
  detail: string;
};

const state = ref<MonitorSnapshot>({
  running: false,
  url: "http://192.168.31.153/state",
  connected: false,
  pressed: false,
  right_alt_down: false,
  last_error: null,
  last_update: null,
  uptime: 0,
  value: 1
});

const autoStart = ref(false);
const logs = ref<LogEntry[]>([]);
const urlInput = ref(state.value.url);
const busy = ref(false);

const statusText = computed(() => {
  if (!state.value.running) return "未启动";
  if (!state.value.connected) return "等待连接";
  return state.value.pressed ? "按钮按下" : "按钮松开";
});

const statusClass = computed(() => ({
  running: state.value.running,
  pressed: state.value.pressed,
  offline: state.value.running && !state.value.connected
}));

function formatUptime(seconds: number) {
  const h = Math.floor(seconds / 3600);
  const m = Math.floor((seconds % 3600) / 60);
  const s = seconds % 60;
  return `${h}时 ${m}分 ${s}秒`;
}

async function refresh() {
  state.value = await invoke<MonitorSnapshot>("get_status");
  urlInput.value = state.value.url;
  autoStart.value = await invoke<boolean>("get_autostart");
  logs.value = await invoke<LogEntry[]>("get_logs", { limit: 120 });
}

async function start() {
  busy.value = true;
  try {
    await invoke("start_monitor", { url: urlInput.value, pollMs: 80 });
    await refresh();
  } finally {
    busy.value = false;
  }
}

async function stop() {
  busy.value = true;
  try {
    await invoke("stop_monitor");
    await refresh();
  } finally {
    busy.value = false;
  }
}

async function setAutoStart() {
  autoStart.value = await invoke<boolean>("set_autostart", { enabled: autoStart.value });
}

async function clearLogs() {
  await invoke("clear_logs");
  logs.value = [];
}

onMounted(async () => {
  await refresh();

  if (autoStart.value && !state.value.running) {
    await start();
  }

  await listen<MonitorSnapshot>("monitor://state", (event) => {
    state.value = event.payload;
    urlInput.value = event.payload.url;
  });

  await listen<LogEntry>("monitor://log", (event) => {
    logs.value.unshift(event.payload);
    logs.value = logs.value.slice(0, 120);
  });
});
</script>

<template>
  <main class="app-shell">
    <section class="topbar">
      <div>
        <h1>按键模拟</h1>
        <p>ESP32-C3 按钮状态转右 Alt</p>
      </div>
      <div class="status-pill" :class="statusClass">{{ statusText }}</div>
    </section>

    <section class="control-band">
      <label class="field">
        <span>网页或状态地址</span>
        <input v-model="urlInput" :disabled="state.running" />
      </label>

      <div class="actions">
        <button v-if="!state.running" :disabled="busy" @click="start">启动监听</button>
        <button v-else :disabled="busy" class="secondary" @click="stop">停止监听</button>
      </div>

      <label class="switch">
        <input v-model="autoStart" type="checkbox" @change="setAutoStart" />
        <span>开机自动启动</span>
      </label>
    </section>

    <section class="metrics">
      <div class="metric">
        <span>连接</span>
        <strong>{{ state.connected ? "正常" : "未连接" }}</strong>
      </div>
      <div class="metric">
        <span>GPIO 值</span>
        <strong>{{ state.value }}</strong>
      </div>
      <div class="metric">
        <span>输出规则</span>
        <strong>单击右Alt / 双击回车</strong>
      </div>
      <div class="metric">
        <span>开发板运行时间</span>
        <strong>{{ formatUptime(state.uptime) }}</strong>
      </div>
      <div class="metric wide">
        <span>最后更新</span>
        <strong>{{ state.last_update || "--" }}</strong>
      </div>
      <div class="metric wide">
        <span>错误</span>
        <strong>{{ state.last_error || "无" }}</strong>
      </div>
    </section>

    <section class="log-panel">
      <div class="log-head">
        <h2>日志</h2>
        <button class="ghost" @click="clearLogs">清空</button>
      </div>
      <div class="log-list">
        <div v-if="logs.length === 0" class="empty">暂无日志</div>
        <div v-for="item in logs" :key="`${item.time}-${item.event}-${item.detail}`" class="log-row">
          <span class="log-time">{{ item.time }}</span>
          <span class="log-event">{{ item.event }}</span>
          <span class="log-detail">{{ item.detail }}</span>
        </div>
      </div>
    </section>
  </main>
</template>
