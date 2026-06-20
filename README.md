# 自動水やり機 — 作成マニュアル

[本田み。氏の Note 記事](https://note.com/f168l/n/n22884bba0859) をベースに、ESP32 + 温湿度センサー + リレー + 電磁弁でバルコニー自動散水システムを自作するためのドキュメント一式です。

**このリポジトリは「作り方マニュアル」です。** 実機の組み立てはご自身で行ってください。

## どちらのルートを選ぶか

| | **簡易ルート（推奨・工作ほぼなし）** | **フル DIY ルート（本リポジトリ本体）** |
|---|--------------------------------------|----------------------------------------|
| AC100V 配線 | 不要（スマートプラグに挿すだけ） | リレー + コンセント線切断が必要 |
| 温度連動 | Tapo アプリ + 温湿度センサー | ESP32 + 自作ファームウェア |
| 遠隔操作 | Tapo アプリ | ブラウザ（ローカル Web） |
| カスタマイズ性 | アプリの範囲内 | コードで自由 |
| 依存 | Tapo アカウント・クラウド | なし（ローカル完結） |

**リレー工作や 100V 配線を避けたい場合は簡易ルートから始めてください。** 下記「簡易ルート」を読んだうえで、必要ならフル DIY に進めます。

---

## 簡易ルート — スマートプラグ + 屋外コンセントボックス

記事と同じ「電磁弁でミスト散水」を、**ESP32・リレー・AC 配線なし**で近づける構成です。

### 構成イメージ

```
[屋内コンセント] ── 延長コード（屋外対応） ── [防雨コンセントボックス]
                                                      │
                                              [Tapo スマートプラグ]
                                                      │
                                              [電磁弁付き散水キットの電源]
                                                      │
                                              [ミストチューブ → バルコニー]
```

温度連動を入れる場合（37℃ 超で自動散水）:

```
[Tapo 温湿度センサー] ── Tapo アプリ自動化 ── [Tapo スマートプラグ ON/OFF]
```

### 部品例

| 部品 | 例 | 役割 |
|------|-----|------|
| 電磁弁付き散水キット | [YIUS ミスト散水（記事と同系）](https://www.amazon.co.jp/dp/B08DHS82M7) | 蛇口接続・通電で散水 |
| スマートプラグ | [Tapo P110M](https://www.amazon.co.jp/dp/B0C9PYN7RN) 等 | 電源の ON/OFF・スケジュール |
| 温湿度センサー（温度連動時） | Tapo T310 等 | バルコニー温度の取得 |
| 防雨コンセントボックス | [タカショー LSO-69（屋外大型）](https://www.amazon.co.jp/dp/B0BDKSZQV5) 等 | プラグ部分の雨よけ |
| 屋外延長コード | 防雨型・定格余裕あり | 屋内コンセントからボックスへ |

### 手順（概要）

1. **散水キット**を蛇口に取り付け、ミストチューブをバルコニーに這わせる（記事と同様で最も手間）
2. **防雨ボックス**をバルコニー等に固定（下向き・水たまりしない位置）
3. ボックス内に **Tapo プラグ**を設置し、散水キットの電源プラグを接続
4. 延長コードで **屋内のコンセント**から給電（プラグ本体はボックス内に収める）
5. Tapo アプリで端末追加・動作確認（手動 ON/OFF で短時間通水テスト）
6. **温度連動（任意）:** T310 をバルコニーに設置 → アプリで「温度が 37℃ を超えたらプラグ ON、N 分後 OFF」等の自動化を作成
7. **時刻だけでよい場合:** スケジュールのみで OK（温度センサー不要）

### 防雨・屋外の注意

- **スマートプラグ単体は屋内向け**のことが多い。バルコニー直置きせず、**防雨コンセントボックス内**に収める
- ボックスの蓋は下向き・隙間からの吹き込み雨を想定し、たまり水が出る向きに設置
- ケーブル入口は下向きにし、防水パッキン・テープで隙間を減らす
- 延長コードは **屋外使用可・容量余裕**（電磁弁の消費電力を確認）のものを使う
- 雷・台風時はブレーカー OFF やプラグ抜きを検討
- 電磁弁は **断電時に閉じる**タイプか商品説明で確認（記事著者と同じ選び方）

詳細な電気安全は [`docs/safety-checklist.md`](docs/safety-checklist.md) のうち、屋外・漏電・停電時の項目を簡易ルートにも適用してください。

### 簡易ルートのトレードオフ

- Tapo アカウント登録とクラウド経由の操作が必要
- 閾値・散水時間の細かいロジックは ESP32 自作より制限されがち
- フル DIY 版の [`firmware/`](firmware/)・配線図は**不要**

---

## フル DIY ルート — 読む順序

1. [`docs/reference/note-article-snapshot.md`](docs/reference/note-article-snapshot.md) — 元記事の要点
2. [`docs/bom.md`](docs/bom.md) — 部品を揃える
3. [`docs/safety-checklist.md`](docs/safety-checklist.md) — **作業前に必読**
4. [`docs/diagrams/pin-terminal-map.md`](docs/diagrams/pin-terminal-map.md) + 配線図 SVG
5. [`docs/build-guide.md`](docs/build-guide.md) — 段階的に組み立てる
6. [`docs/firmware.md`](docs/firmware.md) — コードを書き込む
7. [`docs/customization.md`](docs/customization.md) — 閾値などを変える
8. [`docs/troubleshooting.md`](docs/troubleshooting.md) — 困ったとき

## フル DIY — ファームウェア概要

- スケッチ: `firmware/auto_watering.ino`
- 設定: `firmware/include/config.h`
- デフォルト: 37℃ 超で自動散水、ブラウザから手動 ON/OFF

## コンパイル確認（任意）

Arduino CLI を入れたうえで:

```bash
arduino-cli core update-index
arduino-cli core install esp32:esp32
arduino-cli lib install "DHT sensor library"
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/auto_watering.ino
```

## 成果物チェックリスト

- [ ] `docs/bom.md`
- [ ] `docs/diagrams/`（3 SVG + ピン対応表）
- [ ] `firmware/`（ソース + 書き込み手順）
- [ ] `docs/build-guide.md`
- [ ] `docs/safety-checklist.md`
- [ ] `docs/troubleshooting.md`
- [ ] `docs/customization.md`
