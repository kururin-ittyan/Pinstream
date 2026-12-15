#pragma once
#include <Arduino.h>
#include <utility>
#include <type_traits>

#define PINSTREAM_VERSION "0.59.156"
#define PINSTREAM_MAJOR_VERSION 0
#define PINSTREAM_MINOR_VERSION 59
#define PINSTREAM_PATCH_VERSION 156

class Servo;

#define pinstream_pins(tagtype)\
constexpr pinstream::PinStream<0,tagtype>d0;\
constexpr pinstream::PinStream<1,tagtype>d1;\
constexpr pinstream::PinStream<2,tagtype>d2;\
constexpr pinstream::PinStream<3,tagtype>d3;\
constexpr pinstream::PinStream<4,tagtype>d4;\
constexpr pinstream::PinStream<5,tagtype>d5;\
constexpr pinstream::PinStream<6,tagtype>d6;\
constexpr pinstream::PinStream<7,tagtype>d7;\
constexpr pinstream::PinStream<8,tagtype>d8;\
constexpr pinstream::PinStream<9,tagtype>d9;\
constexpr pinstream::PinStream<10,tagtype>d10;\
constexpr pinstream::PinStream<11,tagtype>d11;\
constexpr pinstream::PinStream<12,tagtype>d12;\
constexpr pinstream::PinStream<13,tagtype>d13;\
constexpr pinstream::PinStream<A0,tagtype>a0;\
constexpr pinstream::PinStream<A1,tagtype>a1;\
constexpr pinstream::PinStream<A2,tagtype>a2;\
constexpr pinstream::PinStream<A3,tagtype>a3;\
constexpr pinstream::PinStream<A4,tagtype>a4;\
constexpr pinstream::PinStream<A5,tagtype>a5;\
constexpr pinstream::PinStream<A6,tagtype>a6;\
constexpr pinstream::PinStream<A7,tagtype>a7;\
constexpr pinstream::PinStream<99,tagtype>any;



namespace pinstream{
    template <uint8_t pinnum,typename modetag>
    struct PinStream{};
    template <uint8_t pinnum>
    struct defaultmode{};
    enum class state:uint8_t{
        good=0b00,
        eof=0b01,
        fail=0b10,
        bad=0b11
    };

    namespace detail{
        constexpr uint8_t clog=22;
        constexpr uint8_t cerr=23;

        template <typename Dummy>
        struct statestrageholder{
            static uint8_t data[6];
        };

        template <typename Dummy>
        uint8_t statestrageholder<Dummy>::data[6]={0,0,0,0,0,0};
        using strage=statestrageholder<void>;

        inline state getstate(uint8_t id){
            if(id>=24)return state::bad;
            uint8_t byte_idx=id>>2;
            uint8_t bit_shift=(id&0x03)<<1;
            return static_cast<state>((strage::data[byte_idx]>>bit_shift)&0x03);
        }

        inline void setstate(uint8_t id,state s){
            if(id>=24)return;
            uint8_t byte_idx=id>>2;
            uint8_t bit_shift=(id&0x03)<<1;
            strage::data[byte_idx]&=~(0x03<<bit_shift);
            strage::data[byte_idx]|=static_cast<uint8_t>(s)<<bit_shift;
        }

        //atmega328pのピン番号とポートの対応表
        // typeのcompilecheck
        template <uint8_t pinnum>
        struct ispwm{
            static constexpr bool value=false;
        };
        template <>struct ispwm<3>{static constexpr bool value=true;};
        template <>struct ispwm<5>{static constexpr bool value=true;};
        template <>struct ispwm<6>{static constexpr bool value=true;};
        template <>struct ispwm<9>{static constexpr bool value=true;};
        template <>struct ispwm<10>{static constexpr bool value=true;};
        template <>struct ispwm<11>{static constexpr bool value=true;};


        template <uint8_t pinnum>
        struct isanalog{static constexpr bool value=(pinnum>=A0&&pinnum<=A5);};
        template <uint8_t pinnum>
        struct adconly{static constexpr bool value=(pinnum==A6||pinnum==A7);};


        //mode識別タグ
        struct inputtag{};
        struct outputtag{};
        struct pulluptag{};
        struct pwmtag{};
        struct dinputtag{};
        struct doutputtag{};
        struct bitstag{};
        struct servotag{};

        template <typename modetag>
        struct any_write_allowed { static constexpr bool value = true; };
        template <>
        struct any_write_allowed<pwmtag> { static constexpr bool value = false; };
        template <>
        struct any_write_allowed<servotag> { static constexpr bool value = false; };


        //型識別
        template <bool B>
        struct bool_constant{};


        //detail::enable_if
        template <bool B,typename T=void>struct enable_if{};
        template <typename T>struct enable_if<true,T>{using type=T;};


        //input
        //analog
        template <uint8_t pinnum>
        int readdispatch(inputtag, bool_constant<true>){
            pinMode(pinnum,INPUT);
            return analogRead(pinnum);
        }

        //digital
        template <uint8_t pinnum>
        int readdispatch(inputtag, bool_constant<false>){
            pinMode(pinnum,INPUT);
            return digitalRead(pinnum);
        }

        //pullup
        template <uint8_t pinnum,bool in_analog>
        int readdispatch(pulluptag, bool_constant<in_analog>){
            pinMode(pinnum,INPUT_PULLUP);
            return digitalRead(pinnum);
        }

        //dinput
        template <uint8_t pinnum,bool in_analog>
        int readdispatch(dinputtag, bool_constant<in_analog>){
            pinMode(pinnum,INPUT);
            return digitalRead(pinnum);
        }

        // bit input
        template <uint8_t pinnum, bool in_analog>
        bool readdispatch(bitstag, bool_constant<in_analog>){
            static_assert(!adconly<pinnum>::value,"adconly pin cannot be digital input");
            pinMode(pinnum, INPUT);
            return digitalRead(pinnum) == HIGH;
        }

        


        template <uint8_t pinnum,typename modetag>
        int readpin(){
            static_assert(pinnum<=21,"pin number out of range");
            if (getstate(pinnum)!=state::good) return 0;
            using in_analog=bool_constant<isanalog<pinnum>::value||adconly<pinnum>::value>;
            int result=readdispatch<pinnum>(modetag{},in_analog{});
            return result;
        }


        // void_t相当（C++11対応）
        template <typename...>
        struct make_void {
            using type = void;
        };

        // Validate the Servo interface when servo output is used.

        // Servo型のインターフェース確認
        template <typename T, typename Angle, typename = void>
        struct is_servo_compatible {
            static constexpr bool value = false;
        };

        template <typename T, typename Angle>
        struct is_servo_compatible<T,Angle,typename make_void<decltype(std::declval<T&>().attach(uint8_t{}),std::declval<T&>().write(std::declval<Angle>()))>::type>{
            static constexpr bool value = true;
        };

        // Keep one servo object for each (pin, Servo type), independent of
        // the type of the angle expression passed to operator<<.
        template <uint8_t pinnum, typename servotype>
        struct servo_holder {
            static servotype servo;
            static bool attached;
        };

        template <uint8_t pinnum, typename servotype>
        servotype servo_holder<pinnum,servotype>::servo;

        template <uint8_t pinnum, typename servotype>
        bool servo_holder<pinnum,servotype>::attached = false;

#if defined(INVALID_SERVO)
        template <uint8_t pinnum, typename servotype>
        typename enable_if<std::is_same<servotype,::Servo>::value,bool>::type
        attach_servo(servotype& servo){
            return servo.attach(pinnum)!=INVALID_SERVO;
        }
        template <uint8_t pinnum, typename servotype>
        typename enable_if<!std::is_same<servotype,::Servo>::value,bool>::type
        attach_servo(servotype& servo){
            static_assert(std::is_same<decltype(servo.attach(pinnum)),bool>::value,
                "Custom Servo attach(pin) must return bool (true on success)");
            return servo.attach(pinnum);
        }
#else
        template <uint8_t pinnum, typename servotype>
        bool attach_servo(servotype& servo){
            static_assert(std::is_same<decltype(servo.attach(pinnum)),bool>::value,
                "Servo attach(pin) must return bool when INVALID_SERVO is unavailable");
            return servo.attach(pinnum);
        }
#endif

        // Servo型が適合している場合
        template <uint8_t pinnum, typename servotype, typename T>
        typename enable_if<is_servo_compatible<servotype, T>::value,void>::type
        servo_imple(T angle) {
            static_assert(std::is_default_constructible<servotype>::value,
                "Servo type must be default constructible");
            auto& servo = servo_holder<pinnum,servotype>::servo;
            bool& attached = servo_holder<pinnum,servotype>::attached;
            // 初回のみ接続
            if (!attached) {
                if (!attach_servo<pinnum>(servo)) {
                    setstate(pinnum,state::fail);
                    return;
                }
                attached = true;
            }
            servo.write(angle);
        }



        // Servo型が適合していない場合
        template <uint8_t pinnum, typename servotype, typename T>
        typename enable_if<!is_servo_compatible<servotype, T>::value,void>::type
        servo_imple(T) {static_assert(is_servo_compatible<servotype, T>::value,"Servo type is incomplete or must provide attach(uint8_t) and write(angle); include <Servo.h> before using servo:: pin output");}
        template <uint8_t pinnum,bool in_analog,typename T,typename servotype = ::Servo>
        void writedispatch(servotag,bool_constant<in_analog>,T angle){
            static_assert(!adconly<pinnum>::value,"adconly pin cannot be output");
            servo_imple<pinnum, servotype>(angle);
        }


        // A0-A5 use analogWrite in output mode.
        template <uint8_t pinnum,typename T>
        void writedispatch(outputtag,bool_constant<true>,T val){
            static_assert(!adconly<pinnum>::value,"adconly pin cannot be output");
            pinMode(pinnum,OUTPUT);
            analogWrite(pinnum,val);
        }

        // D0-D13 use digitalWrite in output mode.
        template <uint8_t pinnum,typename T>
        void writedispatch(outputtag,bool_constant<false>,T val){
            pinMode(pinnum,OUTPUT);
            digitalWrite(pinnum,val);
        }

        //pwm
        template <uint8_t pinnum,bool in_analog,typename T>
        void writedispatch(pwmtag,bool_constant<in_analog>,T val){
            static_assert(ispwm<pinnum>::value,"pwm pin only");
            pinMode(pinnum,OUTPUT);
            analogWrite(pinnum,val);
        }

        //doutput
        template <uint8_t pinnum,bool in_analog,typename T>
        void writedispatch(doutputtag,bool_constant<in_analog>,T val){
            static_assert(!adconly<pinnum>::value,"adconly pin cannot be output");
            pinMode(pinnum,OUTPUT);
            digitalWrite(pinnum,val);
        }

        // bit output
        template <uint8_t pinnum, bool in_analog, typename T>
        void writedispatch(bitstag, bool_constant<in_analog>, T val){
            static_assert(!adconly<pinnum>::value,"adconly pin cannot be digital output");
            pinMode(pinnum, OUTPUT);
            digitalWrite(pinnum, static_cast<bool>(val) ? HIGH : LOW);
        }

        template <uint8_t pinnum,typename modetag,typename T>
        void writepin_impl(T val,std::true_type){
            using in_analog=bool_constant<isanalog<pinnum>::value||adconly<pinnum>::value>;
            if (getstate(pinnum)!=state::good) return;
            writedispatch<pinnum>(modetag{},in_analog{},val);
        }

        template <uint8_t pinnum,typename modetag,typename T>
        void writepin_impl(T val,std::false_type){
            using in_analog=bool_constant<isanalog<pinnum>::value||adconly<pinnum>::value>;
            if (getstate(pinnum)!=state::good) return;
            writedispatch<pinnum>(modetag{},in_analog{},val);
        }

        template <uint8_t pinnum,typename modetag,typename T>
        void writepin(T val){
            static_assert(pinnum<=21,"pin number out of range");
            writepin_impl<pinnum,modetag>(val,
                std::is_same<modetag,servotag>{});
        }


        struct statechecker{state target;};

        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx==N),void>::type
        read_array_impl(T(&arr)[N]){
            //終了条件
        }

        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx<N),void>::type
        read_array_impl(T(&arr)[N]){
            // 処理
            if (getstate(idx)==state::good)
                arr[idx]=static_cast<T>(readpin<idx,modetag>());
            read_array_impl<idx+1,N,modetag>(arr);
        }
        template <uint8_t pinnum,typename modetag,typename T>
        typename enable_if<adconly<pinnum>::value,void>::type
        write_safe_impl(T){}

        template <uint8_t pinnum,typename modetag,typename T>
        typename enable_if<!adconly<pinnum>::value,void>::type
        write_safe_impl(T val){
            writepin<pinnum,modetag>(val);
        }

        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx==N),void>::type
        write_array_impl(const T(&)[N]){
            //終了条件
        }
        template <size_t idx,size_t N,typename modetag,typename T>
        typename enable_if<(idx<N),void>::type
        write_array_impl(const T (&arr)[N]){
            // 処理
            write_safe_impl<idx,modetag>(arr[idx]);
            write_array_impl<idx+1,N,modetag>(arr);
        }

        template <size_t idx,typename modetag,typename T>
        typename enable_if<(idx==20),void>::type
        write_all_impl(T){}

        template <size_t idx,typename modetag,typename T>
        typename enable_if<(idx<20),void>::type
        write_all_impl(T single_val){
            writepin<idx,modetag>(single_val);
            write_all_impl<idx+1,modetag>(single_val);
        }


    }
    template <uint8_t pinnum,typename modetag>
    bool operator!(PinStream<pinnum,modetag>){
        return detail::getstate(pinnum)!=state::good;
    }
    template <typename modetag>
    bool operator!(PinStream<99,modetag>) = delete;
    template <uint8_t pinnum>
    bool operator!(defaultmode<pinnum>){
        return detail::getstate(pinnum)!=state::good;
    }

    //any
    template <typename modetag,typename T,size_t N>
    PinStream<99,modetag> operator>>(PinStream<99,modetag> stream,T(&arr)[N]){
        static_assert(N>0,"array size must be greater than 0");
        static_assert(N<=22,"array size must be less than or equal to 22");
        detail::read_array_impl<0,N,modetag>(arr);
        return stream;
    }

    //any[]
    template <typename modetag,typename T,size_t N>
    PinStream<99,modetag> operator<<(PinStream<99,modetag> stream,const T(&arr)[N]){
        static_assert(detail::any_write_allowed<modetag>::value,
            "bulk output is disabled for pwm::any and servo::any");
        static_assert(N>0,"array size must be greater than 0");
        static_assert(N<=22,"array size must be less than or equal to 22");
        detail::write_array_impl<0,N,modetag>(arr);
        return stream;
    }

    //any
    template <typename modetag,typename T>
    PinStream<99,modetag> operator<<(PinStream<99,modetag> stream,T single_val){
        static_assert(detail::any_write_allowed<modetag>::value,
            "bulk output is disabled for pwm::any and servo::any");
        detail::write_all_impl<0,modetag>(single_val);
        return stream;
    }



    constexpr detail::statechecker good{state::good};
    constexpr detail::statechecker eof{state::eof};
    constexpr detail::statechecker fail{state::fail};
    constexpr detail::statechecker bad{state::bad};

    // Clear or explicitly replace one pin's stream state.
    template <uint8_t pinnum,typename modetag>
    typename detail::enable_if<(pinnum<=21),PinStream<pinnum,modetag>>::type
    clear(PinStream<pinnum,modetag> stream,state s=state::good){
        detail::setstate(pinnum,s);
        return stream;
    }

    template <uint8_t pinnum,typename modetag>
    bool operator>>(detail::statechecker checker,PinStream<pinnum,modetag>){
        return detail::getstate(pinnum)==checker.target;
    }
    template <typename modetag>
    bool operator>>(detail::statechecker,PinStream<99,modetag>) = delete;



    //<<
    template <uint8_t pinnum,typename modetag,typename T>
    typename detail::enable_if<(pinnum<=21),PinStream<pinnum,modetag>>::type operator<<(PinStream<pinnum,modetag>stream,T val){
        detail::writepin<pinnum,modetag>(val);
        return stream;
    }

    //>>
    template <uint8_t pinnum,typename modetag,typename T>
    typename detail::enable_if<(pinnum<=21),PinStream<pinnum,modetag>>::type operator>>(PinStream<pinnum,modetag>stream,T&out_val){
        if (detail::getstate(pinnum)==state::good)
            out_val=static_cast<T>(detail::readpin<pinnum,modetag>());
        return stream;
    }


    //default pin mode
    //<<
    template <uint8_t pinnum,typename T>
    typename detail::enable_if<(pinnum<=21),defaultmode<pinnum>>::type operator<<(defaultmode<pinnum> stream,T val){
        detail::writepin<pinnum,detail::outputtag>(val);
        return stream;
    }
    //>>
    template <uint8_t pinnum,typename T>
    typename detail::enable_if<(pinnum<=21),defaultmode<pinnum>>::type operator>>(defaultmode<pinnum> stream,T&out_val){
        out_val=static_cast<T>(detail::readpin<pinnum,detail::inputtag>());
        return stream;
    }



    

}

//マクロによる自動生成
namespace input{pinstream_pins(pinstream::detail::inputtag);}
namespace output{pinstream_pins(pinstream::detail::outputtag);}
namespace pullup{pinstream_pins(pinstream::detail::pulluptag);}
namespace dinput{pinstream_pins(pinstream::detail::dinputtag);}
namespace doutput{pinstream_pins(pinstream::detail::doutputtag);}
namespace bits{pinstream_pins(pinstream::detail::bitstag);}
namespace pwm{pinstream_pins(pinstream::detail::pwmtag);}
namespace servo{pinstream_pins(pinstream::detail::servotag);}
//省略形の許可
namespace in=input;
namespace out=output;
namespace pu=pullup;
namespace din=dinput;
namespace dout=doutput;
namespace b=bits;
namespace p=pwm;
namespace s=servo;



//最終行
#undef pinstream_pins
