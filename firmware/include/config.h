#pragma once

// Wi-Fi — 書き込み前に自宅 SSID に変更
#define WIFI_SSID "YOUR_SSID"
#define WIFI_PASSWORD "YOUR_PASSWORD"

// 温度閾値（℃）— 記事デフォルト 37
#define TEMP_THRESHOLD_C 37.0f

// 散水時間（ミリ秒）
#define WATER_DURATION_MS 30000

// 手動 ON の最大継続時間（溢水防止）
#define MANUAL_MAX_ON_MS 30000

// センサー読取間隔
#define SENSOR_READ_INTERVAL_MS 5000

// 自動散水後のクールダウン
#define COOLDOWN_MS 120000

// ピン割当 — pin-terminal-map.md と一致
#define DHT_PIN 4
#define RELAY_PIN 16
#define RELAY_ACTIVE_LOW true

// DHT22 を使用（DHT11 の場合は DHT11 に変更）
#define DHT_TYPE DHT22
