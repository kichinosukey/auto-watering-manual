# Auto-Watering Manual Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** `~/projects/auto-watering-manual` に、Note 記事ベースの自動水やり機を自分で作れるマニュアル一式（部品表・配線図・ファームウェア・手順・安全・FAQ）を揃える。

**Architecture:** Arduino IDE + ESP32 単一スケッチ。設定は `firmware/include/config.h`。文書は `docs/` 配下に責務分離。SVG 配線図 + ピン対応表で低電圧/AC を分離記載。

**Tech Stack:** ESP32 (Arduino core), DHT library, WebServer, Markdown, SVG, arduino-cli (compile verify)

---

## File Map

| File | Responsibility |
|------|----------------|
| `README.md` | 入口・読む順序・コンパイル確認コマンド |
| `docs/reference/note-article-snapshot.md` | 記事要点スナップショット |
| `docs/bom.md` | 部品リスト + 代替品 |
| `docs/diagrams/*.svg` | ブロック図・配線図 |
| `docs/diagrams/pin-terminal-map.md` | ピン/端子対応表 |
| `docs/build-guide.md` | P0–P7 段階手順 |
| `docs/safety-checklist.md` | 安全・電気・防水 |
| `docs/firmware.md` | 書き込み・動作確認 |
| `docs/customization.md` | パラメータ変更 |
| `docs/troubleshooting.md` | FAQ |
| `firmware/auto_watering.ino` | メインスケッチ |
| `firmware/include/config.h` | 設定定数 |
| `firmware/README.md` | ファームウェア概要 |

---

### Task 1: Repository scaffold

**Files:**
- Create: `README.md`, `.gitignore`, `firmware/README.md`

- [ ] **Step 1:** `.gitignore` に `.venv/`, `.DS_Store`, `firmware/.pio/` を追加
- [ ] **Step 2:** `README.md` にプロジェクト概要・ドキュメント読む順序・`arduino-cli compile` 手順を記載
- [ ] **Step 3:** `firmware/README.md` に依存ライブラリ一覧を記載

---

### Task 2: Article snapshot

**Files:**
- Create: `docs/reference/note-article-snapshot.md`

- [ ] **Step 1:** 記事の部品4点・動作仕様（37℃）・構築フェーズ・著者の選定理由を Markdown で固定化
- [ ] **Step 2:** 元 URL を References として末尾に記載

---

### Task 3: BOM (部品リスト)

**Files:**
- Create: `docs/bom.md`

- [ ] **Step 1:** Primary BOM 表（記事掲載品: ESP32, DHT, リレー, 電磁弁, ミストチューブ15m）
- [ ] **Step 2:** Alternative 表（DHT22/DHT11, リレー論理, ESP32 ボード形状）
- [ ] **Step 3:** 周辺部品（防水箱, ジャンパ線, ヒューズタップ, USB電源等）

---

### Task 4: Pin map + wiring diagrams

**Files:**
- Create: `docs/diagrams/pin-terminal-map.md`
- Create: `docs/diagrams/system-overview.svg`
- Create: `docs/diagrams/wiring-esp32-low-voltage.svg`
- Create: `docs/diagrams/wiring-relay-ac.svg`

- [ ] **Step 1:** `pin-terminal-map.md` — 信号名|GPIO|相手端子|備考 表（DHT_PIN=4, RELAY_PIN=16）
- [ ] **Step 2:** `system-overview.svg` — ブロック図（ASCII/SVG）
- [ ] **Step 3:** `wiring-esp32-low-voltage.svg` — ESP32↔DHT↔リレー
- [ ] **Step 4:** `wiring-relay-ac.svg` — AC100V 側 + 資格境界注記

---

### Task 5: Firmware

**Files:**
- Create: `firmware/include/config.h`
- Create: `firmware/auto_watering.ino`

- [ ] **Step 1:** `config.h` — Wi-Fi, 閾値, ピン, タイミング定数
- [ ] **Step 2:** `auto_watering.ino` — DHT 読取, Web UI, 自動/手動散水, MANUAL_MAX_ON_MS
- [ ] **Step 3:** `docs/firmware.md` — Arduino IDE / arduino-cli 書き込み手順, 初回シリアル確認

---

### Task 6: Build guide

**Files:**
- Create: `docs/build-guide.md`

- [ ] **Step 1:** P0–P7 各フェーズ（目的・手順・合格基準チェックリスト）
- [ ] **Step 2:** 各フェーズが参照する文書（BOM, diagrams, firmware）を明記

---

### Task 7: Safety checklist

**Files:**
- Create: `docs/safety-checklist.md`

- [ ] **Step 1:** 電気工事士法・作業境界セクション
- [ ] **Step 2:** 作業前/配線/停電/屋外/水漏れ チェックリスト

---

### Task 8: Customization + troubleshooting

**Files:**
- Create: `docs/customization.md`
- Create: `docs/troubleshooting.md`

- [ ] **Step 1:** `customization.md` — 閾値・時間・手動UI・Wi-Fi・ピン変更表
- [ ] **Step 2:** `troubleshooting.md` — ≥5 項目、症状→原因→対処形式

---

### Task 9: Verification pass

**Files:**
- Modify: `README.md` (traceability checklist)

- [ ] **Step 1:** `arduino-cli compile --fqbn esp32:esp32:esp32 firmware/auto_watering.ino` が通ることを確認（ボードマネージャ未導入時は手順のみ記載）
- [ ] **Step 2:** BOM ↔ pin map ↔ config.h のピン番号突合
- [ ] **Step 3:** README に成果物一覧と planning-spec トレーサビリティチェックリストを追加

---

## Spec Coverage Self-Review

| planning-spec criterion | Task |
|-------------------------|------|
| 部品リスト | Task 3 |
| 回路図・配線図 | Task 4 |
| ファームウェア | Task 5 |
| 段階的ビルド | Task 6 |
| 安全チェック | Task 7 |
| FAQ | Task 8 |
| カスタマイズ | Task 8 |
| 第三者追試 | Task 6 + Task 9 |

All criteria mapped. No TBD placeholders.
