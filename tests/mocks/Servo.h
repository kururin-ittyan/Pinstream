#pragma once
#define Servo_h
#include <stdint.h>

class Servo {
public:
    uint8_t last_pin = 0xFF;
    int last_angle = -1;
    bool fail_attach = false;

    static int attach_count;
    static int write_count;
    static int last_written;

    uint8_t attach(uint8_t pin) {
        if (fail_attach) return 0xFF;
        last_pin = pin;
        ++attach_count;
        return 1;
    }
    void write(int angle) {
        last_angle = angle;
        last_written = angle;
        ++write_count;
    }
};
int Servo::attach_count = 0;
int Servo::write_count = 0;
int Servo::last_written = -1;
