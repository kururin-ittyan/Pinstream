// Host tests for the newer board definitions:
// Nano Every / Pico 2 / Pico 2 W / M5Stack / M5Stack Core2 / UNO R4.
// Compiled once per board macro set from run_tests.sh; the M5 boards are
// also compiled with PINSTREAM_ALLOW_M5_INTERNAL.
#include "Pinstream.h"
#include <cassert>
#include <cstring>
#include <iostream>

int main() {
#if defined(ARDUINO_AVR_NANO_EVERY)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "Arduino Nano Every") == 0);
    assert(TOTAL_PIN_NUM == 22);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#elif defined(ARDUINO_RASPBERRY_PI_PICO_2W)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "Raspberry Pi Pico 2 W") == 0);
    assert(TOTAL_PIN_NUM == 30);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#elif defined(ARDUINO_RASPBERRY_PI_PICO_2)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "Raspberry Pi Pico 2") == 0);
    assert(TOTAL_PIN_NUM == 30);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#elif defined(ARDUINO_M5STACK_Core2) || defined(ARDUINO_M5STACK_CORE2)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "M5Stack Core2") == 0);
    assert(TOTAL_PIN_NUM == 40);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#elif defined(ARDUINO_M5STACK_CORE) || defined(ARDUINO_M5Stack_Core_ESP32) || defined(ARDUINO_M5STACK_FIRE)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "M5Stack") == 0);
    assert(TOTAL_PIN_NUM == 40);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#elif defined(ARDUINO_XIAO_ESP32S3)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "XIAO ESP32-S3") == 0);
    assert(TOTAL_PIN_NUM == 49);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#elif defined(ARDUINO_UNOR4_WIFI)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "Arduino UNO R4 WiFi") == 0);
    assert(TOTAL_PIN_NUM == 20);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#elif defined(ARDUINO_UNOR4_MINIMA)
    assert(std::strcmp(PINSTREAM_BOARD_NAME, "Arduino UNO R4 Minima") == 0);
    assert(TOTAL_PIN_NUM == 20);
    assert(PINSTREAM_BOARD_NO_VARSPEEDSERVO == 1);
#else
    assert(false && "test_boards.cpp compiled without a new-board macro");
#endif

#if defined(ARDUINO_XIAO_ESP32S3)
    // Silk naming: d0 = GPIO1, d5 = GPIO6, d6 = GPIO43, d8 = GPIO7.
    doutput::d0 << HIGH;
    assert(mock_pins().digital_val[1] == HIGH);
    doutput::d5 << HIGH;
    assert(mock_pins().digital_val[6] == HIGH);
    doutput::d6 << HIGH;
    assert(mock_pins().digital_val[43] == HIGH);
    doutput::d8 << HIGH;
    assert(mock_pins().digital_val[7] == HIGH);
    doutput::d10 << HIGH;
    assert(mock_pins().digital_val[9] == HIGH);
    mock_pins().analog_val[1] = 512;
    int av = 0;
    input::a0 >> av;
    assert(av == 512);
    pwm::d9 << 128;
    assert(mock_pins().analog_val[8] == 128);
    std::cout << "board test passed: " << PINSTREAM_BOARD_NAME << std::endl;
    return 0;
#else
    // Digital output/input on pins valid on every new board.
    doutput::d13 << HIGH;
    assert(mock_pins().digital_val[13] == HIGH);
    assert(mock_pins().pinmode_calls[13] >= 1);
    mock_pins().digital_val[14] = HIGH;
    mock_pins().analog_val[14] = 512;
    int v = 0;
#if defined(ARDUINO_AVR_NANO_EVERY) || defined(ARDUINO_UNOR4_MINIMA) || \
    defined(ARDUINO_UNOR4_WIFI)
    input::a0 >> v; // A0 == pin 14 on these boards
#else
    input::d14 >> v;
#endif
    assert(v == HIGH || v == 512);

    // PWM output (pin choice differs: GPIO 6-11 are flash pins on M5).
#if defined(ARDUINO_M5STACK_CORE) || defined(ARDUINO_M5Stack_Core_ESP32) || \
    defined(ARDUINO_M5STACK_FIRE) || \
    defined(ARDUINO_M5STACK_Core2) || defined(ARDUINO_M5STACK_CORE2) || \
    defined(ARDUINO_RASPBERRY_PI_PICO_2) || defined(ARDUINO_RASPBERRY_PI_PICO_2W)
    pwm::d13 << 128;
    assert(mock_pins().analog_val[13] == 128);
#else
    pwm::d9 << 128;
    assert(mock_pins().analog_val[9] == 128);
#endif

#if defined(PINSTREAM_ALLOW_M5_INTERNAL)
    // Allowed M5 internal pin (21 = internal I2C SDA on both M5 boards):
    // usable, but Pinstream must never call pinMode() on it, so the
    // M5.begin() initialization is not disturbed. Mode switching too.
    const int before = mock_pins().pinmode_calls[21];
    doutput::d21 << HIGH;
    assert(mock_pins().digital_val[21] == HIGH);
    int iv = 0;
    dinput::d21 >> iv;
    doutput::d21 << LOW;
    assert(mock_pins().pinmode_calls[21] == before);
#endif

    std::cout << "board test passed: " << PINSTREAM_BOARD_NAME << std::endl;
    return 0;
#endif
}
