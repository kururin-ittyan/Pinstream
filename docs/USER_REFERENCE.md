# Pinstream User Reference (v1.0.0)

> **注意**: このリファレンスは旧版（v1.0.0 時点）のものです。最新版の仕様・対応ボード・サーボバックエンドについては [README.md](../README.md) と [USAGE.md](../USAGE.md) を参照してください。1.3.0の新項目（ESP32-P4対応、ピン予約 `PINSTREAM_RESERVE_I2C` 等、実行時ピン `any(pin)`、Streamシリーズ併用）はこのリファレンスには含まれません。
>
> **Note**: This reference documents the old v1.0.0 release. For the current specification, supported boards, and servo backends, see [README_en.md](../README_en.md) and [USAGE_en.md](../USAGE_en.md). The 1.3.0 additions (ESP32-P4 support, pin reservation such as `PINSTREAM_RESERVE_I2C`, runtime pins `any(pin)`, Stream-series combination) are not covered here.

Pinstreamは、Arduino互換マイコン向けに設計された C++11 ヘッダオンリーの `iostream` 風 I/O・サーボ・ログ制御ライブラリです。

## 目次

1. [対応環境・マクロ設定](#1-対応環境マクロ設定)
2. [ピン入出力モード一覧](#2-ピン入出力モード一覧)
3. [単一ピン操作 (`<<` / `>>`)](#3-単一ピン操作--)
4. [拡張ピン操作 (`toggle` / `pulse_in` / `tie`)](#4-拡張ピン操作-toggle--pulse_in--tie)
5. [変換・演算パイプ (`>>` / `<<`)](#5-変換演算パイプ--)
6. [一括ピン操作 (`any`)](#6-一括ピン操作-any)
7. [標準 PWM サーボ (`servo::`)](#7-標準-pwm-サーボ-servo)
8. [近藤科学 ICS サーボ (`kondo::` / `ics::`)](#8-近藤科学-ics-サーボ-kondo--ics)
9. [ログストリーム (`clog` / `cerr` / `logstream` / `erasedlogger`)](#9-ログストリーム-clog--cerr--logstream--erasedlogger)
10. [ストリーム状態管理 (`good` / `eof` / `fail` / `bad`)](#10-ストリーム状態管理-good--eof--fail--bad)
11. [バージョン・ボード情報マクロ](#11-バージョンボード情報マクロ)
12. [よくあるコンパイルエラーと対処](#12-よくあるコンパイルエラーと対処)

---

## 1. 対応環境・マクロ設定

### 対応ボード（自動判定）
- `ATmega328P` (`__AVR_ATmega328P__`): Arduino Uno / Nano 等（`d0`〜`d13`, `a0`〜`a7`）
- `ATmega32U4` (`__AVR_ATmega32U4__`): Arduino Leonardo / Micro 等（`d0`〜`d13`, `a0`〜`a5`）
- `ATmega2560` (`__AVR_ATmega2560__`): Arduino Mega（`d0`〜`d53`, `a0`〜`a15`）
- `ESP32` (`ARDUINO_ARCH_ESP32` / `ESP32`): `d0`〜`d39`
- `RP2040` (`ARDUINO_ARCH_RP2040` / `RP2040`): Raspberry Pi Pico 等（`d0`〜`d29`, `a0`〜`a3`）

### コンパイル時エラーメッセージ言語設定
`#include "Pinstream.h"` より前に以下を定義すると、`static_assert` メッセージの言語を切り替えられます（未指定時は英語）。

| マクロ | 言語 |
|---|---|
| `PINSTREAM_LANG_EN` | 英語（デフォルト） |
| `PINSTREAM_LANG_JA` | 日本語 |
| `PINSTREAM_LANG_FR` | フランス語 |
| `PINSTREAM_LANG_TL` | タガログ語 |
| `PINSTREAM_LANG_DE` | ドイツ語 |

---

## 2. ピン入出力モード一覧

| 名前空間 | 短縮エイリアス | 内部タグ | 動作概要 | ADC専用ピン (`A6`/`A7`, ESP32 `34..39`) |
|---|---|---|---|---|
| `input::` | `in::`, `read::` | `inputtag` | アナログピンは `analogRead`、デジタルピンは `digitalRead` | 入力可 (`analogRead`) |
| `output::` | `out::`, `o::`, `write::` | `outputtag` | アナログピンは `analogWrite`、デジタルピンは `digitalWrite` | コンパイルエラー |
| `pullup::` | `pu::`, `up::` | `pulluptag` | `INPUT_PULLUP` + `digitalRead` | コンパイルエラー |
| `dinput::` | `din::`, `di::` | `dinputtag` | アナログピンを含め `INPUT` + `digitalRead` | コンパイルエラー |
| `doutput::` | `dout::` | `doutputtag` | アナログピンを含め `OUTPUT` + `digitalWrite` | コンパイルエラー |
| `bits::` | `b::` | `bitstag` | `HIGH`/`LOW` (`bool`) としてデジタル入出力 | コンパイルエラー |
| `pwm::` | `p::` | `pwmtag` | PWM対応ピンのみ `analogWrite` | コンパイルエラー |
| `servo::` | `s::` | `servotag` | 標準 `Servo` ライブラリで角度出力 | コンパイルエラー |
| `pin::` | なし | `defaultmode` | `<<` は `output::`、`>>` は `input::` と同等 | 入力のみ可 |

---

## 3. 単一ピン操作 (`<<` / `>>`)

すべてのピンストリーム演算子 `<<` と `>>` は同じピンオブジェクトを返すため、メソッドチェーンが可能です。

```cpp
int val = 0;
input::a0 >> val;        // 読み取り
output::d13 << HIGH;     // 書き込み
pin::d13 << LOW;         // デフォルトモードで書き込み
pin::a0 >> val;          // デフォルトモードで読み取り
dinput::d2 >> doutput::d13; // ピン間直接転送
```

---

## 4. 拡張ピン操作 (`toggle` / `pulse_in` / `tie`)

### `pinstream::toggle(pin)` / `pin << pinstream::toggle_pin`
直近の出力状態を内部ビットキャッシュで追跡し、`HIGH` / `LOW` を反転させます（ESP32等で `OUTPUT` ピンの `digitalRead` が0を返す問題の影響を受けません）。

```cpp
pinstream::toggle(doutput::d13);
doutput::d13 << pinstream::toggle_pin;
pinstream::toggle(pin::d13);
```

### `pinstream::pulse_in(pin, state, timeout_us = 1000000UL)`
`INPUT` 設定後に `pulseIn()` を呼び出し、パルス幅（マイクロ秒）を返します。状態が `good` でない場合は `0` を返します。

```cpp
unsigned long duration = pinstream::pulse_in(input::d2, HIGH, 50000UL);
```

### `pinstream::tie(pins...)`
複数のピン（または `kondo::idX`）をまとめて1つのグループとして操作します。

```cpp
pinstream::tie(doutput::d2, doutput::d3, doutput::d4) << HIGH;

int out_arr[3] = {HIGH, LOW, HIGH};
pinstream::tie(doutput::d2, doutput::d3, doutput::d4) << out_arr;

int in_arr[2] = {};
pinstream::tie(dinput::d5, dinput::d6) >> in_arr;
```

---

## 5. 変換・演算パイプ (`>>` / `<<`)

| 関数 / オブジェクト | 機能 |
|---|---|
| `pinstream::map_range(in_min, in_max, out_min, out_max)` | 線形スケーリング（0除算時は `out_min`） |
| `pinstream::clamp(min_v, max_v)` | 範囲制限 |
| `pinstream::scale(factor)` | 乗算スケーリング |
| `pinstream::invert` | 論理反転（0以外 → 0、0 → 1） |
| `pinstream::threshold(th, hi=1, lo=0)` | しきい値判定（`th` 以上なら `hi`、未満なら `lo`） |
| `pinstream::is_odd` / `pinstream::is_even` | 奇数 / 偶数判定（`1` / `0`） |
| `pinstream::transform(fn)` | 任意の関数・ラムダ式適用 |

パイプ演算子同士の合成（`op1 >> op2`）も可能です。

```cpp
int v = 0;
(input::a0 >> pinstream::map_range(0, 1023, 0, 255)) >> v;
(pinstream::scale(2) >> pinstream::clamp(0, 255) >> pwm::d9) << raw;
(pwm::d9 << pinstream::clamp(0, 255)) << raw;
```

---

## 6. 一括ピン操作 (`any`)

`any` はピン番号 `0` から昇順で配列または単一値を読み書きします。`adconly` ピンは自動的に安全スキップされます。

```cpp
int buf[TOTAL_PIN_NUM] = {};
dinput::any >> buf;

int pattern[4] = {HIGH, LOW, HIGH, LOW};
doutput::any << pattern;

bits::any << LOW;
```

---

## 7. 標準 PWM サーボ (`servo::`)

`<Servo.h>`（または `ESP32Servo.h` / 互換クラス）は `Pinstream.h` の**前・後のどちらの順でインクルードしても動作**します（テンプレート遅延実体化により、未使用時は RAM・Flash を一切消費しません）。初回出力時に自動で `attach()` が呼ばれ、失敗時は `state::fail` に遷移します。

---

## 8. 近藤科学 ICS サーボ (`kondo::` / `ics::`)

近藤科学の `IcsHardSerialClass` / `IcsSoftSerialClass`（ICS 3.5 / 3.6）に対応しています。`Pinstream.h` 内部では ICS 関連ヘッダを `#include` しておらず、`kondo::` / `ics::` を使用しない場合は RAM・Flash を消費しません（全サーボ状態リセットは `pinstream::clear_all_ics()` を使用します）。

### バインド方法（2通り）
- **ポインタ / 型消去方式（グローバル `kondo::id0`〜`id31`）**:
  - `kondo::bind(krs);` / `kondo::bind(&krs);` / `kondo::unbind();` / `kondo::is_bound()`
- **非ポインタ方式（テンプレート参照 `ics_bus_stream`）**:
  - `auto bus = pinstream::make_kondo(krs);` → `bus[0] << 7500;` / `bus.id(0) >> pos;`

### 主な操作
| 操作 | 構文 | 説明 |
|---|---|---|
| 生ポジション出力 | `kondo::id0 << 7500;` | `3500`〜`11500` にクランプして `setPos` |
| 角度指定 (±135°) | `kondo::id0 << pinstream::ics_deg(45.0f);` | `0°` = `7500` 基準で変換 |
| 角度指定 (0〜270°) | `kondo::id0 << pinstream::ics_deg270(135.0f);` | `135°` = `7500` 基準で変換 |
| 現在位置取得 | `kondo::id0 >> pos;` | ICS 3.6は `getPos` を実行。非対応（ICS 3.5等）時は `setFree()` を呼ばず `-1` 相当で `state::fail` に遷移 |
| 脱力 | `kondo::id0 << pinstream::ics_free;` | `setFree(id)` を実行 |
| 速度 / 電流 / ストレッチ | `kondo::id0 << pinstream::ics_spd(64);` | `ics_spd` / `ics_cur` / `ics_strc` |
| 一括操作 | `kondo::any << arr;` / `kondo::any >> arr;` | ID `0..N-1` を一括読み書き |

通信エラー（戻り値 `< 0`）または未バインド時は、対象IDの状態が `state::fail` になります。

---

## 9. ログストリーム (`clog` / `cerr` / `logstream` / `erasedlogger`)

`write(const char*, size_t)` または `write(const uint8_t*, size_t)` を持つ任意の出力先（`Serial`, `Wire`, `HardwareSerial`, `SoftwareSerial`, SPIラッパー等）を利用できます。

- **ポインタを使わない方式（ゼロオーバーヘッド）**:
  `auto log = pinstream::make_clog(Serial);`
- **ポインタ（型消去）方式（グローバル切替可能）**:
  `pinstream::set_clog(Serial);` / `pinstream::set_cerr(&Wire);`
  `pinstream::clog << "value=" << 123 << pinstream::endl;`

対応型: `const char*`, `char`, `int`, `unsigned int`, `long`, `unsigned long`, `float`, `double`, `bool`, `pinstream::endl`, `pinstream::flush`

---

## 10. ストリーム状態管理 (`good` / `eof` / `fail` / `bad`)

- 状態確認: `if (input::d2)`, `if (!input::d2)`, `if (pinstream::fail >> input::d2)`
- リセット: `pinstream::clear(input::d2)`, `pinstream::clear(kondo::id0)`, `pinstream::clear_all()`
- 強制設定: `pinstream::setstate(input::d2, pinstream::state::eof)`

---

## 11. バージョン・ボード情報マクロ

- `PINSTREAM_VERSION` (`"0.64.464-ple"`), `PINSTREAM_MAJOR_VERSION`, `PINSTREAM_MINOR_VERSION`, `PINSTREAM_PATCH_VERSION`
- `PINSTREAM_BOARD_VERSION`, `PINSTREAM_BOARD_NAME`
- `PINSTREAM_LANG_VERSION`

---

## 12. よくあるコンパイルエラーと対処

- **`adconly pin cannot be ...`**: `A6`/`A7`（328P）や GPIO `34..39`（ESP32）を出力・プルアップ・デジタル入力に指定しています。`input::` のみ使用してください。
- **`pwm pin only`**: `pwm::` にPWM非対応ピンを指定しています。対象ボードのPWMピンを使用してください。
- **`Servo type is incomplete...`**: `Pinstream.h` より前に `<Servo.h>` をインクルードしてください。

---

## 13. 高速化オプション (`Usesmode`)

`#include "Pinstream.h"` より前に `#define Usesmode 1`（または `PINSTREAM_USESMODE 1`）を指定すると、入出力時の `pinMode()` 呼び出しをコンパイル時に省略できます（既定値は `0`：`pinMode()` あり）。`setup()` 内で一度だけモード確定し、`loop()` 内で高速にトグル・出力したい場合に有効です。
