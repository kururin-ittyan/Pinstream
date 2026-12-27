// Host tests for pin reservation (1.3.0) and runtime any(pin).
// Compiled by run_tests.sh in two flavours:
//  - with -DPINSTREAM_RESERVE_I2C -DPINSTREAM_RESERVE_SPI
//    -DPINSTREAM_RESERVE_CS_PIN=2 : bus pins must be untouchable
//  - without reservation defines: the same pins are usable, and
//    any(pin) works as a plain runtime pin.
#include "Pinstream.h"
#include <cassert>
#include <iostream>

#if defined(ARDUINO_XIAO_ESP32S3)
static const uint8_t kFreePin = 1;   // GPIO1 = silk D0
#elif defined(CONFIG_IDF_TARGET_ESP32P4)
static const uint8_t kFreePin = 13;  // GPIO13
#elif defined(__AVR_ATmega328P__)
static const uint8_t kFreePin = 9;   // D9 (PWM)
#else
static const uint8_t kFreePin = 13;  // ESP32 GPIO13
#endif

int main() {
    const uint8_t sda = PINSTREAM_I2C_SDA_PIN;
    const uint8_t scl = PINSTREAM_I2C_SCL_PIN;
    const uint8_t sck = PINSTREAM_SPI_SCK_PIN;
    const uint8_t cs = 2;

#if defined(PINSTREAM_RESERVE_I2C)
    // Bulk any must skip every reserved pin (no pinMode, no drive).
    doutput::any << HIGH;
    const uint8_t reserved[] = {
        sda, scl, sck, PINSTREAM_SPI_MISO_PIN, PINSTREAM_SPI_MOSI_PIN,
        PINSTREAM_SPI_SS_PIN, cs};
    for (size_t i = 0; i < sizeof(reserved); ++i) {
        assert(mock_pins().pinmode_calls[reserved[i]] == 0);
        assert(mock_pins().digital_val[reserved[i]] == 0);
    }
    // A free pin was driven by the bulk write.
    assert(mock_pins().digital_val[kFreePin] == HIGH);

    // Runtime any(reserved) fails sticky and touches nothing.
    auto bad = doutput::any(sda);
    bad << HIGH;
    assert(!bad);
    assert(pinstream::fail >> bad);
    assert(mock_pins().pinmode_calls[sda] == 0);
    assert(mock_pins().digital_val[sda] == 0);
    // Still fail on retry until cleared; clearing does not make a
    // reserved pin usable.
    bad << HIGH;
    assert(!bad);
    pinstream::clear(bad);
    bad << HIGH;
    assert(!bad);
    assert(mock_pins().pinmode_calls[sda] == 0);

    // Runtime any(cs) / any(sck) are reserved too.
    assert(!doutput::any(cs));
    doutput::any(cs) << HIGH;
    assert(mock_pins().pinmode_calls[cs] == 0);
    pwm::any(sck) << 128;
    assert(!pwm::any(sck));
    assert(mock_pins().analog_val[sck] == 0);

    // Reading a reserved pin fails and leaves the output untouched.
    int v = 12345;
    dinput::any(scl) >> v;
    assert(v == 12345);
    assert(mock_pins().pinmode_calls[scl] == 0);
#else
    // No reservation: bus pins are ordinary pins.
    doutput::any(sda) << HIGH;
    assert(mock_pins().digital_val[sda] == HIGH);
    assert(doutput::any(sda));
    (void)scl; (void)sck; (void)cs;
#endif

    // Runtime any(free pin) write/read/pwm.
    pinstream::clear_all();
    doutput::any(kFreePin) << HIGH;
    assert(mock_pins().digital_val[kFreePin] == HIGH);
    assert(doutput::any(kFreePin));
    mock_pins().digital_val[kFreePin] = HIGH;
    int rv = 0;
    dinput::any(kFreePin) >> rv;
    assert(rv == HIGH);
    pwm::any(kFreePin) << 200;
    assert(mock_pins().analog_val[kFreePin] == 200);

    // Out-of-range runtime pin: fail, no crash, no hardware access.
    assert(!doutput::any(200));
    doutput::any(200) << HIGH;
    int ov = 999;
    dinput::any(200) >> ov;
    assert(ov == 999);

#if defined(ARDUINO_ARCH_ESP32) && !defined(ARDUINO_XIAO_ESP32S3) && \
    !defined(CONFIG_IDF_TARGET_ESP32P4)
    // ADC-only GPIO34 via output::any(pin): fail, no analogWrite.
    pinstream::clear_all();
    output::any(34) << 128;
    assert(!output::any(34));
    assert(mock_pins().analog_val[34] == 0);
    assert(mock_pins().pinmode_calls[34] == 0);
#endif

#if defined(ARDUINO_XIAO_ESP32S3)
    // Protected camera/mic pins via runtime any(pin): fail, untouched.
    pinstream::clear_all();
    doutput::any(10) << HIGH;
    assert(!doutput::any(10));
    assert(mock_pins().pinmode_calls[10] == 0);
    doutput::any(42) << HIGH;
    assert(!doutput::any(42));
    assert(mock_pins().pinmode_calls[42] == 0);
#endif

    std::cout << "reserve/any test passed: " << PINSTREAM_BOARD_NAME
#if defined(PINSTREAM_RESERVE_I2C)
              << " (reserved)"
#else
              << " (unreserved)"
#endif
              << std::endl;
    return 0;
}
