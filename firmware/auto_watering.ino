#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include "include/config.h"

DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

float lastTemp = NAN;
float lastHumidity = NAN;
unsigned long lastSensorRead = 0;
unsigned long lastAutoWaterEnd = 0;
unsigned long manualOnSince = 0;
bool valveOpen = false;
bool manualMode = false;

void setValve(bool open) {
  valveOpen = open;
  bool level = RELAY_ACTIVE_LOW ? !open : open;
  digitalWrite(RELAY_PIN, level ? HIGH : LOW);
}

void readSensor() {
  if (millis() - lastSensorRead < SENSOR_READ_INTERVAL_MS) return;
  lastSensorRead = millis();
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) lastTemp = t;
  if (!isnan(h)) lastHumidity = h;
}

void autoWaterTick() {
  if (manualMode) return;
  if (isnan(lastTemp)) return;
  if (lastTemp < TEMP_THRESHOLD_C) return;
  if (valveOpen) return;
  if (millis() - lastAutoWaterEnd < COOLDOWN_MS) return;

  setValve(true);
  Serial.printf("Auto water ON (temp=%.1f)\n", lastTemp);
}

void valveTimeoutTick() {
  static unsigned long waterStarted = 0;
  if (valveOpen && waterStarted == 0) waterStarted = millis();

  if (!valveOpen) {
    waterStarted = 0;
    return;
  }

  unsigned long maxMs = manualMode ? MANUAL_MAX_ON_MS : WATER_DURATION_MS;
  if (millis() - waterStarted >= maxMs) {
    setValve(false);
    if (manualMode) manualMode = false;
    lastAutoWaterEnd = millis();
    Serial.println("Valve OFF (timeout)");
    waterStarted = 0;
  }
}

String pageHtml() {
  String html = "<!DOCTYPE html><html><head><meta charset=utf-8>";
  html += "<meta name=viewport content=\"width=device-width,initial-scale=1\">";
  html += "<title>Auto Watering</title></head><body>";
  html += "<h1>バルコニー自動散水</h1>";
  html += "<p>温度: ";
  html += isnan(lastTemp) ? "—" : String(lastTemp, 1);
  html += " ℃ / 湿度: ";
  html += isnan(lastHumidity) ? "—" : String(lastHumidity, 1);
  html += " %</p>";
  html += "<p>閾値: " + String(TEMP_THRESHOLD_C, 1) + " ℃</p>";
  html += "<p>弁: " + String(valveOpen ? "OPEN" : "CLOSED");
  html += manualMode ? " (手動)" : " (自動)";
  html += "</p>";
  html += "<p><a href=\"/on\"><button>散水 ON</button></a> ";
  html += "<a href=\"/off\"><button>散水 OFF</button></a></p>";
  html += "</body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html; charset=utf-8", pageHtml());
}

void handleOn() {
  manualMode = true;
  manualOnSince = millis();
  setValve(true);
  server.sendHeader("Location", "/");
  server.send(302);
}

void handleOff() {
  manualMode = false;
  setValve(false);
  lastAutoWaterEnd = millis();
  server.sendHeader("Location", "/");
  server.send(302);
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  setValve(false);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("WiFi connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.begin();
}

void loop() {
  server.handleClient();
  readSensor();
  autoWaterTick();
  valveTimeoutTick();
}
