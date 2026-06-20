# ピン・端子対応表

本マニュアルのデフォルト配線。`firmware/include/config.h` と一致させること。

## 低電圧側（ESP32 ↔ センサー ↔ リレー）

| 信号名 | ESP32 | 相手部品端子 | 備考 |
|--------|-------|-------------|------|
| DHT データ | GPIO **4** | DHT SIG / DATA | 3.3V 動作。モジュール版は基板の DAT |
| DHT VCC | 3V3 | DHT VCC / + | |
| DHT GND | GND | DHT GND / - | |
| リレー IN | GPIO **16** | IN / SIG | ロジック入力 |
| リレー VCC | 5V (VIN/USB) | VCC | ジャンパで 5V 選択のモジュールあり |
| リレー GND | GND | GND | ESP32 GND と共通 |

## リレー ↔ AC 負荷（電磁弁）

| 信号名 | リレー端子 | 相手部品 | 備考 |
|--------|-----------|---------|------|
| AC 入力（火） | COM | 電源側（プラグ片側） | **作業前にブレーカー OFF** |
| AC 出力（火） | NO | 電磁弁へ | 通電開弁: NO 経由で弁に送る典型構成 |
| AC 中立 | — | コンセント中立を直結 | リレーは火線側のみ切替が一般的 |

> **⚠ 100V 配線は感電の危険があります。** 資格が必要な作業の境界は [`safety-checklist.md`](../safety-checklist.md) を参照。

## デフォルト定数（config.h）

```c
#define DHT_PIN 4
#define RELAY_PIN 16
#define RELAY_ACTIVE_LOW true
```

ピンを変更した場合は配線図 SVG も更新すること。
