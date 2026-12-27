# Changelog

Pinstream の主な変更履歴です。主な仕様変更・更新内容を記載しています。

## [1.3.1] - 2026-12-27

### Fixed
- **ADC専用ピンへのアナログ出力の拒否**（Issue #18）: ESP32系の入力専用ピン
  （GPIO34-39）へ `output::d34 << 128` のように書くと、従来はアナログ経路に
  入って `analogWrite` まで到達していた。コンパイル時ピンは `static_assert` で
  拒否し、実行時 `output::any(adc_only_pin)` はハードウェアを触らず `fail` に
  するよう修正
- **StreamBusReserve例のESP32/M5Stack対応**（Issue #19）: 汎用ESP32 / M5Stack /
  Core2 には `input::a0` が無く `pwm::d9`（GPIO9、フラッシュ除外）も使えず
  コンパイルできなかった。ボード別 `#if` で実在するアナログ入力・PWMピン
  （GPIO26 / GPIO13）へ切り替え。READMEクイックスタートと BasicUsage に
  対象ボード（Uno/Nano等のピン名前提）の注記を追加
- **ICS `operator!` の一貫性**（Issue #20）: `IcsServoStream::operator!` が
  バス未バインド時に `operator bool` と食い違っていた。`!static_cast<bool>(...)`
  相当に一本化
- ホストテストに上記の拒否・fail・一貫性ケースと、StreamBusReserve の
  ボード別ピン選択のコンパイル確認を追加

## [1.3.0] - 2026-12-23

### Added
- **ESP32-P4 対応**: 汎用SoCボード定義 `esp32p4.hpp`（d0-d54=GPIO0-54、
  a0-a7=GPIO16-23、a8-a13=GPIO49-54、全GPIO PWM対応、入力専用ピンなし）。
  判定は `CONFIG_IDF_TARGET_ESP32P4` で汎用ESP32定義より前に行い、全P4ボードを拾う。
  従来は汎用 `esp32.hpp`（MAX_PIN_NUM 39）にフォールバックしGPIO40-54が使えなかった
- **ピン予約（Streamシリーズ併用）**: include前の `PINSTREAM_RESERVE_I2C` /
  `PINSTREAM_RESERVE_SPI` / `PINSTREAM_RESERVE_CS_PIN n` /
  `PINSTREAM_RESERVED_PIN(pin)` 述語で、Wirestream / IMUstream /
  Servostream（PCA9685）/ Camerastream（ArduChip SPI+CS、SCCB）のバスピンを保護。
  コンパイル時ピンはコンパイルエラー、一括 `any` は自動スキップ、実行時
  `any(pin)` は `fail` でハードウェアを触らない。未使用時RAM/Flash追加0。
  既定バスピンは各ボード定義の `PINSTREAM_I2C_SDA_PIN` 等で上書き可能。
  Pinstream側の依存追加はなし（`depends=`なし維持）
- **実行時ピン `any(pin)`**: `doutput::any(pin) << HIGH;` 等を実装。
  従来USAGEに記載がありながら未実装だった（`any(7)` が呼び出せなかった）問題の修正。
  無効・保護・予約ピンは sticky `fail`。`servo::any(pin)` は非対応
  （実行時選択サーボはServostream）
- 併用例 `examples/StreamBusReserve/`（Pinstream単体でコンパイル可能）、
  README/USAGE（日英）にStreamシリーズ節（責務境界・予約の使い方）を追加
- ホストテストにESP32-P4構成・予約/実行時anyケース・拒否ケースを追加。
  CIにESP32-P4コンパイル（判定ガード付き）・予約拒否・VarSpeedServo拒否を追加

### Changed
- ボード定義バージョンを `1.5.0`、言語定義を `1.2.0`（予約ピン診断を5言語追加）に更新
- ライセンス表記を本体に合わせて v2.4 に統一（README日英・`src/Pinstream.h`。
  ライセンス本体は変更なし）
- `clog` の説明を実態に合わせて修正: I2C/SPIトランザクションは行わないため、
  I2C通信はWirestream、SPIは各ドライバの輸送が担当

### Removed
- ルート直下の旧 `Pinstream.h`（1.0.0複製）を削除。本体は `src/Pinstream.h`。
  旧版が必要な場合は過去タグを参照

### Verification
- ホストテスト全通過（ESP32-P4・予約・実行時any含む）
- 実コアコンパイル: ESP32-P4（esp32コア4.0.0、判定ガード付き）、XIAO ESP32-S3、
  Arduino Nano/Uno。ESP32Servo / ServoEasing on ESP32-P4も実コンパイル成功
- 実機動作は未確認（全ボード）

## [1.2.0] - 2026-12-22

### Added
- **XIAO ESP32-S3 / XIAO ESP32-S3 Sense 対応**: 専用ボード定義
  `xiao_esp32s3.hpp`。ピン名はシルクのD番号（d0-d10 = GPIO1,2,3,4,5,6,43,44,7,8,9、
  a0-a5/a8-a10）。`any` の実行時番号はGPIO番号。Senseのカメラ
  （GPIO10-18,38,39,40,47,48）・PDMマイク（GPIO41,42）ピンは保護
  （解除は `PINSTREAM_ALLOW_XIAO_INTERNAL`）。SD共用D8-D10とLED/CS
  （GPIO21）はブロックしない

### Added
- **CI（GitHub Actions）**: ホスト単体テスト、代表ボード×サーボバックエンドの
  実コアコンパイル、非対応組み合わせ（VarSpeedServo on UNO R4 / ESP32）の
  意図した失敗確認を自動実行
- **ボード × サーボライブラリ対応表**を README / USAGE（日英）に追加

### Changed
- VarSpeedServo 非対応のコンパイルエラーメッセージに推奨代替ライブラリを明記
  （全5言語）。あわせて `PINSTREAM_BOARD_NO_VARSPEEDSERVO` を ESP32 / RP2040 /
  RP2350 / Nano R4 / Nano Every（megaAVR未検証のため拒否）の各ボード定義に追加し、
  非対応組み合わせを全ボードでコンパイル時に拒否するよう統一

## [1.1.1] - 2026-12-21

### Fixed
- **M5Stack Core / Basic のボード判定を修正**: esp32 コアが実際に定義する
  `ARDUINO_M5STACK_CORE` が判定に無く、汎用 `esp32.hpp` にフォールバックして
  内部ピン保護が効かなかった。判定に `ARDUINO_M5STACK_CORE` を追加
  （既存の `ARDUINO_M5Stack_Core_ESP32` / `ARDUINO_M5STACK_FIRE` も維持）
- バージョンを `1.1.1` に更新

## [1.1.0] - 2026-12-20

### Added
- **マルチサーボ対応**: `Servo` / `VarSpeedServo` / `ServoEasing` /
  `ServoEaser` のどれを include しても同じ `servo::d9 << 90;` 構文で
  制御可能。include 順序非依存、未使用バックエンドは 0 バイト。
  非Servoライブラリの複数同時 include はコンパイルエラーで、
  `PINSTREAM_USE_SERVO_STD` / `_VAR_SPEED` / `_EASING` / `_EASER`
  による明示選択も可能
- バックエンド拡張ヘルパー: `servo_write_speed`（VarSpeedServo）、
  `servo_set_speed` / `servo_set_easing_type` / `servo_ease_to` /
  `servo_start_ease_to`（ServoEasing）、`servo_ease_to_duration`
  （ServoEasing / ServoEaser）、`servo_stop` / `servo_is_moving`、
  `servo::dX.update()`（ServoEaser）
- ホストテスト `tests/test_servo_backends.cpp` とモック3種を追加
  （4バックエンド × include順2通り、同時include、明示マクロ、
  コンパイル失敗ケース）
- **対応ボード拡張**: Arduino Nano Every（ATmega4809 / `megaavr`）、
  Raspberry Pi Pico 2 / Pico 2 W（RP2350、2 W の無線占用ピン
  `23, 24, 25, 29` はデフォルト保護）、M5Stack（Core / Basic / Fire）、
  M5Stack Core2、Arduino UNO R4 Minima / WiFi を追加。
  `library.properties` の `architectures` に `megaavr` を追加
- M5Stack / Core2 の内部ピン（LCD / SD / 内部 I2C 等）はデフォルトで
  コンパイルエラー。`PINSTREAM_ALLOW_M5_INTERNAL` 定義時のみ使用可で、
  その場合も Pinstream は内部ピンへ `pinMode()` を発行しない
  （`M5.begin()` の初期化を壊さない）
- VarSpeedServo（AVR 専用）を M5Stack / Core2 / UNO R4 で使うと
  コンパイルエラー（`PINSTREAM_BOARD_NO_VARSPEEDSERVO`）
- ホストテスト `tests/test_boards.cpp` を追加（新ボード7構成＋
  M5 内部ピン保護・許可・VarSpeedServo 非対応ボードの拒否ケース）
- バージョンを `1.1.0` に更新

## [1.0.705] - 2026-12-20

### Fixed
- **ESP32 でコンパイルできない問題を修正**: 短縮エイリアス
  `namespace read=input;` / `namespace write=output;` が、ESP32 コアが
  宣言する POSIX の `::read` / `::write` 関数と衝突していた。
  ESP32 ではこの2つのエイリアスを無効化した（`#ifndef ESP32`）。
  ESP32 では代わりに `in::` / `out::`（または `input::` / `output::`）を
  使うこと。他のエイリアスと他ボードでの `read::` / `write::` は従来どおり
- バージョンを `1.0.705` に更新

## [1.0.700] - 2026-12-19

最適化リリース。API・意味論は原則維持し、余計な処理を削減。

### Added
- **pinMode キャッシュ**（デフォルト有効）: Pinstream が最後に設定したモードを
  ピンごとに記憶し（3bit/ピン）、同じモードの連続操作では `pinMode()` の
  再発行を省略。モード切り替え時は従来どおり発行するため、操作ごとの
  モード変更はそのまま使える
  - PWM / アナログ出力では `pinMode()` を前置せず `analogWrite()` のみを呼ぶ
    （ESP32 で LEDC の解除・再アタッチが毎回起きる経路を回避）。
    PWM 後のデジタル書き込みでは `pinMode(OUTPUT)` が発行され PWM が切り離される
  - Servo attach したピンはキャッシュを忘れ、次回操作で `pinMode()` が再発行される
  - ライブラリ外でピンモードを変更した場合用に `pinstream::forget_pinmode()`
    （全ピン版・ピン指定版）を追加
  - `#define PINSTREAM_NO_PINMODE_CACHE` で従来動作（毎回 `pinMode()`）に戻せる
  - `Usesmode=1` は従来どおり `pinMode()` 一切なし・キャッシュ更新なし
- pinMode キャッシュのホストテスト `tests/test_pinmode_cache.cpp` を追加
  （全6ボード + `Usesmode=1` + `PINSTREAM_NO_PINMODE_CACHE`）

### Fixed
- **AVR（Uno/Nano 等）でコンパイルできない問題を修正**: Arduino AVR コアには
  libstdc++ ヘッダが無いため、`<utility>` / `<type_traits>` / `<cstring>` /
  `<cstdio>` / `<limits>` への依存を除去。必要な traits は `detail` 内の
  最小実装に置き換え、文字列・書式化・整数限界は C ヘッダ
  （`<string.h>` / `<stdio.h>` / `<limits.h>`）に寄せた。全ボード共通の単一経路で、
  `std::numeric_limits::max()` と Arduino の `max` マクロの衝突も解消

### Changed
- `map_range` に高速パスを追加: 32bit で済む範囲では 64bit 除算を回避し、
  32bit 同士の積では 64bit 乗除算1回に集約。結果は long 全域で従来と同一
- バージョンを `1.0.700` に更新

## [1.0.500] - 2026-12-19

### Added
- **Arduino Nano R4 (Renesas RA4M1 / `ARDUINO_NANO_R4`)** に対応（`src/boards/nano_r4.hpp` を追加）
  - `D0`〜`D13`・`A0`〜`A7` の全22ピンをデジタル I/O 対応として定義（`adc_only=false`）、PWM は `3, 5, 6, 9, 10, 11`、`is_analog` は `A0..A7`
  - `src/Pinstream.h` で `ARDUINO_NANO_R4` を判定して読み込み（Nano R4 は `ARDUINO_UNOR4_MINIMA` も同時定義されるため優先判定）
- `library.properties` の `architectures` に `renesas_uno` を追加
- `tests/run_tests.sh` のテスト対象に `ARDUINO_NANO_R4` を追加（全6ボード検証）

## [1.0.0] - 2026-12-18

メジャーバージョン `1.0.0` への更新版。機能・挙動は `0.65.0-lastwait` と同一。

### Changed
- `PINSTREAM_VERSION`、`library.properties`、`README.md`、`README_en.md`、`USAGE.md`、`USAGE_en.md` を `1.0.0` に更新
- ライセンス表記に `v2.3 またはそれ以降のバージョン（or any later version）` を明記（`LICENSE` / `LICENSE_EN.md` 第15条）

## [0.65.0-lastwait] - 2026-12-18

### Changed
- `LICENSE` / `LICENSE_EN.md` / `Pinstream.h` / `README.md` / `README_en.md` に `v2.3 or any later version` の文言を追加
- `1.0.0` 前の最終ホストチェックを実施（全テスト PASS）

## [0.65.0] - 2026-12-18

1.0.0 正式リリースに向けた準備バージョン（`-ple` サフィックスを解除）。

### Added
- `LICENSE` を追加（`Pinstream Low Copyright Custom License v2.3`）
  - ヘッダオンリー／テンプレート未改変利用の例外（第9条2項）
  - 改変時の最小限デバッグ用リバースエンジニアリング（第9条4項）
  - ソースコード3年提供ルール・ライセンス全文同梱義務（第8条）
  - 直接許諾・追加制限の禁止（第11条）、違反治癒規定（第13条）
  - AI学習モデルの一般公開義務（第5条2項）
- `library.properties` を追加（Arduino ライブラリ形式対応、`version=0.65.0`）
- `CHANGELOG.md` を追加

### Changed
- `Pinstream.h` 冒頭に著作権表示・ライセンス表記コメントを追加
- `PINSTREAM_VERSION` を `0.64.464-ple` から `0.65.0` に更新
- `README.md`、`USAGE.md` のバージョン表記を `0.65.0` に統一

## [0.64.464-ple] - 2026-12-17

### Changed / Fixed
- `detail::assert_valid_pin<pinnum>()` により6箇所すべての個別ピン操作へ `pin_valid` 検査を統一
- `map_range` の演算を `long double` から符号なし64ビット整数ベースの完全整数演算（飽和処理付き）へ変更
- ICS 3.5 のドキュメント整合性を修正、`tests/` 回帰テスト一式を追加

## [0.64.444-ple] - 2026-12-16

### Added / Changed
- 個別ピン操作 `readpin_unchecked()` / `writepin()` に `pin_valid` 検査を追加（`PINSTREAM_ALLOW_INVALID_PIN` で無効化可）

## [0.64.439-ple] - 2026-12-16

### Fixed
- 全5ボード定義（`1.4.0`）に `PINSTREAM_PIN_VALID(pin)` を追加（ESP32 フラッシュ接続 GPIO `6..11` および欠番ピンを除外）
- ICS 3.5 `getPos()` 非対応時に `setFree()` を呼ばず `-1`（`state::fail`）を返すよう修正
- `pulse::pullup` で `INPUT_PULLUP` を設定するよう修正、`erasedlogger::operator!` のバインド判定を修正
- `Usesmode` の値検証（`0` または `1`）と C++11 厳密準拠リテラルへ統一

## [0.64.379-ple] - 2026-12-16

### Added
- `pinstream::shortcuts` および `#define PINSTREAM_SHORT_NAMES`（オプトイン短縮名）
- `toggle` / `pulse::` / `tie` / パイプ短縮エイリアス / `kondo::` マニピュレータ / 状態確認名前空間

## [0.64.0-ple] - 2026-12-16

### Added
- `Usesmode` マクロ（`0`: `pinMode()` あり、`1`: 省略）
- `pin >> pin` 直接転送、`threshold` / `is_odd` / `is_even` パイプ
- `getstate_const<id>()` / `setstate_const<id>()` による重複状態参照削減

## [0.63.0-ple] - 2026-12-16

### Added
- 近藤科学 ICS サーボ対応（`kondo::` / `ics::`、内部 `#include` ゼロ、未使用時0バイト）
- `out_cache` ビットセット、`pipe_op >> pipe_op` 合成、`lang/lang.hpp` v1.1.0

## [0.62.0] - 2026-12-16

### Added / Fixed
- `logstream` / `erasedlogger` 完成、`pin::` デフォルトモード、`lang/lang.hpp` v1.0.0 有効化
- `atmega32u4.hpp` の `STRAGE_SIZE` 配列外アクセス不具合を修正
- `toggle` / `pulse_in` / `tie` / 変換パイプ（`map_range`, `clamp`, `scale`, `invert`, `transform`）を追加
