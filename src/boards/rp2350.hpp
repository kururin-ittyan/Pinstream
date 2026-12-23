#pragma once
#include <Arduino.h>

// Raspberry Pi Pico 2 / Pico 2 W (RP2350)
// Servo compatibility notes:
//   - VarSpeedServo: UNSUPPORTED on RP2350 (AVR-only library)
//   - Servo / ServoEasing: supported via arduino-pico / RP2040-compatible core
#define PINSTREAM_BOARD_NO_VARSPEEDSERVO 1
#define PINSTREAM_BOARD_VERSION "1.5.0"
#define PINSTREAM_BOARD_MAJOR_VERSION 1
#define PINSTREAM_BOARD_MINOR_VERSION 5
#define PINSTREAM_BOARD_PATCH_VERSION 0

#if defined(ARDUINO_RASPBERRY_PI_PICO_2W)
  #define PINSTREAM_BOARD_NAME "Raspberry Pi Pico 2 W"
#else
  #define PINSTREAM_BOARD_NAME "Raspberry Pi Pico 2"
#endif

#define PINSTREAM_boardrp2350_VERSION "1.5.0"
#define PINSTREAM_boardrp2350_MAJOR_VERSION 1
#define PINSTREAM_boardrp2350_MINOR_VERSION 5
#define PINSTREAM_boardrp2350_PATCH_VERSION 0
#define PINSTREAM_boardrp2350_NAME PINSTREAM_BOARD_NAME

#define MAX_PIN_NUM 29
#define TOTAL_PIN_NUM 30
#define STRAGE_SIZE ((TOTAL_PIN_NUM + 5) / 4)
#define strage_size STRAGE_SIZE

#define pinstream_pins(tagtype)\
constexpr pinstream::PinStream<0,tagtype>d0;\
constexpr pinstream::PinStream<1,tagtype>d1;\
constexpr pinstream::PinStream<2,tagtype>d2;\
constexpr pinstream::PinStream<3,tagtype>d3;\
constexpr pinstream::PinStream<4,tagtype>d4;\
constexpr pinstream::PinStream<5,tagtype>d5;\
constexpr pinstream::PinStream<6,tagtype>d6;\
constexpr pinstream::PinStream<7,tagtype>d7;\
constexpr pinstream::PinStream<8,tagtype>d8;\
constexpr pinstream::PinStream<9,tagtype>d9;\
constexpr pinstream::PinStream<10,tagtype>d10;\
constexpr pinstream::PinStream<11,tagtype>d11;\
constexpr pinstream::PinStream<12,tagtype>d12;\
constexpr pinstream::PinStream<13,tagtype>d13;\
constexpr pinstream::PinStream<14,tagtype>d14;\
constexpr pinstream::PinStream<15,tagtype>d15;\
constexpr pinstream::PinStream<16,tagtype>d16;\
constexpr pinstream::PinStream<17,tagtype>d17;\
constexpr pinstream::PinStream<18,tagtype>d18;\
constexpr pinstream::PinStream<19,tagtype>d19;\
constexpr pinstream::PinStream<20,tagtype>d20;\
constexpr pinstream::PinStream<21,tagtype>d21;\
constexpr pinstream::PinStream<22,tagtype>d22;\
constexpr pinstream::PinStream<23,tagtype>d23;\
constexpr pinstream::PinStream<24,tagtype>d24;\
constexpr pinstream::PinStream<25,tagtype>d25;\
constexpr pinstream::PinStream<26,tagtype>d26;\
constexpr pinstream::PinStream<27,tagtype>d27;\
constexpr pinstream::PinStream<28,tagtype>d28;\
constexpr pinstream::PinStream<29,tagtype>d29;\
constexpr pinstream::PinStream<A0,tagtype>a0;\
constexpr pinstream::PinStream<A1,tagtype>a1;\
constexpr pinstream::PinStream<A2,tagtype>a2;\
constexpr pinstream::PinStream<A3,tagtype>a3;\
constexpr pinstream::PinStream<255,tagtype>any;

#define pinstream_default_pins()\
constexpr pinstream::defaultmode<0>d0;\
constexpr pinstream::defaultmode<1>d1;\
constexpr pinstream::defaultmode<2>d2;\
constexpr pinstream::defaultmode<3>d3;\
constexpr pinstream::defaultmode<4>d4;\
constexpr pinstream::defaultmode<5>d5;\
constexpr pinstream::defaultmode<6>d6;\
constexpr pinstream::defaultmode<7>d7;\
constexpr pinstream::defaultmode<8>d8;\
constexpr pinstream::defaultmode<9>d9;\
constexpr pinstream::defaultmode<10>d10;\
constexpr pinstream::defaultmode<11>d11;\
constexpr pinstream::defaultmode<12>d12;\
constexpr pinstream::defaultmode<13>d13;\
constexpr pinstream::defaultmode<14>d14;\
constexpr pinstream::defaultmode<15>d15;\
constexpr pinstream::defaultmode<16>d16;\
constexpr pinstream::defaultmode<17>d17;\
constexpr pinstream::defaultmode<18>d18;\
constexpr pinstream::defaultmode<19>d19;\
constexpr pinstream::defaultmode<20>d20;\
constexpr pinstream::defaultmode<21>d21;\
constexpr pinstream::defaultmode<22>d22;\
constexpr pinstream::defaultmode<23>d23;\
constexpr pinstream::defaultmode<24>d24;\
constexpr pinstream::defaultmode<25>d25;\
constexpr pinstream::defaultmode<26>d26;\
constexpr pinstream::defaultmode<27>d27;\
constexpr pinstream::defaultmode<28>d28;\
constexpr pinstream::defaultmode<29>d29;\
constexpr pinstream::defaultmode<A0>a0;\
constexpr pinstream::defaultmode<A1>a1;\
constexpr pinstream::defaultmode<A2>a2;\
constexpr pinstream::defaultmode<A3>a3;

#define is_pwm(pin) ((pin)>=0&&(pin)<=29)
#define is_analog(pin) ((pin)>=26&&(pin)<=29)
#define adc_only(pin) (false)

// On Pico 2 W, GPIO 23, 24, 25, 29 are wired to the onboard wireless chip.
#if defined(ARDUINO_RASPBERRY_PI_PICO_2W) && !defined(PINSTREAM_ALLOW_PICO2W_INTERNAL)
  #define PINSTREAM_PIN_VALID(pin) ((pin)>=0&&(pin)<=29&&(pin)!=23&&(pin)!=24&&(pin)!=25&&(pin)!=29)
#else
  #define PINSTREAM_PIN_VALID(pin) ((pin)>=0&&(pin)<=29)
#endif

// Default bus pins for PINSTREAM_RESERVE_I2C / PINSTREAM_RESERVE_SPI
// (Pico 2 I2C0/SPI0 defaults). Override any of these before including Pinstream.h if your
// board or bus wiring differs (e.g. Wirestream on non-default pins).
#ifndef PINSTREAM_I2C_SDA_PIN
#define PINSTREAM_I2C_SDA_PIN 4
#endif
#ifndef PINSTREAM_I2C_SCL_PIN
#define PINSTREAM_I2C_SCL_PIN 5
#endif
#ifndef PINSTREAM_SPI_SCK_PIN
#define PINSTREAM_SPI_SCK_PIN 18
#endif
#ifndef PINSTREAM_SPI_MISO_PIN
#define PINSTREAM_SPI_MISO_PIN 16
#endif
#ifndef PINSTREAM_SPI_MOSI_PIN
#define PINSTREAM_SPI_MOSI_PIN 19
#endif
#ifndef PINSTREAM_SPI_SS_PIN
#define PINSTREAM_SPI_SS_PIN 17
#endif
