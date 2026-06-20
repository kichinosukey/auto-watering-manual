# ファームウェア — 書き込みと動作確認

## 事前準備

1. [Arduino IDE](https://www.arduino.cc/en/software) をインストール
2. **Board Manager** で `esp32` by Espressif Systems をインストール
3. **ライブラリマネージャ** で `DHT sensor library` (Adafruit) をインストール

## 設定変更

`firmware/include/config.h` を開き、最低限次を変更:

```c
#define WIFI_SSID "あなたのSSID"
#define WIFI_PASSWORD "あなたのパスワード"
```

2.4GHz Wi-Fi のみ対応（ESP32 の制約）。

## 書き込み手順（Arduino IDE）

1. `firmware/auto_watering.ino` を開く
2. ツール → ボード → **ESP32 Dev Module**
3. ツール → ポート → USB 接続された COM ポート
4. **書き込み** をクリック

## シリアルモニタ確認

- ボーレート: **115200**
- 起動後 `WiFi connecting....` → `IP: 192.168.x.x` が表示されれば OK
- ブラウザでその IP を開く

## arduino-cli（任意）

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install "DHT sensor library"
cd firmware
arduino-cli compile --fqbn esp32:esp32:esp32 auto_watering.ino
arduino-cli upload -p /dev/cu.usbserial-* --fqbn esp32:esp32:esp32 auto_watering.ino
```

（ポート名は環境に合わせて変更。macOS は `ls /dev/cu.*` で確認）

## 動作確認の目安

| 確認項目 | 期待結果 |
|---------|---------|
| シリアル IP 表示 | 192.168.x.x 形式 |
| ブラウザ `/` | 温湿度と閾値が表示 |
| `/on` | リレー作動音、弁開（P4 以降） |
| 温度 ≥ 閾値 | 自動で散水ログ `Auto water ON` |

## コード上の追跡ポイント

| 機能 | 場所 |
|------|------|
| 温度閾値 | `config.h` → `TEMP_THRESHOLD_C` |
| 自動トリガ | `autoWaterTick()` |
| Web 手動 ON/OFF | `handleOn()` / `handleOff()` |
| ルート UI | `handleRoot()` / `pageHtml()` |

カスタマイズは [`customization.md`](customization.md) を参照。
