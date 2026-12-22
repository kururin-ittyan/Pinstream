#pragma once
#include <Arduino.h>

// ESP32-P4 (generic SoC definition, all ESP32-P4 boards).
// Detection is by CONFIG_IDF_TARGET_ESP32P4 in Pinstream.h, before the
// generic classic-ESP32 definition, so every P4 board (ESP32P4 Dev
// Module / Function-EV-Board, Waveshare, Adafruit Metro ESP32-P4, ...)
// gets this definition instead of falling back to esp32.hpp
// (MAX_PIN_NUM 39, classic-ESP32 flash-pin rules).
//
// Pin names are GPIO numbers: d0-d54 = GPIO0-GPIO54,
// a0-a7 = GPIO16-23 (ADC1), a8-a13 = GPIO49-54 (ADC2), following the
// arduino-esp32 esp32p4 variant. The runtime pin number taken by
// `any(pin)` is also the GPIO number.
//
// Chip facts (Espressif ESP-IDF GPIO documentation / datasheet):
// - 55 GPIOs (GPIO0-GPIO54); flash, in-package PSRAM, MIPI CSI/DSI and
//   USB 2.0 High-Speed use dedicated pins and consume no GPIO.
// - ADC: GPIO16-23 (ADC1, 8ch) and GPIO49-54 (ADC2, 6ch). No DAC.
// - No input-only GPIOs. LEDC PWM (8 channels) routes through the GPIO
//   matrix, so every GPIO is PWM-capable (channel count still limits
//   how many PWM/servo outputs can run at once).
// - Caution pins (valid, but think before driving them; reserve them
//   with PINSTREAM_RESERVED_PIN if your board uses them):
//   GPIO34-38 strapping (GPIO37/38 = UART0 TX/RX), GPIO24/25 USB
//   Serial/JTAG, GPIO26/27 USB Full-Speed OTG, GPIO0/1 often the
//   32.768kHz crystal. Board-level wiring (Ethernet RMII, SDMMC,
//   ESP-Hosted SDIO to a companion chip, audio codec, ...) differs per
//   board and is intentionally not hard-coded here; protect those pins
//   with the reservation macros (see USAGE).
// - Default bus pins below follow the arduino-esp32 esp32p4 variant
//   (ESP32P4 Dev Module / Function-EV-Board: SDA=7, SCL=8, the same
//   pins Camerastream's OV5647 SCCB example uses). Other P4 boards
//   differ (e.g. Adafruit Metro ESP32-P4: SDA=33, SCL=32); override
//   PINSTREAM_I2C_SDA_PIN etc. before including Pinstream.h.
// VarSpeedServo is AVR-only; on ESP32-P4 use ESP32Servo or ServoEasing
// (compile-verified range is stated in README/USAGE; hardware is
// unverified).
#define PINSTREAM_BOARD_NO_VARSPEEDSERVO 1

#define PINSTREAM_BOARD_VERSION "1.5.0"
#define PINSTREAM_BOARD_MAJOR_VERSION 1
#define PINSTREAM_BOARD_MINOR_VERSION 5
#define PINSTREAM_BOARD_PATCH_VERSION 0
#define PINSTREAM_BOARD_NAME "ESP32-P4"

#define PINSTREAM_boardesp32p4_VERSION "1.5.0"
#define PINSTREAM_boardesp32p4_MAJOR_VERSION 1
#define PINSTREAM_boardesp32p4_MINOR_VERSION 5
#define PINSTREAM_boardesp32p4_PATCH_VERSION 0
#define PINSTREAM_boardesp32p4_NAME "ESP32-P4"

#define MAX_PIN_NUM 54
#define TOTAL_PIN_NUM 55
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
constexpr pinstream::PinStream<54,tagtype>d54;\
constexpr pinstream::PinStream<16,tagtype>a0;\
constexpr pinstream::PinStream<17,tagtype>a1;\
constexpr pinstream::PinStream<18,tagtype>a2;\
constexpr pinstream::PinStream<19,tagtype>a3;\
constexpr pinstream::PinStream<20,tagtype>a4;\
constexpr pinstream::PinStream<21,tagtype>a5;\
constexpr pinstream::PinStream<22,tagtype>a6;\
constexpr pinstream::PinStream<23,tagtype>a7;\
constexpr pinstream::PinStream<49,tagtype>a8;\
constexpr pinstream::PinStream<50,tagtype>a9;\
constexpr pinstream::PinStream<51,tagtype>a10;\
constexpr pinstream::PinStream<52,tagtype>a11;\
constexpr pinstream::PinStream<53,tagtype>a12;\
constexpr pinstream::PinStream<54,tagtype>a13;\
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
constexpr pinstream::defaultmode<54>d54;\
constexpr pinstream::defaultmode<16>a0;\
constexpr pinstream::defaultmode<17>a1;\
constexpr pinstream::defaultmode<18>a2;\
constexpr pinstream::defaultmode<19>a3;\
constexpr pinstream::defaultmode<20>a4;\
constexpr pinstream::defaultmode<21>a5;\
constexpr pinstream::defaultmode<22>a6;\
constexpr pinstream::defaultmode<23>a7;\
constexpr pinstream::defaultmode<49>a8;\
constexpr pinstream::defaultmode<50>a9;\
constexpr pinstream::defaultmode<51>a10;\
constexpr pinstream::defaultmode<52>a11;\
constexpr pinstream::defaultmode<53>a12;\
constexpr pinstream::defaultmode<54>a13;\

#define PINSTREAM_ESP32P4_STRAPPING_PIN(pin) ((pin)>=34&&(pin)<=38)
#define PINSTREAM_ESP32P4_USB_PIN(pin) ((pin)>=24&&(pin)<=27)
#define PINSTREAM_ESP32P4_CAUTION_PIN(pin) (PINSTREAM_ESP32P4_STRAPPING_PIN(pin)||PINSTREAM_ESP32P4_USB_PIN(pin)||(pin)==0||(pin)==1)

#define is_pwm(pin) ((pin)>=0&&(pin)<=54)
#define is_analog(pin) (((pin)>=16&&(pin)<=23)||((pin)>=49&&(pin)<=54))
#define adc_only(pin) (false)

#define PINSTREAM_PIN_VALID(pin) ((pin)>=0&&(pin)<=54)

// Default bus pins for PINSTREAM_RESERVE_I2C / PINSTREAM_RESERVE_SPI
// (arduino-esp32 esp32p4 variant defaults). Override any of these
// before including Pinstream.h if your board differs.
#ifndef PINSTREAM_I2C_SDA_PIN
#define PINSTREAM_I2C_SDA_PIN 7
#endif
#ifndef PINSTREAM_I2C_SCL_PIN
#define PINSTREAM_I2C_SCL_PIN 8
#endif
#ifndef PINSTREAM_SPI_SCK_PIN
#define PINSTREAM_SPI_SCK_PIN 36
#endif
#ifndef PINSTREAM_SPI_MISO_PIN
#define PINSTREAM_SPI_MISO_PIN 33
#endif
#ifndef PINSTREAM_SPI_MOSI_PIN
#define PINSTREAM_SPI_MOSI_PIN 32
#endif
#ifndef PINSTREAM_SPI_SS_PIN
#define PINSTREAM_SPI_SS_PIN 26
#endif
