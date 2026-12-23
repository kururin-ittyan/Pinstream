#pragma once
#include <Arduino.h>

// Seeed XIAO ESP32-S3 / XIAO ESP32-S3 Sense (ESP32-S3-based)
// Pin names follow the board silk / Arduino D numbering, not GPIO numbers:
//   d0-d10 = GPIO 1,2,3,4,5,6,43,44,7,8,9
//   a0-a5, a8-a10 = GPIO 1-6, 7,8,9 (ADC1)
// The runtime pin number taken by `any` (and servo attach) is the GPIO
// number, e.g. any(7) is GPIO7 = silk D8, not D7.
// The esp32 core has no separate Sense board selection, so the Sense
// expansion pins are protected on both variants (they are not exposed on
// the plain XIAO, so this costs nothing there):
//   camera GPIO10-18,38,39,40,47,48, PDM microphone GPIO41,42
// are blocked by default. Define PINSTREAM_ALLOW_XIAO_INTERNAL to override.
// SD-shared D8-D10 (GPIO7,8,9) and LED / SD CS (GPIO21) are not blocked;
// GPIO21 has no d-name object, reach it via any(21).
// USB (GPIO19,20), flash/PSRAM (GPIO26-37), boot (GPIO0) and the
// nonexistent GPIO22-25 are invalid.
// VarSpeedServo is AVR-only; on ESP32-S3 use ESP32Servo or ServoEasing.
#define PINSTREAM_BOARD_NO_VARSPEEDSERVO 1

#define PINSTREAM_BOARD_VERSION "1.5.0"
#define PINSTREAM_BOARD_MAJOR_VERSION 1
#define PINSTREAM_BOARD_MINOR_VERSION 5
#define PINSTREAM_BOARD_PATCH_VERSION 0
#define PINSTREAM_BOARD_NAME "XIAO ESP32-S3"

#define PINSTREAM_boardxiao_esp32s3_VERSION "1.5.0"
#define PINSTREAM_boardxiao_esp32s3_MAJOR_VERSION 1
#define PINSTREAM_boardxiao_esp32s3_MINOR_VERSION 5
#define PINSTREAM_boardxiao_esp32s3_PATCH_VERSION 0
#define PINSTREAM_boardxiao_esp32s3_NAME "XIAO ESP32-S3"

#define MAX_PIN_NUM 48
#define TOTAL_PIN_NUM 49
#define STRAGE_SIZE ((TOTAL_PIN_NUM + 5) / 4)
#define strage_size STRAGE_SIZE

#define pinstream_pins(tagtype)\
constexpr pinstream::PinStream<1,tagtype>d0;\
constexpr pinstream::PinStream<2,tagtype>d1;\
constexpr pinstream::PinStream<3,tagtype>d2;\
constexpr pinstream::PinStream<4,tagtype>d3;\
constexpr pinstream::PinStream<5,tagtype>d4;\
constexpr pinstream::PinStream<6,tagtype>d5;\
constexpr pinstream::PinStream<43,tagtype>d6;\
constexpr pinstream::PinStream<44,tagtype>d7;\
constexpr pinstream::PinStream<7,tagtype>d8;\
constexpr pinstream::PinStream<8,tagtype>d9;\
constexpr pinstream::PinStream<9,tagtype>d10;\
constexpr pinstream::PinStream<1,tagtype>a0;\
constexpr pinstream::PinStream<2,tagtype>a1;\
constexpr pinstream::PinStream<3,tagtype>a2;\
constexpr pinstream::PinStream<4,tagtype>a3;\
constexpr pinstream::PinStream<5,tagtype>a4;\
constexpr pinstream::PinStream<6,tagtype>a5;\
constexpr pinstream::PinStream<7,tagtype>a8;\
constexpr pinstream::PinStream<8,tagtype>a9;\
constexpr pinstream::PinStream<9,tagtype>a10;\
constexpr pinstream::PinStream<255,tagtype>any;

#define pinstream_default_pins()\
constexpr pinstream::defaultmode<1>d0;\
constexpr pinstream::defaultmode<2>d1;\
constexpr pinstream::defaultmode<3>d2;\
constexpr pinstream::defaultmode<4>d3;\
constexpr pinstream::defaultmode<5>d4;\
constexpr pinstream::defaultmode<6>d5;\
constexpr pinstream::defaultmode<43>d6;\
constexpr pinstream::defaultmode<44>d7;\
constexpr pinstream::defaultmode<7>d8;\
constexpr pinstream::defaultmode<8>d9;\
constexpr pinstream::defaultmode<9>d10;\
constexpr pinstream::defaultmode<1>a0;\
constexpr pinstream::defaultmode<2>a1;\
constexpr pinstream::defaultmode<3>a2;\
constexpr pinstream::defaultmode<4>a3;\
constexpr pinstream::defaultmode<5>a4;\
constexpr pinstream::defaultmode<6>a5;\
constexpr pinstream::defaultmode<7>a8;\
constexpr pinstream::defaultmode<8>a9;\
constexpr pinstream::defaultmode<9>a10;

#define PINSTREAM_XIAO_EXPOSED_PIN(pin) (((pin)>=1&&(pin)<=9)||(pin)==21||(pin)==43||(pin)==44)
#define PINSTREAM_XIAO_INTERNAL_PIN(pin) (((pin)>=10&&(pin)<=18)||(pin)==38||(pin)==39||(pin)==40||(pin)==41||(pin)==42||(pin)==47||(pin)==48)

#define is_pwm(pin) PINSTREAM_XIAO_EXPOSED_PIN(pin)
#define is_analog(pin) ((pin)>=1&&(pin)<=10)
#define adc_only(pin) (false)

#if defined(PINSTREAM_ALLOW_XIAO_INTERNAL)
  #define PINSTREAM_PIN_VALID(pin) (PINSTREAM_XIAO_EXPOSED_PIN(pin)||PINSTREAM_XIAO_INTERNAL_PIN(pin))
#else
  #define PINSTREAM_PIN_VALID(pin) PINSTREAM_XIAO_EXPOSED_PIN(pin)
#endif

// Default bus pins for PINSTREAM_RESERVE_I2C / PINSTREAM_RESERVE_SPI
// (XIAO_ESP32S3 variant defaults (SDA=D4/GPIO5, SCL=D5/GPIO6, SCK=D8/GPIO7, MISO=D9/GPIO8, MOSI=D10/GPIO9, SS=D7/GPIO44)). Override any of these before including Pinstream.h if your
// board or bus wiring differs (e.g. Wirestream on non-default pins).
#ifndef PINSTREAM_I2C_SDA_PIN
#define PINSTREAM_I2C_SDA_PIN 5
#endif
#ifndef PINSTREAM_I2C_SCL_PIN
#define PINSTREAM_I2C_SCL_PIN 6
#endif
#ifndef PINSTREAM_SPI_SCK_PIN
#define PINSTREAM_SPI_SCK_PIN 7
#endif
#ifndef PINSTREAM_SPI_MISO_PIN
#define PINSTREAM_SPI_MISO_PIN 8
#endif
#ifndef PINSTREAM_SPI_MOSI_PIN
#define PINSTREAM_SPI_MOSI_PIN 9
#endif
#ifndef PINSTREAM_SPI_SS_PIN
#define PINSTREAM_SPI_SS_PIN 44
#endif
