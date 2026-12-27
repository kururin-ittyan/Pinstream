// Pinstream 1.3.1: using Pinstream alongside the other Stream
// libraries (Wirestream / IMUstream / Servostream / Camerastream).
//
// This sketch itself only needs Pinstream, so it compiles on its own.
// The reservation defines below tell Pinstream that the I2C and SPI
// bus pins belong to another library: compile-time use of those pins
// becomes a compile error, bulk `any` operations skip them, and
// runtime `any(pin)` on them sets state::fail without touching the
// hardware.
//
// Typical combined use:
//   - Wirestream / IMUstream / Servostream (PCA9685) own I2C
//     (PINSTREAM_RESERVE_I2C). On XIAO ESP32-S3 that is D4/D5
//     (GPIO5/6); on ESP32-P4 Dev Module GPIO7/8 (also the camera
//     SCCB pins Camerastream uses).
//   - Camerastream ArduChip owns SPI plus its CS pin
//     (PINSTREAM_RESERVE_SPI + PINSTREAM_RESERVE_CS_PIN).
//   - Pinstream drives the remaining pins: PWM/LED output from IMU or
//     camera statistics, buttons, status LEDs, single servos via
//     servo:: (motion/sequences/PCA9685 belong to Servostream).
//
// If your board or bus wiring uses non-default pins, override
// PINSTREAM_I2C_SDA_PIN / PINSTREAM_I2C_SCL_PIN / PINSTREAM_SPI_*_PIN
// before including Pinstream.h.
#define PINSTREAM_RESERVE_I2C
#define PINSTREAM_RESERVE_SPI
// #define PINSTREAM_RESERVE_CS_PIN 10  // e.g. ArduChip CS on Nano/Uno

#include "Pinstream.h"

void setup() {
    Serial.begin(115200);
    pinstream::set_clog(Serial);
    pinstream::clog << "Pinstream v" << PINSTREAM_VERSION
                    << " on " << PINSTREAM_BOARD_NAME << pinstream::endl;
    // Wirestream/IMUstream/etc. would be begun here in a real sketch;
    // their bus pins are already protected from Pinstream by the
    // reservation defines above.
}

void loop() {
    // Example: map an analog input (or an IMU/camera statistic you
    // computed with another Stream library) to a PWM output.
    // Pin choice differs per board family: generic ESP32 / M5Stack /
    // Core2 have no a0-style names and GPIO9 is flash-excluded, so
    // they use GPIO26 (analog in) and GPIO13 (PWM); XIAO silk D8-D10
    // are the SPI bus, so it uses D0. Adjust to free pins on your
    // board -- if you pick a reserved bus pin, this stops compiling,
    // which is the point.
    int level = 0;
#if defined(ARDUINO_XIAO_ESP32S3)
    (input::a0 >> pinstream::map_range(0, 1023, 0, 255)) >> level;
    pwm::d0 << level;  // GPIO1
#elif (defined(ESP32) || defined(ARDUINO_ARCH_ESP32)) && \
      !defined(CONFIG_IDF_TARGET_ESP32P4)
    (input::d26 >> pinstream::map_range(0, 1023, 0, 255)) >> level;
    pwm::d13 << level;  // GPIO13
#else
    (input::a0 >> pinstream::map_range(0, 1023, 0, 255)) >> level;
    pwm::d9 << level;
#endif

    // Runtime-selected pin: invalid/protected/reserved pins fail
    // sticky instead of being driven. (GPIO2 is an internal pin on
    // M5Stack Core2, so the ESP32 family uses GPIO14 here.)
#if defined(ARDUINO_XIAO_ESP32S3) || defined(CONFIG_IDF_TARGET_ESP32P4) || \
    !(defined(ESP32) || defined(ARDUINO_ARCH_ESP32))
    uint8_t status_pin = 2;
#else
    uint8_t status_pin = 14;
#endif
    doutput::any(status_pin) << HIGH;
    if (!doutput::any(status_pin)) {
        pinstream::clog << "status pin unavailable" << pinstream::endl;
        pinstream::clear(doutput::any(status_pin));
    }
    delay(100);
}
