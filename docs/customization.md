# カスタマイズガイド

`firmware/include/config.h` と `firmware/auto_watering.ino` を編集。変更後は **再書き込み** が必要。

| 変更したいこと | 編集箇所 | 注意 |
|----------------|----------|------|
| 温度閾値 | `TEMP_THRESHOLD_C` | 低すぎると過散水・階下迷惑 |
| 自動散水時間 | `WATER_DURATION_MS` | ミリ秒（30000 = 30秒） |
| 手動 ON 上限 | `MANUAL_MAX_ON_MS` | 放置時の溢水防止 |
| クールダウン | `COOLDOWN_MS` | 連続自動作動の間隔 |
| Wi-Fi | `WIFI_SSID` / `WIFI_PASSWORD` | 2.4GHz のみ |
| センサー型 | `DHT_TYPE` | DHT11 / DHT22 |
| ピン変更 | `DHT_PIN`, `RELAY_PIN` | [`pin-terminal-map.md`](diagrams/pin-terminal-map.md) も更新 |
| リレー論理反転 | `RELAY_ACTIVE_LOW` | リレーが常時 ON なら `true`/`false` を切替 |
| 手動 UI 文言 | `pageHtml()` 内 HTML | UTF-8 維持。ボタンラベル変更可 |
| Web ルート追加 | `setup()` の `server.on(...)` | 上級者向け |

## 例: 閾値を 35℃ に変更

```c
#define TEMP_THRESHOLD_C 35.0f
```

## 例: 散水を 1 分に

```c
#define WATER_DURATION_MS 60000
```

## 配線図との整合

ピンやリレー論理を変えたら、必ず次も更新:

1. `docs/diagrams/pin-terminal-map.md`
2. 必要なら SVG 配線図
3. `docs/build-guide.md` P1/P4 の記述
