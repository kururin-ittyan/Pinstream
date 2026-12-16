#pragma once
#include <Arduino.h>
#include <utility>
#include <type_traits>

#define PINSTREAM_board328p_VERSION "1.0.0"

#define PINSTREAM_board328p_MAJOR_VERSION 1
#define PINSTREAM_board328p_MINOR_VERSION 0
#define PINSTREAM_board328p_PATCH_VERSION 0

#define MAX_PIN_NUM 69

#define TOTAL_PIN_NUM 70

#define PINSTREAM_board328p_NAME "ATmega2560"

#define STRAGE_SIZE 18

#define clog 70
#define cerr 71

#define strage_size 18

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



#define is_pwm(pin) (pin>=2&&pin<=13||pin==44||pin==45||pin==46)
#define is_analog(pin) (pin>=A0&&pin<=A15)
#define adc_only(pin) (false)