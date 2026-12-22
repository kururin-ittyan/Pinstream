#pragma once

#define PINSTREAM_LANG_VERSION "1.2.0"
#define PINSTREAM_LANG_MAJOR_VERSION 1
#define PINSTREAM_LANG_MINOR_VERSION 2
#define PINSTREAM_LANG_PATCH_VERSION 0

// Language selection: define one of
//   PINSTREAM_LANG_EN (default)
//   PINSTREAM_LANG_JA
//   PINSTREAM_LANG_FR
//   PINSTREAM_LANG_TL
//   PINSTREAM_LANG_DE

#if !defined(PINSTREAM_LANG_EN) && !defined(PINSTREAM_LANG_JA) && \
    !defined(PINSTREAM_LANG_FR) && !defined(PINSTREAM_LANG_TL) && \
    !defined(PINSTREAM_LANG_DE)
    #define PINSTREAM_LANG_EN
#endif

#if defined(PINSTREAM_LANG_JA)
    #define PINSTREAM_MSG_PIN_OUT_OF_RANGE "Pinstream: ピン番号が範囲外です"
    #define PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT "Pinstream: ADC専用ピンはデジタル入力に使用できません"
    #define PINSTREAM_MSG_ADCONLY_OUTPUT "Pinstream: ADC専用ピンは出力に使用できません"
    #define PINSTREAM_MSG_ADCONLY_PWM "Pinstream: ADC専用ピンはPWM出力に使用できません"
    #define PINSTREAM_MSG_PWM_ONLY "Pinstream: PWM対応ピンのみ使用できます"
    #define PINSTREAM_MSG_ANALOG_ONLY "Pinstream: アナログ出力対応ピンのみ使用できます"
    #define PINSTREAM_MSG_SERVO_INCOMPLETE "Pinstream: Servo型が不完全か、attach(uint8_t)とwrite(angle)が未定義です。servo::使用前に<Servo.h>をincludeしてください"
    #define PINSTREAM_MSG_SERVO_DEFAULT_CONSTRUCTIBLE "Pinstream: Servo型はデフォルト構築可能である必要があります"
    #define PINSTREAM_MSG_SERVO_NO_BACKEND "Pinstream: サーボライブラリがincludeされていません。servo::使用前にServo.h / VarSpeedServo.h / ServoEasing.hpp / ServoEaser.hのいずれかをincludeしてください"
    #define PINSTREAM_MSG_SERVO_MULTIPLE_BACKENDS "Pinstream: 非Servoサーボライブラリが複数includeされています。1つだけincludeするか、PINSTREAM_USE_SERVO_STD / _EASING / _EASER / _VAR_SPEEDで明示選択してください"
    #define PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED "Pinstream: この拡張操作は選択中のサーボバックエンドでは使えません"
    #define PINSTREAM_MSG_SERVO_VARSPEED_UNSUPPORTED_BOARD "Pinstream: VarSpeedServoはAVR専用のため、このボードでは使えません。代替: ESP32/M5Stack系はESP32ServoかServoEasing（要ESP32Servo）、RP2040/RP2350はServoかServoEasing、Renesas系はServo / ServoEasing / ServoEaserを使ってください"
    #define PINSTREAM_MSG_ARRAY_SIZE_ZERO "Pinstream: 配列サイズは0より大きい必要があります"
    #define PINSTREAM_MSG_ARRAY_SIZE_EXCEEDED "Pinstream: 配列サイズはTOTAL_PIN_NUM以下である必要があります"
    #define PINSTREAM_MSG_BULK_NOT_ALLOWED "Pinstream: このモードでは一括出力は許可されていません"
    #define PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE "Pinstream: ICSサーボIDは0〜31の範囲で指定してください"
    #define PINSTREAM_MSG_TIE_SIZE_MISMATCH "Pinstream: tie()のピン数と配列サイズが一致しません"
    #define PINSTREAM_MSG_PIN_RESERVED "Pinstream: このピンは予約されています（PINSTREAM_RESERVE_I2C / _SPI / _CS_PIN / PINSTREAM_RESERVED_PIN）。バス側（Wirestream/IMUstream/Servostream/Camerastream等）と競合するため使えません"
#elif defined(PINSTREAM_LANG_FR)
    #define PINSTREAM_MSG_PIN_OUT_OF_RANGE "Pinstream: numero de broche hors limites"
    #define PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT "Pinstream: une broche ADC uniquement ne peut pas etre une entree numerique"
    #define PINSTREAM_MSG_ADCONLY_OUTPUT "Pinstream: une broche ADC uniquement ne peut pas etre une sortie"
    #define PINSTREAM_MSG_ADCONLY_PWM "Pinstream: une broche ADC uniquement ne peut pas etre une sortie PWM"
    #define PINSTREAM_MSG_PWM_ONLY "Pinstream: broche compatible PWM uniquement"
    #define PINSTREAM_MSG_ANALOG_ONLY "Pinstream: sortie analogique uniquement"
    #define PINSTREAM_MSG_SERVO_INCOMPLETE "Pinstream: le type Servo est incomplet ou doit fournir attach(uint8_t) et write(angle); incluez <Servo.h> avant d'utiliser servo::"
    #define PINSTREAM_MSG_SERVO_DEFAULT_CONSTRUCTIBLE "Pinstream: le type Servo doit etre constructible par defaut"
    #define PINSTREAM_MSG_SERVO_NO_BACKEND "Pinstream: aucune bibliotheque servo incluse; incluez Servo.h, VarSpeedServo.h, ServoEasing.hpp ou ServoEaser.h avant servo::"
    #define PINSTREAM_MSG_SERVO_MULTIPLE_BACKENDS "Pinstream: plusieurs bibliotheques servo non-Servo incluses; incluez-en une seule ou choisissez avec PINSTREAM_USE_SERVO_STD/_EASING/_EASER/_VAR_SPEED"
    #define PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED "Pinstream: operation non prise en charge par le backend servo selectionne"
    #define PINSTREAM_MSG_SERVO_VARSPEED_UNSUPPORTED_BOARD "Pinstream: VarSpeedServo est reserve a AVR et ne fonctionne pas sur cette carte; alternatives: ESP32Servo ou ServoEasing (requiert ESP32Servo) sur ESP32/M5Stack, Servo ou ServoEasing sur RP2040/RP2350, Servo, ServoEasing ou ServoEaser sur Renesas"
    #define PINSTREAM_MSG_ARRAY_SIZE_ZERO "Pinstream: la taille du tableau doit etre superieure a 0"
    #define PINSTREAM_MSG_ARRAY_SIZE_EXCEEDED "Pinstream: la taille du tableau doit etre inferieure ou egale a TOTAL_PIN_NUM"
    #define PINSTREAM_MSG_BULK_NOT_ALLOWED "Pinstream: la sortie groupee n'est pas autorisee pour ce mode"
    #define PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE "Pinstream: l'ID du servo ICS doit etre compris entre 0 et 31"
    #define PINSTREAM_MSG_TIE_SIZE_MISMATCH "Pinstream: la taille du tableau doit correspondre au nombre de broches de tie()"
    #define PINSTREAM_MSG_PIN_RESERVED "Pinstream: broche reservee (PINSTREAM_RESERVE_I2C / _SPI / _CS_PIN / PINSTREAM_RESERVED_PIN); elle appartient a un bus (Wirestream/IMUstream/Servostream/Camerastream)"
#elif defined(PINSTREAM_LANG_TL)
    #define PINSTREAM_MSG_PIN_OUT_OF_RANGE "Pinstream: lampas sa saklaw ang numero ng pin"
    #define PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT "Pinstream: hindi maaaring gawing digital input ang pin na para sa ADC lamang"
    #define PINSTREAM_MSG_ADCONLY_OUTPUT "Pinstream: hindi maaaring gawing output ang pin na para sa ADC lamang"
    #define PINSTREAM_MSG_ADCONLY_PWM "Pinstream: hindi maaaring gawing PWM output ang pin na para sa ADC lamang"
    #define PINSTREAM_MSG_PWM_ONLY "Pinstream: para sa PWM pin lamang"
    #define PINSTREAM_MSG_ANALOG_ONLY "Pinstream: para sa analog output lamang"
    #define PINSTREAM_MSG_SERVO_INCOMPLETE "Pinstream: kulang ang uri ng Servo o kailangan nito ng attach(uint8_t) at write(angle); i-include ang <Servo.h> bago gamitin ang servo::"
    #define PINSTREAM_MSG_SERVO_DEFAULT_CONSTRUCTIBLE "Pinstream: kailangang default-constructible ang uri ng Servo"
    #define PINSTREAM_MSG_SERVO_NO_BACKEND "Pinstream: walang servo library na na-include; i-include ang Servo.h, VarSpeedServo.h, ServoEasing.hpp o ServoEaser.h bago ang servo::"
    #define PINSTREAM_MSG_SERVO_MULTIPLE_BACKENDS "Pinstream: maraming non-Servo servo library ang na-include; isa lang ang i-include o pumili gamit ang PINSTREAM_USE_SERVO_STD/_EASING/_EASER/_VAR_SPEED"
    #define PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED "Pinstream: hindi suportado ng napiling servo backend ang operasyong ito"
    #define PINSTREAM_MSG_SERVO_VARSPEED_UNSUPPORTED_BOARD "Pinstream: para sa AVR lamang ang VarSpeedServo at hindi gumagana sa board na ito; alternatibo: ESP32Servo o ServoEasing (kailangan ng ESP32Servo) sa ESP32/M5Stack, Servo o ServoEasing sa RP2040/RP2350, Servo, ServoEasing o ServoEaser sa Renesas"
    #define PINSTREAM_MSG_ARRAY_SIZE_ZERO "Pinstream: dapat mas malaki sa 0 ang laki ng array"
    #define PINSTREAM_MSG_ARRAY_SIZE_EXCEEDED "Pinstream: dapat mas maliit o katumbas ng TOTAL_PIN_NUM ang laki ng array"
    #define PINSTREAM_MSG_BULK_NOT_ALLOWED "Pinstream: hindi pinapayagan ang sabayang output para sa mode na ito"
    #define PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE "Pinstream: ang ICS servo ID ay dapat nasa pagitan ng 0 at 31"
    #define PINSTREAM_MSG_TIE_SIZE_MISMATCH "Pinstream: dapat tumugma ang laki ng array sa bilang ng pin sa tie()"
    #define PINSTREAM_MSG_PIN_RESERVED "Pinstream: naka-reserve ang pin na ito (PINSTREAM_RESERVE_I2C / _SPI / _CS_PIN / PINSTREAM_RESERVED_PIN); pag-aari ito ng bus (Wirestream/IMUstream/Servostream/Camerastream)"
#elif defined(PINSTREAM_LANG_DE)
    #define PINSTREAM_MSG_PIN_OUT_OF_RANGE "Pinstream: Pin-Nummer ausserhalb des gueltigen Bereichs"
    #define PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT "Pinstream: Ein reiner ADC-Pin kann kein digitaler Eingang sein"
    #define PINSTREAM_MSG_ADCONLY_OUTPUT "Pinstream: Ein reiner ADC-Pin kann kein Ausgang sein"
    #define PINSTREAM_MSG_ADCONLY_PWM "Pinstream: Ein reiner ADC-Pin kann kein PWM-Ausgang sein"
    #define PINSTREAM_MSG_PWM_ONLY "Pinstream: Nur fuer PWM-faehige Pins"
    #define PINSTREAM_MSG_ANALOG_ONLY "Pinstream: Nur fuer analoge Ausgabe"
    #define PINSTREAM_MSG_SERVO_INCOMPLETE "Pinstream: Servo-Typ ist unvollstaendig oder muss attach(uint8_t) und write(angle) bereitstellen; <Servo.h> vor servo:: einbinden"
    #define PINSTREAM_MSG_SERVO_DEFAULT_CONSTRUCTIBLE "Pinstream: Servo-Typ muss standardkonstruierbar sein"
    #define PINSTREAM_MSG_SERVO_NO_BACKEND "Pinstream: keine Servo-Bibliothek eingebunden; Servo.h, VarSpeedServo.h, ServoEasing.hpp oder ServoEaser.h vor servo:: einbinden"
    #define PINSTREAM_MSG_SERVO_MULTIPLE_BACKENDS "Pinstream: mehrere Nicht-Servo-Servo-Bibliotheken eingebunden; nur eine einbinden oder mit PINSTREAM_USE_SERVO_STD/_EASING/_EASER/_VAR_SPEED auswaehlen"
    #define PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED "Pinstream: Operation wird vom gewaehlten Servo-Backend nicht unterstuetzt"
    #define PINSTREAM_MSG_SERVO_VARSPEED_UNSUPPORTED_BOARD "Pinstream: VarSpeedServo ist AVR-spezifisch und laeuft auf diesem Board nicht; Alternativen: ESP32Servo oder ServoEasing (braucht ESP32Servo) auf ESP32/M5Stack, Servo oder ServoEasing auf RP2040/RP2350, Servo, ServoEasing oder ServoEaser auf Renesas"
    #define PINSTREAM_MSG_ARRAY_SIZE_ZERO "Pinstream: Array-Groesse muss groesser als 0 sein"
    #define PINSTREAM_MSG_ARRAY_SIZE_EXCEEDED "Pinstream: Array-Groesse darf hoechstens TOTAL_PIN_NUM sein"
    #define PINSTREAM_MSG_BULK_NOT_ALLOWED "Pinstream: Sammelausgabe ist fuer diesen Modus nicht zulaessig"
    #define PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE "Pinstream: Die ICS-Servo-ID muss zwischen 0 und 31 liegen"
    #define PINSTREAM_MSG_TIE_SIZE_MISMATCH "Pinstream: Die Array-Groesse muss der Pin-Anzahl von tie() entsprechen"
    #define PINSTREAM_MSG_PIN_RESERVED "Pinstream: Pin ist reserviert (PINSTREAM_RESERVE_I2C / _SPI / _CS_PIN / PINSTREAM_RESERVED_PIN); er gehoert zu einem Bus (Wirestream/IMUstream/Servostream/Camerastream)"
#else
    #define PINSTREAM_MSG_PIN_OUT_OF_RANGE "Pinstream: pin number out of range"
    #define PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT "Pinstream: adconly pin cannot be digital input"
    #define PINSTREAM_MSG_ADCONLY_OUTPUT "Pinstream: adconly pin cannot be output"
    #define PINSTREAM_MSG_ADCONLY_PWM "Pinstream: adconly pin cannot be pwm output"
    #define PINSTREAM_MSG_PWM_ONLY "Pinstream: pwm pin only"
    #define PINSTREAM_MSG_ANALOG_ONLY "Pinstream: analog output only"
    #define PINSTREAM_MSG_SERVO_INCOMPLETE "Pinstream: Servo type is incomplete or must provide attach(uint8_t) and write(angle); include <Servo.h> before using servo:: pin output"
    #define PINSTREAM_MSG_SERVO_DEFAULT_CONSTRUCTIBLE "Pinstream: Servo type must be default constructible"
    #define PINSTREAM_MSG_SERVO_NO_BACKEND "Pinstream: no servo library included; include Servo.h, VarSpeedServo.h, ServoEasing.hpp or ServoEaser.h before using servo::"
    #define PINSTREAM_MSG_SERVO_MULTIPLE_BACKENDS "Pinstream: multiple non-Servo servo libraries included; include only one or select with PINSTREAM_USE_SERVO_STD/_EASING/_EASER/_VAR_SPEED"
    #define PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED "Pinstream: this operation is not supported by the selected servo backend"
    #define PINSTREAM_MSG_SERVO_VARSPEED_UNSUPPORTED_BOARD "Pinstream: VarSpeedServo is AVR-only and does not work on this board; alternatives: ESP32Servo or ServoEasing (requires ESP32Servo) on ESP32/M5Stack, Servo or ServoEasing on RP2040/RP2350, Servo, ServoEasing or ServoEaser on Renesas"
    #define PINSTREAM_MSG_ARRAY_SIZE_ZERO "Pinstream: array size must be greater than 0"
    #define PINSTREAM_MSG_ARRAY_SIZE_EXCEEDED "Pinstream: array size must be less than or equal to TOTAL_PIN_NUM"
    #define PINSTREAM_MSG_BULK_NOT_ALLOWED "Pinstream: bulk output is not allowed for this mode"
    #define PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE "Pinstream: ICS servo ID must be between 0 and 31"
    #define PINSTREAM_MSG_TIE_SIZE_MISMATCH "Pinstream: array size must match the number of pins in tie()"
    #define PINSTREAM_MSG_PIN_RESERVED "Pinstream: pin is reserved (PINSTREAM_RESERVE_I2C / _SPI / _CS_PIN / PINSTREAM_RESERVED_PIN); it belongs to a bus (Wirestream/IMUstream/Servostream/Camerastream)"
#endif
