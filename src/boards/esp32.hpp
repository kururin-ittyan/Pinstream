#pragma once
#include <Arduino.h>

// VarSpeedServo is AVR-only; on ESP32 use ESP32Servo or ServoEasing.
#define PINSTREAM_BOARD_NO_VARSPEEDSERVO 1

#define PINSTREAM_BOARD_VERSION "1.5.0"
#define PINSTREAM_BOARD_MAJOR_VERSION 1
#define PINSTREAM_BOARD_MINOR_VERSION 5
#define PINSTREAM_BOARD_PATCH_VERSION 0
#define PINSTREAM_BOARD_NAME "ESP32"

#define PINSTREAM_boardesp32_VERSION "1.5.0"
#define PINSTREAM_boardesp32_MAJOR_VERSION 1
#define PINSTREAM_boardesp32_MINOR_VERSION 5
#define PINSTREAM_boardesp32_PATCH_VERSION 0
#define PINSTREAM_boardesp32_NAME "ESP32"

#define MAX_PIN_NUM 39
#define TOTAL_PIN_NUM 40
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
constexpr pinstream::PinStream<30,tagtype>d30;\
constexpr pinstream::PinStream<31,tagtype>d31;\
constexpr pinstream::PinStream<32,tagtype>d32;\
constexpr pinstream::PinStream<33,tagtype>d33;\
constexpr pinstream::PinStream<34,tagtype>d34;\
constexpr pinstream::PinStream<35,tagtype>d35;\
constexpr pinstream::PinStream<36,tagtype>d36;\
constexpr pinstream::PinStream<37,tagtype>d37;\
constexpr pinstream::PinStream<38,tagtype>d38;\
constexpr pinstream::PinStream<39,tagtype>d39;\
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
constexpr pinstream::defaultmode<30>d30;\
constexpr pinstream::defaultmode<31>d31;\
constexpr pinstream::defaultmode<32>d32;\
constexpr pinstream::defaultmode<33>d33;\
constexpr pinstream::defaultmode<34>d34;\
constexpr pinstream::defaultmode<35>d35;\
constexpr pinstream::defaultmode<36>d36;\
constexpr pinstream::defaultmode<37>d37;\
constexpr pinstream::defaultmode<38>d38;\
constexpr pinstream::defaultmode<39>d39;

#define is_pwm(pin) ((pin)>=0&&(pin)<=39&&!((pin)>=6&&(pin)<=11)&&(pin)!=20&&(pin)!=24&&!((pin)>=28&&(pin)<=31)&&!((pin)>=34&&(pin)<=39))
#define is_analog(pin) ((pin)==0||(pin)==2||(pin)==4||((pin)>=12&&(pin)<=15)||((pin)>=25&&(pin)<=27)||((pin)>=32&&(pin)<=39))
#define adc_only(pin) ((pin)>=34&&(pin)<=39)

#define PINSTREAM_PIN_VALID(pin) ((pin)>=0&&(pin)<=39&&!((pin)>=6&&(pin)<=11)&&(pin)!=20&&(pin)!=24&&!((pin)>=28&&(pin)<=31))

// Default bus pins for PINSTREAM_RESERVE_I2C / PINSTREAM_RESERVE_SPI
// (arduino-esp32 esp32 variant defaults). Override any of these before including Pinstream.h if your
// board or bus wiring differs (e.g. Wirestream on non-default pins).
#ifndef PINSTREAM_I2C_SDA_PIN
#define PINSTREAM_I2C_SDA_PIN 21
#endif
#ifndef PINSTREAM_I2C_SCL_PIN
#define PINSTREAM_I2C_SCL_PIN 22
#endif
#ifndef PINSTREAM_SPI_SCK_PIN
#define PINSTREAM_SPI_SCK_PIN 18
#endif
#ifndef PINSTREAM_SPI_MISO_PIN
#define PINSTREAM_SPI_MISO_PIN 19
#endif
#ifndef PINSTREAM_SPI_MOSI_PIN
#define PINSTREAM_SPI_MOSI_PIN 23
#endif
#ifndef PINSTREAM_SPI_SS_PIN
#define PINSTREAM_SPI_SS_PIN 5
#endif
