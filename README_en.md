# Pinstream

Pinstream is a C++11 header-only library for Arduino that provides `iostream`-style operators for pin I/O, servo control, and logging.

- **Current Version**: `1.0.705` (Board definitions: `1.4.0` / Language definitions: `1.1.0`)
- **Supported Boards**: ATmega328P (Uno/Nano), ATmega32U4 (Leonardo/Micro), ATmega2560 (Mega), ESP32, RP2040 (Raspberry Pi Pico), Arduino Nano R4 (Renesas RA4M1)
- **License**: [Pinstream Low Copyright Custom License v2.3 or any later version](LICENSE) ([English reference translation](LICENSE_EN.md); the Japanese version always prevails)
- **Japanese README**: [README.md](README.md)

## Key Features

- **Mode-Specific Pin Operations**: `input::` / `output::` / `pullup::` / `dinput::` / `doutput::` / `bits::` / `pwm::` / `servo::`
- **Kondo Kagaku ICS Servo Support (`kondo::` / `ics::`)**: Serial servo control via `kondo::id0 << 7500;` or `ics_deg(45.0f)`
- **Default Mode (`pin::`)**: Read and write without specifying a mode (`pin::d13 << HIGH;` / `pin::a0 >> val;`)
- **Extended Pin Helpers**: `pinstream::toggle()` / `toggle_pin`, `pulse_in()`, and multi-pin grouping with `pinstream::tie(...)`
- **Transform Pipes**: Chain `map_range`, `clamp`, `scale`, `invert`, and `transform` directly inside `>>` / `<<`
- **Log Streams (`clog` / `cerr`)**: Output to `Serial`, `Wire` (I2C), `UART`, `SPI`, or any compatible writer (both non-pointer `logstream` and type-erased pointer `erasedlogger`)
- **Bulk Operations**: `any >> array`, `any << array`, `any << value`
- **Stream State Tracking**: `good` / `eof` / `fail` / `bad`, `operator!`, `explicit operator bool()`, `clear()` / `clear_all()`
- **Multilingual Compile-Time Diagnostics (`lang/lang.hpp`)**: English (`EN`), Japanese (`JA`), French (`FR`), Tagalog (`TL`), and German (`DE`)

## Quick Start

```cpp
#define PINSTREAM_LANG_EN // Optional (default is EN); JA / FR / TL / DE also supported
#include <Servo.h>        // May be included before or after Pinstream.h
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

## Verification Status (1.0.705)

- **Host Unit Tests (PASS)**: Verified via `tests/run_tests.sh` across all 6 board definitions with `-std=c++11 -pedantic-errors -Wall -Wextra -Werror`, `Usesmode=0/1`, `map_range` integer arithmetic, pinMode cache, ESP32 invalid-pin rejection, and ICS 3.5/3.6 mock behavior.
- **Not Yet Verified (Real Hardware / Arduino Core)**: On-device builds, wiring tests for AVR / ESP32 / RP2040 / Renesas RA4M1 (Nano R4), and physical communication tests with Kondo Kagaku KRS servos have not yet been performed.

## Documentation & Files

- Changelog: [CHANGELOG.md](CHANGELOG.md)
- Usage Guide: [USAGE_en.md](USAGE_en.md) ([日本語](USAGE.md))
- License: [LICENSE](LICENSE) ([English reference translation](LICENSE_EN.md))
- Arduino Library Metadata: [library.properties](library.properties)
- Host Regression Test Suite: `tests/run_tests.sh` (`tests/mocks/` + full suite, `map_range`, and ESP32 invalid-pin rejection tests)
- Examples:
  - [examples/BasicUsage/BasicUsage.ino](examples/BasicUsage/BasicUsage.ino)
  - [examples/KondoIcsServo/KondoIcsServo.ino](examples/KondoIcsServo/KondoIcsServo.ino)

## Version Macros

- `PINSTREAM_VERSION` / `PINSTREAM_MAJOR_VERSION` / `PINSTREAM_MINOR_VERSION` / `PINSTREAM_PATCH_VERSION`
- `PINSTREAM_BOARD_VERSION` / `PINSTREAM_BOARD_NAME`
- `PINSTREAM_LANG_VERSION`

## License Summary

Distributed under the **Pinstream Low Copyright Custom License v2.3 or any later version**. See [LICENSE](LICENSE) for the authoritative Japanese text.

- Research, education, and AI analysis (including RAG and AI-agent modifications) are explicitly permitted.
- Unmodified header-only usage does **not** trigger source-disclosure or relinking obligations on the host application (Article 9.2).
- Distributing a modified version of the library requires releasing it under the same license and maintaining access to complete corresponding source code for at least 3 years (Article 8).
- Any AI model created or updated using this library as training data that is provided or operated for third parties **must** be made accessible to the general public (free or paid), rather than kept exclusively closed (Article 5.2).
