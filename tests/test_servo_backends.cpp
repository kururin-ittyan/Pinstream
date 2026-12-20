// Multi-servo backend tests.
// Select the backend under test with one of:
//   -DBACKEND_STD / -DBACKEND_VAR_SPEED / -DBACKEND_EASING / -DBACKEND_EASER
// Include order with -DORDER_SERVO_FIRST (default: Pinstream first).
// Extra headers for simultaneous-include cases:
//   -DALSO_INCLUDE_SERVO -DALSO_INCLUDE_VAR_SPEED
//   -DALSO_INCLUDE_EASING -DALSO_INCLUDE_EASER
#include <cassert>
#include <cstdio>

#if defined(ORDER_SERVO_FIRST)
#  if defined(BACKEND_STD) || defined(ALSO_INCLUDE_SERVO)
#    include "Servo.h"
#  endif
#  if defined(BACKEND_VAR_SPEED) || defined(ALSO_INCLUDE_VAR_SPEED)
#    include "VarSpeedServo.h"
#  endif
#  if defined(BACKEND_EASING) || defined(ALSO_INCLUDE_EASING)
#    include "ServoEasing.h"
#  endif
#  if defined(BACKEND_EASER) || defined(ALSO_INCLUDE_EASER)
#    include "ServoEaser.h"
#  endif
#  include "Pinstream.h"
#else
#  include "Pinstream.h"
#  if defined(BACKEND_STD) || defined(ALSO_INCLUDE_SERVO)
#    include "Servo.h"
#  endif
#  if defined(BACKEND_VAR_SPEED) || defined(ALSO_INCLUDE_VAR_SPEED)
#    include "VarSpeedServo.h"
#  endif
#  if defined(BACKEND_EASING) || defined(ALSO_INCLUDE_EASING)
#    include "ServoEasing.h"
#  endif
#  if defined(BACKEND_EASER) || defined(ALSO_INCLUDE_EASER)
#    include "ServoEaser.h"
#  endif
#endif

int main() {
    servo::d9 << 90;
    servo::d9 << 45;

#if defined(BACKEND_STD)
    assert(Servo::attach_count == 1);
    assert(Servo::write_count == 2);
    assert(Servo::last_written == 45);
#elif defined(BACKEND_VAR_SPEED)
    assert(VarSpeedServo::attach_count == 1);
    assert(VarSpeedServo::write_count == 2);
    assert(VarSpeedServo::last_angle == 45);
    pinstream::servo_write_speed(servo::d9, 120, 30, true);
    assert(VarSpeedServo::last_angle == 120);
    assert(VarSpeedServo::last_speed == 30);
    assert(VarSpeedServo::last_wait == true);
    assert(!pinstream::servo_is_moving(servo::d9));
    pinstream::servo_write_speed(servo::d9, 10, 5);
    assert(pinstream::servo_is_moving(servo::d9));
    pinstream::servo_stop(servo::d9);
    assert(VarSpeedServo::stop_count == 1);
    assert(!pinstream::servo_is_moving(servo::d9));
#elif defined(BACKEND_EASING)
    assert(ServoEasing::attach_count == 1);
    assert(ServoEasing::write_count == 2);
    assert(ServoEasing::last_angle == 45);
    pinstream::servo_set_speed(servo::d9, 60);
    assert(ServoEasing::last_speed == 60);
    pinstream::servo_set_easing_type(servo::d9, 3);
    assert(ServoEasing::last_easing_type == 3);
    pinstream::servo_ease_to(servo::d9, 120);
    assert(ServoEasing::ease_count == 1);
    assert(ServoEasing::last_angle == 120);
    pinstream::servo_ease_to(servo::d9, 30, 90);
    assert(ServoEasing::last_speed == 90);
    pinstream::servo_start_ease_to(servo::d9, 150, 45);
    assert(ServoEasing::start_ease_count == 1);
    assert(pinstream::servo_is_moving(servo::d9));
    pinstream::servo_ease_to_duration(servo::d9, 10, 2000);
    assert(ServoEasing::ease_duration_count == 1);
    assert(ServoEasing::last_duration == 2000);
    pinstream::servo_stop(servo::d9);
    assert(ServoEasing::stop_count == 1);
#elif defined(BACKEND_EASER)
    // Basic write goes to the underlying Servo; attach+begin once.
    assert(Servo::attach_count == 1);
    assert(ServoEaser::begin_count == 1);
    assert(Servo::write_count == 2);
    assert(Servo::last_written == 45);
    pinstream::servo_ease_to_duration(servo::d9, 120, 1500);
    assert(ServoEaser::ease_count == 1);
    assert(ServoEaser::last_angle == 120);
    assert(ServoEaser::last_duration == 1500);
    servo::d9.update();
    servo::d9.update();
    assert(ServoEaser::update_count == 2);
#else
#  error "select a BACKEND_* macro"
#endif

    std::printf("servo backend test passed\n");
    return 0;
}
