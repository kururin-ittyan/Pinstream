# Pinstream

Pinstreamは、Arduino向けに開発した `iostream` ライクな感覚でピン入出力やログ出力を行えるC++11ヘッダオンリーライブラリです。

- **現行バージョン**: `1.3.1`（ボード定義: `1.5.0` / 言語定義: `1.2.0`）
- **対応ボード**: ATmega328P (Uno/Nano)、ATmega32U4 (Leonardo/Micro)、ATmega2560 (Mega)、Arduino Nano Every (ATmega4809)、ESP32、ESP32-P4、XIAO ESP32-S3 (Sense)、M5Stack (Core/Basic/Fire)、M5Stack Core2、RP2040 (Raspberry Pi Pico)、RP2350 (Raspberry Pi Pico 2/2 W)、Arduino Nano R4 / UNO R4 Minima・WiFi (Renesas RA4M1)
- **ライセンス**: [Pinstream Low Copyright Custom License v2.4 またはそれ以降のバージョン（or any later version）](LICENSE)（[English Reference](LICENSE_EN.md)）
- **English**: [README_en.md](README_en.md) / [USAGE_en.md](USAGE_en.md)

## 主な機能

- **モード別ピン操作**: `input::` / `output::` / `pullup::` / `dinput::` / `doutput::` / `bits::` / `pwm::` / `servo::`
- **近藤科学 ICS サーボ対応 (`kondo::` / `ics::`)**: `kondo::id0 << 7500;` や `ics_deg(45.0f)` によるシリアルサーボ制御
- **デフォルトモード (`pin::`)**: `pin::d13 << HIGH;` / `pin::a0 >> val;` のようにモード指定なしで入出力
- **ピン拡張機能**: `pinstream::toggle()` / `toggle_pin`、`pulse_in()`、複数ピン同時操作 `pinstream::tie(...)`
- **演算・変換パイプ**: `map_range`、`clamp`、`scale`、`invert`、`transform` を `>>` / `<<` に組み込み可能
- **ログストリーム (`clog` / `cerr`)**: `Serial`・`UART` 等のバイトストリーム出力先に対応（非ポインタ版 `logstream` と型消去ポインタ版 `erasedlogger` の両方を提供。I2C通信そのものはWirestreamの担当）
- **一括操作**: `any >> array`、`any << array`、`any << value`（予約ピンは自動スキップ）
- **実行時ピン (`any(pin)`)**: `doutput::any(pin) << HIGH;`（無効・保護・予約ピンは `fail` になりハードウェアを触らない）
- **ピン予約（新Stream併用）**: `PINSTREAM_RESERVE_I2C` / `PINSTREAM_RESERVE_SPI` / `PINSTREAM_RESERVE_CS_PIN` でWirestream/IMUstream/Servostream/Camerastreamのバスピンをコンパイル時に保護（未使用時コスト0、依存追加なし）
- **状態管理**: `good` / `eof` / `fail` / `bad`、`operator!`、`explicit operator bool()`、`clear()` / `clear_all()`
- **多言語コンパイル時エラー (`lang/lang.hpp`)**: 英語 (`EN`)、日本語 (`JA`)、フランス語 (`FR`)、タガログ語 (`TL`)、ドイツ語 (`DE`) に対応

## ボード × サーボライブラリ対応表

`servo::` で使えるサーボライブラリはボードにより異なります（実コア・実ライブラリでコンパイル確認した範囲。〇=可、×=不可、△=未確認）。

| ボード | Servo（標準） | VarSpeedServo | ServoEasing | ServoEaser | 代替・備考 |
|---|---|---|---|---|---|
| ATmega328P / 32U4 / 2560（Uno/Nano/Leonardo/Mega） | 〇 | 〇 | 〇 | 〇 | 4バックエンド全部可（Unoで確認） |
| Arduino Nano Every（ATmega4809） | 〇 | × | △ | △ | VarSpeedServoはmegaAVR未検証のためコンパイルエラーで拒否 |
| XIAO ESP32-S3 (Sense) | ×（ESP32Servo 〇） | × | 〇（要ESP32Servo） | × | ピン名はシルクのD番号（d0-d10）。`any` の実行時番号はGPIO番号 |
| ESP32-P4 | ×（ESP32Servo 〇） | × | 〇（要ESP32Servo） | × | d0-d54=GPIO0-54、a0-a13。判定は `CONFIG_IDF_TARGET_ESP32P4` |
| ESP32 / M5Stack / M5Stack Core2 | ×（ESP32Servo 〇） | × | 〇（要ESP32Servo） | × | `<ESP32Servo.h>` が標準バックエンドとして使える |
| RP2040 / RP2350（Pico / Pico 2・2 W） | 〇（コア同梱） | × | 〇 | × | ServoEaserはコア同梱Servoと互換性問題 |
| Nano R4 / UNO R4（Renesas RA4M1） | 〇 | × | 〇 | 〇 | VarSpeedServoはAVR専用のため拒否 |

## Streamシリーズとの併用（1.3.0〜）

Pinstreamは基盤（ピン入出力）で、他のStreamライブラリへは依存しません（`depends=`なし）。
併用時はバスピンを予約して、Pinstreamがバスを踏まないようにしてください。

| ライブラリ | 担当 | Pinstreamとの境界 |
|---|---|---|
| Wirestream | I2Cマスター（無バッファ） | `PINSTREAM_RESERVE_I2C` でSDA/SCLを保護。`clog` はI2Cトランザクションを行わないので、I2C通信はWirestreamで |
| IMUstream | BMI270/BNO055/MPU系IMU | I2C（BMI270はSPIも）を予約し、姿勢・統計をPinstreamのPWM/LEDへ。割り込みピンは `dinput::` で読める |
| Servostream | サーボのモーション/シーケンス/PCA9685 | PCA9685はI2C予約。単体サーボの即時書き込みは `servo::`、軌道・同期・PCA9685はServostream。同じピンへ両方から書かない |
| Camerastream | カメラ行ストリーム（DVP/CSI/FIFO） | ArduChipはSPI+CSを予約、XIAOカメラピンは既定で保護、P4のCSIは専用ピンでSCCB（GPIO7/8）はI2C予約で守れる。統計をPWM/LEDへ |

```cpp
#define PINSTREAM_RESERVE_I2C   // Wirestream/IMUstream/Servostream/Camerastream SCCB
#define PINSTREAM_RESERVE_SPI   // Camerastream ArduChip 等
// #define PINSTREAM_RESERVE_CS_PIN 10
#include "Pinstream.h"
```

予約ピンをコンパイル時ピンで使うとコンパイルエラー、一括 `any` は予約ピンを自動スキップ、
実行時 `any(pin)` は `fail` になってハードウェアを触りません。既定バスピンはボード定義
（`PINSTREAM_I2C_SDA_PIN` 等）で、ボードや配線が違う場合はinclude前に上書きできます。
併用例: [examples/StreamBusReserve/StreamBusReserve.ino](examples/StreamBusReserve/StreamBusReserve.ino)
（Pinstream単体でコンパイル可能）。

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

> 上記クイックスタートと `examples/BasicUsage` は Uno/Nano 等の `a0` / `d9` / `d13`
> ピン名を前提としています。汎用ESP32 / M5Stack / Core2 には `a0` 形式の名前が無く
> GPIO9 はフラッシュ除外のため、例えば `input::d26` と `pwm::d13` を使ってください
> （ボード別ピン選択は `examples/StreamBusReserve` 参照）。

## 検証状況（1.3.1）

- **ホスト環境単体テスト（PASS）**: `tests/run_tests.sh` により、全ボード構成（ESP32-P4含む）・`-std=c++11 -pedantic-errors -Wall -Wextra -Werror`・`Usesmode=0/1`・`map_range`・pinModeキャッシュ・ESP32/M5内部ピン/Pico 2 W無線ピン/XIAOカメラピン拒否・VarSpeedServo非対応ボード拒否・ピン予約（I2C/SPI/CS/カスタム述語）と一括`any`の予約スキップ・実行時`any(pin)`のfail動作・マルチサーボ4バックエンド・ICS 3.5/3.6 モック動作を確認済みです。
- **実コアコンパイル確認済み**: ESP32-P4（esp32コア4.0.0、`esp32:esp32:esp32p4`、ボード定義選択ガード・予約・実行時`any(pin)`・d54/a13込み）、XIAO ESP32-S3、Arduino Nano/Unoで1.3.0の実コンパイル成功を確認済みです。既存ボード（Nano Every / Pico 2・2 W / UNO R4 / M5Stack系等）は1.2.0時点で実コアコンパイル確認済みで、CIでも継続確認します。
- **実サーボライブラリ実コンパイル確認済み**: Uno で Servo / VarSpeedServo / ServoEasing / ServoEaser の4バックエンド全部が基本書き込みと拡張ヘルパーまで実ライブラリでコンパイル成功（Servo は include 順序の前後どちらも同一サイズ）。Nano Every / UNO R4 Minima の標準 Servo、UNO R4 の ServoEasing・ServoEaser も成功し、VarSpeedServo on UNO R4 は設計通りコンパイルエラーで弾かれることを確認済みです。
- **実機動作は未確認**: 全ボードで実機での動作・波形・配線テスト、および近藤科学 KRS サーボの実機通信テストは未実施です。ESP32 / M5Stack 系とESP32-P4では ESP32Servo と ServoEasing（要 ESP32Servo）、Pico / Pico 2 では標準 Servo と ServoEasing の実コンパイル成功も確認済みです（標準 Servo / ServoEaser は現行 esp32 コア、ServoEaser は RP 系コア同梱 Servo との互換性問題で不可。詳細は USAGE 参照）。

## ドキュメント・資料

- 変更履歴: [CHANGELOG.md](CHANGELOG.md)
- 使用方法ガイド: [USAGE.md](USAGE.md)（[English](USAGE_en.md)）
- ライセンス全文: [LICENSE](LICENSE)（[English Reference](LICENSE_EN.md)）
- Arduino ライブラリ定義: [library.properties](library.properties)
- ホスト回帰テスト一式: `tests/run_tests.sh`（モック `tests/mocks/` + 統合テスト・`map_range`・pinModeキャッシュ・ESP32不正ピン拒否テスト）
- サンプルスケッチ:
  - [examples/BasicUsage/BasicUsage.ino](examples/BasicUsage/BasicUsage.ino)
  - [examples/KondoIcsServo/KondoIcsServo.ino](examples/KondoIcsServo/KondoIcsServo.ino)
  - [examples/StreamBusReserve/StreamBusReserve.ino](examples/StreamBusReserve/StreamBusReserve.ino)

## バージョン取得マクロ

- `PINSTREAM_VERSION` / `PINSTREAM_MAJOR_VERSION` / `PINSTREAM_MINOR_VERSION` / `PINSTREAM_PATCH_VERSION`
- `PINSTREAM_BOARD_VERSION` / `PINSTREAM_BOARD_NAME`
- `PINSTREAM_LANG_VERSION`

## ライセンス概要

`Pinstream Low Copyright Custom License v2.4 またはそれ以降のバージョン（or any later version）` の下で配布されています。詳細は [LICENSE](LICENSE) を確認してください。

- 研究・教育・AI解析（RAG / エージェント改変等）は許可されます。
- 未改変のヘッダオンリー利用は、本体アプリへのソース公開・再リンク義務の対象外です（第9条第2項）。
- 改変ライブラリの配布時は同一ライセンスでの公開と、3年間のソースコード提供手段の確保が必要です（第8条）。
- 本ライブラリを学習データとして作成・更新されたAIモデルを第三者に提供・運用する場合、有償・無償を問わず一般の個人がアクセスできる形態での公開が必要です（第5条第2項）。
