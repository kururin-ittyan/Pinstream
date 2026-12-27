/*
 * Pinstream - C++11 header-only iostream-style I/O library for Arduino
 * Copyright (c) 2026 kururin-ittyan
 * Original Repository: https://github.com/kururin-ittyan/Pinstream
 *
 * Licensed under the Pinstream Low Copyright Custom License v2.4 or any later version.
 * See the LICENSE file in the repository root for full terms.
 */
#pragma once
#include <Arduino.h>
// No STL headers (<utility>, <type_traits>, ...): the Arduino AVR core
// ships avr-gcc without libstdc++ headers, so including them breaks
// Uno/Nano builds. The few traits Pinstream needs are implemented in
// detail below; the rest uses C headers available on every core.
#include <string.h>
#include <limits.h>
#if !defined(__AVR__)
#include <stdio.h>
#endif

#include "lang/lang.hpp"

#if defined(__AVR_ATmega328P__)
    #include "boards/atmega328p.hpp"
#elif defined(__AVR_ATmega2560__)
    #include "boards/atmega_mega.hpp"
#elif defined(__AVR_ATmega32U4__)
    #include "boards/atmega32u4.hpp"
#elif defined(ARDUINO_AVR_NANO_EVERY) || defined(__AVR_ATmega4809__)
    #include "boards/atmega4809.hpp"
#elif defined(ARDUINO_M5STACK_Core2) || defined(ARDUINO_M5STACK_CORE2)
    #include "boards/m5stack_core2.hpp"
#elif defined(ARDUINO_M5STACK_CORE) || defined(ARDUINO_M5Stack_Core_ESP32) || defined(ARDUINO_M5STACK_FIRE)
    #include "boards/m5stack.hpp"
#elif defined(ARDUINO_XIAO_ESP32S3)
    #include "boards/xiao_esp32s3.hpp"
#elif defined(CONFIG_IDF_TARGET_ESP32P4)
    #include "boards/esp32p4.hpp"
#elif defined(ARDUINO_ARCH_ESP32)||defined(ESP32)
    #include "boards/esp32.hpp"
#elif defined(ARDUINO_RASPBERRY_PI_PICO_2W) || defined(ARDUINO_RASPBERRY_PI_PICO_2) || defined(PICO_RP2350)
    #include "boards/rp2350.hpp"
#elif defined(ARDUINO_ARCH_RP2040)||defined(RP2040)
    #include "boards/rp2040.hpp"
#elif defined(ARDUINO_NANO_R4)
    #include "boards/nano_r4.hpp"
#elif defined(ARDUINO_UNOR4_MINIMA) || defined(ARDUINO_UNOR4_WIFI)
    #include "boards/uno_r4.hpp"
#else
    #error "Unsupported board. Please define the appropriate board header file."
#endif

// M5Stack / Core2 internal pins (LCD, SD, internal I2C, ...): blocked by
// PINSTREAM_PIN_VALID unless PINSTREAM_ALLOW_M5_INTERNAL is defined.
// When allowed, Pinstream still never calls pinMode() on them, so the
// initialization done by M5.begin() is not disturbed; only the pinMode
// cache records the requested mode (see ensure_pin_mode below).
#if defined(PINSTREAM_ALLOW_M5_INTERNAL) && defined(PINSTREAM_M5_INTERNAL_PIN)
    #define PINSTREAM_INTERNAL_PIN(pin) PINSTREAM_M5_INTERNAL_PIN(pin)
#elif defined(PINSTREAM_ALLOW_M5_INTERNAL) && defined(PINSTREAM_M5_CORE2_INTERNAL_PIN)
    #define PINSTREAM_INTERNAL_PIN(pin) PINSTREAM_M5_CORE2_INTERNAL_PIN(pin)
#else
    #define PINSTREAM_INTERNAL_PIN(pin) (false)
#endif

// ---- Pin reservation (1.3.0, for use alongside the other Stream
// libraries: Wirestream / IMUstream / Servostream on I2C, Camerastream
// ArduChip on SPI, camera SCCB, ...) ----
// Define before including Pinstream.h:
//   #define PINSTREAM_RESERVE_I2C          reserve the board-default
//                                          I2C SDA/SCL pins
//   #define PINSTREAM_RESERVE_SPI          reserve the board-default
//                                          SPI SCK/MISO/MOSI/SS pins
//   #define PINSTREAM_RESERVE_CS_PIN 10    reserve one extra CS pin
//                                          (e.g. Camerastream ArduChip CS)
//   #define PINSTREAM_RESERVED_PIN(pin) ((pin)==4||(pin)==5)
//                                          custom reserved-pin predicate
// The board-default bus pins come from the board definition
// (PINSTREAM_I2C_SDA_PIN etc.) and can be overridden before the include
// when the board or the bus wiring differs. Reserved pins are rejected
// at compile time for compile-time pins, skipped by bulk `any`
// operations, and make runtime `any(pin)` set state::fail without
// touching the hardware. With no reservation defined the predicate is
// constant-false and costs no RAM/Flash. Define
// PINSTREAM_ALLOW_RESERVED_PIN to bypass the compile-time rejection
// (bulk/runtime behaviour is unchanged).
#if defined(PINSTREAM_RESERVE_I2C)
    #define PINSTREAM_RESERVED_I2C_PIN(pin) ((pin)==PINSTREAM_I2C_SDA_PIN||(pin)==PINSTREAM_I2C_SCL_PIN)
#else
    #define PINSTREAM_RESERVED_I2C_PIN(pin) (false)
#endif
#if defined(PINSTREAM_RESERVE_SPI)
    #define PINSTREAM_RESERVED_SPI_PIN(pin) ((pin)==PINSTREAM_SPI_SCK_PIN||(pin)==PINSTREAM_SPI_MISO_PIN||(pin)==PINSTREAM_SPI_MOSI_PIN||(pin)==PINSTREAM_SPI_SS_PIN)
#else
    #define PINSTREAM_RESERVED_SPI_PIN(pin) (false)
#endif
#if defined(PINSTREAM_RESERVE_CS_PIN)
    #define PINSTREAM_RESERVED_CS_PIN(pin) ((pin)==PINSTREAM_RESERVE_CS_PIN)
#else
    #define PINSTREAM_RESERVED_CS_PIN(pin) (false)
#endif
#ifndef PINSTREAM_RESERVED_PIN
    #define PINSTREAM_RESERVED_PIN(pin) (false)
#endif
#define PINSTREAM_PIN_RESERVED(pin) (PINSTREAM_RESERVED_I2C_PIN(pin)||PINSTREAM_RESERVED_SPI_PIN(pin)||PINSTREAM_RESERVED_CS_PIN(pin)||PINSTREAM_RESERVED_PIN(pin))

#ifndef Usesmode
    #ifdef PINSTREAM_USESMODE
        #define Usesmode PINSTREAM_USESMODE
    #else
        #define Usesmode 0
    #endif
#endif
#if Usesmode != 0 && Usesmode != 1
    #error "Pinstream: Usesmode must be 0 or 1"
#endif

#define PINSTREAM_VERSION "1.3.1"
#define PINSTREAM_MAJOR_VERSION 1
#define PINSTREAM_MINOR_VERSION 3
#define PINSTREAM_PATCH_VERSION 1

class Servo;
class ServoEasing;
class ServoEaser;
class VarSpeedServo;

namespace pinstream{
    template <uint8_t pinnum>
    struct servo_type_for_pin{
        using type = ::Servo;
    };

    template <typename T>
    struct servo_attach_result{
        template <typename Result>
        static bool succeeded(const Result& result){
            return static_cast<bool>(result);
        }
    };

    template <>
    struct servo_attach_result<::Servo>{
        template <typename Result>
        static bool succeeded(const Result& result){
            return result!=0xFF;
        }
    };

    // ServoEasing::attach returns a servo index (0 is valid),
    // or INVALID_SERVO (255) on failure.
    template <>
    struct servo_attach_result<::ServoEasing>{
        template <typename Result>
        static bool succeeded(const Result& result){
            return result!=0xFF;
        }
    };

    // VarSpeedServo::attach returns a channel number, or 0 on failure.
    template <>
    struct servo_attach_result<::VarSpeedServo>{
        template <typename Result>
        static bool succeeded(const Result& result){
            return result!=0;
        }
    };
}

namespace pinstream{
    enum class state:uint8_t{
        good=0,
        eof=1,
        fail=2,
        bad=3
    };

    namespace detail{
        constexpr uint8_t clog=TOTAL_PIN_NUM;
        constexpr uint8_t cerr=TOTAL_PIN_NUM+1;

        template <typename Dummy>
        struct statestrageholder{
            static uint8_t data[STRAGE_SIZE];
        };

        template <typename Dummy>
        uint8_t statestrageholder<Dummy>::data[STRAGE_SIZE]={};
        using strage=statestrageholder<void>;

        template <uint8_t id>
        inline state getstate_const(){
            static_assert(id < TOTAL_PIN_NUM + 2, PINSTREAM_MSG_PIN_OUT_OF_RANGE);
            constexpr uint8_t byte_idx = id >> 2;
            constexpr uint8_t bit_shift = (id & 0x03) << 1;
            return static_cast<state>((strage::data[byte_idx] >> bit_shift) & 0x03);
        }

        template <uint8_t id>
        inline void setstate_const(state s){
            static_assert(id < TOTAL_PIN_NUM + 2, PINSTREAM_MSG_PIN_OUT_OF_RANGE);
            constexpr uint8_t byte_idx = id >> 2;
            constexpr uint8_t bit_shift = (id & 0x03) << 1;
            uint8_t value = static_cast<uint8_t>(s) & 0x03;
            strage::data[byte_idx] &= static_cast<uint8_t>(~(0x03 << bit_shift));
            strage::data[byte_idx] |= static_cast<uint8_t>(value << bit_shift);
        }

        inline state getstate(uint8_t id){
            if(id>=TOTAL_PIN_NUM+2)return state::bad;
            uint8_t byte_idx=id>>2;
            uint8_t bit_shift=(id&0x03)<<1;
            return static_cast<state>((strage::data[byte_idx]>>bit_shift)&0x03);
        }

        inline void setstate(uint8_t id,state s){
            if(id>=TOTAL_PIN_NUM+2)return;

            uint8_t value=static_cast<uint8_t>(s);
            if(value>0x03)return;

            uint8_t byte_idx=id>>2;
            uint8_t bit_shift=(id&0x03)<<1;

            strage::data[byte_idx]&=static_cast<uint8_t>(~(0x03<<bit_shift));
            strage::data[byte_idx]|=static_cast<uint8_t>(value<<bit_shift);
        }

        // pinMode cache (1.0.700): remember the mode Pinstream last set on
        // each pin, so repeated operations in the same mode can skip
        // pinMode(). Switching modes between operations still calls
        // pinMode() exactly as before. Define PINSTREAM_NO_PINMODE_CACHE
        // to restore calling pinMode() on every operation.
        enum class pin_mode_state:uint8_t{
            unknown=0,
            input=1,
            pullup=2,
            output=3,
            pwm=4
        };

#if Usesmode == 0 && !defined(PINSTREAM_NO_PINMODE_CACHE)
        template <typename Dummy>
        struct pin_mode_cache_holder{
            static uint8_t data[(TOTAL_PIN_NUM * 3 + 7) / 8];
        };
        template <typename Dummy>
        uint8_t pin_mode_cache_holder<Dummy>::data[(TOTAL_PIN_NUM * 3 + 7) / 8] = {};
        using pin_mode_cache = pin_mode_cache_holder<void>;

        inline pin_mode_state get_pin_mode(uint8_t pin){
            const size_t bit_idx = static_cast<size_t>(pin) * 3;
            const size_t byte_idx = bit_idx >> 3;
            const uint8_t bit_shift = static_cast<uint8_t>(bit_idx & 0x07);
            uint16_t bits = pin_mode_cache::data[byte_idx];
            if(bit_shift > 5 && byte_idx + 1 < sizeof(pin_mode_cache::data)){
                bits |= static_cast<uint16_t>(pin_mode_cache::data[byte_idx + 1]) << 8;
            }
            return static_cast<pin_mode_state>((bits >> bit_shift) & 0x07);
        }

        inline void set_pin_mode(uint8_t pin, pin_mode_state mode){
            const size_t bit_idx = static_cast<size_t>(pin) * 3;
            const size_t byte_idx = bit_idx >> 3;
            const uint8_t bit_shift = static_cast<uint8_t>(bit_idx & 0x07);
            const uint16_t mask = static_cast<uint16_t>(0x07u << bit_shift);
            uint16_t bits = pin_mode_cache::data[byte_idx];
            if(bit_shift > 5 && byte_idx + 1 < sizeof(pin_mode_cache::data)){
                bits |= static_cast<uint16_t>(pin_mode_cache::data[byte_idx + 1]) << 8;
            }
            bits = static_cast<uint16_t>((bits & ~mask) |
                (static_cast<uint16_t>(mode) << bit_shift));
            pin_mode_cache::data[byte_idx] = static_cast<uint8_t>(bits & 0xFF);
            if(bit_shift > 5 && byte_idx + 1 < sizeof(pin_mode_cache::data)){
                pin_mode_cache::data[byte_idx + 1] = static_cast<uint8_t>(bits >> 8);
            }
        }
#endif

        inline void ensure_pin_mode(uint8_t pin, pin_mode_state mode, uint8_t arduino_mode){
#if Usesmode == 0
            if(PINSTREAM_INTERNAL_PIN(pin)){
                // Allowed M5 internal pin: never call pinMode() (would
                // disturb M5.begin() setup); record the mode in the
                // cache only, so mode switching stays consistent.
#if !defined(PINSTREAM_NO_PINMODE_CACHE)
                set_pin_mode(pin, mode);
#endif
                (void)arduino_mode;
                return;
            }
#if defined(PINSTREAM_NO_PINMODE_CACHE)
            (void)mode;
            pinMode(pin, arduino_mode);
#else
            if(get_pin_mode(pin) != mode){
                pinMode(pin, arduino_mode);
                set_pin_mode(pin, mode);
            }
#endif
#else
            (void)pin; (void)mode; (void)arduino_mode;
#endif
        }

        template <uint8_t pinnum>
        inline void ensure_pin_mode(pin_mode_state mode, uint8_t arduino_mode){
            ensure_pin_mode(pinnum, mode, arduino_mode);
        }

        // PWM/analog output: analogWrite() sets the pin to OUTPUT itself,
        // so no pinMode() is issued here (on ESP32 a preceding pinMode()
        // would detach the LEDC channel and force a re-attach every write).
        // Only the state is recorded, so a later digital operation still
        // runs pinMode(OUTPUT) and detaches PWM/LEDC.
        template <uint8_t pinnum>
        inline void ensure_pwm_mode(){
#if Usesmode == 0
#if defined(PINSTREAM_NO_PINMODE_CACHE)
            if(!PINSTREAM_INTERNAL_PIN(pinnum)){
                pinMode(pinnum, OUTPUT);
            }
#else
            if(get_pin_mode(pinnum) != pin_mode_state::pwm){
                set_pin_mode(pinnum, pin_mode_state::pwm);
            }
#endif
#endif
        }

        inline void forget_pin_mode(uint8_t pin){
#if Usesmode == 0 && !defined(PINSTREAM_NO_PINMODE_CACHE)
            if(pin < TOTAL_PIN_NUM) set_pin_mode(pin, pin_mode_state::unknown);
#else
            (void)pin;
#endif
        }

        inline void forget_all_pin_modes(){
#if Usesmode == 0 && !defined(PINSTREAM_NO_PINMODE_CACHE)
            for(size_t i = 0; i < sizeof(pin_mode_cache::data); ++i){
                pin_mode_cache::data[i] = 0;
            }
#endif
        }

        // compile-time pin capability checks
        template <uint8_t pinnum>
        struct ispwm{
            static constexpr bool value=is_pwm(pinnum);
        };
        template <uint8_t pinnum>
        struct isanalog{
            static constexpr bool value=is_analog(pinnum);
        };
        template <uint8_t pinnum>
        struct adconly{
            static constexpr bool value=adc_only(pinnum);
        };
        template <uint8_t pinnum>
        struct pin_valid{
#ifdef PINSTREAM_PIN_VALID
            static constexpr bool value=PINSTREAM_PIN_VALID(pinnum);
#else
            static constexpr bool value=(pinnum < TOTAL_PIN_NUM);
#endif
        };

        template <uint8_t pinnum>
        struct pin_reserved{
            static constexpr bool value=PINSTREAM_PIN_RESERVED(pinnum);
        };

        template <uint8_t pinnum>
        inline void assert_valid_pin(){
            static_assert(pinnum < TOTAL_PIN_NUM, PINSTREAM_MSG_PIN_OUT_OF_RANGE);
#ifndef PINSTREAM_ALLOW_INVALID_PIN
            static_assert(pin_valid<pinnum>::value, PINSTREAM_MSG_PIN_OUT_OF_RANGE);
#endif
#ifndef PINSTREAM_ALLOW_RESERVED_PIN
            static_assert(!pin_reserved<pinnum>::value, PINSTREAM_MSG_PIN_RESERVED);
#endif
        }

        // Runtime-pin helpers (any(pin)): the board macros are plain
        // constant expressions, so they also evaluate at runtime.
        inline bool runtime_pin_valid(uint8_t pin){
#ifdef PINSTREAM_PIN_VALID
            return pin < TOTAL_PIN_NUM && PINSTREAM_PIN_VALID(pin);
#else
            return pin < TOTAL_PIN_NUM;
#endif
        }
        inline bool runtime_pin_reserved(uint8_t pin){
            (void)pin;
            return PINSTREAM_PIN_RESERVED(pin);
        }
        inline bool runtime_pin_usable(uint8_t pin){
            return runtime_pin_valid(pin) && !runtime_pin_reserved(pin);
        }

        inline void ensure_pwm_mode_runtime(uint8_t pin){
#if Usesmode == 0
#if defined(PINSTREAM_NO_PINMODE_CACHE)
            if(!PINSTREAM_INTERNAL_PIN(pin)){
                pinMode(pin, OUTPUT);
            }
#else
            if(get_pin_mode(pin) != pin_mode_state::pwm){
                set_pin_mode(pin, pin_mode_state::pwm);
            }
#endif
#else
            (void)pin;
#endif
        }

        // mode tags
        struct inputtag{};
        struct outputtag{};
        struct pulluptag{};
        struct pwmtag{};
        struct dinputtag{};
        struct doutputtag{};
        struct bitstag{};
        struct servotag{};

        template <typename modetag>
        struct any_write_allowed{ static constexpr bool value = false; };
        template <>
        struct any_write_allowed<outputtag>{ static constexpr bool value = true; };
        template <>
        struct any_write_allowed<doutputtag>{ static constexpr bool value = true; };
        template <>
        struct any_write_allowed<bitstag>{ static constexpr bool value = true; };

        template <bool B>
        struct bool_constant{ static constexpr bool value = B; };

        template <bool B,typename T=void>struct enable_if{};
        template <typename T>struct enable_if<true,T>{using type=T;};

        template <typename...>
        struct make_void{
            using type = void;
        };

        // Minimal replacements for the <utility>/<type_traits> pieces
        // used below (see the include note at the top of this file).
        template <typename T>
        T&& declval();

        template <typename T>
        struct is_const : bool_constant<false>{};
        template <typename T>
        struct is_const<const T> : bool_constant<true>{};

        template <typename T, typename = void>
        struct is_default_constructible : bool_constant<false>{};
        template <typename T>
        struct is_default_constructible<T,
            typename make_void<decltype(T())>::type> : bool_constant<true>{};

        // input dispatch
        template <uint8_t pinnum>
        int readdispatch(inputtag, bool_constant<true>){
            ensure_pin_mode<pinnum>(pin_mode_state::input, INPUT);
            return analogRead(pinnum);
        }

        template <uint8_t pinnum>
        int readdispatch(inputtag, bool_constant<false>){
            ensure_pin_mode<pinnum>(pin_mode_state::input, INPUT);
            return digitalRead(pinnum);
        }

        template <uint8_t pinnum,bool in_analog>
        int readdispatch(pulluptag, bool_constant<in_analog>){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT);
            ensure_pin_mode<pinnum>(pin_mode_state::pullup, INPUT_PULLUP);
            return digitalRead(pinnum);
        }

        template <uint8_t pinnum,bool in_analog>
        int readdispatch(dinputtag, bool_constant<in_analog>){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT);
            ensure_pin_mode<pinnum>(pin_mode_state::input, INPUT);
            return digitalRead(pinnum);
        }

        template <uint8_t pinnum, bool in_analog>
        bool readdispatch(bitstag, bool_constant<in_analog>){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT);
            ensure_pin_mode<pinnum>(pin_mode_state::input, INPUT);
            return digitalRead(pinnum) == HIGH;
        }

        template <uint8_t pinnum,typename modetag>
        int readpin_unchecked(){
            assert_valid_pin<pinnum>();
            using in_analog=bool_constant<isanalog<pinnum>::value||adconly<pinnum>::value>;
            return static_cast<int>(readdispatch<pinnum>(modetag{},in_analog{}));
        }

        template <uint8_t pinnum,typename modetag>
        int readpin(){
            if (getstate_const<pinnum>()!=state::good) return 0;
            return readpin_unchecked<pinnum, modetag>();
        }

        // Servo interface validation
        template <typename T, typename Angle, typename = void>
        struct is_servo_compatible{
            static constexpr bool value = false;
        };

        template <typename T, typename Angle>
        struct is_servo_compatible<T,Angle,typename make_void<decltype(declval<T&>().attach(uint8_t{}),declval<T&>().write(declval<Angle>()))>::type>{
            static constexpr bool value = true;
        };

        // ---- Multi-servo backend selection ----
        // The servo library headers are never included here; the classes
        // are only forward-declared at the top of this file. Which backend
        // is present is detected with is_complete_type, evaluated only
        // when a servo:: operation is instantiated (i.e. after all of the
        // sketch's #includes), so include order does not matter and an
        // unused backend generates no code. Do not instantiate
        // servo_backend_selection anywhere else: evaluating it before the
        // servo header is included would memoize a false result.
        template <typename T, typename = void>
        struct is_complete_type : bool_constant<false>{};
        template <typename T>
        struct is_complete_type<T, typename make_void<decltype(sizeof(T))>::type>
            : bool_constant<true>{};

        template <typename T>
        struct dependent_false : bool_constant<false>{};

        // Dependent wrapper: naming is_complete_type<Concrete> directly
        // inside a template definition can memoize the incomplete result
        // before the servo header is included (observed with GCC).
        // Routing through a Dummy-dependent type defers instantiation
        // until the enclosing template is actually used.
        template <typename T, typename Dummy>
        struct is_complete_for : is_complete_type<T>{};

        // backend ids: 0 none, 1 Servo, 2 VarSpeedServo,
        //              3 ServoEasing, 4 ServoEaser, 5 multiple
        template <int Id>
        struct servo_backend_tag{};

#ifdef PINSTREAM_USE_SERVO_STD
        static constexpr int servo_explicit_std = 1;
#else
        static constexpr int servo_explicit_std = 0;
#endif
#ifdef PINSTREAM_USE_SERVO_VAR_SPEED
        static constexpr int servo_explicit_var_speed = 1;
#else
        static constexpr int servo_explicit_var_speed = 0;
#endif
#ifdef PINSTREAM_USE_SERVO_EASING
        static constexpr int servo_explicit_easing = 1;
#else
        static constexpr int servo_explicit_easing = 0;
#endif
#ifdef PINSTREAM_USE_SERVO_EASER
        static constexpr int servo_explicit_easer = 1;
#else
        static constexpr int servo_explicit_easer = 0;
#endif

        template <typename Dummy>
        struct servo_backend_selection{
        private:
            static constexpr int explicit_count =
                servo_explicit_std + servo_explicit_var_speed +
                servo_explicit_easing + servo_explicit_easer;
            static constexpr int nonservo_count =
                (is_complete_for<::VarSpeedServo, Dummy>::value ? 1 : 0) +
                (is_complete_for<::ServoEasing, Dummy>::value ? 1 : 0) +
                (is_complete_for<::ServoEaser, Dummy>::value ? 1 : 0);
        public:
            static constexpr int id =
                explicit_count > 1 ? 5 :
                servo_explicit_std ? 1 :
                servo_explicit_var_speed ? 2 :
                servo_explicit_easing ? 3 :
                servo_explicit_easer ? 4 :
                nonservo_count >= 2 ? 5 :
                is_complete_for<::VarSpeedServo, Dummy>::value ? 2 :
                is_complete_for<::ServoEasing, Dummy>::value ? 3 :
                is_complete_for<::ServoEaser, Dummy>::value ? 4 :
                is_complete_for<::Servo, Dummy>::value ? 1 : 0;
        };

        template <uint8_t pinnum, typename servotype>
        struct servo_holder{
            static servotype servo;
            static bool attached;
        };

        template <uint8_t pinnum, typename servotype>
        servotype servo_holder<pinnum,servotype>::servo;

        template <uint8_t pinnum, typename servotype>
        bool servo_holder<pinnum,servotype>::attached = false;

        template <uint8_t pinnum, typename servotype>
        bool attach_servo(servotype& servo){
            return pinstream::servo_attach_result<servotype>::succeeded(servo.attach(pinnum));
        }

        // Boards that define PINSTREAM_BOARD_NO_VARSPEEDSERVO (every
        // non-classic-AVR board: VarSpeedServo is AVR-only) reject the
        // VarSpeedServo backend at compile time.
        // Dummy-dependent so the static_assert fires only when a
        // VarSpeedServo operation is actually instantiated, not merely
        // because the board header defines the macro.
        template <typename servotype, typename Dummy>
        struct servo_board_supported{
            static void check(){}
        };
        template <typename Dummy>
        struct servo_board_supported<::VarSpeedServo, Dummy>{
            static void check(){
#ifdef PINSTREAM_BOARD_NO_VARSPEEDSERVO
                static_assert(dependent_false<Dummy>::value,
                              PINSTREAM_MSG_SERVO_VARSPEED_UNSUPPORTED_BOARD);
#endif
            }
        };

        template <uint8_t pinnum, typename servotype>
        bool ensure_servo_attached(){
            servo_board_supported<servotype, servo_backend_tag<pinnum>>::check();
            static_assert(is_default_constructible<servotype>::value,
                PINSTREAM_MSG_SERVO_DEFAULT_CONSTRUCTIBLE);
            auto& servo = servo_holder<pinnum,servotype>::servo;
            bool& attached = servo_holder<pinnum,servotype>::attached;
            if (!attached){
                forget_pin_mode(pinnum);
                if (!attach_servo<pinnum>(servo)){
                    setstate(pinnum,state::fail);
                    return false;
                }
                attached = true;
            }
            return true;
        }

        template <uint8_t pinnum, typename servotype, typename T>
        typename enable_if<is_servo_compatible<servotype, T>::value,void>::type
        servo_imple(T angle){
            if (ensure_servo_attached<pinnum,servotype>()){
                servo_holder<pinnum,servotype>::servo.write(angle);
            }
        }

        template <uint8_t pinnum, typename servotype, typename T>
        typename enable_if<!is_servo_compatible<servotype, T>::value,void>::type
        servo_imple(T){
            static_assert(is_servo_compatible<servotype, T>::value, PINSTREAM_MSG_SERVO_INCOMPLETE);
        }

        // ServoEaser adapter: wraps a ::Servo, bound on first use.
        // Basic write goes straight to the underlying Servo (immediate,
        // like the other backends); eased moves use servo_ease_to_duration
        // plus servo::dX.update() from loop().
        template <uint8_t pinnum>
        struct servo_easer_holder{
            static ::Servo servo;
            static ::ServoEaser easer;
            static bool attached;
        };
        template <uint8_t pinnum>
        ::Servo servo_easer_holder<pinnum>::servo;
        template <uint8_t pinnum>
        ::ServoEaser servo_easer_holder<pinnum>::easer;
        template <uint8_t pinnum>
        bool servo_easer_holder<pinnum>::attached = false;

        template <uint8_t pinnum>
        bool ensure_servo_easer_attached(){
            static_assert(is_complete_for<::Servo, servo_backend_tag<pinnum>>::value &&
                          is_complete_for<::ServoEaser, servo_backend_tag<pinnum>>::value,
                          PINSTREAM_MSG_SERVO_INCOMPLETE);
            bool& attached = servo_easer_holder<pinnum>::attached;
            if (!attached){
                forget_pin_mode(pinnum);
                if (servo_easer_holder<pinnum>::servo.attach(pinnum) == 0xFF){
                    setstate(pinnum,state::fail);
                    return false;
                }
                servo_easer_holder<pinnum>::easer.begin(
                    servo_easer_holder<pinnum>::servo, 20);
                attached = true;
            }
            return true;
        }

        template <uint8_t pinnum, typename T>
        void servo_write_backend(T angle, servo_backend_tag<1>){
            servo_imple<pinnum, typename pinstream::servo_type_for_pin<pinnum>::type>(angle);
        }
        template <uint8_t pinnum, typename T>
        void servo_write_backend(T angle, servo_backend_tag<2>){
            servo_imple<pinnum, ::VarSpeedServo>(angle);
        }
        template <uint8_t pinnum, typename T>
        void servo_write_backend(T angle, servo_backend_tag<3>){
            servo_imple<pinnum, ::ServoEasing>(angle);
        }
        template <uint8_t pinnum, typename T>
        void servo_write_backend(T angle, servo_backend_tag<4>){
            if (ensure_servo_easer_attached<pinnum>()){
                servo_easer_holder<pinnum>::servo.write(angle);
            }
        }
        template <uint8_t pinnum, typename T>
        void servo_write_backend(T, servo_backend_tag<0>){
            static_assert(dependent_false<T>::value, PINSTREAM_MSG_SERVO_NO_BACKEND);
        }
        template <uint8_t pinnum, typename T>
        void servo_write_backend(T, servo_backend_tag<5>){
            static_assert(dependent_false<T>::value, PINSTREAM_MSG_SERVO_MULTIPLE_BACKENDS);
        }

        template <uint8_t pinnum, typename T>
        void servo_write(T angle){
            servo_write_backend<pinnum>(angle,
                servo_backend_tag<servo_backend_selection<servo_backend_tag<pinnum>>::id>{});
        }

        // servo::dX.update() dispatch (ServoEaser only)
        template <uint8_t pinnum>
        void servo_update_backend(servo_backend_tag<4>){
            if (ensure_servo_easer_attached<pinnum>()){
                servo_easer_holder<pinnum>::easer.update();
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_update_backend(servo_backend_tag<Id>){
            static_assert(dependent_false<servo_backend_tag<Id>>::value,
                          PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED);
        }
        template <uint8_t pinnum>
        void servo_update(servotag){
            servo_update_backend<pinnum>(
                servo_backend_tag<servo_backend_selection<servo_backend_tag<pinnum>>::id>{});
        }
        template <uint8_t pinnum, typename modetag>
        void servo_update(modetag){
            static_assert(dependent_false<modetag>::value,
                          PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED);
        }

        template <typename Dummy>
        struct out_cache_holder{
            static uint8_t data[(TOTAL_PIN_NUM + 7) / 8];
        };
        template <typename Dummy>
        uint8_t out_cache_holder<Dummy>::data[(TOTAL_PIN_NUM + 7) / 8] = {};
        using out_cache = out_cache_holder<void>;

        inline bool get_cached_out(uint8_t pin){
            return (out_cache::data[pin >> 3] >> (pin & 0x07)) & 0x01;
        }
        inline void set_cached_out(uint8_t pin, bool high){
            if(high) out_cache::data[pin >> 3] |= static_cast<uint8_t>(1u << (pin & 0x07));
            else out_cache::data[pin >> 3] &= static_cast<uint8_t>(~(1u << (pin & 0x07)));
        }

        template <uint8_t pinnum,bool in_analog,typename T>
        void writedispatch(servotag,bool_constant<in_analog>,T angle){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_OUTPUT);
            servo_write<pinnum>(angle);
        }

        template <uint8_t pinnum,typename T>
        void writedispatch(outputtag,bool_constant<true>,T val){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_OUTPUT);
            static_assert(isanalog<pinnum>::value, PINSTREAM_MSG_ANALOG_ONLY);
            ensure_pwm_mode<pinnum>();
            analogWrite(pinnum,val);
        }

        template <uint8_t pinnum,typename T>
        void writedispatch(outputtag,bool_constant<false>,T val){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_OUTPUT);
            detail::set_cached_out(pinnum, static_cast<bool>(val));
            ensure_pin_mode<pinnum>(pin_mode_state::output, OUTPUT);
            digitalWrite(pinnum,val);
        }

        template <uint8_t pinnum,bool in_analog,typename T>
        void writedispatch(pwmtag,bool_constant<in_analog>,T val){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_PWM);
            static_assert(ispwm<pinnum>::value, PINSTREAM_MSG_PWM_ONLY);
            ensure_pwm_mode<pinnum>();
            analogWrite(pinnum,val);
        }

        template <uint8_t pinnum,bool in_analog,typename T>
        void writedispatch(doutputtag,bool_constant<in_analog>,T val){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_OUTPUT);
            detail::set_cached_out(pinnum, static_cast<bool>(val));
            ensure_pin_mode<pinnum>(pin_mode_state::output, OUTPUT);
            digitalWrite(pinnum,val);
        }

        template <uint8_t pinnum, bool in_analog, typename T>
        void writedispatch(bitstag, bool_constant<in_analog>, T val){
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_OUTPUT);
            detail::set_cached_out(pinnum, static_cast<bool>(val));
            ensure_pin_mode<pinnum>(pin_mode_state::output, OUTPUT);
            digitalWrite(pinnum, static_cast<bool>(val) ? HIGH : LOW);
        }

        template <uint8_t pinnum,typename modetag,typename T>
        void writepin(T val){
            assert_valid_pin<pinnum>();
            if (getstate_const<pinnum>()!=state::good) return;
            using in_analog=bool_constant<isanalog<pinnum>::value||adconly<pinnum>::value>;
            writedispatch<pinnum>(modetag{},in_analog{},val);
        }

        template <uint8_t pinnum>
        void togglepin(){
            assert_valid_pin<pinnum>();
            static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_OUTPUT);
            if (getstate_const<pinnum>()!=state::good) return;
            bool next = !get_cached_out(pinnum);
            set_cached_out(pinnum, next);
            ensure_pin_mode<pinnum>(pin_mode_state::output, OUTPUT);
            digitalWrite(pinnum, next ? HIGH : LOW);
        }

        struct statechecker{state target;};

        // Safe array read: skip adconly pins when mode requires digital input
        template <typename modetag>
        struct requires_digital_pin{ static constexpr bool value = false; };
        template <> struct requires_digital_pin<dinputtag>{ static constexpr bool value = true; };
        template <> struct requires_digital_pin<pulluptag>{ static constexpr bool value = true; };
        template <> struct requires_digital_pin<bitstag>{ static constexpr bool value = true; };

        template <uint8_t pinnum,typename modetag,typename T>
        typename enable_if<(!pin_valid<pinnum>::value || pin_reserved<pinnum>::value || (adconly<pinnum>::value && requires_digital_pin<modetag>::value)),void>::type
        read_safe_impl(T&){}

        template <uint8_t pinnum,typename modetag,typename T>
        typename enable_if<(pin_valid<pinnum>::value && !pin_reserved<pinnum>::value && !(adconly<pinnum>::value && requires_digital_pin<modetag>::value)),void>::type
        read_safe_impl(T& out_val){
            if (getstate_const<pinnum>()==state::good)
                out_val=static_cast<T>(readpin_unchecked<pinnum,modetag>());
        }

        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx==N),void>::type
        read_array_impl(T(&)[N]){}

        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx<N),void>::type
        read_array_impl(T(&arr)[N]){
            read_safe_impl<idx,modetag>(arr[idx]);
            read_array_impl<idx+1,N,modetag>(arr);
        }

        template <uint8_t pinnum,typename modetag,typename T>
        typename enable_if<(!pin_valid<pinnum>::value || pin_reserved<pinnum>::value || adconly<pinnum>::value),void>::type
        write_safe_impl(T){}

        template <uint8_t pinnum,typename modetag,typename T>
        typename enable_if<(pin_valid<pinnum>::value && !pin_reserved<pinnum>::value && !adconly<pinnum>::value),void>::type
        write_safe_impl(T val){
            writepin<pinnum,modetag>(val);
        }

        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx==N),void>::type
        write_array_impl(const T(&)[N]){}

        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx<N),void>::type
        write_array_impl(const T (&arr)[N]){
            write_safe_impl<idx,modetag>(arr[idx]);
            write_array_impl<idx+1,N,modetag>(arr);
        }

        template <size_t idx,typename modetag,typename T>
        typename enable_if<(idx==TOTAL_PIN_NUM),void>::type
        write_all_impl(T){}

        template <size_t idx,typename modetag,typename T>
        typename enable_if<(idx<TOTAL_PIN_NUM),void>::type
        write_all_impl(T single_val){
            write_safe_impl<idx,modetag>(single_val);
            write_all_impl<idx+1,modetag>(single_val);
        }

        // Write adapter supporting both write(const char*, size_t) and write(const uint8_t*, size_t)
        template <typename Logger>
        auto write_bytes_impl(Logger& target, const char* data, size_t size, int)
            -> decltype(target.write(data, size), void()){
            target.write(data, size);
        }

        template <typename Logger>
        auto write_bytes_impl(Logger& target, const char* data, size_t size, long)
            -> decltype(target.write(reinterpret_cast<const uint8_t*>(data), size), void()){
            target.write(reinterpret_cast<const uint8_t*>(data), size);
        }

        template <typename Logger>
        void write_bytes(Logger& target, const char* data, size_t size){
            write_bytes_impl(target, data, size, 0);
        }

        template <typename Logger, typename = void>
        struct has_flush : bool_constant<false>{};

        template <typename Logger>
        struct has_flush<Logger, typename make_void<decltype(declval<Logger&>().flush())>::type> : bool_constant<true>{};

        template <typename Logger>
        typename enable_if<has_flush<Logger>::value, void>::type
        flush_logger(Logger& target){
            target.flush();
        }

        template <typename Logger>
        typename enable_if<!has_flush<Logger>::value, void>::type
        flush_logger(Logger&){}

        inline void format_long(char* buf, size_t buf_size, long val){
#if defined(__AVR__)
            (void)buf_size;
            ltoa(val, buf, 10);
#else
            snprintf(buf, buf_size, "%ld", val);
#endif
        }

        inline void format_ulong(char* buf, size_t buf_size, unsigned long val){
#if defined(__AVR__)
            (void)buf_size;
            ultoa(val, buf, 10);
#else
            snprintf(buf, buf_size, "%lu", val);
#endif
        }

        inline void format_double(char* buf, size_t buf_size, double val){
#if defined(__AVR__)
            (void)buf_size;
            dtostrf(val, 0, 6, buf);
#else
            snprintf(buf, buf_size, "%.6f", val);
#endif
        }

        // Kondo Kagaku ICS servo helpers & state storage (IDs 0..31)
        constexpr int ICS_MIN_POS = 3500;
        constexpr int ICS_CENTER_POS = 7500;
        constexpr int ICS_MAX_POS = 11500;
        constexpr uint8_t ICS_MAX_SERVOS = 32;

        template <typename Dummy>
        struct ics_state_holder{
            static uint8_t data[8]; // 32 * 2 bits = 64 bits = 8 bytes
        };

        template <typename Dummy>
        uint8_t ics_state_holder<Dummy>::data[8] = {};
        using ics_state = ics_state_holder<void>;

        inline state get_ics_state(uint8_t id){
            if(id >= ICS_MAX_SERVOS) return state::bad;
            uint8_t byte_idx = id >> 2;
            uint8_t bit_shift = (id & 0x03) << 1;
            return static_cast<state>((ics_state::data[byte_idx] >> bit_shift) & 0x03);
        }

        inline void set_ics_state(uint8_t id, state s){
            if(id >= ICS_MAX_SERVOS) return;
            uint8_t value = static_cast<uint8_t>(s);
            if(value > 0x03) return;
            uint8_t byte_idx = id >> 2;
            uint8_t bit_shift = (id & 0x03) << 1;
            ics_state::data[byte_idx] &= static_cast<uint8_t>(~(0x03 << bit_shift));
            ics_state::data[byte_idx] |= static_cast<uint8_t>(value << bit_shift);
        }

        inline int clamp_ics_pos(int pos){
            return pos < ICS_MIN_POS ? ICS_MIN_POS : (pos > ICS_MAX_POS ? ICS_MAX_POS : pos);
        }

        template <typename IcsBus>
        auto ics_get_pos_impl(IcsBus& bus, uint8_t id, int)
            -> decltype(bus.getPos(id)){
            return static_cast<int>(bus.getPos(id));
        }

        template <typename IcsBus>
        int ics_get_pos_impl(IcsBus&, uint8_t, long){
            return -1; // getPos() unsupported (ICS 3.5): report failure instead of calling setFree()
        }

        template <typename IcsBus>
        auto ics_set_spd_impl(IcsBus& bus, uint8_t id, uint8_t spd, int)
            -> decltype(bus.setSpd(id, spd), int{}){
            return static_cast<int>(bus.setSpd(id, spd));
        }

        template <typename IcsBus>
        int ics_set_spd_impl(IcsBus&, uint8_t, uint8_t, long){ return -1; }

        template <typename IcsBus>
        auto ics_set_cur_impl(IcsBus& bus, uint8_t id, uint8_t cur, int)
            -> decltype(bus.setCur(id, cur), int{}){
            return static_cast<int>(bus.setCur(id, cur));
        }

        template <typename IcsBus>
        int ics_set_cur_impl(IcsBus&, uint8_t, uint8_t, long){ return -1; }

        template <typename IcsBus>
        auto ics_set_strc_impl(IcsBus& bus, uint8_t id, uint8_t strc, int)
            -> decltype(bus.setStrc(id, strc), int{}){
            return static_cast<int>(bus.setStrc(id, strc));
        }

        template <typename IcsBus>
        int ics_set_strc_impl(IcsBus&, uint8_t, uint8_t, long){ return -1; }

        struct ics_vtable{
            int (*set_pos_fn)(void*, uint8_t, int);
            int (*get_pos_fn)(void*, uint8_t);
            int (*set_free_fn)(void*, uint8_t);
            int (*set_spd_fn)(void*, uint8_t, uint8_t);
            int (*set_cur_fn)(void*, uint8_t, uint8_t);
            int (*set_strc_fn)(void*, uint8_t, uint8_t);
        };

        template <typename Dummy>
        struct erased_ics_bus_holder{
            static void* instance;
            static const ics_vtable* vtable;
        };

        template <typename Dummy> void* erased_ics_bus_holder<Dummy>::instance = nullptr;
        template <typename Dummy> const ics_vtable* erased_ics_bus_holder<Dummy>::vtable = nullptr;
        using erased_ics_bus = erased_ics_bus_holder<void>;

        template <typename IcsBus>
        int ics_trampoline_set_pos(void* inst, uint8_t id, int pos){
            return static_cast<int>(static_cast<IcsBus*>(inst)->setPos(id, pos));
        }
        template <typename IcsBus>
        int ics_trampoline_get_pos(void* inst, uint8_t id){
            return ics_get_pos_impl(*static_cast<IcsBus*>(inst), id, 0);
        }
        template <typename IcsBus>
        int ics_trampoline_set_free(void* inst, uint8_t id){
            return static_cast<int>(static_cast<IcsBus*>(inst)->setFree(id));
        }
        template <typename IcsBus>
        int ics_trampoline_set_spd(void* inst, uint8_t id, uint8_t spd){
            return ics_set_spd_impl(*static_cast<IcsBus*>(inst), id, spd, 0);
        }
        template <typename IcsBus>
        int ics_trampoline_set_cur(void* inst, uint8_t id, uint8_t cur){
            return ics_set_cur_impl(*static_cast<IcsBus*>(inst), id, cur, 0);
        }
        template <typename IcsBus>
        int ics_trampoline_set_strc(void* inst, uint8_t id, uint8_t strc){
            return ics_set_strc_impl(*static_cast<IcsBus*>(inst), id, strc, 0);
        }
    } // namespace detail

    template <uint8_t pinnum,typename modetag>
    struct PinStream{
        explicit operator bool() const{
            return detail::getstate(pinnum)==state::good;
        }
        // ServoEaser backend only: drive the easing from loop().
        void update() const{
            detail::servo_update<pinnum>(modetag{});
        }
    };

    // Runtime pin stream returned by `any(pin)` (1.3.0). The pin number
    // is a runtime value (board pin numbering: GPIO number on ESP32 /
    // XIAO / ESP32-P4, Arduino pin number elsewhere). Invalid, protected
    // or reserved pins set state::fail and never touch the hardware,
    // matching the sticky good/fail vocabulary of the other Stream
    // libraries. Only instantiated when used, so unused code pays
    // nothing. servo::any(pin) is intentionally not supported (servo
    // holders are per compile-time pin); use a compile-time pin or
    // Servostream for runtime-selected servos.
    template <typename modetag>
    struct RuntimePinStream{
        uint8_t pin;
        explicit RuntimePinStream(uint8_t p) : pin(p){}
        explicit operator bool() const{
            return detail::runtime_pin_usable(pin) &&
                   detail::getstate(pin)==state::good;
        }
        bool good() const{ return static_cast<bool>(*this); }
        bool fail() const{ return !good(); }
    };

    template <typename modetag>
    struct PinStream<255,modetag>{
        RuntimePinStream<modetag> operator()(uint8_t pin) const{
            return RuntimePinStream<modetag>(pin);
        }
    };

    namespace detail{
        // Returns false (and sets fail) when the runtime pin must not
        // be touched: out of range, protected, reserved, already in a
        // non-good state, or incompatible with the mode.
        template <typename modetag>
        bool runtime_pin_check_write(uint8_t pin){
            if(!runtime_pin_usable(pin)){
                if(pin < TOTAL_PIN_NUM) setstate(pin, state::fail);
                return false;
            }
            if(getstate(pin) != state::good) return false;
            return true;
        }
        template <typename modetag>
        bool runtime_pin_check_read(uint8_t pin){
            return runtime_pin_check_write<modetag>(pin);
        }
    } // namespace detail

    // Runtime pin write: doutput::any(pin) << HIGH, pwm::any(pin) << v,
    // output::any(pin) << v (analog pins use analogWrite, as output::dX
    // does), bits::any(pin) << bool.
    template <typename T>
    RuntimePinStream<detail::doutputtag> operator<<(
            RuntimePinStream<detail::doutputtag> stream, T val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_write<detail::doutputtag>(pin)){
            if(adc_only(pin)){
                detail::setstate(pin, state::fail);
            }else{
                detail::set_cached_out(pin, static_cast<bool>(val));
                detail::ensure_pin_mode(pin, detail::pin_mode_state::output, OUTPUT);
                digitalWrite(pin, val);
            }
        }
        return stream;
    }
    template <typename T>
    RuntimePinStream<detail::bitstag> operator<<(
            RuntimePinStream<detail::bitstag> stream, T val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_write<detail::bitstag>(pin)){
            if(adc_only(pin)){
                detail::setstate(pin, state::fail);
            }else{
                detail::set_cached_out(pin, static_cast<bool>(val));
                detail::ensure_pin_mode(pin, detail::pin_mode_state::output, OUTPUT);
                digitalWrite(pin, static_cast<bool>(val) ? HIGH : LOW);
            }
        }
        return stream;
    }
    template <typename T>
    RuntimePinStream<detail::pwmtag> operator<<(
            RuntimePinStream<detail::pwmtag> stream, T val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_write<detail::pwmtag>(pin)){
            if(adc_only(pin) || !is_pwm(pin)){
                detail::setstate(pin, state::fail);
            }else{
                detail::ensure_pwm_mode_runtime(pin);
                analogWrite(pin, val);
            }
        }
        return stream;
    }
    template <typename T>
    RuntimePinStream<detail::outputtag> operator<<(
            RuntimePinStream<detail::outputtag> stream, T val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_write<detail::outputtag>(pin)){
            if(adc_only(pin)){
                detail::setstate(pin, state::fail);
            }else if(is_analog(pin)){
                detail::ensure_pwm_mode_runtime(pin);
                analogWrite(pin, val);
            }else{
                detail::set_cached_out(pin, static_cast<bool>(val));
                detail::ensure_pin_mode(pin, detail::pin_mode_state::output, OUTPUT);
                digitalWrite(pin, val);
            }
        }
        return stream;
    }
    // servo::any(pin) is not supported (see RuntimePinStream note).
    template <typename T>
    RuntimePinStream<detail::servotag> operator<<(
            RuntimePinStream<detail::servotag> stream, T){
        if(stream.pin < TOTAL_PIN_NUM)
            detail::setstate(stream.pin, state::fail);
        return stream;
    }

    // Runtime pin read: input::any(pin) >> v (analog pins analogRead),
    // dinput::any(pin) / pullup::any(pin) / bits::any(pin) >> v.
    template <typename T>
    RuntimePinStream<detail::inputtag> operator>>(
            RuntimePinStream<detail::inputtag> stream, T& out_val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_read<detail::inputtag>(pin)){
            detail::ensure_pin_mode(pin, detail::pin_mode_state::input, INPUT);
            out_val = static_cast<T>((is_analog(pin) || adc_only(pin))
                ? analogRead(pin) : digitalRead(pin));
        }
        return stream;
    }
    template <typename T>
    RuntimePinStream<detail::dinputtag> operator>>(
            RuntimePinStream<detail::dinputtag> stream, T& out_val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_read<detail::dinputtag>(pin)){
            if(adc_only(pin)){
                detail::setstate(pin, state::fail);
            }else{
                detail::ensure_pin_mode(pin, detail::pin_mode_state::input, INPUT);
                out_val = static_cast<T>(digitalRead(pin));
            }
        }
        return stream;
    }
    template <typename T>
    RuntimePinStream<detail::pulluptag> operator>>(
            RuntimePinStream<detail::pulluptag> stream, T& out_val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_read<detail::pulluptag>(pin)){
            if(adc_only(pin)){
                detail::setstate(pin, state::fail);
            }else{
                detail::ensure_pin_mode(pin, detail::pin_mode_state::pullup, INPUT_PULLUP);
                out_val = static_cast<T>(digitalRead(pin));
            }
        }
        return stream;
    }
    template <typename T>
    RuntimePinStream<detail::bitstag> operator>>(
            RuntimePinStream<detail::bitstag> stream, T& out_val){
        const uint8_t pin = stream.pin;
        if(detail::runtime_pin_check_read<detail::bitstag>(pin)){
            if(adc_only(pin)){
                detail::setstate(pin, state::fail);
            }else{
                detail::ensure_pin_mode(pin, detail::pin_mode_state::input, INPUT);
                out_val = static_cast<T>(digitalRead(pin) == HIGH);
            }
        }
        return stream;
    }

    template <typename modetag>
    RuntimePinStream<modetag> clear(RuntimePinStream<modetag> stream){
        if(stream.pin < TOTAL_PIN_NUM)
            detail::setstate(stream.pin, state::good);
        return stream;
    }
    template <typename modetag>
    bool operator!(RuntimePinStream<modetag> stream){
        return !static_cast<bool>(stream);
    }
    template <typename modetag>
    bool operator>>(detail::statechecker checker,
                    RuntimePinStream<modetag> stream){
        if(stream.pin >= TOTAL_PIN_NUM) return checker.target == state::bad;
        return detail::getstate(stream.pin)==checker.target;
    }

    // ---- Servo backend extension helpers ----
    // Each helper works only with the backend noted; using it with any
    // other backend is a static_assert. Backend selection is evaluated
    // here, at the call site, like servo:: writes.
    namespace detail{
        template <uint8_t pinnum, int Id>
        void servo_ext_unsupported(servo_backend_tag<Id>){
            static_assert(dependent_false<servo_backend_tag<Id>>::value,
                          PINSTREAM_MSG_SERVO_EXT_UNSUPPORTED);
        }

        // VarSpeedServo: write(angle, speed, wait)
        template <uint8_t pinnum>
        void servo_write_speed_backend(int angle, uint8_t speed, bool wait,
                                       servo_backend_tag<2>){
            if (ensure_servo_attached<pinnum, ::VarSpeedServo>()){
                servo_holder<pinnum, ::VarSpeedServo>::servo.write(angle, speed, wait);
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_write_speed_backend(int, uint8_t, bool, servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
        }

        // VarSpeedServo / ServoEasing: stop()
        template <uint8_t pinnum>
        void servo_stop_backend(servo_backend_tag<2>){
            if (ensure_servo_attached<pinnum, ::VarSpeedServo>()){
                servo_holder<pinnum, ::VarSpeedServo>::servo.stop();
            }
        }
        template <uint8_t pinnum>
        void servo_stop_backend(servo_backend_tag<3>){
            if (ensure_servo_attached<pinnum, ::ServoEasing>()){
                servo_holder<pinnum, ::ServoEasing>::servo.stop();
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_stop_backend(servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
        }

        // ServoEasing: setSpeed / setEasingType / easeTo / startEaseTo
        template <uint8_t pinnum>
        void servo_set_speed_backend(int degrees_per_second, servo_backend_tag<3>){
            if (ensure_servo_attached<pinnum, ::ServoEasing>()){
                servo_holder<pinnum, ::ServoEasing>::servo.setSpeed(
                    static_cast<uint_fast16_t>(degrees_per_second));
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_set_speed_backend(int, servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
        }

        template <uint8_t pinnum>
        void servo_set_easing_type_backend(int easing_type, servo_backend_tag<3>){
            if (ensure_servo_attached<pinnum, ::ServoEasing>()){
                servo_holder<pinnum, ::ServoEasing>::servo.setEasingType(
                    static_cast<uint_fast8_t>(easing_type));
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_set_easing_type_backend(int, servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
        }

        template <uint8_t pinnum>
        void servo_ease_to_backend(int angle, int speed, bool use_speed,
                                   servo_backend_tag<3>){
            if (ensure_servo_attached<pinnum, ::ServoEasing>()){
                if (use_speed){
                    servo_holder<pinnum, ::ServoEasing>::servo.easeTo(
                        angle, static_cast<uint_fast16_t>(speed));
                }else{
                    servo_holder<pinnum, ::ServoEasing>::servo.easeTo(angle);
                }
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_ease_to_backend(int, int, bool, servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
        }

        template <uint8_t pinnum>
        void servo_start_ease_to_backend(int angle, int speed, bool use_speed,
                                         servo_backend_tag<3>){
            if (ensure_servo_attached<pinnum, ::ServoEasing>()){
                if (use_speed){
                    servo_holder<pinnum, ::ServoEasing>::servo.startEaseTo(
                        angle, static_cast<uint_fast16_t>(speed));
                }else{
                    servo_holder<pinnum, ::ServoEasing>::servo.startEaseTo(angle);
                }
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_start_ease_to_backend(int, int, bool, servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
        }

        // Duration-based eased move: ServoEaser easeTo(angle, dur_ms),
        // ServoEasing easeToD(angle, dur_ms). ServoEaser additionally
        // needs servo::dX.update() called from loop().
        template <uint8_t pinnum>
        void servo_ease_to_duration_backend(int angle, unsigned long dur_ms,
                                            servo_backend_tag<4>){
            if (ensure_servo_easer_attached<pinnum>()){
                servo_easer_holder<pinnum>::easer.easeTo(
                    angle, static_cast<int>(dur_ms));
            }
        }
        template <uint8_t pinnum>
        void servo_ease_to_duration_backend(int angle, unsigned long dur_ms,
                                            servo_backend_tag<3>){
            if (ensure_servo_attached<pinnum, ::ServoEasing>()){
                servo_holder<pinnum, ::ServoEasing>::servo.easeToD(
                    angle, static_cast<uint32_t>(dur_ms));
            }
        }
        template <uint8_t pinnum, int Id>
        void servo_ease_to_duration_backend(int, unsigned long,
                                            servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
        }

        // VarSpeedServo / ServoEasing: isMoving() (no attach side effect)
        template <uint8_t pinnum>
        bool servo_is_moving_backend(servo_backend_tag<2>){
            servo_board_supported<::VarSpeedServo, servo_backend_tag<pinnum>>::check();
            return servo_holder<pinnum, ::VarSpeedServo>::attached &&
                   servo_holder<pinnum, ::VarSpeedServo>::servo.isMoving();
        }
        template <uint8_t pinnum>
        bool servo_is_moving_backend(servo_backend_tag<3>){
            return servo_holder<pinnum, ::ServoEasing>::attached &&
                   servo_holder<pinnum, ::ServoEasing>::servo.isMoving();
        }
        template <uint8_t pinnum, int Id>
        bool servo_is_moving_backend(servo_backend_tag<Id>){
            servo_ext_unsupported<pinnum>(servo_backend_tag<Id>{});
            return false;
        }
    } // namespace detail

    template <uint8_t pinnum>
    void servo_write_speed(PinStream<pinnum,detail::servotag>, int angle,
                           uint8_t speed, bool wait = false){
        detail::servo_write_speed_backend<pinnum>(angle, speed, wait,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_stop(PinStream<pinnum,detail::servotag>){
        detail::servo_stop_backend<pinnum>(
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_set_speed(PinStream<pinnum,detail::servotag>,
                         int degrees_per_second){
        detail::servo_set_speed_backend<pinnum>(degrees_per_second,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_set_easing_type(PinStream<pinnum,detail::servotag>,
                               int easing_type){
        detail::servo_set_easing_type_backend<pinnum>(easing_type,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_ease_to(PinStream<pinnum,detail::servotag>, int angle){
        detail::servo_ease_to_backend<pinnum>(angle, 0, false,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_ease_to(PinStream<pinnum,detail::servotag>, int angle, int speed){
        detail::servo_ease_to_backend<pinnum>(angle, speed, true,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_start_ease_to(PinStream<pinnum,detail::servotag>, int angle){
        detail::servo_start_ease_to_backend<pinnum>(angle, 0, false,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_start_ease_to(PinStream<pinnum,detail::servotag>, int angle,
                             int speed){
        detail::servo_start_ease_to_backend<pinnum>(angle, speed, true,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    void servo_ease_to_duration(PinStream<pinnum,detail::servotag>, int angle,
                                unsigned long dur_ms){
        detail::servo_ease_to_duration_backend<pinnum>(angle, dur_ms,
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }

    template <uint8_t pinnum>
    bool servo_is_moving(PinStream<pinnum,detail::servotag>){
        return detail::servo_is_moving_backend<pinnum>(
            detail::servo_backend_tag<detail::servo_backend_selection<detail::servo_backend_tag<pinnum>>::id>{});
    }


    template <uint8_t pinnum>
    struct defaultmode{
        explicit operator bool() const{
            return detail::getstate(pinnum)==state::good;
        }
    };

    // Log manipulators
    struct endl_t{};
    struct flush_t{};
    constexpr endl_t endl{};
    constexpr flush_t flush{};

    // Non-pointer (reference/template) log stream
    template <typename Logger,uint8_t streamid=detail::clog>
    struct logstream{
        Logger& target;

        explicit logstream(Logger& logger) : target(logger){}

        explicit operator bool() const{
            return detail::getstate(streamid)==state::good;
        }

        logstream& operator<<(const char* str){
            if(str==nullptr){
                detail::setstate(streamid,state::fail);
                return *this;
            }
            if(detail::getstate(streamid)!=state::good) return *this;
            detail::write_bytes(target, str, strlen(str));
            return *this;
        }

        logstream& operator<<(char c){
            if(detail::getstate(streamid)!=state::good) return *this;
            detail::write_bytes(target, &c, 1);
            return *this;
        }

        logstream& operator<<(int val){return *this << static_cast<long>(val);}
        logstream& operator<<(unsigned int val){return *this << static_cast<unsigned long>(val);}

        logstream& operator<<(long val){
            if(detail::getstate(streamid)!=state::good) return *this;
            char buf[24];
            detail::format_long(buf, sizeof(buf), val);
            detail::write_bytes(target, buf, strlen(buf));
            return *this;
        }

        logstream& operator<<(unsigned long val){
            if(detail::getstate(streamid)!=state::good) return *this;
            char buf[24];
            detail::format_ulong(buf, sizeof(buf), val);
            detail::write_bytes(target, buf, strlen(buf));
            return *this;
        }

        logstream& operator<<(double val){
            if(detail::getstate(streamid)!=state::good) return *this;
            char buf[32];
            detail::format_double(buf, sizeof(buf), val);
            detail::write_bytes(target, buf, strlen(buf));
            return *this;
        }

        logstream& operator<<(float val){
            return *this << static_cast<double>(val);
        }

        logstream& operator<<(bool val){
            return *this << (val ? "true" : "false");
        }

        logstream& operator<<(endl_t){
            *this << '\n';
            detail::flush_logger(target);
            return *this;
        }

        logstream& operator<<(flush_t){
            if(detail::getstate(streamid)==state::good){
                detail::flush_logger(target);
            }
            return *this;
        }
    };

    template <typename Logger>
    logstream<Logger, detail::clog> make_clog(Logger& logger){
        return logstream<Logger, detail::clog>(logger);
    }

    template <typename Logger>
    logstream<Logger, detail::cerr> make_cerr(Logger& logger){
        return logstream<Logger, detail::cerr>(logger);
    }

    // Type-erased (pointer-based) log stream
    template <uint8_t streamid>
    struct erasedlogger{
        static void* instance;
        static void(*write_fn)(void*, const char*, size_t);
        static void(*flush_fn)(void*);

        template <typename Logger>
        static void trampoline_write(void* inst, const char* data, size_t size){
            detail::write_bytes(*static_cast<Logger*>(inst), data, size);
        }

        template <typename Logger>
        static void trampoline_flush(void* inst){
            detail::flush_logger(*static_cast<Logger*>(inst));
        }

        template <typename Logger>
        void bind(Logger& logger){
            instance = static_cast<void*>(&logger);
            write_fn = &trampoline_write<Logger>;
            flush_fn = &trampoline_flush<Logger>;
            detail::setstate(streamid, state::good);
        }

        template <typename Logger>
        void bind(Logger* logger){
            if(logger == nullptr){
                unbind();
                detail::setstate(streamid, state::fail);
                return;
            }
            bind(*logger);
        }

        void unbind(){
            instance = nullptr;
            write_fn = nullptr;
            flush_fn = nullptr;
        }

        bool is_bound() const{
            return instance != nullptr && write_fn != nullptr;
        }

        explicit operator bool() const{
            return is_bound() && detail::getstate(streamid) == state::good;
        }

        void write(const char* data, size_t size){
            if(data == nullptr || !is_bound()){
                detail::setstate(streamid, state::fail);
                return;
            }
            if(detail::getstate(streamid) != state::good) return;
            write_fn(instance, data, size);
        }

        erasedlogger& operator<<(const char* str){
            if(str == nullptr){
                detail::setstate(streamid, state::fail);
                return *this;
            }
            write(str, strlen(str));
            return *this;
        }

        erasedlogger& operator<<(char c){
            write(&c, 1);
            return *this;
        }

        erasedlogger& operator<<(int val){return *this << static_cast<long>(val);}
        erasedlogger& operator<<(unsigned int val){return *this << static_cast<unsigned long>(val);}

        erasedlogger& operator<<(long val){
            if(detail::getstate(streamid) != state::good || !is_bound()){
                if(!is_bound()) detail::setstate(streamid, state::fail);
                return *this;
            }
            char buf[24];
            detail::format_long(buf, sizeof(buf), val);
            write(buf, strlen(buf));
            return *this;
        }

        erasedlogger& operator<<(unsigned long val){
            if(detail::getstate(streamid) != state::good || !is_bound()){
                if(!is_bound()) detail::setstate(streamid, state::fail);
                return *this;
            }
            char buf[24];
            detail::format_ulong(buf, sizeof(buf), val);
            write(buf, strlen(buf));
            return *this;
        }

        erasedlogger& operator<<(double val){
            if(detail::getstate(streamid) != state::good || !is_bound()){
                if(!is_bound()) detail::setstate(streamid, state::fail);
                return *this;
            }
            char buf[32];
            detail::format_double(buf, sizeof(buf), val);
            write(buf, strlen(buf));
            return *this;
        }

        erasedlogger& operator<<(float val){
            return *this << static_cast<double>(val);
        }

        erasedlogger& operator<<(bool val){
            return *this << (val ? "true" : "false");
        }

        erasedlogger& operator<<(endl_t){
            *this << '\n';
            if(flush_fn != nullptr && instance != nullptr && detail::getstate(streamid) == state::good){
                flush_fn(instance);
            }
            return *this;
        }

        erasedlogger& operator<<(flush_t){
            if(flush_fn != nullptr && instance != nullptr && detail::getstate(streamid) == state::good){
                flush_fn(instance);
            }
            return *this;
        }
    };

    template <uint8_t streamid>
    void* erasedlogger<streamid>::instance = nullptr;

    template <uint8_t streamid>
    void(*erasedlogger<streamid>::write_fn)(void*, const char*, size_t) = nullptr;

    template <uint8_t streamid>
    void(*erasedlogger<streamid>::flush_fn)(void*) = nullptr;

    static erasedlogger<detail::clog> clog;
    static erasedlogger<detail::cerr> cerr;

    template <typename Logger>
    void set_clog(Logger& logger){ clog.bind(logger); }

    template <typename Logger>
    void set_clog(Logger* logger){ clog.bind(logger); }

    template <typename Logger>
    void set_cerr(Logger& logger){ cerr.bind(logger); }

    template <typename Logger>
    void set_cerr(Logger* logger){ cerr.bind(logger); }

    // Kondo Kagaku ICS Servo Stream Support
    struct ics_free_t{};
    constexpr ics_free_t ics_free{};

    struct ics_spd{ uint8_t value; explicit ics_spd(uint8_t v) : value(v){} };
    struct ics_cur{ uint8_t value; explicit ics_cur(uint8_t v) : value(v){} };
    struct ics_strc{ uint8_t value; explicit ics_strc(uint8_t v) : value(v){} };
    struct ics_pos{ int value; };

    inline ics_pos ics_deg(float deg){
        long p = static_cast<long>(detail::ICS_CENTER_POS + (deg * 8000.0f / 270.0f));
        return ics_pos{detail::clamp_ics_pos(static_cast<int>(p))};
    }

    inline ics_pos ics_deg270(float deg){
        return ics_deg(deg - 135.0f);
    }

    template <uint8_t servo_id>
    struct IcsServoStream{
        static_assert(servo_id < detail::ICS_MAX_SERVOS, PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE);

        explicit operator bool() const{
            return detail::erased_ics_bus::instance != nullptr &&
                   detail::get_ics_state(servo_id) == state::good;
        }
    };

    template <>
    struct IcsServoStream<255>{};

    template <uint8_t servo_id>
    bool operator!(IcsServoStream<servo_id> s){
        return !static_cast<bool>(s);
    }

    inline bool operator!(IcsServoStream<255>) = delete;

    template <uint8_t servo_id>
    IcsServoStream<servo_id> clear(IcsServoStream<servo_id> s){
        detail::set_ics_state(servo_id, state::good);
        return s;
    }

    template <uint8_t servo_id>
    IcsServoStream<servo_id> setstate(IcsServoStream<servo_id> s, state st){
        detail::set_ics_state(servo_id, st);
        return s;
    }

    template <uint8_t servo_id>
    bool operator>>(detail::statechecker checker, IcsServoStream<servo_id>){
        return detail::get_ics_state(servo_id) == checker.target;
    }

    inline bool operator>>(detail::statechecker, IcsServoStream<255>) = delete;

    template <uint8_t servo_id>
    IcsServoStream<servo_id> operator<<(IcsServoStream<servo_id> s, int pos){
        if(detail::get_ics_state(servo_id) != state::good) return s;
        if(detail::erased_ics_bus::instance == nullptr || detail::erased_ics_bus::vtable == nullptr){
            detail::set_ics_state(servo_id, state::fail);
            return s;
        }
        int res = detail::erased_ics_bus::vtable->set_pos_fn(detail::erased_ics_bus::instance, servo_id, detail::clamp_ics_pos(pos));
        if(res < 0) detail::set_ics_state(servo_id, state::fail);
        return s;
    }

    template <uint8_t servo_id>
    IcsServoStream<servo_id> operator<<(IcsServoStream<servo_id> s, ics_pos p){
        return s << p.value;
    }

    template <uint8_t servo_id>
    IcsServoStream<servo_id> operator<<(IcsServoStream<servo_id> s, ics_free_t){
        if(detail::get_ics_state(servo_id) != state::good) return s;
        if(detail::erased_ics_bus::instance == nullptr || detail::erased_ics_bus::vtable == nullptr){
            detail::set_ics_state(servo_id, state::fail);
            return s;
        }
        int res = detail::erased_ics_bus::vtable->set_free_fn(detail::erased_ics_bus::instance, servo_id);
        if(res < 0) detail::set_ics_state(servo_id, state::fail);
        return s;
    }

    template <uint8_t servo_id>
    IcsServoStream<servo_id> operator<<(IcsServoStream<servo_id> s, ics_spd spd){
        if(detail::get_ics_state(servo_id) != state::good) return s;
        if(detail::erased_ics_bus::instance == nullptr || detail::erased_ics_bus::vtable == nullptr){
            detail::set_ics_state(servo_id, state::fail);
            return s;
        }
        int res = detail::erased_ics_bus::vtable->set_spd_fn(detail::erased_ics_bus::instance, servo_id, spd.value);
        if(res < 0) detail::set_ics_state(servo_id, state::fail);
        return s;
    }

    template <uint8_t servo_id>
    IcsServoStream<servo_id> operator<<(IcsServoStream<servo_id> s, ics_cur cur){
        if(detail::get_ics_state(servo_id) != state::good) return s;
        if(detail::erased_ics_bus::instance == nullptr || detail::erased_ics_bus::vtable == nullptr){
            detail::set_ics_state(servo_id, state::fail);
            return s;
        }
        int res = detail::erased_ics_bus::vtable->set_cur_fn(detail::erased_ics_bus::instance, servo_id, cur.value);
        if(res < 0) detail::set_ics_state(servo_id, state::fail);
        return s;
    }

    template <uint8_t servo_id>
    IcsServoStream<servo_id> operator<<(IcsServoStream<servo_id> s, ics_strc strc){
        if(detail::get_ics_state(servo_id) != state::good) return s;
        if(detail::erased_ics_bus::instance == nullptr || detail::erased_ics_bus::vtable == nullptr){
            detail::set_ics_state(servo_id, state::fail);
            return s;
        }
        int res = detail::erased_ics_bus::vtable->set_strc_fn(detail::erased_ics_bus::instance, servo_id, strc.value);
        if(res < 0) detail::set_ics_state(servo_id, state::fail);
        return s;
    }

    template <uint8_t servo_id, typename T>
    IcsServoStream<servo_id> operator>>(IcsServoStream<servo_id> s, T& out_pos){
        if(detail::get_ics_state(servo_id) != state::good) return s;
        if(detail::erased_ics_bus::instance == nullptr || detail::erased_ics_bus::vtable == nullptr){
            detail::set_ics_state(servo_id, state::fail);
            return s;
        }
        int res = detail::erased_ics_bus::vtable->get_pos_fn(detail::erased_ics_bus::instance, servo_id);
        if(res < 0){
            detail::set_ics_state(servo_id, state::fail);
            return s;
        }
        out_pos = static_cast<T>(res);
        return s;
    }

    // Bulk ICS operations via any (IDs 0..N-1)
    template <typename T, size_t N>
    IcsServoStream<255> operator<<(IcsServoStream<255> s, const T(&arr)[N]){
        static_assert(N > 0, PINSTREAM_MSG_ARRAY_SIZE_ZERO);
        static_assert(N <= detail::ICS_MAX_SERVOS, PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE);
        for(size_t i = 0; i < N; ++i){
            uint8_t id = static_cast<uint8_t>(i);
            if(detail::get_ics_state(id) == state::good &&
               detail::erased_ics_bus::instance != nullptr &&
               detail::erased_ics_bus::vtable != nullptr){
                int res = detail::erased_ics_bus::vtable->set_pos_fn(
                    detail::erased_ics_bus::instance, id, detail::clamp_ics_pos(static_cast<int>(arr[i])));
                if(res < 0) detail::set_ics_state(id, state::fail);
            }
        }
        return s;
    }

    template <typename T, size_t N>
    IcsServoStream<255> operator>>(IcsServoStream<255> s, T(&arr)[N]){
        static_assert(N > 0, PINSTREAM_MSG_ARRAY_SIZE_ZERO);
        static_assert(N <= detail::ICS_MAX_SERVOS, PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE);
        for(size_t i = 0; i < N; ++i){
            uint8_t id = static_cast<uint8_t>(i);
            if(detail::get_ics_state(id) == state::good &&
               detail::erased_ics_bus::instance != nullptr &&
               detail::erased_ics_bus::vtable != nullptr){
                int res = detail::erased_ics_bus::vtable->get_pos_fn(detail::erased_ics_bus::instance, id);
                if(res < 0) detail::set_ics_state(id, state::fail);
                else arr[i] = static_cast<T>(res);
            }
        }
        return s;
    }

    // Non-pointer (template/reference) Kondo ICS bus wrapper
    template <typename IcsBus>
    struct ics_bus_stream{
        IcsBus& bus;
        explicit ics_bus_stream(IcsBus& b) : bus(b){}

        struct handle{
            IcsBus& bus;
            uint8_t id;

            handle& operator<<(int pos){
                if(id >= detail::ICS_MAX_SERVOS){
                    return *this;
                }
                if(detail::get_ics_state(id) != state::good) return *this;
                int res = static_cast<int>(bus.setPos(id, detail::clamp_ics_pos(pos)));
                if(res < 0) detail::set_ics_state(id, state::fail);
                return *this;
            }

            handle& operator<<(ics_pos p){
                return *this << p.value;
            }

            explicit operator bool() const{
                return id < detail::ICS_MAX_SERVOS && detail::get_ics_state(id) == state::good;
            }
            bool operator!() const{
                return id >= detail::ICS_MAX_SERVOS || detail::get_ics_state(id) != state::good;
            }

            handle& operator<<(ics_free_t){
                if(id < detail::ICS_MAX_SERVOS && detail::get_ics_state(id) == state::good){
                    int res = static_cast<int>(bus.setFree(id));
                    if(res < 0) detail::set_ics_state(id, state::fail);
                }
                return *this;
            }

            handle& operator<<(ics_spd spd){
                if(id < detail::ICS_MAX_SERVOS && detail::get_ics_state(id) == state::good){
                    int res = detail::ics_set_spd_impl(bus, id, spd.value, 0);
                    if(res < 0) detail::set_ics_state(id, state::fail);
                }
                return *this;
            }

            handle& operator<<(ics_cur cur){
                if(id < detail::ICS_MAX_SERVOS && detail::get_ics_state(id) == state::good){
                    int res = detail::ics_set_cur_impl(bus, id, cur.value, 0);
                    if(res < 0) detail::set_ics_state(id, state::fail);
                }
                return *this;
            }

            handle& operator<<(ics_strc strc){
                if(id < detail::ICS_MAX_SERVOS && detail::get_ics_state(id) == state::good){
                    int res = detail::ics_set_strc_impl(bus, id, strc.value, 0);
                    if(res < 0) detail::set_ics_state(id, state::fail);
                }
                return *this;
            }

            template <typename T>
            handle& operator>>(T& out_pos){
                if(id < detail::ICS_MAX_SERVOS && detail::get_ics_state(id) == state::good){
                    int res = detail::ics_get_pos_impl(bus, id, 0);
                    if(res < 0) detail::set_ics_state(id, state::fail);
                    else out_pos = static_cast<T>(res);
                }
                return *this;
            }
        };

        handle operator[](uint8_t id){ return handle{bus, id}; }
        handle id(uint8_t servo_id){ return handle{bus, servo_id}; }
    };

    template <typename IcsBus>
    ics_bus_stream<IcsBus> make_kondo(IcsBus& bus){
        return ics_bus_stream<IcsBus>(bus);
    }

    // State operators
    template <uint8_t pinnum,typename modetag>
    bool operator!(PinStream<pinnum,modetag>){
        return detail::getstate(pinnum)!=state::good;
    }
    template <typename modetag>
    bool operator!(PinStream<255,modetag>) = delete;
    template <uint8_t pinnum>
    bool operator!(defaultmode<pinnum>){
        return detail::getstate(pinnum)!=state::good;
    }

    template <typename Logger, uint8_t streamid>
    bool operator!(const logstream<Logger, streamid>&){
        return detail::getstate(streamid)!=state::good;
    }

    template <uint8_t streamid>
    bool operator!(const erasedlogger<streamid>& l){
        return !l.is_bound() || detail::getstate(streamid)!=state::good;
    }

    // Bulk array operations (any)
    template <typename modetag,typename T,size_t N>
    PinStream<255,modetag> operator>>(PinStream<255,modetag> stream,T(&arr)[N]){
        static_assert(N>0, PINSTREAM_MSG_ARRAY_SIZE_ZERO);
        static_assert(N<=TOTAL_PIN_NUM, PINSTREAM_MSG_ARRAY_SIZE_EXCEEDED);
        detail::read_array_impl<0,N,modetag>(arr);
        return stream;
    }

    template <typename modetag,typename T,size_t N>
    PinStream<255,modetag> operator<<(PinStream<255,modetag> stream,const T(&arr)[N]){
        static_assert(detail::any_write_allowed<modetag>::value, PINSTREAM_MSG_BULK_NOT_ALLOWED);
        static_assert(N>0, PINSTREAM_MSG_ARRAY_SIZE_ZERO);
        static_assert(N<=TOTAL_PIN_NUM, PINSTREAM_MSG_ARRAY_SIZE_EXCEEDED);
        detail::write_array_impl<0,N,modetag>(arr);
        return stream;
    }

    template <typename modetag,typename T>
    PinStream<255,modetag> operator<<(PinStream<255,modetag> stream,T single_val){
        static_assert(detail::any_write_allowed<modetag>::value, PINSTREAM_MSG_BULK_NOT_ALLOWED);
        detail::write_all_impl<0,modetag>(single_val);
        return stream;
    }

    constexpr detail::statechecker good{state::good};
    constexpr detail::statechecker eof{state::eof};
    constexpr detail::statechecker fail{state::fail};
    constexpr detail::statechecker bad{state::bad};

    // State management functions
    template <uint8_t pinnum,typename modetag>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),PinStream<pinnum,modetag>>::type
    clear(PinStream<pinnum,modetag> stream){
        detail::setstate(pinnum,state::good);
        return stream;
    }

    template <uint8_t pinnum>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),defaultmode<pinnum>>::type
    clear(defaultmode<pinnum> stream){
        detail::setstate(pinnum,state::good);
        return stream;
    }

    template <uint8_t streamid>
    void clear(erasedlogger<streamid>&){
        detail::setstate(streamid,state::good);
    }

    inline void clear_all(){
        for(size_t i=0; i<STRAGE_SIZE; ++i){
            detail::strage::data[i]=0;
        }
    }

    inline void clear_all_ics(){
        for(size_t i=0; i<8; ++i){
            detail::ics_state::data[i]=0;
        }
    }

    // Forget the cached pinMode state (see pinMode cache in detail).
    // Call this after changing a pin mode outside Pinstream
    // (direct pinMode() / analogWrite() / Servo attach etc.), so the
    // next Pinstream operation re-issues pinMode() for that pin.
    // With no argument, all pins are forgotten.
    inline void forget_pinmode(){
        detail::forget_all_pin_modes();
    }

    inline void forget_pinmode(uint8_t pin){
        detail::forget_pin_mode(pin);
    }

    template <uint8_t pinnum,typename modetag>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),PinStream<pinnum,modetag>>::type
    setstate(PinStream<pinnum,modetag> stream,state s){
        detail::setstate(pinnum,s);
        return stream;
    }

    template <uint8_t pinnum>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),defaultmode<pinnum>>::type
    setstate(defaultmode<pinnum> stream,state s){
        detail::setstate(pinnum,s);
        return stream;
    }

    template <uint8_t streamid>
    void setstate(erasedlogger<streamid>&, state s){
        detail::setstate(streamid, s);
    }

    template <uint8_t pinnum,typename modetag>
    bool operator>>(detail::statechecker checker,PinStream<pinnum,modetag>){
        return detail::getstate(pinnum)==checker.target;
    }
    template <typename modetag>
    bool operator>>(detail::statechecker,PinStream<255,modetag>) = delete;

    template <uint8_t pinnum>
    bool operator>>(detail::statechecker checker,defaultmode<pinnum>){
        return detail::getstate(pinnum)==checker.target;
    }

    template <uint8_t streamid>
    bool operator>>(detail::statechecker checker, const erasedlogger<streamid>&){
        return detail::getstate(streamid)==checker.target;
    }

    // Core PinStream << / >>
    template <uint8_t pinnum,typename modetag,typename T>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),PinStream<pinnum,modetag>>::type
    operator<<(PinStream<pinnum,modetag> stream,T val){
        detail::writepin<pinnum,modetag>(val);
        return stream;
    }

    template <uint8_t pinnum,typename modetag,typename T>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),PinStream<pinnum,modetag>>::type
    operator>>(PinStream<pinnum,modetag> stream,T& out_val){
        if (detail::getstate_const<pinnum>()==state::good)
            out_val=static_cast<T>(detail::readpin_unchecked<pinnum,modetag>());
        return stream;
    }

    // Defaultmode << / >>
    template <uint8_t pinnum,typename T>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),defaultmode<pinnum>>::type
    operator<<(defaultmode<pinnum> stream,T val){
        detail::writepin<pinnum,detail::outputtag>(val);
        return stream;
    }

    template <uint8_t pinnum,typename T>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM),defaultmode<pinnum>>::type
    operator>>(defaultmode<pinnum> stream,T& out_val){
        if(detail::getstate_const<pinnum>()==state::good)
            out_val=static_cast<T>(detail::readpin_unchecked<pinnum,detail::inputtag>());
        return stream;
    }

    // Direct pin-to-pin transfer (src >> dst)
    template <uint8_t src_pin, typename src_mode, uint8_t dst_pin, typename dst_mode>
    typename detail::enable_if<(src_pin<=MAX_PIN_NUM && dst_pin<=MAX_PIN_NUM), PinStream<dst_pin, dst_mode>>::type
    operator>>(PinStream<src_pin, src_mode>, PinStream<dst_pin, dst_mode> dst){
        if(detail::getstate_const<src_pin>()==state::good){
            dst << detail::readpin_unchecked<src_pin, src_mode>();
        }
        return dst;
    }

    template <uint8_t src_pin, uint8_t dst_pin>
    typename detail::enable_if<(src_pin<=MAX_PIN_NUM && dst_pin<=MAX_PIN_NUM), defaultmode<dst_pin>>::type
    operator>>(defaultmode<src_pin>, defaultmode<dst_pin> dst){
        if(detail::getstate_const<src_pin>()==state::good){
            dst << detail::readpin_unchecked<src_pin, detail::inputtag>();
        }
        return dst;
    }

    template <uint8_t src_pin, typename src_mode, uint8_t dst_pin>
    typename detail::enable_if<(src_pin<=MAX_PIN_NUM && dst_pin<=MAX_PIN_NUM), defaultmode<dst_pin>>::type
    operator>>(PinStream<src_pin, src_mode>, defaultmode<dst_pin> dst){
        if(detail::getstate_const<src_pin>()==state::good){
            dst << detail::readpin_unchecked<src_pin, src_mode>();
        }
        return dst;
    }

    template <uint8_t src_pin, uint8_t dst_pin, typename dst_mode>
    typename detail::enable_if<(src_pin<=MAX_PIN_NUM && dst_pin<=MAX_PIN_NUM), PinStream<dst_pin, dst_mode>>::type
    operator>>(defaultmode<src_pin>, PinStream<dst_pin, dst_mode> dst){
        if(detail::getstate_const<src_pin>()==state::good){
            dst << detail::readpin_unchecked<src_pin, detail::inputtag>();
        }
        return dst;
    }

    // Pin extensions: toggle, pulse_in, multi-pin tie, and stream transform pipes
    struct toggle_pin_t{};
    constexpr toggle_pin_t toggle_pin{};

    template <uint8_t pinnum, typename modetag>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), PinStream<pinnum, modetag>>::type
    toggle(PinStream<pinnum, modetag> stream){
        detail::togglepin<pinnum>();
        return stream;
    }

    template <uint8_t pinnum>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), defaultmode<pinnum>>::type
    toggle(defaultmode<pinnum> stream){
        detail::togglepin<pinnum>();
        return stream;
    }

    template <uint8_t pinnum, typename modetag>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), PinStream<pinnum, modetag>>::type
    operator<<(PinStream<pinnum, modetag> stream, toggle_pin_t){
        detail::togglepin<pinnum>();
        return stream;
    }

    template <uint8_t pinnum>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), defaultmode<pinnum>>::type
    operator<<(defaultmode<pinnum> stream, toggle_pin_t){
        detail::togglepin<pinnum>();
        return stream;
    }

    template <uint8_t pinnum, typename modetag>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), PinStream<pinnum, modetag>>::type
    operator>>(PinStream<pinnum, modetag> stream, toggle_pin_t){
        detail::togglepin<pinnum>();
        return stream;
    }

    template <uint8_t pinnum>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), defaultmode<pinnum>>::type
    operator>>(defaultmode<pinnum> stream, toggle_pin_t){
        detail::togglepin<pinnum>();
        return stream;
    }

    constexpr toggle_pin_t toggle_op{};

    template <uint8_t pinnum, typename modetag>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), unsigned long>::type
    pulse_in(PinStream<pinnum, modetag>, uint8_t pulse_state, unsigned long timeout = 1000000UL){
        detail::assert_valid_pin<pinnum>();
        static_assert(!detail::adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT);
        if(detail::getstate(pinnum) != state::good) return 0;
        detail::ensure_pin_mode<pinnum>(detail::pin_mode_state::input, INPUT);
        return pulseIn(pinnum, pulse_state, timeout);
    }

    template <uint8_t pinnum>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), unsigned long>::type
    pulse_in(defaultmode<pinnum>, uint8_t pulse_state, unsigned long timeout = 1000000UL){
        detail::assert_valid_pin<pinnum>();
        static_assert(!detail::adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT);
        if(detail::getstate(pinnum) != state::good) return 0;
        detail::ensure_pin_mode<pinnum>(detail::pin_mode_state::input, INPUT);
        return pulseIn(pinnum, pulse_state, timeout);
    }

    // Stream transform pipes (supports `pin >> op >> var`, `op >> pin << val`, `pin << op << val`)
    template <typename Fn>
    struct pipe_op{
        Fn fn;
    };

    template <typename F1, typename F2>
    struct compose_fn{
        F1 f1;
        F2 f2;
        template <typename V>
        auto operator()(V x) const -> decltype(f2(f1(x))){
            return f2(f1(x));
        }
    };

    template <typename F1, typename F2>
    pipe_op<compose_fn<F1, F2>> operator>>(pipe_op<F1> a, pipe_op<F2> b){
        return pipe_op<compose_fn<F1, F2>>{compose_fn<F1, F2>{a.fn, b.fn}};
    }

    template <typename Fn>
    pipe_op<Fn> transform(Fn fn){
        return pipe_op<Fn>{fn};
    }

    struct map_range_fn{
        long in_min, in_max, out_min, out_max;

        static unsigned long long abs_diff_ull(long a, long b){
            // |a-b| always fits in unsigned long, so compute the
            // difference there first (32-bit on AVR) and only then widen.
            typedef unsigned long ulong;
            return (a >= b)
                ? static_cast<unsigned long long>(static_cast<ulong>(a) - static_cast<ulong>(b))
                : static_cast<unsigned long long>(static_cast<ulong>(b) - static_cast<ulong>(a));
        }

        static unsigned long long add_mod_carry(unsigned long long& rem, unsigned long long add, unsigned long long den){
            if(add >= den - rem){
                rem -= (den - add);
                return 1ULL;
            }
            rem += add;
            return 0ULL;
        }

        static unsigned long long mul_div_sat_ull(unsigned long long dx, unsigned long long dy, unsigned long long den){
            if(dx == 0ULL || dy == 0ULL) return 0ULL;
            // Fast path (1.0.700): typical ranges (e.g. ADC 0..1023 ->
            // PWM 0..255) fit in 32 bits, avoiding 64-bit division
            // routines on AVR. Results are identical to the exact path.
            if(dx <= 0xFFFFULL && dy <= 0xFFFFULL){
                if(den > 0xFFFFFFFFULL) return 0ULL;
                return static_cast<unsigned long long>(
                    (static_cast<uint32_t>(dx) * static_cast<uint32_t>(dy)) /
                    static_cast<uint32_t>(den));
            }
            // Product of two 32-bit values always fits in 64 bits, so a
            // single 64-bit multiply/divide is exact here.
            if(dx <= 0xFFFFFFFFULL && dy <= 0xFFFFFFFFULL){
                return (dx * dy) / den;
            }
            const unsigned long long ull_max = ~0ULL;
            if(dx <= ull_max / dy){
                return (dx * dy) / den;
            }
            // Exact overflow-safe quotient/remainder decomposition (pure integer, no UB)
            unsigned long long q_dx = dx / den;
            unsigned long long r_dx = dx % den;
            if(q_dx > ull_max / dy) return ull_max;
            unsigned long long res = q_dx * dy;

            unsigned long long q_bit = 0ULL;
            unsigned long long r_bit = r_dx;
            unsigned long long cur_dy = dy;
            unsigned long long q_rem = 0ULL;
            unsigned long long r_rem = 0ULL;

            while(cur_dy != 0ULL){
                if(cur_dy & 1ULL){
                    if(q_bit > ull_max - q_rem) return ull_max;
                    q_rem += q_bit;
                    unsigned long long carry = add_mod_carry(r_rem, r_bit, den);
                    if(carry > ull_max - q_rem) return ull_max;
                    q_rem += carry;
                }
                cur_dy >>= 1;
                if(cur_dy != 0ULL){
                    if(q_bit > ull_max / 2ULL) return ull_max;
                    q_bit <<= 1;
                    q_bit += add_mod_carry(r_bit, r_bit, den);
                }
            }
            if(q_rem > ull_max - res) return ull_max;
            return res + q_rem;
        }

        long operator()(long x) const{
            if(in_max == in_min) return out_min;
            const bool neg_dx = (x < in_min);
            const bool neg_dy = (out_max < out_min);
            const bool neg_den = (in_max < in_min);
            const bool neg_res = ((neg_dx != neg_dy) != neg_den);

            const unsigned long long dx = abs_diff_ull(x, in_min);
            const unsigned long long dy = abs_diff_ull(out_max, out_min);
            const unsigned long long den = abs_diff_ull(in_max, in_min);
            const unsigned long long mag = mul_div_sat_ull(dx, dy, den);

            const long lmin = LONG_MIN;
            const long lmax = LONG_MAX;
            if(!neg_res){
                const unsigned long long head = abs_diff_ull(lmax, out_min);
                if(mag >= head) return lmax;
                return static_cast<long>(static_cast<unsigned long long>(out_min) + mag);
            } else {
                const unsigned long long head = abs_diff_ull(out_min, lmin);
                if(mag >= head) return lmin;
                return static_cast<long>(static_cast<unsigned long long>(out_min) - mag);
            }
        }
    };

    inline pipe_op<map_range_fn> map_range(long in_min, long in_max, long out_min, long out_max){
        return pipe_op<map_range_fn>{map_range_fn{in_min, in_max, out_min, out_max}};
    }

    template <typename T>
    struct clamp_fn{
        T min_v, max_v;
        T operator()(T x) const{
            return x < min_v ? min_v : (x > max_v ? max_v : x);
        }
    };

    template <typename T>
    pipe_op<clamp_fn<T>> clamp(T min_v, T max_v){
        return pipe_op<clamp_fn<T>>{clamp_fn<T>{min_v, max_v}};
    }

    template <typename Factor>
    struct scale_fn{
        Factor factor;
        template <typename V>
        auto operator()(V x) const -> decltype(x * factor){
            return x * factor;
        }
    };

    template <typename Factor>
    pipe_op<scale_fn<Factor>> scale(Factor factor){
        return pipe_op<scale_fn<Factor>>{scale_fn<Factor>{factor}};
    }

    struct invert_fn{
        template <typename V>
        int operator()(V x) const{
            return x ? 0 : 1;
        }
    };

    constexpr pipe_op<invert_fn> invert{invert_fn{}};

    template <typename T>
    struct threshold_fn{
        T th;
        int high_val;
        int low_val;
        template <typename V>
        int operator()(V x) const{
            return (x >= th) ? high_val : low_val;
        }
    };

    template <typename T>
    pipe_op<threshold_fn<T>> threshold(T th, int high_val = 1, int low_val = 0){
        return pipe_op<threshold_fn<T>>{threshold_fn<T>{th, high_val, low_val}};
    }

    struct is_odd_fn{
        template <typename V>
        int operator()(V x) const{
            return (static_cast<long>(x) & 1L) != 0 ? 1 : 0;
        }
    };

    struct is_even_fn{
        template <typename V>
        int operator()(V x) const{
            return (static_cast<long>(x) & 1L) == 0 ? 1 : 0;
        }
    };

    constexpr pipe_op<is_odd_fn> is_odd{is_odd_fn{}};
    constexpr pipe_op<is_even_fn> is_even{is_even_fn{}};

    template <typename Value>
    struct piped_value{
        Value value;
        template <typename T>
        typename detail::enable_if<!detail::is_const<T>::value, piped_value&>::type
        operator>>(T& out_val){
            out_val = static_cast<T>(value);
            return *this;
        }
        template <uint8_t dst_pin, typename dst_mode>
        typename detail::enable_if<(dst_pin <= MAX_PIN_NUM), PinStream<dst_pin, dst_mode>>::type
        operator>>(PinStream<dst_pin, dst_mode> dst) const{
            return dst << value;
        }
        template <uint8_t dst_pin>
        typename detail::enable_if<(dst_pin <= MAX_PIN_NUM), defaultmode<dst_pin>>::type
        operator>>(defaultmode<dst_pin> dst) const{
            return dst << value;
        }
        template <typename NextFn>
        auto operator>>(pipe_op<NextFn> op) const -> piped_value<decltype(op.fn(value))>{
            return piped_value<decltype(op.fn(value))>{op.fn(value)};
        }
    };

    template <typename Stream, typename Fn>
    struct piped_output{
        Stream stream;
        Fn fn;
        template <typename Val>
        Stream operator<<(Val val){
            return stream << fn(val);
        }
    };

    // Input: pin >> op >> var
    template <uint8_t pinnum, typename modetag, typename Fn>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), piped_value<decltype(detail::declval<Fn>()(int{}))>>::type
    operator>>(PinStream<pinnum, modetag>, pipe_op<Fn> op){
        int raw = (detail::getstate_const<pinnum>()==state::good) ? detail::readpin_unchecked<pinnum, modetag>() : 0;
        return piped_value<decltype(op.fn(raw))>{op.fn(raw)};
    }

    template <uint8_t pinnum, typename Fn>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), piped_value<decltype(detail::declval<Fn>()(int{}))>>::type
    operator>>(defaultmode<pinnum>, pipe_op<Fn> op){
        int raw = (detail::getstate_const<pinnum>()==state::good) ? detail::readpin_unchecked<pinnum, detail::inputtag>() : 0;
        return piped_value<decltype(op.fn(raw))>{op.fn(raw)};
    }

    // Output: (op >> pin) << val  and  (pin << op) << val
    template <uint8_t pinnum, typename modetag, typename Fn>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), piped_output<PinStream<pinnum, modetag>, Fn>>::type
    operator>>(pipe_op<Fn> op, PinStream<pinnum, modetag> stream){
        return piped_output<PinStream<pinnum, modetag>, Fn>{stream, op.fn};
    }

    template <uint8_t pinnum, typename Fn>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), piped_output<defaultmode<pinnum>, Fn>>::type
    operator>>(pipe_op<Fn> op, defaultmode<pinnum> stream){
        return piped_output<defaultmode<pinnum>, Fn>{stream, op.fn};
    }

    template <uint8_t pinnum, typename modetag, typename Fn>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), piped_output<PinStream<pinnum, modetag>, Fn>>::type
    operator<<(PinStream<pinnum, modetag> stream, pipe_op<Fn> op){
        return piped_output<PinStream<pinnum, modetag>, Fn>{stream, op.fn};
    }

    template <uint8_t pinnum, typename Fn>
    typename detail::enable_if<(pinnum<=MAX_PIN_NUM), piped_output<defaultmode<pinnum>, Fn>>::type
    operator<<(defaultmode<pinnum> stream, pipe_op<Fn> op){
        return piped_output<defaultmode<pinnum>, Fn>{stream, op.fn};
    }

    // Multi-pin group: pinstream::tie(p1, p2, ...)
    template <typename... Pins>
    struct pin_group;

    template <>
    struct pin_group<>{
        template <typename T>
        void write_all(T){}
        template <typename T, size_t N, size_t Idx = 0>
        void write_array(const T(&)[N]){}
        template <typename T, size_t N, size_t Idx = 0>
        void read_array(T(&)[N]){}
    };

    template <typename Head, typename... Tail>
    struct pin_group<Head, Tail...>{
        Head head;
        pin_group<Tail...> tail;

        explicit pin_group(Head h, Tail... t) : head(h), tail(t...){}

        template <typename T>
        void write_all(T val){
            head << val;
            tail.write_all(val);
        }

        template <typename T, size_t N, size_t Idx = 0>
        typename detail::enable_if<(Idx < N), void>::type
        write_array(const T(&arr)[N]){
            head << arr[Idx];
            tail.template write_array<T, N, Idx + 1>(arr);
        }

        template <typename T, size_t N, size_t Idx = 0>
        typename detail::enable_if<(Idx >= N), void>::type
        write_array(const T(&)[N]){}

        template <typename T, size_t N, size_t Idx = 0>
        typename detail::enable_if<(Idx < N), void>::type
        read_array(T(&arr)[N]){
            head >> arr[Idx];
            tail.template read_array<T, N, Idx + 1>(arr);
        }

        template <typename T, size_t N, size_t Idx = 0>
        typename detail::enable_if<(Idx >= N), void>::type
        read_array(T(&)[N]){}

        template <typename T>
        pin_group& operator<<(T val){
            write_all(val);
            return *this;
        }

        template <typename T, size_t N>
        pin_group& operator<<(const T(&arr)[N]){
            static_assert(N == 1 + sizeof...(Tail), PINSTREAM_MSG_TIE_SIZE_MISMATCH);
            write_array(arr);
            return *this;
        }

        template <typename T, size_t N>
        pin_group& operator>>(T(&arr)[N]){
            static_assert(N == 1 + sizeof...(Tail), PINSTREAM_MSG_TIE_SIZE_MISMATCH);
            read_array(arr);
            return *this;
        }
    };

    template <typename... Pins>
    pin_group<Pins...> tie(Pins... pins){
        return pin_group<Pins...>(pins...);
    }

    template <typename... Pins>
    pin_group<Pins...> t(Pins... pins){
        return pin_group<Pins...>(pins...);
    }

    // Pipe aliases inside pinstream::
    inline pipe_op<map_range_fn> maprange(long in_min, long in_max, long out_min, long out_max){
        return map_range(in_min, in_max, out_min, out_max);
    }
    template <typename T>
    pipe_op<clamp_fn<T>> range(T min_v, T max_v){ return clamp(min_v, max_v); }
    template <typename T>
    pipe_op<clamp_fn<T>> cp(T min_v, T max_v){ return clamp(min_v, max_v); }
    constexpr pipe_op<invert_fn> reverse{invert_fn{}};
    template <typename T>
    pipe_op<threshold_fn<T>> th(T threshold_val, int high_val = 1, int low_val = 0){
        return threshold(threshold_val, high_val, low_val);
    }
    constexpr pipe_op<is_odd_fn> isodd{is_odd_fn{}};
    constexpr pipe_op<is_odd_fn> odd{is_odd_fn{}};
    constexpr pipe_op<is_even_fn> iseven{is_even_fn{}};
    constexpr pipe_op<is_even_fn> even{is_even_fn{}};
    template <typename Fn>
    pipe_op<Fn> trans(Fn fn){ return transform(fn); }

    // Pulse stream helper tags & pending result
    namespace detail{
        struct pulse_input_tag{};
        struct pulse_dinput_tag{};
        struct pulse_pullup_tag{};

        template <uint8_t pinnum>
        struct pulse_pending{
            uint8_t pulse_state;
            uint8_t pin_mode;
            unsigned long timeout_us;
            bool executed;
            unsigned long result;

            pulse_pending(uint8_t st, uint8_t mode = INPUT, unsigned long to = 1000000UL)
                : pulse_state(st), pin_mode(mode), timeout_us(to), executed(false), result(0){}

            pulse_pending& operator>>(unsigned long to){
                timeout_us = to;
                return *this;
            }

            operator unsigned long(){
                if(!executed){
                    executed = true;
                    assert_valid_pin<pinnum>();
                    static_assert(!adconly<pinnum>::value, PINSTREAM_MSG_ADCONLY_DIGITAL_INPUT);
                    if(getstate_const<pinnum>() == state::good){
                        ensure_pin_mode(pinnum,
                            pin_mode == INPUT_PULLUP ? pin_mode_state::pullup
                                                     : pin_mode_state::input,
                            pin_mode);
                        result = pulseIn(pinnum, pulse_state, timeout_us);
                    } else {
                        result = 0;
                    }
                }
                return result;
            }
        };

        // Checker tags for good:: / eof:: / fail:: / bad::
        struct good_check_tag{ static constexpr state target = state::good; };
        struct eof_check_tag{ static constexpr state target = state::eof; };
        struct fail_check_tag{ static constexpr state target = state::fail; };
        struct bad_check_tag{ static constexpr state target = state::bad; };

        // Lazy Kondo trim & rotated mode storage (0 bytes RAM if unused)
        template <typename Dummy>
        struct ics_trim_holder{ static int16_t offsets[ICS_MAX_SERVOS]; };
        template <typename Dummy>
        int16_t ics_trim_holder<Dummy>::offsets[ICS_MAX_SERVOS] = {};
        using ics_trim = ics_trim_holder<void>;

        template <typename Dummy>
        struct ics_rotated_holder{ static uint8_t bits[4]; };
        template <typename Dummy>
        uint8_t ics_rotated_holder<Dummy>::bits[4] = {};
        using ics_rotated = ics_rotated_holder<void>;

        inline bool is_ics_rotated(uint8_t id){
            return (ics_rotated::bits[id >> 3] >> (id & 0x07)) & 0x01;
        }
        inline void set_ics_rotated(uint8_t id, bool on){
            if(on) ics_rotated::bits[id >> 3] |= static_cast<uint8_t>(1u << (id & 0x07));
            else ics_rotated::bits[id >> 3] &= static_cast<uint8_t>(~(1u << (id & 0x07)));
        }

        // Kondo manipulator tags
        struct kondo_deg_t{};
        struct kondo_speed_t{};
        struct kondo_stretch_t{};
        struct kondo_cur_t{};

        template <uint8_t servo_id, typename Tag>
        struct kondo_manip_pending{};
    } // namespace detail

    template <uint8_t pinnum>
    detail::pulse_pending<pinnum> operator>>(PinStream<pinnum, detail::pulse_input_tag>, int pulse_state){
        return detail::pulse_pending<pinnum>(static_cast<uint8_t>(pulse_state));
    }
    template <uint8_t pinnum>
    detail::pulse_pending<pinnum> operator>>(PinStream<pinnum, detail::pulse_dinput_tag>, int pulse_state){
        return detail::pulse_pending<pinnum>(static_cast<uint8_t>(pulse_state));
    }
    template <uint8_t pinnum>
    detail::pulse_pending<pinnum> operator>>(PinStream<pinnum, detail::pulse_pullup_tag>, int pulse_state){
        return detail::pulse_pending<pinnum>(static_cast<uint8_t>(pulse_state), INPUT_PULLUP);
    }

    // State checker namespace streams: good::a0 >> ok_bool;
    template <uint8_t pinnum>
    bool operator>>(PinStream<pinnum, detail::good_check_tag>, bool& out){
        out = (detail::getstate_const<pinnum>() == state::good);
        return out;
    }
    template <uint8_t pinnum>
    bool operator>>(PinStream<pinnum, detail::eof_check_tag>, bool& out){
        out = (detail::getstate_const<pinnum>() == state::eof);
        return out;
    }
    template <uint8_t pinnum>
    bool operator>>(PinStream<pinnum, detail::fail_check_tag>, bool& out){
        out = (detail::getstate_const<pinnum>() == state::fail);
        return out;
    }
    template <uint8_t pinnum>
    bool operator>>(PinStream<pinnum, detail::bad_check_tag>, bool& out){
        out = (detail::getstate_const<pinnum>() == state::bad);
        return out;
    }

    // make:: / set:: helper objects
    struct make_clog_t{
        template <typename Logger>
        logstream<Logger, detail::clog> operator>>(Logger& logger) const{
            return make_clog(logger);
        }
    };
    struct make_cerr_t{
        template <typename Logger>
        logstream<Logger, detail::cerr> operator>>(Logger& logger) const{
            return make_cerr(logger);
        }
    };
    struct make_kondo_t{
        template <typename IcsBus>
        ics_bus_stream<IcsBus> operator>>(IcsBus& bus) const{
            return make_kondo(bus);
        }
    };
    struct set_clog_t{
        template <typename Logger>
        void operator<<(Logger& logger) const{ set_clog(logger); }
        template <typename Logger>
        void operator<<(Logger* logger) const{ set_clog(logger); }
    };
    struct set_cerr_t{
        template <typename Logger>
        void operator<<(Logger& logger) const{ set_cerr(logger); }
        template <typename Logger>
        void operator<<(Logger* logger) const{ set_cerr(logger); }
    };

    namespace make{
        constexpr make_clog_t clog{};
        constexpr make_cerr_t cerr{};
        constexpr make_kondo_t kondo{};
    }
    namespace set{
        constexpr set_clog_t clog{};
        constexpr set_cerr_t cerr{};
    }

    // Kondo manipulator operators (kondo::id0 << kondo::deg << 45.0)
    template <uint8_t servo_id>
    detail::kondo_manip_pending<servo_id, detail::kondo_deg_t>
    operator<<(IcsServoStream<servo_id>, detail::kondo_deg_t){ return {}; }

    template <uint8_t servo_id>
    detail::kondo_manip_pending<servo_id, detail::kondo_speed_t>
    operator<<(IcsServoStream<servo_id>, detail::kondo_speed_t){ return {}; }

    template <uint8_t servo_id>
    detail::kondo_manip_pending<servo_id, detail::kondo_stretch_t>
    operator<<(IcsServoStream<servo_id>, detail::kondo_stretch_t){ return {}; }

    template <uint8_t servo_id>
    detail::kondo_manip_pending<servo_id, detail::kondo_cur_t>
    operator<<(IcsServoStream<servo_id>, detail::kondo_cur_t){ return {}; }

    namespace detail{
        template <uint8_t servo_id>
        IcsServoStream<servo_id> operator<<(kondo_manip_pending<servo_id, kondo_deg_t>, float angle){
            return IcsServoStream<servo_id>{} << ics_deg(angle);
        }
        template <uint8_t servo_id>
        IcsServoStream<servo_id> operator<<(kondo_manip_pending<servo_id, kondo_deg_t>, double angle){
            return IcsServoStream<servo_id>{} << ics_deg(static_cast<float>(angle));
        }
        template <uint8_t servo_id>
        IcsServoStream<servo_id> operator<<(kondo_manip_pending<servo_id, kondo_speed_t>, int val){
            return IcsServoStream<servo_id>{} << ics_spd(static_cast<uint8_t>(val));
        }
        template <uint8_t servo_id>
        IcsServoStream<servo_id> operator<<(kondo_manip_pending<servo_id, kondo_stretch_t>, int val){
            return IcsServoStream<servo_id>{} << ics_strc(static_cast<uint8_t>(val));
        }
        template <uint8_t servo_id>
        IcsServoStream<servo_id> operator<<(kondo_manip_pending<servo_id, kondo_cur_t>, int val){
            return IcsServoStream<servo_id>{} << ics_cur(static_cast<uint8_t>(val));
        }
    }

    template <uint8_t servo_id>
    struct IcsTrimStream{
        static_assert(servo_id < detail::ICS_MAX_SERVOS, PINSTREAM_MSG_ICS_ID_OUT_OF_RANGE);
        IcsTrimStream operator<<(int offset) const{
            detail::ics_trim::offsets[servo_id] = static_cast<int16_t>(offset);
            return *this;
        }
        IcsTrimStream operator>>(int& out) const{
            out = detail::ics_trim::offsets[servo_id];
            return *this;
        }
    };

    struct kondo_rotated_mode_t{
        template <uint8_t servo_id>
        bool operator>>(IcsServoStream<servo_id>) const{
            return detail::is_ics_rotated(servo_id);
        }
        template <uint8_t servo_id>
        void operator<<(IcsServoStream<servo_id>) const{
            detail::set_ics_rotated(servo_id, true);
        }
    };

    // Opt-in shortcut namespace (Option B + C)
    namespace shortcuts{
        using pinstream::toggle_pin;
        constexpr toggle_pin_t toggle{};
        using pinstream::tie;
        using pinstream::t;
        using pinstream::map_range;
        using pinstream::maprange;
        using pinstream::clamp;
        using pinstream::range;
        using pinstream::cp;
        using pinstream::scale;
        using pinstream::invert;
        using pinstream::reverse;
        using pinstream::threshold;
        using pinstream::th;
        using pinstream::is_odd;
        using pinstream::isodd;
        using pinstream::odd;
        using pinstream::is_even;
        using pinstream::iseven;
        using pinstream::even;
        using pinstream::transform;
        using pinstream::trans;
        using pinstream::endl;
        using pinstream::flush;
        using pinstream::clog;
        using pinstream::cerr;
        namespace make = pinstream::make;
        namespace set = pinstream::set;
    }
} // namespace pinstream

namespace pin{pinstream_default_pins();}
namespace input{pinstream_pins(pinstream::detail::inputtag);}
namespace output{pinstream_pins(pinstream::detail::outputtag);}
namespace pullup{pinstream_pins(pinstream::detail::pulluptag);}
namespace dinput{pinstream_pins(pinstream::detail::dinputtag);}
namespace doutput{pinstream_pins(pinstream::detail::doutputtag);}
namespace bits{pinstream_pins(pinstream::detail::bitstag);}
namespace pwm{pinstream_pins(pinstream::detail::pwmtag);}
namespace servo{pinstream_pins(pinstream::detail::servotag);}

namespace kondo{
    inline void unbind(){
        pinstream::detail::erased_ics_bus::instance = nullptr;
        pinstream::detail::erased_ics_bus::vtable = nullptr;
    }

    template <typename IcsBus>
    void bind(IcsBus& bus){
        static const pinstream::detail::ics_vtable vt = {
            &pinstream::detail::ics_trampoline_set_pos<IcsBus>,
            &pinstream::detail::ics_trampoline_get_pos<IcsBus>,
            &pinstream::detail::ics_trampoline_set_free<IcsBus>,
            &pinstream::detail::ics_trampoline_set_spd<IcsBus>,
            &pinstream::detail::ics_trampoline_set_cur<IcsBus>,
            &pinstream::detail::ics_trampoline_set_strc<IcsBus>
        };
        pinstream::detail::erased_ics_bus::instance = static_cast<void*>(&bus);
        pinstream::detail::erased_ics_bus::vtable = &vt;
        for(uint8_t i = 0; i < pinstream::detail::ICS_MAX_SERVOS; ++i){
            pinstream::detail::set_ics_state(i, pinstream::state::good);
        }
    }

    template <typename IcsBus>
    void bind(IcsBus* bus){
        if(bus == nullptr){
            unbind();
            return;
        }
        bind(*bus);
    }

    inline bool is_bound(){
        return pinstream::detail::erased_ics_bus::instance != nullptr;
    }

    constexpr pinstream::IcsServoStream<0> id0{};
    constexpr pinstream::IcsServoStream<1> id1{};
    constexpr pinstream::IcsServoStream<2> id2{};
    constexpr pinstream::IcsServoStream<3> id3{};
    constexpr pinstream::IcsServoStream<4> id4{};
    constexpr pinstream::IcsServoStream<5> id5{};
    constexpr pinstream::IcsServoStream<6> id6{};
    constexpr pinstream::IcsServoStream<7> id7{};
    constexpr pinstream::IcsServoStream<8> id8{};
    constexpr pinstream::IcsServoStream<9> id9{};
    constexpr pinstream::IcsServoStream<10> id10{};
    constexpr pinstream::IcsServoStream<11> id11{};
    constexpr pinstream::IcsServoStream<12> id12{};
    constexpr pinstream::IcsServoStream<13> id13{};
    constexpr pinstream::IcsServoStream<14> id14{};
    constexpr pinstream::IcsServoStream<15> id15{};
    constexpr pinstream::IcsServoStream<16> id16{};
    constexpr pinstream::IcsServoStream<17> id17{};
    constexpr pinstream::IcsServoStream<18> id18{};
    constexpr pinstream::IcsServoStream<19> id19{};
    constexpr pinstream::IcsServoStream<20> id20{};
    constexpr pinstream::IcsServoStream<21> id21{};
    constexpr pinstream::IcsServoStream<22> id22{};
    constexpr pinstream::IcsServoStream<23> id23{};
    constexpr pinstream::IcsServoStream<24> id24{};
    constexpr pinstream::IcsServoStream<25> id25{};
    constexpr pinstream::IcsServoStream<26> id26{};
    constexpr pinstream::IcsServoStream<27> id27{};
    constexpr pinstream::IcsServoStream<28> id28{};
    constexpr pinstream::IcsServoStream<29> id29{};
    constexpr pinstream::IcsServoStream<30> id30{};
    constexpr pinstream::IcsServoStream<31> id31{};
    constexpr pinstream::IcsServoStream<255> any{};
} // namespace kondo

// Short aliases
namespace in=input;
#ifndef ESP32
// On ESP32, the core declares the POSIX ::read / ::write functions,
// so these aliases would collide with them. Use in:: / out:: instead.
namespace read=input;
namespace write=output;
#endif
namespace out=output;
namespace o=output;
namespace pu=pullup;
namespace up=pullup;
namespace din=dinput;
namespace di=dinput;
namespace dout=doutput;
namespace b=bits;
namespace p=pwm;
namespace s=servo;
namespace ics=kondo;

namespace output{
    template <uint8_t... Pins>
    pinstream::pin_group<pinstream::PinStream<Pins, pinstream::detail::outputtag>...> t(){
        return pinstream::tie(pinstream::PinStream<Pins, pinstream::detail::outputtag>{}...);
    }
}
namespace doutput{
    template <uint8_t... Pins>
    pinstream::pin_group<pinstream::PinStream<Pins, pinstream::detail::doutputtag>...> t(){
        return pinstream::tie(pinstream::PinStream<Pins, pinstream::detail::doutputtag>{}...);
    }
}
namespace dinput{
    template <uint8_t... Pins>
    pinstream::pin_group<pinstream::PinStream<Pins, pinstream::detail::dinputtag>...> t(){
        return pinstream::tie(pinstream::PinStream<Pins, pinstream::detail::dinputtag>{}...);
    }
}
namespace input{
    template <uint8_t... Pins>
    pinstream::pin_group<pinstream::PinStream<Pins, pinstream::detail::inputtag>...> t(){
        return pinstream::tie(pinstream::PinStream<Pins, pinstream::detail::inputtag>{}...);
    }
}

namespace pulse{
    namespace input{pinstream_pins(pinstream::detail::pulse_input_tag);}
    namespace dinput{pinstream_pins(pinstream::detail::pulse_dinput_tag);}
    namespace pullup{pinstream_pins(pinstream::detail::pulse_pullup_tag);}
}

namespace good{pinstream_pins(pinstream::detail::good_check_tag);}
namespace eof{pinstream_pins(pinstream::detail::eof_check_tag);}
namespace fail{pinstream_pins(pinstream::detail::fail_check_tag);}
namespace bad{pinstream_pins(pinstream::detail::bad_check_tag);}

namespace kondo{
    inline bool isbound(){ return is_bound(); }
    constexpr pinstream::detail::kondo_deg_t deg{};
    constexpr pinstream::detail::kondo_speed_t speed{};
    constexpr pinstream::detail::kondo_stretch_t stretch{};
    constexpr pinstream::detail::kondo_cur_t cur{};
    constexpr pinstream::ics_free_t free{};

    namespace mode{
        constexpr pinstream::kondo_rotated_mode_t rotated{};
    }

    namespace trim{
        constexpr pinstream::IcsTrimStream<0> id0{};
        constexpr pinstream::IcsTrimStream<1> id1{};
        constexpr pinstream::IcsTrimStream<2> id2{};
        constexpr pinstream::IcsTrimStream<3> id3{};
        constexpr pinstream::IcsTrimStream<4> id4{};
        constexpr pinstream::IcsTrimStream<5> id5{};
        constexpr pinstream::IcsTrimStream<6> id6{};
        constexpr pinstream::IcsTrimStream<7> id7{};
        constexpr pinstream::IcsTrimStream<8> id8{};
        constexpr pinstream::IcsTrimStream<9> id9{};
        constexpr pinstream::IcsTrimStream<10> id10{};
        constexpr pinstream::IcsTrimStream<11> id11{};
        constexpr pinstream::IcsTrimStream<12> id12{};
        constexpr pinstream::IcsTrimStream<13> id13{};
        constexpr pinstream::IcsTrimStream<14> id14{};
        constexpr pinstream::IcsTrimStream<15> id15{};
        constexpr pinstream::IcsTrimStream<16> id16{};
        constexpr pinstream::IcsTrimStream<17> id17{};
        constexpr pinstream::IcsTrimStream<18> id18{};
        constexpr pinstream::IcsTrimStream<19> id19{};
        constexpr pinstream::IcsTrimStream<20> id20{};
        constexpr pinstream::IcsTrimStream<21> id21{};
        constexpr pinstream::IcsTrimStream<22> id22{};
        constexpr pinstream::IcsTrimStream<23> id23{};
        constexpr pinstream::IcsTrimStream<24> id24{};
        constexpr pinstream::IcsTrimStream<25> id25{};
        constexpr pinstream::IcsTrimStream<26> id26{};
        constexpr pinstream::IcsTrimStream<27> id27{};
        constexpr pinstream::IcsTrimStream<28> id28{};
        constexpr pinstream::IcsTrimStream<29> id29{};
        constexpr pinstream::IcsTrimStream<30> id30{};
        constexpr pinstream::IcsTrimStream<31> id31{};
    }
}

#ifdef PINSTREAM_SHORT_NAMES
using namespace pinstream::shortcuts;
#endif

#undef pinstream_pins
#undef pinstream_default_pins
