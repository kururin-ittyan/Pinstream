# Pinstream

Pinstreamは、Arduino向けに開発した `iostream` ライクな感覚でピン入出力やログ出力を行えるC++11ヘッダオンリーライブラリです。

- **現行バージョン**: `1.0.705`（ボード定義: `1.4.0` / 言語定義: `1.1.0`）
- **対応ボード**: ATmega328P (Uno/Nano)、ATmega32U4 (Leonardo/Micro)、ATmega2560 (Mega)、ESP32、RP2040 (Raspberry Pi Pico)、Arduino Nano R4 (Renesas RA4M1)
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

## クイックスタート

```cpp
#define PINSTREAM_LANG_JA // 任意: コンパイル時エラーメッセージを日本語化
#include <Servo.h>        // servo:: を使う場合は Pinstream.h の前後どちらでも可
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

## 検証状況（1.0.705）

- **ホスト環境単体テスト（PASS）**: `tests/run_tests.sh` により、全6ボード定義・`-std=c++11 -pedantic-errors -Wall -Wextra -Werror`・`Usesmode=0/1`・`map_range`・pinModeキャッシュ・ESP32不正ピン拒否・ICS 3.5/3.6 モック動作を確認済みです。
- **未実施（実機・Arduino Core）**: AVR / ESP32 / RP2040 / Renesas RA4M1 (Nano R4) の実機ビルド・配線テスト、および近藤科学 KRS サーボの実機通信テストは未実施です。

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
