#pragma once
#define ServoEaser_h
#include "Servo.h"

// Mock of todbot/ServoEaser (API shape only).
// Real API: void begin(Servo& s, int frameTime);
//           void easeTo(int pos, int durMillis);
//           void update(); bool hasArrived(); bool isRunning();
class ServoEaser {
public:
    static int begin_count;
    static int last_frame_time;
    static int ease_count;
    static int last_angle;
    static int last_duration;
    static int update_count;
    Servo* servo = nullptr;

    void begin(Servo& s, int frame_time) {
        servo = &s;
        last_frame_time = frame_time;
        ++begin_count;
    }
    void easeTo(int pos, int dur_millis) {
        last_angle = pos;
        last_duration = dur_millis;
        ++ease_count;
    }
    void update() { ++update_count; }
    bool hasArrived() { return true; }
    bool isRunning() { return false; }
};
int ServoEaser::begin_count = 0;
int ServoEaser::last_frame_time = -1;
int ServoEaser::ease_count = 0;
int ServoEaser::last_angle = -1;
int ServoEaser::last_duration = -1;
int ServoEaser::update_count = 0;
