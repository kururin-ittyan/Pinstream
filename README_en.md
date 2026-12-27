# Pinstream

Pinstream is a C++11 header-only library for Arduino that provides `iostream`-style operators for pin I/O, servo control, and logging.

- **Current Version**: `1.3.1` (Board definitions: `1.5.0` / Language definitions: `1.2.0`)
- **Supported Boards**: ATmega328P (Uno/Nano), ATmega32U4 (Leonardo/Micro), ATmega2560 (Mega), Arduino Nano Every (ATmega4809), ESP32, ESP32-P4, XIAO ESP32-S3 (Sense), M5Stack (Core/Basic/Fire), M5Stack Core2, RP2040 (Raspberry Pi Pico), RP2350 (Raspberry Pi Pico 2/2 W), Arduino Nano R4 / UNO R4 Minima & WiFi (Renesas RA4M1)
- **License**: [Pinstream Low Copyright Custom License v2.4 or any later version](LICENSE) ([English reference translation](LICENSE_EN.md); the Japanese version always prevails)
- **Japanese README**: [README.md](README.md)

## Key Features

- **Mode-Specific Pin Operations**: `input::` / `output::` / `pullup::` / `dinput::` / `doutput::` / `bits::` / `pwm::` / `servo::`
- **Kondo Kagaku ICS Servo Support (`kondo::` / `ics::`)**: Serial servo control via `kondo::id0 << 7500;` or `ics_deg(45.0f)`
- **Default Mode (`pin::`)**: Read and write without specifying a mode (`pin::d13 << HIGH;` / `pin::a0 >> val;`)
- **Extended Pin Helpers**: `pinstream::toggle()` / `toggle_pin`, `pulse_in()`, and multi-pin grouping with `pinstream::tie(...)`
- **Transform Pipes**: Chain `map_range`, `clamp`, `scale`, `invert`, and `transform` directly inside `>>` / `<<`
- **Log Streams (`clog` / `cerr`)**: Output to byte streams such as `Serial` / `UART` (both non-pointer `logstream` and type-erased pointer `erasedlogger`; I2C communication itself belongs to Wirestream)
- **Bulk Operations**: `any >> array`, `any << array`, `any << value` (reserved pins are skipped automatically)
- **Runtime Pins (`any(pin)`)**: `doutput::any(pin) << HIGH;` (invalid/protected/reserved pins set `fail` and never touch the hardware)
- **Pin Reservation (Stream ecosystem)**: `PINSTREAM_RESERVE_I2C` / `PINSTREAM_RESERVE_SPI` / `PINSTREAM_RESERVE_CS_PIN` protect Wirestream/IMUstream/Servostream/Camerastream bus pins at compile time (zero cost when unused, no added dependency)
- **Stream State Tracking**: `good` / `eof` / `fail` / `bad`, `operator!`, `explicit operator bool()`, `clear()` / `clear_all()`
- **Multilingual Compile-Time Diagnostics (`lang/lang.hpp`)**: English (`EN`), Japanese (`JA`), French (`FR`), Tagalog (`TL`), and German (`DE`)

## Board x Servo Library Matrix

Which servo libraries work with `servo::` depends on the board (compile-verified against real cores/libraries; yes = works, no = does not, ? = unverified).

| Board | Servo (standard) | VarSpeedServo | ServoEasing | ServoEaser | Notes |
|---|---|---|---|---|---|
| ATmega328P / 32U4 / 2560 (Uno/Nano/Leonardo/Mega) | yes | yes | yes | yes | All four backends (verified on Uno) |
| Arduino Nano Every (ATmega4809) | yes | no | ? | ? | VarSpeedServo rejected: megaAVR support unverified |
| XIAO ESP32-S3 (Sense) | no (ESP32Servo: yes) | no | yes (needs ESP32Servo) | no | Pin names follow silk D numbers (d0-d10); `any` runtime numbers are GPIO numbers |
| ESP32-P4 | no (ESP32Servo: yes) | no | yes (needs ESP32Servo) | no | d0-d54 = GPIO0-54, a0-a13; detected via `CONFIG_IDF_TARGET_ESP32P4` |
| ESP32 / M5Stack / M5Stack Core2 | no (ESP32Servo: yes) | no | yes (needs ESP32Servo) | no | `<ESP32Servo.h>` works as the standard backend |
| RP2040 / RP2350 (Pico / Pico 2 & 2 W) | yes (core-bundled) | no | yes | no | ServoEaser incompatible with core-bundled Servo |
| Nano R4 / UNO R4 (Renesas RA4M1) | yes | no | yes | yes | VarSpeedServo is AVR-only, rejected |

## Using Pinstream with the Stream Series (1.3.0+)

Pinstream is the foundation (pin I/O) and does not depend on the other
Stream libraries (no `depends=`). When combining them, reserve the bus
pins so Pinstream never stomps on a bus.

| Library | Role | Boundary with Pinstream |
|---|---|---|
| Wirestream | I2C master (unbuffered) | Protect SDA/SCL with `PINSTREAM_RESERVE_I2C`. `clog` performs no I2C transaction; use Wirestream for I2C |
| IMUstream | BMI270/BNO055/MPU IMUs | Reserve I2C (BMI270 also SPI); feed attitude/statistics to Pinstream PWM/LED. Interrupt pins can be read with `dinput::` |
| Servostream | Servo motion/sequence/PCA9685 | Reserve I2C for PCA9685. Immediate single-servo writes are `servo::`; trajectories, sync and PCA9685 are Servostream. Never write the same pin from both |
| Camerastream | Camera row streaming (DVP/CSI/FIFO) | Reserve SPI+CS for ArduChip; XIAO camera pins are protected by default; P4 CSI uses dedicated pins and its SCCB (GPIO7/8) is covered by the I2C reservation. Feed statistics to PWM/LED |

```cpp
#define PINSTREAM_RESERVE_I2C   // Wirestream/IMUstream/Servostream/Camerastream SCCB
#define PINSTREAM_RESERVE_SPI   // Camerastream ArduChip etc.
// #define PINSTREAM_RESERVE_CS_PIN 10
#include "Pinstream.h"
```

Using a reserved pin as a compile-time pin is a compile error, bulk
`any` operations skip reserved pins, and runtime `any(pin)` sets
`fail` without touching the hardware. Default bus pins come from the
board definition (`PINSTREAM_I2C_SDA_PIN` etc.) and can be overridden
before the include when your board or wiring differs. Example:
[examples/StreamBusReserve/StreamBusReserve.ino](examples/StreamBusReserve/StreamBusReserve.ino)
(compiles with Pinstream alone).

## Quick Start

```cpp
#define PINSTREAM_LANG_EN // Optional (default is EN); JA / FR / TL / DE also supported
#include <Servo.h>        // For servo::; VarSpeedServo / ServoEasing / ServoEaser also work (see USAGE). Before or after Pinstream.h
#include "Pinstream.h"

void setup() {
    Serial.begin(115200);
    pinstream::set_clog(Serial); // Bind Serial to type-erased clog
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

> The quick start above and `examples/BasicUsage` assume Uno/Nano-class
> `a0` / `d9` / `d13` pin names. Generic ESP32 / M5Stack / Core2 have no
> `a0`-style names and GPIO9 is flash-excluded; use e.g. `input::d26` and
> `pwm::d13` there (see `examples/StreamBusReserve` for per-board choices).

## Verification Status (1.3.1)

- **Host Unit Tests (PASS)**: Verified via `tests/run_tests.sh` across all board configurations (including ESP32-P4) with `-std=c++11 -pedantic-errors -Wall -Wextra -Werror`, `Usesmode=0/1`, `map_range` integer arithmetic, pinMode cache, ESP32/M5-internal/Pico 2 W wireless/XIAO camera pin rejection, VarSpeedServo unsupported-board rejection, pin reservation (I2C/SPI/CS/custom predicate) with bulk-`any` skipping, runtime `any(pin)` fail behavior, multi-servo 4 backends, and ICS 3.5/3.6 mock behavior.
- **Real-core compile verified**: ESP32-P4 (esp32 core 4.0.0, `esp32:esp32:esp32p4`, with board-selection guard, reservation, runtime `any(pin)`, d54/a13), XIAO ESP32-S3, and Arduino Nano/Uno compile with 1.3.0 on real cores. Existing boards (Nano Every / Pico 2 & 2 W / UNO R4 / M5Stack family etc.) were real-core compile-verified at 1.2.0 and remain covered by CI.
- **Real servo library compile verified**: On Uno, all four backends (Servo / VarSpeedServo / ServoEasing / ServoEaser) compile against the real libraries, including basic writes and extension helpers (Servo yields identical size whether included before or after Pinstream). Standard Servo on Nano Every and UNO R4 Minima, and ServoEasing / ServoEaser on UNO R4, also compile; VarSpeedServo on UNO R4 is rejected by static_assert as designed.
- **Real hardware not yet verified**: On-device operation, waveform, and wiring tests on all boards, and physical communication tests with Kondo Kagaku KRS servos, have not yet been performed. Servo backends also compile on ESP32 / M5Stack family and ESP32-P4 (ESP32Servo, and ServoEasing which requires ESP32Servo) and on Pico / Pico 2 (standard Servo and ServoEasing); the standard Servo library and ServoEaser do not compile on current esp32 cores, nor ServoEaser with the RP core-bundled Servo (see USAGE).

## Documentation & Files

- Changelog: [CHANGELOG.md](CHANGELOG.md)
- Usage Guide: [USAGE_en.md](USAGE_en.md) ([日本語](USAGE.md))
- License: [LICENSE](LICENSE) ([English reference translation](LICENSE_EN.md))
- Arduino Library Metadata: [library.properties](library.properties)
- Host Regression Test Suite: `tests/run_tests.sh` (`tests/mocks/` + full suite, `map_range`, and ESP32 invalid-pin rejection tests)
- Examples:
  - [examples/BasicUsage/BasicUsage.ino](examples/BasicUsage/BasicUsage.ino)
  - [examples/KondoIcsServo/KondoIcsServo.ino](examples/KondoIcsServo/KondoIcsServo.ino)
  - [examples/StreamBusReserve/StreamBusReserve.ino](examples/StreamBusReserve/StreamBusReserve.ino)

## Version Macros

- `PINSTREAM_VERSION` / `PINSTREAM_MAJOR_VERSION` / `PINSTREAM_MINOR_VERSION` / `PINSTREAM_PATCH_VERSION`
- `PINSTREAM_BOARD_VERSION` / `PINSTREAM_BOARD_NAME`
- `PINSTREAM_LANG_VERSION`

## License Summary

Distributed under the **Pinstream Low Copyright Custom License v2.4 or any later version**. See [LICENSE](LICENSE) for the authoritative Japanese text.

- Research, education, and AI analysis (including RAG and AI-agent modifications) are explicitly permitted.
- Unmodified header-only usage does **not** trigger source-disclosure or relinking obligations on the host application (Article 9.2).
- Distributing a modified version of the library requires releasing it under the same license and maintaining access to complete corresponding source code for at least 3 years (Article 8).
- Any AI model created or updated using this library as training data that is provided or operated for third parties **must** be made accessible to the general public (free or paid), rather than kept exclusively closed (Article 5.2).
