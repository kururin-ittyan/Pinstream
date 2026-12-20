#pragma once
#define _SERVO_EASING_H
#include <stdint.h>
#include "Servo.h"

// Mock of ArminJo/ServoEasing (API shape only). The real library
// includes Servo.h and ServoEasing derives from Servo.
class ServoEasing : public Servo {
public:
    static int attach_count;
    static int write_count;
    static int last_angle;
    static int last_speed;
    static int last_easing_type;
    static int ease_count;
    static int start_ease_count;
    static int ease_duration_count;
    static unsigned long last_duration;
    static int stop_count;
    bool moving = false;

    uint8_t attach(int pin) {
        ++attach_count;
        last_pin = static_cast<uint8_t>(pin);
        return 0; // servo index, INVALID_SERVO (255) on failure
    }
    void write(int angle) {
        last_angle = angle;
        ++write_count;
    }
    void setSpeed(uint_fast16_t degrees_per_second) {
        last_speed = static_cast<int>(degrees_per_second);
    }
    void setEasingType(uint_fast8_t easing_type) {
        last_easing_type = static_cast<int>(easing_type);
    }
    void easeTo(int angle) { last_angle = angle; ++ease_count; }
    void easeTo(int angle, uint_fast16_t speed) {
        last_angle = angle;
        last_speed = static_cast<int>(speed);
        ++ease_count;
    }
    void easeToD(int angle, uint32_t millis) {
        last_angle = angle;
        last_duration = millis;
        ++ease_duration_count;
    }
    bool startEaseTo(int angle) {
        last_angle = angle;
        moving = true;
        ++start_ease_count;
        return true;
    }
    bool startEaseTo(int angle, uint_fast16_t speed, bool = true) {
        last_angle = angle;
        last_speed = static_cast<int>(speed);
        moving = true;
        ++start_ease_count;
        return true;
    }
    void stop() { moving = false; ++stop_count; }
    bool isMoving() { return moving; }
};
int ServoEasing::attach_count = 0;
int ServoEasing::write_count = 0;
int ServoEasing::last_angle = -1;
int ServoEasing::last_speed = -1;
int ServoEasing::last_easing_type = -1;
int ServoEasing::ease_count = 0;
int ServoEasing::start_ease_count = 0;
int ServoEasing::ease_duration_count = 0;
unsigned long ServoEasing::last_duration = 0;
int ServoEasing::stop_count = 0;
