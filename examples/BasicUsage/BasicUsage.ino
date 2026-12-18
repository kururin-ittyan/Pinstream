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
