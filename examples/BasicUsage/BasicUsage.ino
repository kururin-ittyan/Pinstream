// BasicUsage: a0 / d9 / d13 pin names as on Uno/Nano-class boards.
// On generic ESP32 / M5Stack / Core2 there are no a0-style names and
// GPIO9 is flash-excluded; use e.g. input::d26 and pwm::d13 instead
// (see examples/StreamBusReserve for per-board pin choices), and
// ESP32Servo instead of the standard Servo library.
#define PINSTREAM_LANG_JA
#include <Servo.h>
#include "Pinstream.h"

void setup() {
    Serial.begin(115200);

    // ポインタ/型消去版の clog に Serial を設定
    pinstream::set_clog(Serial);
    pinstream::clog << "Pinstream v" << PINSTREAM_VERSION << " started!" << pinstream::endl;

    // ポインタを使わないテンプレート版のログ出力
    auto direct_log = pinstream::make_clog(Serial);
    direct_log << "Board: " << PINSTREAM_BOARD_NAME << pinstream::endl;
}

void loop() {
    // 1. パイプ演算でアナログ入力を 0..255 に変換して PWM 出力
    int brightness = 0;
    (input::a0 >> pinstream::map_range(0, 1023, 0, 255)) >> brightness;
    (pwm::d9 << pinstream::clamp(0, 255)) << brightness;

    // 2. デフォルトモード (pin::) とトグル操作
    pinstream::toggle(pin::d13);

    // 3. 複数ピン同時制御
    int btn = 0;
    pullup::d2 >> pinstream::invert >> btn;
    pinstream::tie(doutput::d4, doutput::d5) << (btn ? HIGH : LOW);

    delay(200);
}
