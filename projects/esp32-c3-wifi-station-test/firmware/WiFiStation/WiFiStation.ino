#include <WiFi.h>

const char *WIFI_SSID = "YOUR_WIFI_SSID";
const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

WiFiServer webServer(80);
unsigned long lastStatusPrint = 0;

void printInfoCard(WiFiClient &client, const char *label, const String &value) {
  client.print("<div class=\"card\"><div class=\"label\">");
  client.print(label);
  client.print("</div><div class=\"value\">");
  client.print(value);
  client.print("</div></div>");
}

void sendBoardInfoPage(WiFiClient &client) {
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html; charset=utf-8");
  client.println("Connection: close");
  client.println();

  client.print("<!doctype html><html lang=\"zh-CN\"><head>");
  client.print("<meta charset=\"utf-8\">");
  client.print("<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">");
  client.print("<title>ESP32-C3 Board Info</title>");
  client.print("<style>");
  client.print("body{margin:0;font-family:Arial,'Microsoft YaHei',sans-serif;background:#f4f7fb;color:#172033;}");
  client.print(".wrap{max-width:760px;margin:0 auto;padding:24px;}");
  client.print("h1{font-size:28px;margin:0 0 8px;}.sub{color:#5f6f89;margin:0 0 22px;}");
  client.print(".grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(220px,1fr));gap:12px;}");
  client.print(".card{background:#fff;border:1px solid #dce4ef;border-radius:8px;padding:16px;box-shadow:0 2px 10px rgba(20,34,55,.06);}");
  client.print(".label{font-size:13px;color:#60708a;margin-bottom:8px;}.value{font-size:18px;font-weight:700;word-break:break-word;}");
  client.print("</style></head><body><main class=\"wrap\">");
  client.print("<h1>ESP32-C3 开发板信息</h1>");
  client.print("<p class=\"sub\">当前网页由开发板本地 HTTP 服务提供</p><section class=\"grid\">");

  printInfoCard(client, "WiFi 状态", WiFi.status() == WL_CONNECTED ? "已连接" : "未连接");
  printInfoCard(client, "SSID", WiFi.SSID());
  printInfoCard(client, "IP 地址", WiFi.localIP().toString());
  printInfoCard(client, "MAC 地址", WiFi.macAddress());
  printInfoCard(client, "WiFi 信号", String(WiFi.RSSI()) + " dBm");
  printInfoCard(client, "芯片型号", ESP.getChipModel());
  printInfoCard(client, "芯片版本", String(ESP.getChipRevision()));
  printInfoCard(client, "CPU 频率", String(ESP.getCpuFreqMHz()) + " MHz");
  printInfoCard(client, "Flash 大小", String(ESP.getFlashChipSize() / 1024 / 1024) + " MB");
  printInfoCard(client, "可用内存", String(ESP.getFreeHeap()) + " bytes");
  printInfoCard(client, "运行时间", String(millis() / 1000) + " 秒");

  client.print("</section></main></body></html>");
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
      Serial.print("HTTP request: ");
      Serial.println(requestLine);

      while (client.available()) {
        String header = client.readStringUntil('\n');
        if (header == "\r") {
          break;
        }
      }

      sendBoardInfoPage(client);
      break;
    }
    delay(1);
  }

  delay(1);
  client.stop();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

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

  webServer.begin();

  Serial.println("HTTP server started");
  Serial.print("Open: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  handleWebClient();

  unsigned long now = millis();
  if (now - lastStatusPrint >= 3000) {
    lastStatusPrint = now;

    if (WiFi.status() == WL_CONNECTED) {
      Serial.print("Connected, IP address: ");
      Serial.println(WiFi.localIP());
    } else {
      Serial.print("WiFi not connected, status: ");
      Serial.println(WiFi.status());
    }
  }

  delay(2);
}
