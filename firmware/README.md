# Firmware

## 依存ライブラリ（Arduino IDE）

| ライブラリ | 用途 |
|-----------|------|
| DHT sensor library (Adafruit) | 温湿度センサー |
| Adafruit Unified Sensor | DHT の依存 |

Board Manager: **esp32 by Espressif Systems**（ESP32 Dev Module）

## ファイル

| ファイル | 内容 |
|---------|------|
| `auto_watering.ino` | メインスケッチ |
| `include/config.h` | Wi-Fi・閾値・ピン設定 |

書き込み手順は [`docs/firmware.md`](../docs/firmware.md) を参照。
