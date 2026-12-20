#pragma once
#define VarSpeedServo_h
#include <stdint.h>

// Mock of netlabtoolkit/VarSpeedServo (API shape only).
class VarSpeedServo {
public:
    static int attach_count;
    static int write_count;
    static int last_angle;
    static int last_speed;
    static bool last_wait;
    static int stop_count;
    bool moving = false;

    uint8_t attach(int pin) {
        (void)pin;
        ++attach_count;
        return 1; // channel number, 0 on failure
    }
    void write(int value) { write(value, 0, false); }
    void write(int value, uint8_t speed) { write(value, speed, false); }
    void write(int value, uint8_t speed, bool wait) {
        last_angle = value;
        last_speed = speed;
        last_wait = wait;
        moving = !wait;
        ++write_count;
    }
    void slowmove(int value, uint8_t speed) { write(value, speed, false); }
    void stop() { moving = false; ++stop_count; }
    bool isMoving() { return moving; }
};
int VarSpeedServo::attach_count = 0;
int VarSpeedServo::write_count = 0;
int VarSpeedServo::last_angle = -1;
int VarSpeedServo::last_speed = -1;
bool VarSpeedServo::last_wait = false;
int VarSpeedServo::stop_count = 0;
