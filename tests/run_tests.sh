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

check_fail_board "XIAO camera pin via any(10)" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
int main(){ doutput::any(10) << HIGH; return 0; }'
check_fail_board "XIAO mic pin via any(42)" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
int main(){ doutput::any(42) << HIGH; return 0; }'
check_fail_board "VarSpeedServo on XIAO ESP32-S3" "-DARDUINO_XIAO_ESP32S3 -DARDUINO_ARCH_ESP32" '#include <Pinstream.h>
#include "VarSpeedServo.h"
int main(){ servo::d9 << 90; return 0; }'

echo "ALL HOST TESTS PASSED!"

