# Pinstream Usage Guide (v1.3.0)

## 1. Installation

Place the `Pinstream` folder in your Arduino `libraries/` folder (or copy `Pinstream.h`, `boards/`, and `lang/` from `src/`), and include `Pinstream.h`.

```cpp
// Optional: select compile-time diagnostic language (default is English: PINSTREAM_LANG_EN)
// PINSTREAM_LANG_EN / PINSTREAM_LANG_JA / PINSTREAM_LANG_FR / PINSTREAM_LANG_TL / PINSTREAM_LANG_DE
#define PINSTREAM_LANG_EN

// Servo.h works whether included before or after Pinstream.h
#include <Servo.h>
#include "Pinstream.h"
```

---

## 2. Basic Pin Operations (Namespace Modes)

| Namespace | Short Aliases | Purpose | Notes |
|---|---|---|---|
| `input::` | `in::`, `read::` | Standard input | `analogRead` on analog pins, `digitalRead` on digital pins |
| `output::` | `out::`, `o::`, `write::` | Standard output | `analogWrite` on analog pins, `digitalWrite` on digital pins |
| `pullup::` | `pu::`, `up::` | Pull-up input | `INPUT_PULLUP` + `digitalRead` (ADC-only pins rejected) |
| `dinput::` | `din::`, `di::` | Digital input | Forces `digitalRead` even on analog-capable pins |
| `doutput::` | `dout::` | Digital output | Forces `digitalWrite` even on analog-capable pins |
| `bits::` | `b::` | 1-bit digital I/O | `HIGH` / `LOW` as `bool`-equivalent values |
| `pwm::` | `p::` | PWM output | PWM-capable pins only (compile error otherwise) |
| `servo::` | `s::` | Servo output | Auto-`attach` on first write and writes angle |

### Servo backends (v1.1.0+)

`servo::` works with any of these four libraries, with the same syntax.
Keep all `#include`s at the top of the file, before any `servo::` use
(the order relative to `Pinstream.h` does not matter).

| Library | Include | Extension helpers |
|---|---|---|
| Servo (standard) | `<Servo.h>` | — |
| VarSpeedServo | `<VarSpeedServo.h>` | `pinstream::servo_write_speed(servo::d9, angle, speed, wait)`, `servo_stop`, `servo_is_moving` |
| ServoEasing | `<ServoEasing.hpp>` (.ino) / `<ServoEasing.h>` | `servo_set_speed`, `servo_set_easing_type`, `servo_ease_to`, `servo_start_ease_to`, `servo_ease_to_duration`, `servo_stop`, `servo_is_moving` |
| ServoEaser | `<Servo.h>` + `<ServoEaser.h>` | `servo_ease_to_duration(servo::d9, angle, dur_ms)` plus `servo::d9.update()` in `loop()` |

- Use only one servo library per sketch. Including two or more non-Servo
  libraries is a compile error (including `Servo.h` alongside is fine;
  the non-Servo backend then takes priority).
- To select explicitly, `#define` one of `PINSTREAM_USE_SERVO_STD` /
  `PINSTREAM_USE_SERVO_VAR_SPEED` / `PINSTREAM_USE_SERVO_EASING` /
  `PINSTREAM_USE_SERVO_EASER` before the includes.
- Using an extension helper with an unsupported backend is a compile error.
- VarSpeedServo is AVR-only, so it cannot be used on M5Stack /
  M5Stack Core2 / UNO R4 (compile error).
- On ESP32-family boards (ESP32 / M5Stack / M5Stack Core2), ESP32Servo
  (`#include <ESP32Servo.h>`) works as the standard backend in place of
  the standard Servo library. ServoEasing also works, but requires
  ESP32Servo to be installed separately. The standard Servo library and
  ServoEaser do not compile on current esp32 cores, so use ESP32Servo
  or ServoEasing on ESP32-family boards.
- On RP2040 / RP2350 (Pico / Pico 2), the standard Servo (bundled with
  the core) and ServoEasing work. ServoEaser does not compile due to an
  incompatibility with the core-bundled Servo.
- With ServoEaser, a basic `servo::d9 << 90;` writes immediately to the
  wrapped Servo. Start eased moves with `servo_ease_to_duration` and
  drive them by calling `servo::d9.update()` in `loop()`.

| `pin::` | None | Default mode | `<<` performs standard output; `>>` performs standard input |

### Board x Servo Library Matrix

Which servo libraries work with `servo::` depends on the board (compile-verified against real cores/libraries; yes = works, no = does not, ? = unverified).

| Board | Servo (standard) | VarSpeedServo | ServoEasing | ServoEaser | Notes |
|---|---|---|---|---|---|
| ATmega328P / 32U4 / 2560 (Uno/Nano/Leonardo/Mega) | yes | yes | yes | yes | All four backends (verified on Uno) |
| Arduino Nano Every (ATmega4809) | yes | no | ? | ? | VarSpeedServo rejected: megaAVR support unverified |
| XIAO ESP32-S3 (Sense) | no (ESP32Servo: yes) | no | yes (needs ESP32Servo) | no | Pin names follow silk D numbers (d0-d10 = GPIO1,2,3,4,5,6,43,44,7,8,9); `any` runtime numbers are GPIO numbers (e.g. `any(7)` is GPIO7 = D8). Camera/PDM mic pins are protected (override: `PINSTREAM_ALLOW_XIAO_INTERNAL`) |
| ESP32-P4 | no (ESP32Servo: yes) | no | yes (needs ESP32Servo) | no | d0-d54 = GPIO0-54, a0-a7 = GPIO16-23, a8-a13 = GPIO49-54; detected via `CONFIG_IDF_TARGET_ESP32P4` before the generic ESP32 definition |
| ESP32 / M5Stack / M5Stack Core2 | no (ESP32Servo: yes) | no | yes (needs ESP32Servo) | no | `<ESP32Servo.h>` works as the standard backend |
| RP2040 / RP2350 (Pico / Pico 2 & 2 W) | yes (core-bundled) | no | yes | no | ServoEaser incompatible with core-bundled Servo |
| Nano R4 / UNO R4 (Renesas RA4M1) | yes | no | yes | yes | VarSpeedServo is AVR-only, rejected |

> **Note for ESP32**: The short aliases `read::` / `write::` are not available
> on ESP32 (since 1.0.705), because they collide with the POSIX `::read` /
> `::write` functions declared by the ESP32 core. Use `in::` / `out::`
> (or `input::` / `output::`) instead. All other aliases work on ESP32.

```cpp
int sensor = 0;
input::a0 >> sensor;
output::d13 << HIGH;
pwm::d9 << 128;
servo::d6 << 90;

// Default mode (pin::)
pin::d13 << HIGH;
pin::a0 >> sensor;
```

---

## 3. Extended Pin Helpers

### 3.1 Toggle (`toggle` / `toggle_pin`)

```cpp
pinstream::toggle(doutput::d13);
doutput::d13 << pinstream::toggle_pin;
pinstream::toggle(pin::d13);
```

### 3.2 Pulse Width Measurement (`pulse_in`)

```cpp
unsigned long us = pinstream::pulse_in(input::d2, HIGH, 1000000UL);
```

### 3.3 Multi-Pin Grouping (`pinstream::tie`)

Read or write multiple pins as a single stream.

```cpp
// Broadcast one value to multiple pins
pinstream::tie(doutput::d2, doutput::d3, doutput::d4) << HIGH;

// Write from an array / read into an array
int outs[3] = {HIGH, LOW, HIGH};
pinstream::tie(doutput::d2, doutput::d3, doutput::d4) << outs;

int ins[2] = {};
pinstream::tie(dinput::d5, dinput::d6) >> ins;
```

### 3.4 Transform Pipes (`>> z` / `z >>` / `<< z`)

Insert transformations (`map_range`, `clamp`, `scale`, `invert`, `transform`) inline during reads or writes.

```cpp
int pwm_val = 0;
// Input pipe: map A0 from 0..1023 to 0..255
(input::a0 >> pinstream::map_range(0, 1023, 0, 255)) >> pwm_val;

// Invert pipe
int pressed = 0;
pullup::d2 >> pinstream::invert >> pressed;

// Output pipe: clamp to 0..255 before writing to PWM
(pinstream::clamp(0, 255) >> pwm::d9) << raw_value;
(pwm::d9 << pinstream::clamp(0, 255)) << raw_value;

// Custom function or lambda
int doubled = 0;
input::a0 >> pinstream::transform([](int v) { return v * 2; }) >> doubled;
```

---

## 4. Bulk Operations (`any`) and Runtime Pins (`any(pin)`)

Read into an array or write an array/scalar across pins in pin-number order (ADC-only and reserved pins are safely skipped).

```cpp
int all_pins[TOTAL_PIN_NUM] = {};
dinput::any >> all_pins;

int pattern[4] = {HIGH, LOW, HIGH, LOW};
doutput::any << pattern;

bits::any << LOW; // Drive all output-capable pins LOW (reserved pins skipped)
```

### 4.1 Runtime pins `any(pin)` (1.3.0+)

Use `any(pin)` when the pin number is chosen at runtime. The number is
the board pin number (GPIO number on ESP32 / XIAO ESP32-S3 / ESP32-P4;
e.g. on XIAO `doutput::any(7)` is GPIO7 = silk D8).

```cpp
uint8_t pin = 13;
doutput::any(pin) << HIGH;
int v = 0;
dinput::any(pin) >> v;
pwm::any(pin) << 128;
if (!doutput::any(pin)) { /* fail: invalid/protected/reserved pin */ }
pinstream::clear(doutput::any(pin));
```

- Invalid, protected (e.g. XIAO camera) and reserved pins set
  `state::fail` and never touch the hardware (sticky; `clear()` does
  not make a reserved/protected pin usable).
- `input::any(pin)` uses `analogRead` on analog pins, `digitalRead`
  otherwise; `output::any(pin)` uses `analogWrite` on analog pins
  (same rules as compile-time pins).
- `servo::any(pin)` is not supported (servo holders are per
  compile-time pin); use Servostream for runtime-selected servos.
- Only instantiated when used, so unused code pays no RAM/Flash.

---

## 5. Log Streams (`clog` / `cerr` / `logstream` / `erasedlogger`)

Works with byte-stream sinks such as `Serial` and `HardwareSerial` (UART), or any object providing `write(const char*, size_t)` or `write(const uint8_t*, size_t)`. `clog` performs no I2C/SPI transaction (`beginTransmission()` etc.); use Wirestream for I2C communication and each driver's transport for SPI.

### Option A: Non-pointer template (`logstream`)

Zero-overhead output with no function-pointer indirection.

```cpp
auto my_log = pinstream::make_clog(Serial);
my_log << "temp=" << 25.5 << " ok=" << true << pinstream::endl;

// Instantiate explicitly for any writer type
pinstream::logstream<HardwareSerial> uart_log(Serial1);
uart_log << "MSG" << pinstream::flush;
```

### Option B: Type-erased pointer (`erasedlogger` / `pinstream::clog` & `pinstream::cerr`)

Swap output targets at runtime or use the global `pinstream::clog` / `pinstream::cerr` streams.

```cpp
pinstream::set_clog(Serial);    // By reference
pinstream::set_cerr(&Serial1);  // By pointer

pinstream::clog << "boot: " << 100 << pinstream::endl;
pinstream::cerr << "error code=" << -1 << pinstream::endl;
```

---

## 6. Stream State Tracking

Each pin and `clog`/`cerr` maintains a 2-bit state flag (`good`, `eof`, `fail`, `bad`).

```cpp
if (!input::d2) {
    // Not in good state
}
if (input::d2) {
    // In good state
}
if (pinstream::fail >> input::d2) {
    pinstream::clear(input::d2); // Reset to good
}

pinstream::clear_all(); // Reset all pin and logger states to good
```


### 6.1 pinMode Cache (1.0.700+)

Each operation still drives the pin in that operation's mode
(`input` / `output` / `pullup`, etc.). Since 1.0.700, Pinstream remembers
the mode it last set on each pin and skips re-issuing `pinMode()` for
repeated operations in the same mode. Switching modes still issues
`pinMode()` exactly as before, so per-operation mode changes keep working.

- PWM / analog output calls only `analogWrite()` without a preceding
  `pinMode()` (`analogWrite()` sets the pin to OUTPUT itself). A digital
  write after PWM re-issues `pinMode(OUTPUT)`, detaching PWM.
- If you change a pin mode outside Pinstream (direct `pinMode()`, etc.),
  call `pinstream::forget_pinmode(pin)` (or with no argument for all
  pins) so the next Pinstream operation re-issues `pinMode()`.
- Define `PINSTREAM_NO_PINMODE_CACHE` before including Pinstream.h to
  restore issuing `pinMode()` on every operation.
- `Usesmode=1` (no `pinMode()` at all) remains the fastest path.

```cpp
pinMode(4, INPUT);              // changed outside Pinstream
pinstream::forget_pinmode(4);   // forget the cached mode
doutput::d4 << HIGH;            // pinMode(4, OUTPUT) is re-issued
```

---

## 7. Board-Specific Notes

- **ATmega328P**: `A6` and `A7` are ADC-only. Using them for digital I/O or PWM triggers a compile-time error.
- **ATmega32U4**: `A0`–`A5` map to pins 18–23; PWM pins are `3, 5, 6, 9, 10, 11, 13`.
- **ESP32**: Flash-connected GPIOs `6`–`11` and input-only ADC pins `34`–`39` are excluded from PWM/output.
- **ESP32-P4**: d0–d54 = GPIO0–54, a0–a7 = GPIO16–23 (ADC1), a8–a13 = GPIO49–54 (ADC2). No input-only pins; every GPIO is PWM-capable (LEDC, 8 channels). Flash/PSRAM/MIPI CSI/DSI/HS USB use dedicated pins and consume no GPIO. Caution pins: strapping GPIO34–38 (37/38 double as UART0), USB GPIO24–27, and the 32.768kHz crystal GPIO0/1 (valid, but reserve them when your board wiring requires). Default bus pins follow the ESP32P4 Dev Module (Function-EV-Board class: SDA=7, SCL=8, SCK=36, MISO=33, MOSI=32, SS=26); override `PINSTREAM_I2C_SDA_PIN` etc. on other boards (e.g. Adafruit Metro ESP32-P4: SDA=33, SCL=32). Board-specific wiring (Ethernet/SDMMC/ESP-Hosted) is not hard-coded in the generic definition; protect it with the reservation predicate.
- **RP2040**: GPIOs `0`–`29` support PWM; `26`–`29` (`A0`–`A3`) support analog input.
- **Arduino Nano R4**: All 22 exposed pins (`D0`–`D13` and `A0`–`A7`) support digital I/O; PWM is supported on `3, 5, 6, 9, 10, 11`; `A0`–`A7` support analog input (`A0` also includes a 12-bit DAC).
- **Arduino Nano Every**: `D0`–`D13` and `A0`–`A7` (22 pins); PWM on `3, 5, 6, 9, 10`; `A0`–`A7` support analog input.
- **Raspberry Pi Pico 2 / 2 W**: GPIOs `0`–`29` support PWM; `26`–`29` (`A0`–`A3`) support analog input. On Pico 2 W the wireless-occupied pins `23, 24, 25, 29` are protected by default (override with `PINSTREAM_ALLOW_PICO2W_INTERNAL`).
- **M5Stack / M5Stack Core2**: Internal pins (LCD / SD / internal I2C, etc.) are compile errors by default. To use them anyway, `#define PINSTREAM_ALLOW_M5_INTERNAL` before including Pinstream; Pinstream still never calls `pinMode()` on internal pins, so `M5.begin()` initialization is not disturbed.
- **Arduino UNO R4 Minima / WiFi**: `D0`–`D13` and `A0`–`A5` (20 pins); PWM on `3, 5, 6, 9, 10, 11`; `A0`–`A5` support analog input.

---

## 8. Kondo Kagaku ICS Servos (`kondo::` / `ics::`)

Supports `IcsHardSerialClass` and `IcsSoftSerialClass` (ICS 3.5 / 3.6).

```cpp
#include <IcsHardSerialClass.h>
#include "Pinstream.h"

IcsHardSerialClass krs(&Serial1, 2, 115200, 1000);

void setup() {
    krs.begin();
    kondo::bind(krs); // Bind to global bus (pointer also accepted)
    kondo::id0 << pinstream::ics_spd(64) << pinstream::ics_deg(0.0f);
}

void loop() {
    kondo::id0 << 9500;                  // Raw position (3500..11500)
    int pos = 0;
    kondo::id0 >> pos;                   // Read position (ICS 3.6: getPos; ICS 3.5 / unsupported: sets state::fail without calling setFree())
    kondo::id0 << pinstream::ics_free;   // Release torque
}
```

For non-pointer usage, use `auto bus = pinstream::make_kondo(krs); bus[0] << 7500;`.

---

## 9. Stream Series Combination and Pin Reservation (1.3.0+)

Pinstream is the foundation (pin I/O) and does not depend on
Wirestream / IMUstream / Servostream / Camerastream (no `depends=`,
no sensor tables). When combining them, reserve the pins owned by the
bus side so Pinstream never stomps on them.

```cpp
#define PINSTREAM_RESERVE_I2C    // Wirestream / IMUstream / Servostream (PCA9685) / Camerastream SCCB
#define PINSTREAM_RESERVE_SPI    // Camerastream ArduChip etc.
#define PINSTREAM_RESERVE_CS_PIN 10  // optional: a single CS pin such as ArduChip CS
#include "Pinstream.h"
```

- Using a reserved pin as a compile-time pin (`doutput::d21` etc.) is a
  compile error (diagnostics in 5 languages). Bulk `any` operations
  skip reserved pins automatically. Runtime `any(pin)` sets `fail`
  and never touches the hardware.
- Default bus pins are the board definition's `PINSTREAM_I2C_SDA_PIN` /
  `PINSTREAM_I2C_SCL_PIN` / `PINSTREAM_SPI_SCK_PIN` /
  `PINSTREAM_SPI_MISO_PIN` / `PINSTREAM_SPI_MOSI_PIN` /
  `PINSTREAM_SPI_SS_PIN`. Override them before the include when your
  board or wiring differs (e.g. Wirestream on non-default pins).
- To protect arbitrary pins, define a predicate:
  `#define PINSTREAM_RESERVED_PIN(pin) ((pin)==4||(pin)==5)`
  (e.g. ESP32-P4 Ethernet/SDMMC/ESP-Hosted wiring, strapping pins).
- With no reservation defined, behavior is unchanged and the RAM/Flash
  cost is zero. `PINSTREAM_ALLOW_RESERVED_PIN` disables only the
  compile-time rejection (bulk/runtime skipping and fail remain).
- Boundaries: immediate single-servo writes are `servo::`; motion,
  sequences and PCA9685 are Servostream (never write the same pin from
  both). I2C communication is Wirestream (`clog` performs no I2C
  transaction). Feeding IMU/camera statistics to Pinstream PWM/LED
  output is the natural combination. Example:
  `examples/StreamBusReserve/StreamBusReserve.ino` (compiles with
  Pinstream alone).
