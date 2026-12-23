#pragma once
#include <Arduino.h>

#define PINSTREAM_BOARD_VERSION "1.5.0"
#define PINSTREAM_BOARD_MAJOR_VERSION 1
#define PINSTREAM_BOARD_MINOR_VERSION 5
#define PINSTREAM_BOARD_PATCH_VERSION 0
#define PINSTREAM_BOARD_NAME "ATmega2560"

#define PINSTREAM_boardmega_VERSION "1.5.0"
#define PINSTREAM_boardmega_MAJOR_VERSION 1
#define PINSTREAM_boardmega_MINOR_VERSION 5
#define PINSTREAM_boardmega_PATCH_VERSION 0
#define PINSTREAM_boardmega_NAME "ATmega2560"

#define MAX_PIN_NUM 69
#define TOTAL_PIN_NUM 70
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
constexpr pinstream::PinStream<40,tagtype>d40;\
constexpr pinstream::PinStream<41,tagtype>d41;\
constexpr pinstream::PinStream<42,tagtype>d42;\
constexpr pinstream::PinStream<43,tagtype>d43;\
constexpr pinstream::PinStream<44,tagtype>d44;\
constexpr pinstream::PinStream<45,tagtype>d45;\
constexpr pinstream::PinStream<46,tagtype>d46;\
constexpr pinstream::PinStream<47,tagtype>d47;\
constexpr pinstream::PinStream<48,tagtype>d48;\
constexpr pinstream::PinStream<49,tagtype>d49;\
constexpr pinstream::PinStream<50,tagtype>d50;\
constexpr pinstream::PinStream<51,tagtype>d51;\
constexpr pinstream::PinStream<52,tagtype>d52;\
constexpr pinstream::PinStream<53,tagtype>d53;\
constexpr pinstream::PinStream<A0,tagtype>a0;\
constexpr pinstream::PinStream<A1,tagtype>a1;\
constexpr pinstream::PinStream<A2,tagtype>a2;\
constexpr pinstream::PinStream<A3,tagtype>a3;\
constexpr pinstream::PinStream<A4,tagtype>a4;\
constexpr pinstream::PinStream<A5,tagtype>a5;\
constexpr pinstream::PinStream<A6,tagtype>a6;\
constexpr pinstream::PinStream<A7,tagtype>a7;\
constexpr pinstream::PinStream<A8,tagtype>a8;\
constexpr pinstream::PinStream<A9,tagtype>a9;\
constexpr pinstream::PinStream<A10,tagtype>a10;\
constexpr pinstream::PinStream<A11,tagtype>a11;\
constexpr pinstream::PinStream<A12,tagtype>a12;\
constexpr pinstream::PinStream<A13,tagtype>a13;\
constexpr pinstream::PinStream<A14,tagtype>a14;\
constexpr pinstream::PinStream<A15,tagtype>a15;\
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
constexpr pinstream::defaultmode<39>d39;\
constexpr pinstream::defaultmode<40>d40;\
constexpr pinstream::defaultmode<41>d41;\
constexpr pinstream::defaultmode<42>d42;\
constexpr pinstream::defaultmode<43>d43;\
constexpr pinstream::defaultmode<44>d44;\
constexpr pinstream::defaultmode<45>d45;\
constexpr pinstream::defaultmode<46>d46;\
constexpr pinstream::defaultmode<47>d47;\
constexpr pinstream::defaultmode<48>d48;\
constexpr pinstream::defaultmode<49>d49;\
constexpr pinstream::defaultmode<50>d50;\
constexpr pinstream::defaultmode<51>d51;\
constexpr pinstream::defaultmode<52>d52;\
constexpr pinstream::defaultmode<53>d53;\
constexpr pinstream::defaultmode<A0>a0;\
constexpr pinstream::defaultmode<A1>a1;\
constexpr pinstream::defaultmode<A2>a2;\
constexpr pinstream::defaultmode<A3>a3;\
constexpr pinstream::defaultmode<A4>a4;\
constexpr pinstream::defaultmode<A5>a5;\
constexpr pinstream::defaultmode<A6>a6;\
constexpr pinstream::defaultmode<A7>a7;\
constexpr pinstream::defaultmode<A8>a8;\
constexpr pinstream::defaultmode<A9>a9;\
constexpr pinstream::defaultmode<A10>a10;\
constexpr pinstream::defaultmode<A11>a11;\
constexpr pinstream::defaultmode<A12>a12;\
constexpr pinstream::defaultmode<A13>a13;\
constexpr pinstream::defaultmode<A14>a14;\
constexpr pinstream::defaultmode<A15>a15;

#define is_pwm(pin) (((pin)>=2&&(pin)<=13)||(pin)==44||(pin)==45||(pin)==46)
#define is_analog(pin) ((pin)>=A0&&(pin)<=A15)
#define adc_only(pin) (false)

#define PINSTREAM_PIN_VALID(pin) ((pin)>=0&&(pin)<=69)

// Default bus pins for PINSTREAM_RESERVE_I2C / PINSTREAM_RESERVE_SPI
// (Mega variant defaults). Override any of these before including Pinstream.h if your
// board or bus wiring differs (e.g. Wirestream on non-default pins).
#ifndef PINSTREAM_I2C_SDA_PIN
#define PINSTREAM_I2C_SDA_PIN 20
#endif
#ifndef PINSTREAM_I2C_SCL_PIN
#define PINSTREAM_I2C_SCL_PIN 21
#endif
#ifndef PINSTREAM_SPI_SCK_PIN
#define PINSTREAM_SPI_SCK_PIN 52
#endif
#ifndef PINSTREAM_SPI_MISO_PIN
#define PINSTREAM_SPI_MISO_PIN 50
#endif
#ifndef PINSTREAM_SPI_MOSI_PIN
#define PINSTREAM_SPI_MOSI_PIN 51
#endif
#ifndef PINSTREAM_SPI_SS_PIN
#define PINSTREAM_SPI_SS_PIN 53
#endif
