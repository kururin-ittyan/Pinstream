#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
CXX="${CXX:-g++}"
FLAGS=(-std=c++11 -pedantic-errors -Wall -Wextra -Werror)
OUT_BIN="$(mktemp)"
trap 'rm -f "$OUT_BIN"' EXIT

BOARDS=(
  -D__AVR_ATmega328P__
  -D__AVR_ATmega32U4__
  -D__AVR_ATmega2560__
  -DARDUINO_ARCH_ESP32
  -DARDUINO_ARCH_RP2040 -DARDUINO_NANO_R4
)

for board in "${BOARDS[@]}"; do
  "$CXX" "${FLAGS[@]}" "$board" -DUsesmode=0 -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_full_suite.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
  "$CXX" "${FLAGS[@]}" "$board" -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_map_range.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
  "$CXX" "${FLAGS[@]}" "$board" -DUsesmode=0 -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_pinmode_cache.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
done

"$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DUsesmode=1 -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_full_suite.cpp" -o "$OUT_BIN"
"$OUT_BIN"
"$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DUsesmode=1 -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_pinmode_cache.cpp" -o "$OUT_BIN"
"$OUT_BIN"
"$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DUsesmode=0 -DPINSTREAM_NO_PINMODE_CACHE -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_pinmode_cache.cpp" -o "$OUT_BIN"
"$OUT_BIN"

check_fail() {
  local label="$1"
  local code="$2"
  if printf '%s\n' "$code" | "$CXX" -std=c++11 -DARDUINO_ARCH_ESP32 -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" -x c++ - -o "$OUT_BIN" 2>/dev/null; then
    echo "ERROR: $label should have failed compile!" >&2
    exit 1
  else
    echo "OK (rejected): $label"
  fi
}

check_fail "output::d6 << HIGH" '#include "Pinstream.h"
int main(){ output::d6 << HIGH; return 0; }'
check_fail "toggle(doutput::d6)" '#include "Pinstream.h"
int main(){ pinstream::toggle(doutput::d6); return 0; }'
check_fail "pulse_in(input::d6, HIGH)" '#include "Pinstream.h"
int main(){ (void)pinstream::pulse_in(input::d6, HIGH); return 0; }'
check_fail "output::d34 << 128 (ADC-only analog path)" '#include "Pinstream.h"
int main(){ output::d34 << 128; return 0; }'
check_fail "pulse::input::d6 >> HIGH" '#include "Pinstream.h"
int main(){ unsigned long u = pulse::input::d6 >> HIGH; (void)u; return 0; }'

# Multi-servo backends: 4 backends x include order 2 ways,
# simultaneous Servo include, explicit macro selection.
for backend in STD VAR_SPEED EASING EASER; do
  for order in "" "-DORDER_SERVO_FIRST"; do
    "$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DBACKEND_$backend $order -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_servo_backends.cpp" -o "$OUT_BIN"
    "$OUT_BIN"
  done
done
"$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DBACKEND_EASING -DALSO_INCLUDE_SERVO -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_servo_backends.cpp" -o "$OUT_BIN"
"$OUT_BIN"
"$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DBACKEND_EASER -DALSO_INCLUDE_SERVO -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_servo_backends.cpp" -o "$OUT_BIN"
"$OUT_BIN"
"$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DBACKEND_VAR_SPEED -DALSO_INCLUDE_EASING -DPINSTREAM_USE_SERVO_VAR_SPEED -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_servo_backends.cpp" -o "$OUT_BIN"
"$OUT_BIN"
"$CXX" "${FLAGS[@]}" -D__AVR_ATmega328P__ -DBACKEND_EASING -DALSO_INCLUDE_VAR_SPEED -DPINSTREAM_USE_SERVO_EASING -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_servo_backends.cpp" -o "$OUT_BIN"
"$OUT_BIN"

check_fail_servo() {
  local label="$1"
  local code="$2"
  if printf '%s\n' "$code" | "$CXX" -std=c++11 -D__AVR_ATmega328P__ -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" -x c++ - -o "$OUT_BIN" 2>/dev/null; then
    echo "ERROR: $label should have failed compile!" >&2
    exit 1
  else
    echo "OK (rejected): $label"
  fi
}

check_fail_servo "servo:: without servo library" '#include <Pinstream.h>
int main(){ servo::d9 << 90; return 0; }'
check_fail_servo "VarSpeedServo + ServoEasing without macro" '#include <Pinstream.h>
#include "VarSpeedServo.h"
#include "ServoEasing.h"
int main(){ servo::d9 << 90; return 0; }'
check_fail_servo "servo::d9.update() on Servo backend" '#include <Pinstream.h>
#include "Servo.h"
int main(){ servo::d9.update(); return 0; }'
check_fail_servo "servo_write_speed on Servo backend" '#include <Pinstream.h>
#include "Servo.h"
int main(){ pinstream::servo_write_speed(servo::d9, 90, 10); return 0; }'

# New boards (Nano Every / Pico 2 / M5Stack / Core2 / UNO R4): board
# macro sets as the real cores define
# them (M5 also defines ESP32, Pico 2 also defines the RP2040 arch macro,
# so board-selection precedence is exercised too).
NEW_BOARDS=(
  "-DARDUINO_AVR_NANO_EVERY -D__AVR_ATmega4809__"
  "-DARDUINO_RASPBERRY_PI_PICO_2 -DARDUINO_ARCH_RP2040"
  "-DARDUINO_RASPBERRY_PI_PICO_2W -DARDUINO_ARCH_RP2040"
  "-DARDUINO_M5STACK_CORE -DARDUINO_ARCH_ESP32 -DESP32"
  "-DARDUINO_M5Stack_Core_ESP32 -DARDUINO_ARCH_ESP32 -DESP32"
  "-DARDUINO_M5STACK_Core2 -DARDUINO_ARCH_ESP32 -DESP32"
  "-DARDUINO_UNOR4_MINIMA"
  "-DARDUINO_UNOR4_WIFI"
  "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32 -DESP32"
  "-DCONFIG_IDF_TARGET_ESP32P4 -DARDUINO_ARCH_ESP32 -DESP32"
)
for board in "${NEW_BOARDS[@]}"; do
  # shellcheck disable=SC2086
  "$CXX" "${FLAGS[@]}" $board -DUsesmode=0 -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_boards.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
  # shellcheck disable=SC2086
  "$CXX" "${FLAGS[@]}" $board -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_map_range.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
done

# M5 internal pins allowed explicitly: usable, but no pinMode() on them.
for board in "-DARDUINO_M5STACK_CORE -DARDUINO_ARCH_ESP32 -DESP32" "-DARDUINO_M5Stack_Core_ESP32 -DARDUINO_ARCH_ESP32 -DESP32" "-DARDUINO_M5STACK_Core2 -DARDUINO_ARCH_ESP32 -DESP32"; do
  # shellcheck disable=SC2086
  "$CXX" "${FLAGS[@]}" $board -DPINSTREAM_ALLOW_M5_INTERNAL -DUsesmode=0 -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_boards.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
  # shellcheck disable=SC2086
  "$CXX" "${FLAGS[@]}" $board -DPINSTREAM_ALLOW_M5_INTERNAL -DUsesmode=0 -DPINSTREAM_NO_PINMODE_CACHE -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" "$SCRIPT_DIR/test_boards.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
done

check_fail_board() {
  local label="$1"
  local defines="$2"
  local code="$3"
  # shellcheck disable=SC2086
  if printf '%s\n' "$code" | "$CXX" -std=c++11 $defines -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" -x c++ - -o "$OUT_BIN" 2>/dev/null; then
    echo "ERROR: $label should have failed compile!" >&2
    exit 1
  else
    echo "OK (rejected): $label"
  fi
}

check_fail_board "M5Stack internal pin d21 by default" "-DARDUINO_M5Stack_Core_ESP32 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
int main(){ doutput::d21 << HIGH; return 0; }'
check_fail_board "M5Stack Core internal pin d21 by default" "-DARDUINO_M5STACK_CORE -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
int main(){ doutput::d21 << HIGH; return 0; }'
check_fail_board "M5Stack Core2 internal pin d21 by default" "-DARDUINO_M5STACK_Core2 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
int main(){ doutput::d21 << HIGH; return 0; }'
check_fail_board "Pico 2 W wireless pin d23 by default" "-DARDUINO_RASPBERRY_PI_PICO_2W -DARDUINO_ARCH_RP2040" '#include <Pinstream.h>
int main(){ doutput::d23 << HIGH; return 0; }'
check_fail_board "VarSpeedServo on M5Stack" "-DARDUINO_M5Stack_Core_ESP32 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d13 << 90; return 0; }'
check_fail_board "VarSpeedServo on UNO R4" "-DARDUINO_UNOR4_MINIMA" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d9 << 90; return 0; }'
check_fail_board "servo_write_speed (VarSpeedServo) on M5Stack Core2" "-DARDUINO_M5STACK_Core2 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ pinstream::servo_write_speed(servo::d13, 90, 10); return 0; }'

check_fail_board "VarSpeedServo on ESP32" "-DARDUINO_ARCH_ESP32 -DESP32" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d13 << 90; return 0; }'
check_fail_board "VarSpeedServo on Pico 2" "-DARDUINO_RASPBERRY_PI_PICO_2 -DARDUINO_ARCH_RP2040" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d9 << 90; return 0; }'
check_fail_board "VarSpeedServo on Nano R4" "-DARDUINO_NANO_R4" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d9 << 90; return 0; }'
check_fail_board "VarSpeedServo on Nano Every (megaAVR unverified)" "-DARDUINO_AVR_NANO_EVERY -D__AVR_ATmega4809__" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d9 << 90; return 0; }'

# XIAO camera/mic pins via any(pin) are runtime pins since 1.3.0: they
# compile, then fail at runtime without touching hardware (asserted in
# test_reserve_any.cpp / test_boards.cpp). Compile-time access to a
# protected pin is still rejected:
check_fail_board "XIAO camera pin via compile-time PinStream<10>" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
int main(){ pinstream::PinStream<10, pinstream::detail::doutputtag> p; p << HIGH; return 0; }'
check_fail_board "VarSpeedServo on XIAO ESP32-S3" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d9 << 90; return 0; }'

# Pin reservation + runtime any(pin) (1.3.0): reserved and unreserved
# flavours on Nano / ESP32 / XIAO / ESP32-P4.
for board in "-D__AVR_ATmega328P__" "-DARDUINO_ARCH_ESP32 -DESP32" \
             "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32 -DESP32" \
             "-DCONFIG_IDF_TARGET_ESP32P4 -DARDUINO_ARCH_ESP32 -DESP32"; do
  # shellcheck disable=SC2086
  "$CXX" "${FLAGS[@]}" $board -DPINSTREAM_RESERVE_I2C -DPINSTREAM_RESERVE_SPI \
    -DPINSTREAM_RESERVE_CS_PIN=2 -DUsesmode=0 \
    -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" \
    "$SCRIPT_DIR/test_reserve_any.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
  # shellcheck disable=SC2086
  "$CXX" "${FLAGS[@]}" $board -DUsesmode=0 \
    -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" \
    "$SCRIPT_DIR/test_reserve_any.cpp" -o "$OUT_BIN"
  "$OUT_BIN"
done

# Reserved compile-time pins must be rejected; P4 strapping/USB pins are
# valid by default but rejectable via a custom predicate; VarSpeedServo
# is rejected on P4 like the other ESP32 boards.
check_fail_board "reserved I2C SDA d21 on ESP32" "-DARDUINO_ARCH_ESP32 -DESP32 -DPINSTREAM_RESERVE_I2C" '#include <Pinstream.h>
int main(){ doutput::d21 << HIGH; return 0; }'
check_fail_board "reserved I2C SDA d4 (GPIO5) on XIAO" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32 -DPINSTREAM_RESERVE_I2C" '#include <Pinstream.h>
int main(){ doutput::d4 << HIGH; return 0; }'
check_fail_board "reserved I2C SDA d7 on ESP32-P4" "-DCONFIG_IDF_TARGET_ESP32P4 -DARDUINO_ARCH_ESP32 -DPINSTREAM_RESERVE_I2C" '#include <Pinstream.h>
int main(){ doutput::d7 << HIGH; return 0; }'
check_fail_board "reserved SPI SCK d13 on Nano" "-D__AVR_ATmega328P__ -DPINSTREAM_RESERVE_SPI" '#include <Pinstream.h>
int main(){ doutput::d13 << HIGH; return 0; }'
check_fail_board "reserved CS pin d10 on Nano" "-D__AVR_ATmega328P__ -DPINSTREAM_RESERVE_CS_PIN=10" '#include <Pinstream.h>
int main(){ doutput::d10 << HIGH; return 0; }'
check_fail_board "custom reserved predicate on ESP32-P4 strapping d35" "-DCONFIG_IDF_TARGET_ESP32P4 -DARDUINO_ARCH_ESP32 -DPINSTREAM_RESERVED_PIN(pin)=((pin)>=34&&(pin)<=38)" '#include <Pinstream.h>
int main(){ doutput::d35 << HIGH; return 0; }'
check_fail_board "VarSpeedServo on ESP32-P4" "-DCONFIG_IDF_TARGET_ESP32P4 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d13 << 90; return 0; }'
check_fail_board "reserved I2C SCL d5 (GPIO6) on XIAO" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32 -DPINSTREAM_RESERVE_I2C" '#include <Pinstream.h>
int main(){ doutput::d5 << HIGH; return 0; }'

# StreamBusReserve example pin choices must compile per board family
# (generic ESP32 / M5Stack / Core2 have no a0 names and GPIO9 is
# flash-excluded; XIAO silk D8-D10 are the SPI bus).
check_example_pins() {
  local label="$1"
  local defines="$2"
  local code="$3"
  # shellcheck disable=SC2086
  printf '%s\n' "$code" | "$CXX" -std=c++11 $defines \
    -DPINSTREAM_RESERVE_I2C -DPINSTREAM_RESERVE_SPI \
    -I"$SCRIPT_DIR/mocks" -I"$REPO_ROOT/src" -x c++ - -o "$OUT_BIN"
  echo "OK (compiles): $label"
}
check_example_pins "StreamBusReserve pins on ESP32" "-DARDUINO_ARCH_ESP32 -DESP32" '#include <Pinstream.h>
int main(){ int level=0; (input::d26 >> pinstream::map_range(0,1023,0,255)) >> level; pwm::d13 << level; doutput::any((uint8_t)14) << HIGH; return 0; }'
check_example_pins "StreamBusReserve pins on M5Stack" "-DARDUINO_M5STACK_CORE -DARDUINO_ARCH_ESP32 -DESP32" '#include <Pinstream.h>
int main(){ int level=0; (input::d26 >> pinstream::map_range(0,1023,0,255)) >> level; pwm::d13 << level; doutput::any((uint8_t)14) << HIGH; return 0; }'
check_example_pins "StreamBusReserve pins on M5Stack Core2" "-DARDUINO_M5STACK_Core2 -DARDUINO_ARCH_ESP32 -DESP32" '#include <Pinstream.h>
int main(){ int level=0; (input::d26 >> pinstream::map_range(0,1023,0,255)) >> level; pwm::d13 << level; doutput::any((uint8_t)14) << HIGH; return 0; }'
check_example_pins "StreamBusReserve pins on XIAO ESP32-S3" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32 -DESP32" '#include <Pinstream.h>
int main(){ int level=0; (input::a0 >> pinstream::map_range(0,1023,0,255)) >> level; pwm::d0 << level; doutput::any((uint8_t)2) << HIGH; return 0; }'
check_example_pins "StreamBusReserve pins on Nano" "-D__AVR_ATmega328P__" '#include <Pinstream.h>
int main(){ int level=0; (input::a0 >> pinstream::map_range(0,1023,0,255)) >> level; pwm::d9 << level; doutput::any((uint8_t)2) << HIGH; return 0; }'

echo "ALL HOST TESTS PASSED!"

