#pragma once
#include <cstdint>
#include <cstddef>
#include <cstring>

#define HIGH 0x1
#define LOW  0x0
#define INPUT 0x0
#define OUTPUT 0x1
#define INPUT_PULLUP 0x2

#if defined(__AVR_ATmega328P__) || defined(ARDUINO_NANO_R4) || defined(ARDUINO_AVR_NANO_EVERY) || defined(__AVR_ATmega4809__)
    #define A0 14
    #define A1 15
    #define A2 16
    #define A3 17
    #define A4 18
    #define A5 19
    #define A6 20
    #define A7 21
#elif defined(__AVR_ATmega32U4__)
    #define A0 18
    #define A1 19
    #define A2 20
    #define A3 21
    #define A4 22
    #define A5 23
#elif defined(__AVR_ATmega2560__)
    #define A0 54
    #define A1 55
    #define A2 56
    #define A3 57
    #define A4 58
    #define A5 59
    #define A6 60
    #define A7 61
    #define A8 62
    #define A9 63
    #define A10 64
    #define A11 65
    #define A12 66
    #define A13 67
    #define A14 68
    #define A15 69
#elif defined(ARDUINO_UNOR4_MINIMA) || defined(ARDUINO_UNOR4_WIFI)
    #define A0 14
    #define A1 15
    #define A2 16
    #define A3 17
    #define A4 18
    #define A5 19
#elif defined(ARDUINO_ARCH_RP2040) || defined(RP2040)
    #define A0 26
    #define A1 27
    #define A2 28
    #define A3 29
#endif

struct MockPinState {
    uint8_t mode[80];
    int pinmode_calls[80];
    int digital_val[80];
    int analog_val[80];
    unsigned long pulse_val[80];
};

inline MockPinState& mock_pins() {
    static MockPinState s{};
    return s;
}

inline void pinMode(uint8_t pin, uint8_t mode) {
    if (pin < 80) {
        mock_pins().mode[pin] = mode;
        ++mock_pins().pinmode_calls[pin];
    }
}

inline void digitalWrite(uint8_t pin, uint8_t val) {
    if (pin < 80) mock_pins().digital_val[pin] = val;
}

inline int digitalRead(uint8_t pin) {
    return (pin < 80) ? mock_pins().digital_val[pin] : 0;
}

inline void analogWrite(uint8_t pin, int val) {
    // Real cores set the pin to OUTPUT inside analogWrite().
    if (pin < 80) {
        mock_pins().mode[pin] = OUTPUT;
        mock_pins().analog_val[pin] = val;
    }
}

inline int analogRead(uint8_t pin) {
    return (pin < 80) ? mock_pins().analog_val[pin] : 0;
}

inline unsigned long pulseIn(uint8_t pin, uint8_t state, unsigned long timeout = 1000000UL) {
    (void)state;
    (void)timeout;
    return (pin < 80) ? mock_pins().pulse_val[pin] : 0;
}
