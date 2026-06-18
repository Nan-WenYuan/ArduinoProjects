#include <WiFi.h>

const char *WIFI_SSID = "YOUR_WIFI_SSID";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const int BUTTON_PIN = 4;

WiFiServer webServer(80);
unsigned long lastSerialPrint = 0;

void sendHeader(WiFiClient &client, const char *contentType) {
  client.println("HTTP/1.1 200 OK");
  client.print("Content-Type: ");
  client.println(contentType);
  client.println("Cache-Control: no-store");
  client.println("Connection: close");
  client.println();
}

void sendPage(WiFiClient &client) {
  sendHeader(client, "text/html; charset=utf-8");
  client.print("<!doctype html><html lang=\"zh-CN\"><head>");
  client.print("<meta charset=\"utf-8\">");
  client.print("<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">");
  client.print("<title>ESP32-C3 Button Monitor</title>");
  client.print("<style>");
  client.print("body{margin:0;font-family:Arial,'Microsoft YaHei',sans-serif;background:#f4f7fb;color:#172033;}");
  client.print(".wrap{max-width:680px;margin:0 auto;padding:28px;}");
  client.print("h1{font-size:28px;margin:0 0 8px;}.sub{color:#5f6f89;margin:0 0 24px;}");
  client.print(".panel{background:#fff;border:1px solid #dce4ef;border-radius:8px;padding:22px;box-shadow:0 2px 10px rgba(20,34,55,.06);}");
  client.print(".status{font-size:34px;font-weight:700;margin:12px 0;}.on{color:#0b7a45;}.off{color:#b42318;}");
  client.print(".row{display:flex;justify-content:space-between;border-top:1px solid #edf1f7;padding:12px 0;font-size:16px;gap:16px;}");
  client.print(".label{color:#60708a;}.value{font-weight:700;text-align:right;word-break:break-word;}");
  client.print("</style></head><body><main class=\"wrap\">");
  client.print("<h1>ESP32-C3 按钮状态</h1>");
  client.print("<p class=\"sub\">GPIO4 实时检测页面</p>");
  client.print("<section class=\"panel\">");
  client.print("<div class=\"label\">当前状态</div>");
  client.print("<div id=\"status\" class=\"status off\">读取中...</div>");
  client.print("<div class=\"row\"><span class=\"label\">最后更新时间</span><span id=\"updated\" class=\"value\">--</span></div>");
  client.print("<div class=\"row\"><span class=\"label\">开发板运行时间</span><span id=\"uptime\" class=\"value\">--</span></div>");
  client.print("<div class=\"row\"><span class=\"label\">GPIO</span><span class=\"value\">GPIO4</span></div>");
  client.print("<div class=\"row\"><span class=\"label\">IP</span><span class=\"value\">");
  client.print(WiFi.localIP());
  client.print("</span></div>");
  client.print("<div class=\"row\"><span class=\"label\">MAC</span><span class=\"value\">");
  client.print(WiFi.macAddress());
  client.print("</span></div>");
  client.print("<div class=\"row\"><span class=\"label\">芯片</span><span class=\"value\">");
  client.print(ESP.getChipModel());
  client.print("</span></div></section>");
  client.print("<script>");
  client.print("function fmt(s){const h=Math.floor(s/3600),m=Math.floor(s%3600/60),x=s%60;return h+'时 '+m+'分 '+x+'秒';}");
  client.print("async function tick(){try{const r=await fetch('/state',{cache:'no-store'});const j=await r.json();const el=document.getElementById('status');el.textContent=j.pressed?'按钮按下':'按钮松开';el.className='status '+(j.pressed?'on':'off');document.getElementById('uptime').textContent=fmt(j.uptime);document.getElementById('updated').textContent=new Date().toLocaleTimeString();}catch(e){document.getElementById('status').textContent='连接中断';}}");
  client.print("tick();setInterval(tick,300);");
  client.print("</script></main></body></html>");
}

void sendState(WiFiClient &client) {
  int value = digitalRead(BUTTON_PIN);
  sendHeader(client, "application/json; charset=utf-8");
  client.print("{\"pin\":");
  client.print(BUTTON_PIN);
  client.print(",\"value\":");
  client.print(value);
  client.print(",\"pressed\":");
  client.print(value == LOW ? "true" : "false");
  client.print(",\"uptime\":");
  client.print(millis() / 1000);
  client.print(",\"millis\":");
  client.print(millis());
  client.print("}");
}

void sendNotFound(WiFiClient &client) {
  client.println("HTTP/1.1 404 Not Found");
  client.println("Content-Type: text/plain; charset=utf-8");
  client.println("Connection: close");
  client.println();
  client.println("Not found");
}

void handleWebClient() {
  WiFiClient client = webServer.available();
  if (!client) {
    return;
  }

  unsigned long start = millis();
  while (client.connected() && millis() - start < 1000) {
    if (client.available()) {
      String requestLine = client.readStringUntil('\r');
      client.readStringUntil('\n');

      while (client.available()) {
        String header = client.readStringUntil('\n');
        if (header == "\r") {
          break;
        }
      }

      if (requestLine.startsWith("GET /state ")) {
        sendState(client);
      } else if (requestLine.startsWith("GET / ")) {
        sendPage(client);
      } else {
        sendNotFound(client);
      }
      break;
    }
    delay(1);
  }

  delay(1);
  client.stop();
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to ");
  Serial.println(WIFI_SSID);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  connectWiFi();

  webServer.begin();
  Serial.println("HTTP server started");
  Serial.print("Open: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  handleWebClient();

  unsigned long now = millis();
  if (now - lastSerialPrint >= 1000) {
    lastSerialPrint = now;
    Serial.print("GPIO4: ");
    Serial.println(digitalRead(BUTTON_PIN) == LOW ? "LOW / pressed" : "HIGH / released");
  }

  delay(2);
}
