# Pinstream

Pinstreamは、Arduino向けに開発した `iostream` ライクな感覚でピン入出力やログ出力を行えるC++11ヘッダオンリーライブラリです。

- **現行バージョン**: `1.2.0`（ボード定義: `1.4.0` / 言語定義: `1.1.0`）
- **対応ボード**: ATmega328P (Uno/Nano)、ATmega32U4 (Leonardo/Micro)、ATmega2560 (Mega)、Arduino Nano Every (ATmega4809)、ESP32、XIAO ESP32-S3 (Sense)、M5Stack (Core/Basic/Fire)、M5Stack Core2、RP2040 (Raspberry Pi Pico)、RP2350 (Raspberry Pi Pico 2/2 W)、Arduino Nano R4 / UNO R4 Minima・WiFi (Renesas RA4M1)
- **ライセンス**: [Pinstream Low Copyright Custom License v2.3 またはそれ以降のバージョン（or any later version）](LICENSE)（[English Reference](LICENSE_EN.md)）
- **English**: [README_en.md](README_en.md) / [USAGE_en.md](USAGE_en.md)

## 主な機能

- **モード別ピン操作**: `input::` / `output::` / `pullup::` / `dinput::` / `doutput::` / `bits::` / `pwm::` / `servo::`
- **近藤科学 ICS サーボ対応 (`kondo::` / `ics::`)**: `kondo::id0 << 7500;` や `ics_deg(45.0f)` によるシリアルサーボ制御
- **デフォルトモード (`pin::`)**: `pin::d13 << HIGH;` / `pin::a0 >> val;` のようにモード指定なしで入出力
- **ピン拡張機能**: `pinstream::toggle()` / `toggle_pin`、`pulse_in()`、複数ピン同時操作 `pinstream::tie(...)`
- **演算・変換パイプ**: `map_range`、`clamp`、`scale`、`invert`、`transform` を `>>` / `<<` に組み込み可能
- **ログストリーム (`clog` / `cerr`)**: `Serial`・`Wire`(I2C)・`UART`・`SPI` 等の出力先に対応（非ポインタ版 `logstream` と型消去ポインタ版 `erasedlogger` の両方を提供）
- **一括操作**: `any >> array`、`any << array`、`any << value`
- **状態管理**: `good` / `eof` / `fail` / `bad`、`operator!`、`explicit operator bool()`、`clear()` / `clear_all()`
- **多言語コンパイル時エラー (`lang/lang.hpp`)**: 英語 (`EN`)、日本語 (`JA`)、フランス語 (`FR`)、タガログ語 (`TL`)、ドイツ語 (`DE`) に対応

## ボード × サーボライブラリ対応表

`servo::` で使えるサーボライブラリはボードにより異なります（実コア・実ライブラリでコンパイル確認した範囲。〇=可、×=不可、△=未確認）。

| ボード | Servo（標準） | VarSpeedServo | ServoEasing | ServoEaser | 代替・備考 |
|---|---|---|---|---|---|
| ATmega328P / 32U4 / 2560（Uno/Nano/Leonardo/Mega） | 〇 | 〇 | 〇 | 〇 | 4バックエンド全部可（Unoで確認） |
| Arduino Nano Every（ATmega4809） | 〇 | × | △ | △ | VarSpeedServoはmegaAVR未検証のためコンパイルエラーで拒否 |
| XIAO ESP32-S3 (Sense) | ×（ESP32Servo 〇） | × | 〇（要ESP32Servo） | × | ピン名はシルクのD番号（d0-d10）。`any` の実行時番号はGPIO番号 |
| ESP32 / M5Stack / M5Stack Core2 | ×（ESP32Servo 〇） | × | 〇（要ESP32Servo） | × | `<ESP32Servo.h>` が標準バックエンドとして使える |
| RP2040 / RP2350（Pico / Pico 2・2 W） | 〇（コア同梱） | × | 〇 | × | ServoEaserはコア同梱Servoと互換性問題 |
| Nano R4 / UNO R4（Renesas RA4M1） | 〇 | × | 〇 | 〇 | VarSpeedServoはAVR専用のため拒否 |

## クイックスタート

```cpp
#define PINSTREAM_LANG_JA // 任意: コンパイル時エラーメッセージを日本語化
#include <Servo.h>        // servo:: 用。VarSpeedServo / ServoEasing / ServoEaser も可（USAGE参照）。Pinstream.h の前後どちらでも可
#include "Pinstream.h"

void setup() {
    Serial.begin(115200);
    pinstream::set_clog(Serial); // ポインタ/型消去版 clog に Serial を紐づけ
    pinstream::clog << "Pinstream v" << PINSTREAM_VERSION << pinstream::endl;
}

void loop() {
    int val = 0;
    (input::a0 >> pinstream::map_range(0, 1023, 0, 255)) >> val;
    pwm::d9 << val;

    pinstream::toggle(output::d13);
    delay(500);
}
```

## 検証状況（1.2.0）

- **ホスト環境単体テスト（PASS）**: `tests/run_tests.sh` により、全13ボード構成（既存6＋新規7）・`-std=c++11 -pedantic-errors -Wall -Wextra -Werror`・`Usesmode=0/1`・`map_range`・pinModeキャッシュ・ESP32/M5内部ピン/Pico 2 W無線ピン拒否・VarSpeedServo非対応ボード拒否・マルチサーボ4バックエンド・ICS 3.5/3.6 モック動作を確認済みです。
- **実コアコンパイル確認済み**: 新規ボード（Arduino Nano Every / Raspberry Pi Pico 2・2 W / Arduino UNO R4 Minima・WiFi / M5Stack Core・Fire・Core2）は、期待するボード定義が選択されることをガード付きで確認し、実 Arduino Core でコンパイル成功を確認済みです。既存ボードも Arduino Uno / Mega（AVR）・ESP32・Raspberry Pi Pico（RP2040）・Arduino Nano R4 で実コアコンパイル確認済みです。
- **実サーボライブラリ実コンパイル確認済み**: Uno で Servo / VarSpeedServo / ServoEasing / ServoEaser の4バックエンド全部が基本書き込みと拡張ヘルパーまで実ライブラリでコンパイル成功（Servo は include 順序の前後どちらも同一サイズ）。Nano Every / UNO R4 Minima の標準 Servo、UNO R4 の ServoEasing・ServoEaser も成功し、VarSpeedServo on UNO R4 は設計通りコンパイルエラーで弾かれることを確認済みです。
- **実機動作は未確認**: 全ボードで実機での動作・波形・配線テスト、および近藤科学 KRS サーボの実機通信テストは未実施です。ESP32 / M5Stack 系では ESP32Servo と ServoEasing（要 ESP32Servo）、Pico / Pico 2 では標準 Servo と ServoEasing の実コンパイル成功も確認済みです（標準 Servo / ServoEaser は現行 esp32 コア、ServoEaser は RP 系コア同梱 Servo との互換性問題で不可。詳細は USAGE 参照）。

## ドキュメント・資料

- 変更履歴: [CHANGELOG.md](CHANGELOG.md)
- 使用方法ガイド: [USAGE.md](USAGE.md)（[English](USAGE_en.md)）
- ライセンス全文: [LICENSE](LICENSE)（[English Reference](LICENSE_EN.md)）
- Arduino ライブラリ定義: [library.properties](library.properties)
- ホスト回帰テスト一式: `tests/run_tests.sh`（モック `tests/mocks/` + 統合テスト・`map_range`・pinModeキャッシュ・ESP32不正ピン拒否テスト）
- サンプルスケッチ:
  - [examples/BasicUsage/BasicUsage.ino](examples/BasicUsage/BasicUsage.ino)
  - [examples/KondoIcsServo/KondoIcsServo.ino](examples/KondoIcsServo/KondoIcsServo.ino)

## バージョン取得マクロ

- `PINSTREAM_VERSION` / `PINSTREAM_MAJOR_VERSION` / `PINSTREAM_MINOR_VERSION` / `PINSTREAM_PATCH_VERSION`
- `PINSTREAM_BOARD_VERSION` / `PINSTREAM_BOARD_NAME`
- `PINSTREAM_LANG_VERSION`

## ライセンス概要

`Pinstream Low Copyright Custom License v2.3 またはそれ以降のバージョン（or any later version）` の下で配布されています。詳細は [LICENSE](LICENSE) を確認してください。

- 研究・教育・AI解析（RAG / エージェント改変等）は許可されます。
- 未改変のヘッダオンリー利用は、本体アプリへのソース公開・再リンク義務の対象外です（第9条第2項）。
- 改変ライブラリの配布時は同一ライセンスでの公開と、3年間のソースコード提供手段の確保が必要です（第8条）。
- 本ライブラリを学習データとして作成・更新されたAIモデルを第三者に提供・運用する場合、有償・無償を問わず一般の個人がアクセスできる形態での公開が必要です（第5条第2項）。
