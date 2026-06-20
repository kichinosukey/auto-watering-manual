# 自動水やり機 — 作成マニュアル

[本田み。氏の Note 記事](https://note.com/f168l/n/n22884bba0859) をベースに、ESP32 + 温湿度センサー + リレー + 電磁弁でバルコニー自動散水システムを自作するためのドキュメント一式です。

**このリポジトリは「作り方マニュアル」です。** 実機の組み立てはご自身で行ってください。

## 読む順序

1. [`docs/reference/note-article-snapshot.md`](docs/reference/note-article-snapshot.md) — 元記事の要点
2. [`docs/bom.md`](docs/bom.md) — 部品を揃える
3. [`docs/safety-checklist.md`](docs/safety-checklist.md) — **作業前に必読**
4. [`docs/diagrams/pin-terminal-map.md`](docs/diagrams/pin-terminal-map.md) + 配線図 SVG
5. [`docs/build-guide.md`](docs/build-guide.md) — 段階的に組み立てる
6. [`docs/firmware.md`](docs/firmware.md) — コードを書き込む
7. [`docs/customization.md`](docs/customization.md) — 閾値などを変える
8. [`docs/troubleshooting.md`](docs/troubleshooting.md) — 困ったとき

## ファームウェア概要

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
