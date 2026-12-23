#pragma once
#include <Arduino.h>

// Arduino Nano Every (ATmega4809 / megaavr)
// Servo compatibility notes:
//   - Servo: supported (Arduino megaAVR core)
//   - VarSpeedServo: UNSUPPORTED / UNVERIFIED (AVR Timer1/Timer3 assumptions; not designed for megaavr)
//   - ServoEasing: check upstream megaAVR support before release
// Rejected at compile time until megaAVR support is verified on hardware.
#define PINSTREAM_BOARD_NO_VARSPEEDSERVO 1
#define PINSTREAM_BOARD_VERSION "1.5.0"
#define PINSTREAM_BOARD_MAJOR_VERSION 1
#define PINSTREAM_BOARD_MINOR_VERSION 5
#define PINSTREAM_BOARD_PATCH_VERSION 0
#define PINSTREAM_BOARD_NAME "Arduino Nano Every"

#define PINSTREAM_boardatmega4809_VERSION "1.5.0"
#define PINSTREAM_boardatmega4809_MAJOR_VERSION 1
#define PINSTREAM_boardatmega4809_MINOR_VERSION 5
#define PINSTREAM_boardatmega4809_PATCH_VERSION 0
#define PINSTREAM_boardatmega4809_NAME "Arduino Nano Every"

#define MAX_PIN_NUM 21
#define TOTAL_PIN_NUM 22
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
constexpr pinstream::PinStream<A0,tagtype>a0;\
constexpr pinstream::PinStream<A1,tagtype>a1;\
constexpr pinstream::PinStream<A2,tagtype>a2;\
constexpr pinstream::PinStream<A3,tagtype>a3;\
constexpr pinstream::PinStream<A4,tagtype>a4;\
constexpr pinstream::PinStream<A5,tagtype>a5;\
constexpr pinstream::PinStream<A6,tagtype>a6;\
constexpr pinstream::PinStream<A7,tagtype>a7;\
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
constexpr pinstream::defaultmode<A0>a0;\
constexpr pinstream::defaultmode<A1>a1;\
constexpr pinstream::defaultmode<A2>a2;\
constexpr pinstream::defaultmode<A3>a3;\
constexpr pinstream::defaultmode<A4>a4;\
constexpr pinstream::defaultmode<A5>a5;\
constexpr pinstream::defaultmode<A6>a6;\
constexpr pinstream::defaultmode<A7>a7;

#define is_pwm(pin) ((pin)==3||(pin)==5||(pin)==6||(pin)==9||(pin)==10)
#define is_analog(pin) ((pin)>=A0&&(pin)<=A7)
#define adc_only(pin) (false)

#define PINSTREAM_PIN_VALID(pin) ((pin)>=0&&(pin)<=21)

// Default bus pins for PINSTREAM_RESERVE_I2C / PINSTREAM_RESERVE_SPI
// (Nano Every defaults (A4/A5, D13/D12/D11/D10)). Override any of these before including Pinstream.h if your
// board or bus wiring differs (e.g. Wirestream on non-default pins).
#ifndef PINSTREAM_I2C_SDA_PIN
#define PINSTREAM_I2C_SDA_PIN 18
#endif
#ifndef PINSTREAM_I2C_SCL_PIN
#define PINSTREAM_I2C_SCL_PIN 19
#endif
#ifndef PINSTREAM_SPI_SCK_PIN
#define PINSTREAM_SPI_SCK_PIN 13
#endif
#ifndef PINSTREAM_SPI_MISO_PIN
#define PINSTREAM_SPI_MISO_PIN 12
#endif
#ifndef PINSTREAM_SPI_MOSI_PIN
#define PINSTREAM_SPI_MOSI_PIN 11
#endif
#ifndef PINSTREAM_SPI_SS_PIN
#define PINSTREAM_SPI_SS_PIN 10
#endif
