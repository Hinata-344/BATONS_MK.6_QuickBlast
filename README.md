# BATONS MK.6 — QuickBlast

麦わら帽子をかぶった、パンチが得意な二輪ロボット。

<img src="images/main.jpg" width="420" alt="MK.6">

- 資料の日付: 2022-11-17
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- 赤外線リモコン操作
- 技: パンチ(ピストル) / ガトリング / カンガルーガン(コングガン) / バズーカ / ジェット / ジェットガトリング
- ジェットの後に攻撃すると威力が増す、という設定

## 操作

市販のテレビ用赤外線リモコン(ELECOM ERC-TV01SBK-MU)

| キー | 動作 |
|---|---|
| 2 / 8 | 前進 / 後退 |
| 4 / 6 | 左折 / 右折 |
| 5 | 停止 |
| 12 / 10 | 右パンチ / 左パンチ |
| 11 | ガトリング ON/OFF |
| 1 | バズーカ |
| 3 | ジェット |
| 音量 + / − | 速度アップ / ダウン |
| 電源 | リセット |

## ハードウェア

| 項目 | 内容 |
|---|---|
| マイコン | Arduino UNO(回路図より) |
| 赤外線受信 | D11 |
| モーター | IN1〜IN4 = D4〜D7、ENA D9 / ENB D10 |
| サーボ(腕) | D2 / D3 |

## 回路図・配線

![circuit.png](docs/circuit.png)

## プログラム

- [`firmware/QuickBlast/QuickBlast.ino`](firmware/QuickBlast/QuickBlast.ino) — リモコン操作プログラム

使用ライブラリ: IRremote, Servo

> IRremote は `decode(&results)` を使う旧API(2.x系の書き方)。新しい版ではそのままコンパイルできない。

Pagesで保管していたコードを `.ino` に書き出したもの。再ビルドは未確認。

## ギャラリー

<img src="images/01.jpg" width="420">
<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">
<img src="images/05.jpg" width="420">

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / [MK.3](https://github.com/Hinata-344/BATONS_MK.3_MAICR) / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / **MK.6** / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / [MK.11](https://github.com/Hinata-344/BATONS_MK.11_Diablo) / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / [MK.14](https://github.com/Hinata-344/BATONS_MK.14_Tony2) / [MK.15](https://github.com/Hinata-344/BATONS_MK.15_RollingShell) / [MK.16](https://github.com/Hinata-344/BATONS_MK.16_SparkleChaser) / [MK.17](https://github.com/Hinata-344/BATONS_MK.17_Beak) / [MK.18](https://github.com/Hinata-344/BATONS_MK.18_Gobbler) / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
