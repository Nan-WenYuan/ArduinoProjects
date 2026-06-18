#include <WiFi.h>

const char *AP_SSID = "esp32-c3";

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_AP);

  if (WiFi.softAP(AP_SSID)) {
    Serial.println("WiFi AP started");
    Serial.print("SSID: ");
    Serial.println(AP_SSID);
    Serial.print("IP address: ");
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println("Failed to start WiFi AP");
  }
}

void loop() {
  delay(1000);
}
