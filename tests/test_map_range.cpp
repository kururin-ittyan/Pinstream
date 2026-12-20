#define PINSTREAM_SHORT_NAMES
#include "Servo.h"
#include "Pinstream.h"
#include <cassert>
#include <iostream>
#include <limits>

int main() {
    assert(PINSTREAM_MAJOR_VERSION == 1 && PINSTREAM_MINOR_VERSION == 0 && PINSTREAM_PATCH_VERSION == 705);

    // 1. Standard ADC -> PWM
    auto m_adc = pinstream::map_range(0, 1023, 0, 255);
    assert(m_adc.fn(0) == 0);
    assert(m_adc.fn(1023) == 255);
    assert(m_adc.fn(512) == 127);

    // 2. Reversed ranges
    auto m_rev1 = pinstream::map_range(100, 0, 0, 200);
    assert(m_rev1.fn(100) == 0);
    assert(m_rev1.fn(0) == 200);
    assert(m_rev1.fn(25) == 150);

    auto m_rev2 = pinstream::map_range(0, 100, 200, 0);
    assert(m_rev2.fn(0) == 200);
    assert(m_rev2.fn(100) == 0);
    assert(m_rev2.fn(25) == 150);

    // 3. Full LONG_MIN .. LONG_MAX exact integer mapping
    const long lmin = std::numeric_limits<long>::min();
    const long lmax = std::numeric_limits<long>::max();
    auto m_full = pinstream::map_range(lmin, lmax, 0, 1000);
    assert(m_full.fn(lmin) == 0);
    assert(m_full.fn(lmax) == 1000);
    assert(m_full.fn(0) == 500);

    // 4. Exact precision near LONG_MAX (no float rounding!)
    auto m_id = pinstream::map_range(0, lmax, 0, lmax);
    assert(m_id.fn(lmax - 1) == lmax - 1);
    assert(m_id.fn(lmax - 2) == lmax - 2);

    // 5. Saturation on huge extrapolation
    auto m_sat = pinstream::map_range(0, 10, 0, 100);
    assert(m_sat.fn(lmax) == lmax);
    assert(m_sat.fn(lmin) == lmin);

    // 6. Zero denominator
    auto m_zero = pinstream::map_range(42, 42, 7, 99);
    assert(m_zero.fn(123) == 7);

    // 7. Fast-path boundaries (1.0.700): results must match exact path
    auto m_16 = pinstream::map_range(0, 65535, 0, 65535);
    assert(m_16.fn(0) == 0);
    assert(m_16.fn(32768) == 32768);
    assert(m_16.fn(65535) == 65535);
    auto m_16b = pinstream::map_range(0, 65535, 65535, 0);
    assert(m_16b.fn(0) == 65535);
    assert(m_16b.fn(65535) == 0);
    assert(m_16b.fn(32768) == 32767);
    auto m_over16 = pinstream::map_range(0, 100000, 0, 100000);
    assert(m_over16.fn(99999) == 99999);
    assert(m_over16.fn(100000) == 100000);
    auto m_big = pinstream::map_range(0, 2000000000L, 0, 2000000000L);
    assert(m_big.fn(123456789L) == 123456789L);
    assert(m_big.fn(2000000000L) == 2000000000L);
    auto m_extrap = pinstream::map_range(0, 1023, 0, 255);
    assert(m_extrap.fn(2046) == 510);
    assert(m_extrap.fn(-1023) == -255);

    std::cout << PINSTREAM_VERSION " PASSED for " << PINSTREAM_BOARD_NAME << "\n";
    return 0;
}
