// Minimal host-side Arduino stub so firmware headers can be unit-tested on a PC.
#ifndef ARDUINO_STUB_H
#define ARDUINO_STUB_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define HIGH 1
#define LOW 0
#define INPUT 0
#define OUTPUT 1
#define A0 14

namespace stub {
inline uint32_t& now() { static uint32_t t = 0; return t; }
inline int* pins() { static int p[64] = {0}; return p; }
inline int* pwm()  { static int p[64] = {0}; return p; }
inline uint8_t* ledcPins() { static uint8_t m[16] = {0}; return m; }
inline int& toneHz() { static int f = 0; return f; }
}
inline unsigned long millis() { return stub::now(); }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t pin, uint8_t v) { if (pin < 64) stub::pins()[pin] = v; }
inline int digitalRead(uint8_t pin) { return (pin < 64) ? stub::pins()[pin] : 0; }
inline void analogWrite(uint8_t pin, int v) { if (pin < 64) stub::pwm()[pin] = v; }
inline void tone(uint8_t pin, unsigned int f) { stub::toneHz() = static_cast<int>(f); if (pin < 64) stub::pins()[pin] = HIGH; }
inline void noTone(uint8_t) { stub::toneHz() = 0; }
inline void ledcSetup(uint8_t, double, uint8_t) {}
inline void ledcAttachPin(uint8_t pin, uint8_t ch) { if (ch < 16) stub::ledcPins()[ch] = pin; }
inline void ledcDetachPin(uint8_t pin) {
    for (int i = 0; i < 16; ++i) {
        if (stub::ledcPins()[i] == pin) stub::ledcPins()[i] = 0;
    }
}
inline void ledcWrite(uint8_t ch, uint32_t duty) {
    if (ch < 16 && stub::ledcPins()[ch] < 64) stub::pwm()[stub::ledcPins()[ch]] = static_cast<int>(duty);
}
inline double ledcWriteTone(uint8_t ch, double freq) {
    stub::toneHz() = static_cast<int>(freq);
    if (ch < 16 && stub::ledcPins()[ch] < 64) stub::pins()[stub::ledcPins()[ch]] = (freq > 0) ? HIGH : LOW;
    return freq;
}
inline void delayMicroseconds(unsigned int) {}
#endif
