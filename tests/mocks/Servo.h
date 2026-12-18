#pragma once
#define Servo_h
#include <cstdint>

class Servo {
public:
    uint8_t last_pin = 0xFF;
    int last_angle = -1;
    bool fail_attach = false;

    uint8_t attach(uint8_t pin) {
        if (fail_attach) return 0xFF;
        last_pin = pin;
        return 1;
    }
    void write(int angle) {
        last_angle = angle;
    }
};
