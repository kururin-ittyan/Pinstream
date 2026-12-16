#pragma once
#include <Arduino.h>
#include <utility>
#include <type_traits>

#define PINSTREAM_board328p_VERSION "1.0.0"

#define PINSTREAM_board328p_MAJOR_VERSION 1
#define PINSTREAM_board328p_MINOR_VERSION 0
#define PINSTREAM_board328p_PATCH_VERSION 0

#define MAX_PIN_NUM 21

#define TOTAL_PIN_NUM 22

#define PINSTREAM_board328p_NAME "ATmega328P"

#define STRAGE_SIZE 6

#define clog 22
#define cerr 23

#define strage_size 6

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


#define is_pwm(pin) (pin==3||pin==5||pin==6||pin==9||pin==10||pin==11)
#define is_analog(pin) (pin>=A0&&pin<=A5)
#define adc_only(pin) (pin==A6||pin==A7)