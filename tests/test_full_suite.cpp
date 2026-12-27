#define PINSTREAM_SHORT_NAMES
#include "Pinstream.h"
#include "Servo.h"
#include <cassert>
#include <iostream>
#include <limits>
#include <string>

struct TestLoggerUint8 {
    std::string buf;
    int flushes = 0;
    size_t write(const uint8_t* data, size_t len) {
        buf.append(reinterpret_cast<const char*>(data), len);
        return len;
    }
    void flush() { ++flushes; }
};

struct TestLoggerChar {
    std::string buf;
    void write(const char* data, size_t len) {
        buf.append(data, len);
    }
};

struct TestIcs36 {
    int pos[32] = {};
    uint8_t spd[32] = {}, cur[32] = {}, strc[32] = {};
    bool freed[32] = {};
    bool fail_next = false;
    int setPos(uint8_t id, int p) {
        if (fail_next) { fail_next = false; return -1; }
        pos[id] = p; freed[id] = false; return p;
    }
    int getPos(uint8_t id) {
        if (fail_next) { fail_next = false; return -1; }
        return pos[id];
    }
    int setFree(uint8_t id) { freed[id] = true; return pos[id]; }
    int setSpd(uint8_t id, uint8_t v) { spd[id] = v; return v; }
    int setCur(uint8_t id, uint8_t v) { cur[id] = v; return v; }
    int setStrc(uint8_t id, uint8_t v) { strc[id] = v; return v; }
};

struct TestIcs35 {
    int pos[32] = {};
    bool freed[32] = {};
    int setPos(uint8_t id, int p) { pos[id] = p; return p; }
    int setFree(uint8_t id) { freed[id] = true; return pos[id]; }
};

int main() {
    // Version check
    assert(PINSTREAM_MAJOR_VERSION == 1);
    assert(PINSTREAM_MINOR_VERSION == 3);
    assert(PINSTREAM_PATCH_VERSION == 1);

    // 1. tie() group I/O and array bounds
    doutput::t<4, 5>() << HIGH;
    assert(mock_pins().digital_val[4] == HIGH && mock_pins().digital_val[5] == HIGH);
    int tie_out[2] = {LOW, HIGH};
    tie(doutput::d4, doutput::d5) << tie_out;
    assert(mock_pins().digital_val[4] == LOW && mock_pins().digital_val[5] == HIGH);
    int tie_in[2] = {0, 0};
    mock_pins().digital_val[2] = HIGH;
    mock_pins().digital_val[3] = LOW;
    tie(dinput::d2, dinput::d3) >> tie_in;
    assert(tie_in[0] == HIGH && tie_in[1] == LOW);

    // 2. pulse:: delayed execution, timeout, pullup mode
    mock_pins().mode[2] = OUTPUT;
    pinstream::forget_pinmode(2); // mode was changed outside Pinstream
    mock_pins().pulse_val[2] = 555UL;
    unsigned long p_pull = pulse::pullup::d2 >> HIGH >> 25000UL;
    assert(p_pull == 555UL);
#if Usesmode == 0
    assert(mock_pins().mode[2] == INPUT_PULLUP);
#endif
    mock_pins().mode[3] = OUTPUT;
    pinstream::forget_pinmode(3); // mode was changed outside Pinstream
    mock_pins().pulse_val[3] = 0UL; // timeout returns 0
    unsigned long p_to = pulse::input::d3 >> LOW >> 1000UL;
    assert(p_to == 0UL);
#if Usesmode == 0
    assert(mock_pins().mode[3] == INPUT);
#endif

    // 3. toggle() output cache behavior (even if digitalRead disagrees)
    doutput::d4 << LOW;
    mock_pins().digital_val[4] = HIGH; // simulate external/ESP32 read mismatch
    doutput::d4 >> toggle;
    assert(mock_pins().digital_val[4] == HIGH); // cache flipped LOW -> HIGH
    doutput::d4 << toggle;
    assert(mock_pins().digital_val[4] == LOW);  // cache flipped HIGH -> LOW

    // 4. erasedlogger & non-pointer logstream with multiple logger signatures
    assert(!static_cast<bool>(clog));
    assert(!clog);
    TestLoggerUint8 lu8;
    TestLoggerChar lchar;
    set::clog << lu8;
    assert(static_cast<bool>(clog));
    clog << "v=" << 12 << " b=" << true << endl;
    assert(lu8.buf == "v=12 b=true\n");
    assert(lu8.flushes == 1);
    set::cerr << &lchar;
    cerr << "err:" << -5 << flush;
    assert(lchar.buf == "err:-5");
    set::cerr << static_cast<TestLoggerChar*>(nullptr);
    assert(!cerr);

    // 5. Servo (included AFTER Pinstream.h -> include-order independent)
    servo::d12 << 90;

    // 6. ICS 3.6 & 3.5 (pointer and non-pointer)
    // operator! must agree with operator bool, including the
    // unbound-bus case (state good but no bus bound yet).
    assert(!static_cast<bool>(kondo::id0));
    assert(!kondo::id0);
    TestIcs36 k36;
    kondo::bind(k36);
    assert(kondo::isbound());
    kondo::id0 << kondo::deg << 0.0;
    assert(k36.pos[0] == 7500);
    kondo::id0 << kondo::speed << 64 << kondo::cur << 30 << kondo::stretch << 40;
    assert(k36.spd[0] == 64 && k36.cur[0] == 30 && k36.strc[0] == 40);
    int rpos = 0;
    kondo::id0 >> rpos;
    assert(rpos == 7500);
    k36.fail_next = true;
    kondo::id0 << 8000;
    assert(!kondo::id0);
    pinstream::clear(kondo::id0);
    assert(static_cast<bool>(kondo::id0));
    assert(!(!kondo::id0));

    auto direct36 = make::kondo >> k36;
    direct36[1] << 9000;
    assert(k36.pos[1] == 9000);

    TestIcs35 k35;
    kondo::bind(k35);
    int kept = 777;
    kondo::id0 >> kept;
    assert(k35.freed[0] == false);
    assert(kept == 777);
    assert(!kondo::id0);
    pinstream::clear(kondo::id0);

    // 7. pin >> pin direct transfer & state propagation
    mock_pins().digital_val[2] = HIGH;
    mock_pins().digital_val[4] = LOW;
    dinput::d2 >> doutput::d4;
    assert(mock_pins().digital_val[4] == HIGH);
    mock_pins().digital_val[2] = LOW;
    pinstream::setstate(dinput::d2, pinstream::state::fail);
    dinput::d2 >> doutput::d4; // src not good -> dst unchanged
    assert(mock_pins().digital_val[4] == HIGH);
    pinstream::clear(dinput::d2);

    // 8. pipe_op >> pipe_op composition
    (scale(2) >> clamp(0, 255) >> pwm::d3) << 200;
    assert(mock_pins().analog_val[3] == 255);
    mock_pins().digital_val[2] = 5;
    int comp_out = -1;
    (dinput::d2 >> scale(3) >> th(10, 1, 0)) >> comp_out;
    assert(comp_out == 1);

    std::cout << "FULL SUITE PASSED: " << PINSTREAM_BOARD_NAME
              << " (Usesmode=" << Usesmode << ")\n";
    return 0;
}
