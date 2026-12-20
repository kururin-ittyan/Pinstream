// pinMode cache tests (1.0.700).
// Compiled three ways by run_tests.sh:
//   default                          -> cache enabled
//   -DUsesmode=1                     -> pinMode never called
//   -DPINSTREAM_NO_PINMODE_CACHE     -> pinMode on every operation
#include "Pinstream.h"
#include "Servo.h"
#include <cassert>
#include <iostream>

#if Usesmode == 0
static int calls(uint8_t pin) { return mock_pins().pinmode_calls[pin]; }
#endif

#if Usesmode == 1 || !defined(PINSTREAM_NO_PINMODE_CACHE)
static int total_calls() {
    int n = 0;
    for (int i = 0; i < 80; ++i) n += mock_pins().pinmode_calls[i];
    return n;
}
#endif

static void reset() {
    mock_pins() = MockPinState{};
    pinstream::forget_pinmode();
}

int main() {
#if Usesmode == 1
    // Usesmode=1: pinMode is never issued, cache is not updated.
    reset();
    doutput::d4 << HIGH;
    doutput::d4 << LOW;
    int v = 0;
    dinput::d4 >> v;
    pwm::d3 << 128;
    pinstream::toggle(doutput::d4);
    assert(total_calls() == 0);
    std::cout << "PINMODE CACHE PASSED (Usesmode=1): " << PINSTREAM_BOARD_NAME << "\n";
    return 0;
#elif defined(PINSTREAM_NO_PINMODE_CACHE)
    // Cache disabled: legacy behavior, pinMode on every operation.
    reset();
    doutput::d4 << HIGH;
    doutput::d4 << LOW;
    doutput::d4 << HIGH;
    assert(calls(4) == 3);
    pwm::d3 << 128;
    pwm::d3 << 64;
    assert(calls(3) == 2); // pinMode before analogWrite, as before
    std::cout << "PINMODE CACHE PASSED (NO_CACHE): " << PINSTREAM_BOARD_NAME << "\n";
    return 0;
#else
    // 1. Same mode repeated: pinMode only on the first operation.
    reset();
    doutput::d4 << HIGH;
    doutput::d4 << LOW;
    doutput::d4 << HIGH;
    assert(calls(4) == 1);
    assert(mock_pins().mode[4] == OUTPUT);
    assert(mock_pins().digital_val[4] == HIGH);

    // 2. Mode switching still re-issues pinMode every change.
    int v = 0;
    mock_pins().digital_val[4] = HIGH;
    dinput::d4 >> v;
    assert(v == HIGH);
    assert(calls(4) == 2);
    assert(mock_pins().mode[4] == INPUT);
    dinput::d4 >> v;
    assert(calls(4) == 2); // same mode: skipped
    pullup::d4 >> v;
    assert(calls(4) == 3);
    assert(mock_pins().mode[4] == INPUT_PULLUP);
    doutput::d4 << LOW;
    assert(calls(4) == 4);
    assert(mock_pins().mode[4] == OUTPUT);

    // 3. analog/digital input share the input state.
    reset();
    mock_pins().analog_val[2] = 512;
    mock_pins().digital_val[2] = HIGH;
    input::d2 >> v;   // analog or digital depending on board
    dinput::d2 >> v;
    assert(calls(2) == 1);

    // 4. PWM: no pinMode before analogWrite; digital write after PWM
    //    re-issues pinMode(OUTPUT) to detach PWM/LEDC.
    reset();
    pwm::d3 << 128;
    pwm::d3 << 64;
    assert(calls(3) == 0);
    assert(mock_pins().analog_val[3] == 64);
    doutput::d3 << HIGH;
    assert(calls(3) == 1);
    assert(mock_pins().mode[3] == OUTPUT);
    pwm::d3 << 32;    // back to PWM: still no pinMode
    assert(calls(3) == 1);
    doutput::d3 << LOW;
    assert(calls(3) == 2);

    // 5. forget_pinmode(): next operation re-issues pinMode.
    reset();
    doutput::d4 << HIGH;
    assert(calls(4) == 1);
    pinMode(4, INPUT); // changed outside Pinstream
    assert(calls(4) == 2);
    pinstream::forget_pinmode(4);
    doutput::d4 << HIGH;
    assert(calls(4) == 3);
    assert(mock_pins().mode[4] == OUTPUT);
    pinstream::forget_pinmode(); // all pins
    doutput::d4 << LOW;
    assert(calls(4) == 4);

    // 6. toggle and pulse go through the cache.
    reset();
    pinstream::toggle(doutput::d4);
    pinstream::toggle(doutput::d4);
    assert(calls(4) == 1);
    mock_pins().pulse_val[2] = 123UL;
    unsigned long p = pulse::pullup::d2 >> HIGH;
    assert(p == 123UL);
    assert(calls(2) == 1);
    assert(mock_pins().mode[2] == INPUT_PULLUP);
    p = pinstream::pulse_in(dinput::d2, HIGH);
    assert(calls(2) == 2); // pullup -> input
    assert(mock_pins().mode[2] == INPUT);

    // 7. any: first sweep issues pinMode per pin, second sweep none.
    reset();
    doutput::any << HIGH;
    const int first = total_calls();
    assert(first > 0);
    doutput::any << LOW;
    assert(total_calls() == first);

    // 8. Servo attach forgets the cached mode of that pin.
    reset();
    doutput::d5 << HIGH;
    assert(calls(5) == 1);
    servo::d5 << 90;   // attach: cache forgotten
    doutput::d5 << LOW;
    assert(calls(5) == 2);

    // 9. Mode switching across all pins (exercises 3-bit packing
    //    across byte boundaries).
    reset();
    static int arr_dummy[TOTAL_PIN_NUM];
    doutput::any << HIGH;
    const int out_calls = total_calls();
    dinput::any >> arr_dummy;
    assert(total_calls() > out_calls);
    const int in_calls = total_calls();
    dinput::any >> arr_dummy;
    assert(total_calls() == in_calls);
    doutput::any << LOW;
    assert(total_calls() > in_calls);

    std::cout << "PINMODE CACHE PASSED: " << PINSTREAM_BOARD_NAME << "\n";
    return 0;
#endif
}
