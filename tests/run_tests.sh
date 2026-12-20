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

echo "ALL HOST TESTS PASSED!"
