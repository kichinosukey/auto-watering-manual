# Auto-Watering Manual — Design Spec

**Date:** 2026-06-20  
**Status:** draft  
**Planning spec:** `docs/planning-spec.md`

## Context

[本田み。氏の Note 記事](https://note.com/f168l/n/n22884bba0859) は、バルコニーの猛暑対策として ESP32 ベースの自動散水システムを紹介している。構成は次のとおり。

| ブロック | 役割 |
|----------|------|
| 温湿度センサー | バルコニー温度・湿度の計測 |
| ESP32 | センサー読取、37℃ 超で散水トリガ、Wi-Fi + Web UI |
| 5V リレーモジュール | ESP32 の低電圧信号で AC100V 回路を開閉 |
| 電磁弁 (AC100V) | 蛇口に接続し水流を制御（通電で開、断電で閉） |
| ミストチューブ | バルコニーに噴霧ノズルを張り巡らせる |

記事は写真と概略図が中心で、部品表・配線詳細・ソースコードは省略されている。本リポジトリは「記事を再現可能なマニュアル一式」として、部品調達から最終確認までを文書化する。

## Goals (from planning-spec)

- 部品リスト（代替品含む）
- 回路図・配線図
- ESP32 ファームウェア + 書き込み手順
- 段階的ビルド手順（各フェーズに合格基準）
- 安全・電気・防水チェックリスト
- トラブルシューティング FAQ
- カスタマイズ手順（閾値・散水時間・手動 UI）

## Approaches Considered

### Approach A — Arduino IDE + 単一 `.ino`（推奨）

| | |
|---|---|
| **概要** | PlatformIO なし。Arduino IDE で ESP32 ボードマネージャ + DHT + WebServer ライブラリを使い、記事と同じ「書いて焼く」体験を再現 |
| **長所** | 初心者に最も馴染みやすい。記事の「コードを書き込む」流れと一致。依存が少ない |
| **短所** | 設定値がコード内定数になりがち（`config.h` で緩和可能） |
| **選定理由** | 対象読者は DIY 初級者。ビルドツールの学習コストを避け、マニュアルの主目的（実機作成）に集中できる |

### Approach B — PlatformIO + `config.json` / `config.h`

| | |
|---|---|
| **概要** | VS Code + PlatformIO で依存管理。設定をファイル分離 |
| **長所** | 再現性・CI 向き。ライブラリバージョン固定が容易 |
| **短所** | 初級者のセットアップが重い。マニュアルが長くなる |
| **不採用理由** | planning-spec の「未経験者が迷わず」に対しオーバーヘッドが大きい |

### Approach C — ESP-IDF (native)

| | |
|---|---|
| **概要** | Espressif 公式 SDK で実装 |
| **長所** | 本番 IoT 向き、低レベル制御 |
| **短所** | 学習曲線が急。記事の Arduino 系エコシステムと乖離 |
| **不採用理由** | スコープ外。YAGNI |

**決定: Approach A** をベースとし、カスタマイズは `firmware/include/config.h` に集約する。

## System Architecture

```
┌─────────────┐     GPIO      ┌──────────────┐    AC100V    ┌─────────────┐
│  DHT22/11   │──────────────▶│    ESP32     │─────────────▶│ Relay Module│──┐
│  (温湿度)    │               │  Wi-Fi STA   │   5V logic   │  (光結合)    │  │
└─────────────┘               │  WebServer   │              └─────────────┘  │
                              │  Auto logic  │                                 │
                              └──────┬───────┘                                 │
                                     │ HTTP (browser)                          │
                                     ▼                                         ▼
                              ┌─────────────┐                          ┌─────────────┐
                              │ Phone / PC  │                          │ Solenoid    │
                              │ Manual ON/OFF│                          │ Valve 100V  │
                              │ Temp display │                          └──────┬──────┘
                              └─────────────┘                                 │
                                                                              ▼
                                                                       ┌─────────────┐
                                                                       │ Mist tubing │
                                                                       │ + nozzles   │
                                                                       └─────────────┘
```

### Control logic (default)

1. **自動モード:** `loop()` で N 秒ごとに温湿度を読取。温度 ≥ `TEMP_THRESHOLD_C`（デフォルト 37.0）かつクールダウン経過時、リレー ON → `WATER_DURATION_MS` 後に OFF。
2. **手動モード:** Web UI のボタンで即時 ON/OFF。**手動 ON 中は自動トリガを抑制**し、ユーザーが OFF するまで継続。ただし安全のため `MANUAL_MAX_ON_MS`（デフォルト `WATER_DURATION_MS` と同値）経過で強制 OFF。
3. **表示:** ルート `/` に現在温湿度・閾値・散水状態を表示。

### Fail-safe assumptions

- 電磁弁は **通電開 / 断電閉**（記事著者が選んだ型）。停電時は閉じる。
- リレーは **アクティブ LOW** 想定をデフォルトとし、BOM にモジュール仕様を明記。実機で反転する場合は `config.h` の `RELAY_ACTIVE_LOW` で切替。

## Repository Layout

```
auto-watering-manual/
├── README.md                 # 入口: 何が入っているか、読む順序
├── docs/
│   ├── planning-spec.md
│   ├── reference/
│   │   └── note-article-snapshot.md   # 記事要点のスナップショット
│   ├── bom.md                # 部品リスト + 代替品
│   ├── build-guide.md        # 段階的ビルド手順
│   ├── safety-checklist.md   # 安全・電気・防水
│   ├── firmware.md           # 書き込み・動作確認
│   ├── customization.md      # 閾値等の変更
│   ├── troubleshooting.md    # FAQ
│   └── diagrams/
│       ├── system-overview.svg
│       ├── wiring-relay-ac.svg
│       └── wiring-esp32-low-voltage.svg
├── firmware/
│   ├── auto_watering.ino
│   ├── include/
│   │   └── config.h          # Wi-Fi, 閾値, ピン割当
│   └── README.md
└── .gitignore
```

## Document Specifications

### `docs/reference/note-article-snapshot.md`

記事 URL の内容を要約・固定化。部品名、動作仕様（37℃）、構築フェーズの写真説明、著者の注意点。リンク切れに備え planning-spec の制約を満たす。

### `docs/bom.md`

| 区分 | 必須列 |
|------|--------|
| コア部品 | 名称, 記事掲載品, 型番/リンク, 数量, 選定理由 |
| 代替品 | 互換条件（電圧, センサー型, リレー論理） |
| 消耗・周辺 | 防水箱, 結束バンド, 延長コード, ヒューズ付きタップ等 |

記事掲載の4点セットを Primary BOM とし、DHT22 vs DHT11、ESP32 開発ボード形状差を Alternative 表で記載。

### `docs/diagrams/*`

最低3図 + **必須ピン対応表**（`docs/diagrams/pin-terminal-map.md` または各配線図内の表）:

1. **system-overview.svg** — ブロック図（上記 Architecture）
2. **wiring-esp32-low-voltage.svg** — 3.3V/5V 側: ESP32 ↔ DHT ↔ リレー IN/VCC/GND
3. **wiring-relay-ac.svg** — AC 側: コンセント線切断 → COM/NO/NC → 電磁弁。⚠ 資格境界の注記付き

**MUST:** ピン/端子対応表は次の列を含む: `信号名 | ESP32 GPIO/端子 | 相手部品端子 | 備考`。BOM・`config.h` のピン定義と一致すること。

形式は SVG（テキスト diff 可能）。Fritzing ソースがあれば `docs/diagrams/source/` に任意配置。

### `docs/build-guide.md`

フェーズ分割（順序は推奨だが各フェーズ独立に検証可能）:

| Phase | 目的 | 合格基準（観測可能） |
|-------|------|----------------------|
| P0 準備 | 部品揃え、工具確認 | BOM 全行チェック完了 |
| P1 低電圧テスト | ESP32 + リレー + LED/電球 | 5 秒周期でリレー LED が点滅 |
| P2 センサー | DHT 読取 | シリアル/ Web に plausible な温湿度 |
| P3 Wi-Fi + Web | STA 接続、ブラウザ操作 | 同一 LAN から温度表示と手動 ON/OFF |
| P4 電磁弁（無水/短時間） | AC 配線、短時間通水 | 手動ボタンで弁音/水流を確認 |
| P5 チューブ敷設 | ミストライン設置 | 全ノズルから霧が出る |
| P6 防水収納 | 屋外箱に収納 | 箱内に結露/浸水なし（24h 目視） |
| P7 自動運用 | 閾値トリガ | 加温（ドライヤー等）または閾値下げで自動散水ログ |

各フェーズ末尾にチェックボックスリスト。

### `docs/safety-checklist.md`

必須セクション:

1. **電気工事士法・100V 作業境界** — ユーザーが自分でできる範囲 vs 電気工事士依頼が必要な作業
2. **作業前** — ブレーカー OFF、テスター確認、ワンタッチ差込みの極性
3. **配線** — リレー定格、負荷容量、延長コードの定格
4. **停電・故障時** — 弁が閉じることの確認手順
5. **屋外・防水** — IP 等級目安、ケーブルグランド、結露対策
6. **水漏れ** — 試運転時の監視、止水弁の位置

### `firmware/` 設計

**Stack:** Arduino core for ESP32 3.x, DHT sensor library (Adafruit), ESP32 WebServer (built-in)

**`config.h` パラメータ:**

```c
#define WIFI_SSID "..."
#define WIFI_PASSWORD "..."
#define TEMP_THRESHOLD_C 37.0f
#define WATER_DURATION_MS 30000
#define MANUAL_MAX_ON_MS 30000
#define SENSOR_READ_INTERVAL_MS 5000
#define COOLDOWN_MS 120000
#define DHT_PIN 4
#define RELAY_PIN 16
#define RELAY_ACTIVE_LOW true
#define DHT_TYPE DHT22
```

**モジュール構成 (`auto_watering.ino`):**

- `setup()` — Serial, DHT, pinMode, WiFi.begin, route 登録
- `handleRoot()` — HTML + 現在値
- `handleValveOn()` / `handleValveOff()` — 手動
- `readSensor()` — 失敗時は前回値保持 + ログ
- `autoWaterTick()` — 閾値判定
- `setValve(bool)` — リレー論理抽象化

エラーハンドリング:

- DHT NaN → 散水トリガしない（安全側）
- Wi-Fi 切断 → 自動ロジックは継続、Web のみ不可（再接続ループ）

### `docs/customization.md`

変更手順を表形式:

| 変更したいこと | 編集箇所 | 注意 |
|----------------|----------|------|
| 温度閾値 | `TEMP_THRESHOLD_C` | 誤設定で過散水 |
| 散水時間 | `WATER_DURATION_MS` | 水道代・階下への配慮 |
| 手動 ON 上限時間 | `MANUAL_MAX_ON_MS` | 放置時の溢水防止 |
| 手動 UI ラベル/ボタン | `auto_watering.ino` 内 `handleRoot()` HTML 文字列 | UTF-8 エンコーディング維持 |
| クールダウン | `COOLDOWN_MS` | 連続作動防止 |
| Wi-Fi | `WIFI_SSID` / `WIFI_PASSWORD` | 再書き込み必要 |
| ピン変更 | `DHT_PIN`, `RELAY_PIN` | 配線図も更新 |

### `docs/troubleshooting.md`

**MUST:** 各エントリは `### 症状` → `**原因候補**` → `**対処**` の3部構成。最低5項目。

最低エントリ:

1. シリアルに `failed to read from DHT` — 配線, 抵抗, 型番
2. リレーが鳴るが弁が動かない — AC 側配線, COM/NO 取り違え
3. Web に繋がらない — IP 確認, 2.4GHz, ファイアウォール
4. 自動散水しない — 閾値, クールダウン, センサー設置位置（直射日光）
5. リレー常時 ON — `RELAY_ACTIVE_LOW` 反転

## Testing Strategy (documentation verification)

実機ビルドは Non-Scope だが、マニュアル品質は次で検証する:

### Traceability matrix (planning-spec → verification)

| Planning done criterion | Artifact | Verification method | Pass condition |
|-------------------------|----------|---------------------|----------------|
| 部品リスト | `docs/bom.md` | 文書レビュー | 記事4品 + 代替 + 選定基準が表形式で揃う |
| 回路図・配線図 | `docs/diagrams/*`, pin map | 突合レビュー | 3図 + ピン対応表が存在し BOM/`config.h` と一致 |
| ファームウェア | `firmware/`, `docs/firmware.md` | `arduino-cli compile` + コードレビュー | コンパイル成功、閾値・Web ルートがコード上で追跡可能 |
| 段階的ビルド | `docs/build-guide.md` | フェーズレビュー | 全フェーズに観測可能な合格基準チェックリストあり |
| 安全チェック | `docs/safety-checklist.md` | 必須項目レビュー | 資格境界・停電挙動・防水・感電警告がチェック形式 |
| FAQ | `docs/troubleshooting.md` | テンプレート検査 | ≥5 項目、症状→原因→対処形式 |
| カスタマイズ | `docs/customization.md` | 表レビュー | 閾値・時間・手動 UI・Wi-Fi・ピンの変更手順あり |
| 第三者追試 | 一式 | **Fresh-reader walkthrough** | 別レビュアが build-guide のみで P0→P3 まで手順矛盾・未定義参照ゼロと判定 |

1. **文書レビュー** — BOM ↔ 配線図 ↔ `config.h` ピン定義の一致
2. **静的チェック** — firmware が Arduino CLI でコンパイル可能（`arduino-cli compile` を README に記載）
3. **追試シミュレーション** — build-guide の各フェーズが前フェーズの成果物を参照しており、未定義用語がないこと
4. **Fresh-reader walkthrough** — マニュアル未読のレビュアがチェックリストに従い P0〜P3 を紙上追試し、ブロッカーを記録。ブロッカー 0 で合格

## Out of Scope (reaffirmed)

クラウド連携、ソーラー、多ゾーン、組立代行、動作保証。

## Self-Review Checklist

- [x] No TBD placeholders
- [x] Aligns with planning-spec done criteria
- [x] Safety/legal must-holds addressed in safety-checklist section
- [x] Article snapshot planned for URL independence
- [x] Customization path explicit via config.h
- [x] Three approaches documented with recommendation
