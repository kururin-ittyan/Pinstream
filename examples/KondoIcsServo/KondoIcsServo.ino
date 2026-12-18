#include <IcsHardSerialClass.h>
#include "Pinstream.h"

const byte EN_PIN = 2;
const long BAUDRATE = 115200;
const int TIMEOUT = 1000;

IcsHardSerialClass krs(&Serial1, EN_PIN, BAUDRATE, TIMEOUT);

void setup() {
    Serial.begin(115200);
    krs.begin();

    // 近藤科学 ICS バスを Pinstream にバインド
    kondo::bind(krs);
    pinstream::set_clog(Serial);

    // 速度・電流制限・ストレッチ設定
    kondo::id0 << pinstream::ics_spd(64)
               << pinstream::ics_cur(30)
               << pinstream::ics_strc(60);

    // ニュートラル位置 (7500 = 0度) へ移動
    kondo::id0 << pinstream::ics_deg(0.0f);
}

void loop() {
    // +45度 と -45度 を往復
    kondo::id0 << pinstream::ics_deg(45.0f);
    delay(500);

    int pos = 0;
    kondo::id0 >> pos;
    if (kondo::id0) {
        pinstream::clog << "ID0 pos=" << pos << pinstream::endl;
    } else {
        pinstream::clear(kondo::id0);
    }

    kondo::id0 << pinstream::ics_deg(-45.0f);
    delay(500);
}
