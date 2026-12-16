#pragma once
#include <Arduino.h>
#include <utility>
#include <type_traits>

#define PINSTREAM_board328p_VERSION "1.0.0"

#define PINSTREAM_board328p_MAJOR_VERSION 1
#define PINSTREAM_board328p_MINOR_VERSION 0
#define PINSTREAM_board328p_PATCH_VERSION 0

#define MAX_PIN_NUM 39

#define TOTAL_PIN_NUM 40

#define PINSTREAM_board328p_NAME "ESP32"

#define STRAGE_SIZE 12

#define clog 40
#define cerr 41

#define strage_size 12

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


#define is_pwm(pin) ( \
    (pin==34 || pin==35 || pin==36 || pin==39 || \
     pin==6 || pin==7 || pin==8 || pin==9 || pin==10 || pin==11) \
    ? false : true \
)
#define is_analog(pin) (pin>=0&&pin<=2||pin==4||pin>=12&&pin<=15||pin>=25&&pin<=27||pin>=32&&pin<=39)
#define adc_only(pin) (pin>=34&&pin<=39)