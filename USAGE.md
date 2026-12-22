# Pinstream 使用方法ガイド (v1.2.0)

## 1. 導入方法

`Pinstream` フォルダごと Arduino の `libraries/` フォルダに配置（または `src/` 内の `Pinstream.h`・`boards/`・`lang/` を使用）し、`Pinstream.h` をインクルードします。

```cpp
// 任意: エラーメッセージ言語の選択（未指定時は英語 PINSTREAM_LANG_EN）
// PINSTREAM_LANG_JA / PINSTREAM_LANG_EN / PINSTREAM_LANG_FR / PINSTREAM_LANG_TL / PINSTREAM_LANG_DE
#define PINSTREAM_LANG_JA

// Servo.h は Pinstream.h の前後どちらでインクルードしても動作します
#include <Servo.h>
#include "Pinstream.h"
```

---

## 2. ピン操作の基本（名前空間別モード）

| 名前空間 | 短縮エイリアス | 用途 | 備考 |
|---|---|---|---|
| `input::` | `in::`, `read::` | 通常入力 | アナログピンは `analogRead`、デジタルピンは `digitalRead` |
| `output::` | `out::`, `o::`, `write::` | 通常出力 | アナログピンは `analogWrite`、デジタルピンは `digitalWrite` |
| `pullup::` | `pu::`, `up::` | プルアップ入力 | `INPUT_PULLUP` + `digitalRead`（ADC専用ピン不可） |
| `dinput::` | `din::`, `di::` | デジタル入力 | アナログピンもデジタルとして `digitalRead` |
| `doutput::` | `dout::` | デジタル出力 | アナログピンもデジタルとして `digitalWrite` |
| `bits::` | `b::` | 1bitデジタル入出力 | `HIGH` / `LOW` を `bool` 相当で入出力 |
| `pwm::` | `p::` | PWM出力 | PWM対応ピンのみ許可（非対応ピンはコンパイルエラー） |
| `servo::` | `s::` | サーボ出力 | 初回書き込み時に自動 `attach` し角度を `write` |
| `pin::` | なし | デフォルトモード | `<<` は通常出力、`>>` は通常入力として動作 |

### サーボバックエンド（v1.1.0〜）

`servo::` は次の4ライブラリのどれを使っても同じ構文で書けます。
`#include` はファイル先頭にまとめ、`servo::` の使用より前に置いてください
（`Pinstream.h` とサーボライブラリの前後は問いません）。

| ライブラリ | include | 拡張ヘルパー |
|---|---|---|
| Servo（標準） | `<Servo.h>` | — |
| VarSpeedServo | `<VarSpeedServo.h>` | `pinstream::servo_write_speed(servo::d9, 角度, 速度, 待機)`、`servo_stop`、`servo_is_moving` |
| ServoEasing | `<ServoEasing.hpp>`（.ino）/ `<ServoEasing.h>` | `servo_set_speed`、`servo_set_easing_type`、`servo_ease_to`、`servo_start_ease_to`、`servo_ease_to_duration`、`servo_stop`、`servo_is_moving` |
| ServoEaser | `<Servo.h>` + `<ServoEaser.h>` | `servo_ease_to_duration(servo::d9, 角度, 時間ms)` と `loop()` での `servo::d9.update()` |

- 1スケッチで使うサーボライブラリは1つだけにしてください。非Servoの
  ライブラリを2つ以上 include するとコンパイルエラーになります
  （`Servo.h` との同時 include は可で、その場合は非Servo側が優先されます）。
- 明示選択したい場合は、include より前に
  `PINSTREAM_USE_SERVO_STD` / `PINSTREAM_USE_SERVO_VAR_SPEED` /
  `PINSTREAM_USE_SERVO_EASING` / `PINSTREAM_USE_SERVO_EASER`
  のいずれかを `#define` してください。
- 拡張ヘルパーを非対応バックエンドで使うとコンパイルエラーになります。
- VarSpeedServo は AVR 専用のため、M5Stack / M5Stack Core2 /
  UNO R4 では使えません（コンパイルエラーになります）。
- ESP32 系（ESP32 / M5Stack / M5Stack Core2）では、標準 Servo の代わりに
  ESP32Servo（`#include <ESP32Servo.h>`）がそのまま標準バックエンドとして
  使えます。ServoEasing も使えますが、ESP32Servo が別途必要です。
  現行 esp32 コアでは標準 Servo と ServoEaser はコンパイルできないため、
  ESP32 系では ESP32Servo か ServoEasing を使ってください。
- RP2040 / RP2350（Pico / Pico 2）では標準 Servo（コア同梱）と
  ServoEasing が使えます。ServoEaser はコア同梱 Servo との互換性問題で
  コンパイルできません。
- ServoEaser の基本書き込み `servo::d9 << 90;` は内包する Servo へ
  即時書き込みします。イージング移動は `servo_ease_to_duration` で
  開始し、`loop()` で `servo::d9.update()` を呼んで駆動してください。

### ボード × サーボライブラリ対応表

`servo::` で使えるサーボライブラリはボードにより異なります（実コア・実ライブラリでコンパイル確認した範囲。〇=可、×=不可、△=未確認）。

| ボード | Servo（標準） | VarSpeedServo | ServoEasing | ServoEaser | 代替・備考 |
|---|---|---|---|---|---|
| ATmega328P / 32U4 / 2560（Uno/Nano/Leonardo/Mega） | 〇 | 〇 | 〇 | 〇 | 4バックエンド全部可（Unoで確認） |
| Arduino Nano Every（ATmega4809） | 〇 | × | △ | △ | VarSpeedServoはmegaAVR未検証のためコンパイルエラーで拒否 |
| XIAO ESP32-S3 (Sense) | ×（ESP32Servo 〇） | × | 〇（要ESP32Servo） | × | ピン名はシルクのD番号（d0-d10 = GPIO1,2,3,4,5,6,43,44,7,8,9）。`any` の実行時番号はGPIO番号（例: `any(7)` はGPIO7=D8）。カメラ/PDMマイクピンは保護（解除は `PINSTREAM_ALLOW_XIAO_INTERNAL`） |
| ESP32 / M5Stack / M5Stack Core2 | ×（ESP32Servo 〇） | × | 〇（要ESP32Servo） | × | `<ESP32Servo.h>` が標準バックエンドとして使える |
| RP2040 / RP2350（Pico / Pico 2・2 W） | 〇（コア同梱） | × | 〇 | × | ServoEaserはコア同梱Servoと互換性問題 |
| Nano R4 / UNO R4（Renesas RA4M1） | 〇 | × | 〇 | 〇 | VarSpeedServoはAVR専用のため拒否 |

> **ESP32 での注意**: ESP32 コアが宣言する POSIX の `::read` / `::write` 関数と
> 衝突するため、ESP32 では短縮エイリアス `read::` / `write::` は使えません
> （1.0.705〜）。代わりに `in::` / `out::`（または `input::` / `output::`）を
> 使ってください。他のエイリアスは ESP32 でもそのまま使えます。

```cpp
int sensor = 0;
input::a0 >> sensor;
output::d13 << HIGH;
pwm::d9 << 128;
servo::d6 << 90;

// デフォルトモード (pin::)
pin::d13 << HIGH;
pin::a0 >> sensor;
```

---

## 3. ピン拡張機能

### 3.1 トグル (`toggle` / `toggle_pin`)

```cpp
pinstream::toggle(doutput::d13);
doutput::d13 << pinstream::toggle_pin;
pinstream::toggle(pin::d13);
```

### 3.2 パルス幅計測 (`pulse_in`)

```cpp
unsigned long us = pinstream::pulse_in(input::d2, HIGH, 1000000UL);
```

### 3.3 複数ピンのグループ化 (`pinstream::tie`)

任意のピンをまとめて1つのストリームとして読み書きできます。

```cpp
// 同値一括出力
pinstream::tie(doutput::d2, doutput::d3, doutput::d4) << HIGH;

// 配列からの個別出力・配列への個別入力
int outs[3] = {HIGH, LOW, HIGH};
pinstream::tie(doutput::d2, doutput::d3, doutput::d4) << outs;

int ins[2] = {};
pinstream::tie(dinput::d5, dinput::d6) >> ins;
```

### 3.4 演算・変換パイプ (`>> z` / `z >>` / `<< z`)

入出力の途中に変換処理（`map_range`, `clamp`, `scale`, `invert`, `transform`）を挟めます。

```cpp
int pwm_val = 0;
// 入力パイプ: A0の値を 0..1023 から 0..255 に変換して格納
(input::a0 >> pinstream::map_range(0, 1023, 0, 255)) >> pwm_val;

// 反転パイプ
int pressed = 0;
pullup::d2 >> pinstream::invert >> pressed;

// 出力パイプ: 0..255 にクランプしてから PWM 出力
(pinstream::clamp(0, 255) >> pwm::d9) << raw_value;
(pwm::d9 << pinstream::clamp(0, 255)) << raw_value;

// 任意の関数/ラムダ式
int doubled = 0;
input::a0 >> pinstream::transform([](int v) { return v * 2; }) >> doubled;
```

---

## 4. 一括操作 (`any`)

ピン番号順に配列へ読み取り、または配列・単一値を一括出力します（ADC専用ピンは安全にスキップされます）。

```cpp
int all_pins[TOTAL_PIN_NUM] = {};
dinput::any >> all_pins;

int pattern[4] = {HIGH, LOW, HIGH, LOW};
doutput::any << pattern;

bits::any << LOW; // 全出力可能ピンを LOW に設定
```

---

## 5. ログストリーム (`clog` / `cerr` / `logstream` / `erasedlogger`)

`Serial`、`Wire` (I2C)、`HardwareSerial` (UART)、`SPI`ラッパーなど、`write(const char*, size_t)` または `write(const uint8_t*, size_t)` を持つ任意の出力先を利用できます。

### 方法A: ポインタを使わない方法（テンプレート・参照版 `logstream`）

関数ポインタを経由せずゼロオーバーヘッドで出力します。

```cpp
auto my_log = pinstream::make_clog(Serial);
my_log << "temp=" << 25.5 << " ok=" << true << pinstream::endl;

// 任意のクラスを直接指定する場合
pinstream::logstream<TwoWire> i2c_log(Wire);
i2c_log << "MSG" << pinstream::flush;
```

### 方法B: ポインタを使う方法（型消去版 `erasedlogger` / `pinstream::clog`・`pinstream::cerr`）

実行時に出力先を切り替えたり、グローバルな `pinstream::clog` / `pinstream::cerr` として使えます。

```cpp
pinstream::set_clog(Serial);    // 参照渡し
pinstream::set_cerr(&Serial1);  // ポインタ渡し

pinstream::clog << "boot: " << 100 << pinstream::endl;
pinstream::cerr << "error code=" << -1 << pinstream::endl;
```

---

## 6. 状態管理

各ピンおよび `clog`/`cerr` は2ビットの状態フラグ（`good`, `eof`, `fail`, `bad`）を持ちます。

```cpp
if (!input::d2) {
    // good 以外の状態
}
if (input::d2) {
    // good の状態
}
if (pinstream::fail >> input::d2) {
    pinstream::clear(input::d2); // good に戻す
}

pinstream::clear_all(); // 全ピン・ログの状態を good にリセット
```

### 6.1 pinMode キャッシュ（1.0.700〜）

各操作は従来どおり、その操作のモード（`input` / `output` / `pullup` 等）でピンを駆動します。
1.0.700 からは、Pinstream が最後に設定したモードをピンごとに覚えており、
同じモードの連続操作では `pinMode()` の再発行を省略します。モードを切り替えるときは
従来どおり `pinMode()` が発行されるため、操作ごとのモード変更はそのまま使えます。

- PWM / アナログ出力では `pinMode()` を前置せず `analogWrite()` のみを呼びます
  （`analogWrite()` 自身が出力設定を行います）。PWM の後にデジタル書き込みを行うと
  `pinMode(OUTPUT)` が発行され、PWM が切り離されます。
- Pinstream の外で直接 `pinMode()` 等によりピンモードを変更した場合は、
  `pinstream::forget_pinmode(pin)`（全ピンは引数なし）を呼んでください。
  次の Pinstream 操作で `pinMode()` が再発行されます。
- 従来どおり毎回 `pinMode()` を発行したい場合は、include 前に
  `#define PINSTREAM_NO_PINMODE_CACHE` を定義してください。
- `Usesmode=1`（`pinMode()` 一切なし）は従来どおり最速経路として維持されます。

```cpp
pinMode(4, INPUT);              // Pinstream の外で変更
pinstream::forget_pinmode(4);   // キャッシュを忘れさせる
doutput::d4 << HIGH;            // pinMode(4, OUTPUT) が再発行される
```

---

## 7. ボード別の注意事項

- **ATmega328P**: `A6`, `A7` はADC専用ピンです。デジタル入出力・PWMに指定するとコンパイルエラーになります。
- **ATmega32U4**: `A0`〜`A5` はピン番号 18〜23 に対応し、PWMピンは `3, 5, 6, 9, 10, 11, 13` です。
- **ESP32**: GPIO `6`〜`11`（フラッシュ接続）および `34`〜`39`（入力専用ADC）はPWM・出力対象外です。
- **RP2040**: GPIO `0`〜`29` がPWM対応、`26`〜`29` (`A0`〜`A3`) がアナログ入力対応です。
- **Arduino Nano R4**: `D0`〜`D13` および `A0`〜`A7`（全22ピン）がデジタル I/O 対応、PWM は `3, 5, 6, 9, 10, 11`、`A0`〜`A7` がアナログ入力対応（`A0` は DAC も搭載）です。
- **Arduino Nano Every**: `D0`〜`D13` および `A0`〜`A7`（全22ピン）、PWM は `3, 5, 6, 9, 10`、`A0`〜`A7` がアナログ入力対応です。
- **Raspberry Pi Pico 2 / 2 W**: GPIO `0`〜`29` がPWM対応、`26`〜`29` (`A0`〜`A3`) がアナログ入力対応です。Pico 2 W の無線占用ピン `23, 24, 25, 29` はデフォルトで保護されます（`PINSTREAM_ALLOW_PICO2W_INTERNAL` で解除）。
- **M5Stack / M5Stack Core2**: 内部ピン（LCD / SD / 内部 I2C 等）はデフォルトでコンパイルエラーになります。あえて使う場合は include 前に `#define PINSTREAM_ALLOW_M5_INTERNAL` してください。その場合も Pinstream は内部ピンへ `pinMode()` を発行しません（`M5.begin()` の初期化を壊さないため）。
- **Arduino UNO R4 Minima / WiFi**: `D0`〜`D13` および `A0`〜`A5`（全20ピン）、PWM は `3, 5, 6, 9, 10, 11`、`A0`〜`A5` がアナログ入力対応です。

---

## 8. 近藤科学 ICS サーボモータ (`kondo::` / `ics::`)

`IcsHardSerialClass` / `IcsSoftSerialClass`（ICS 3.5 / 3.6）に対応しています。

```cpp
#include <IcsHardSerialClass.h>
#include "Pinstream.h"

IcsHardSerialClass krs(&Serial1, 2, 115200, 1000);

void setup() {
    krs.begin();
    kondo::bind(krs); // グローバルバスへバインド（ポインタ渡しも可）
    kondo::id0 << pinstream::ics_spd(64) << pinstream::ics_deg(0.0f);
}

void loop() {
    kondo::id0 << 9500;                  // 生ポジション指定 (3500..11500)
    int pos = 0;
    kondo::id0 >> pos;                  // 現在位置取得 (ICS3.6: getPos / 3.5など非対応時は state::fail、setFree()は呼ばない)
    kondo::id0 << pinstream::ics_free;  // 脱力
}
```

非ポインタ版を使いたい場合は `auto bus = pinstream::make_kondo(krs); bus[0] << 7500;` も利用できます。
