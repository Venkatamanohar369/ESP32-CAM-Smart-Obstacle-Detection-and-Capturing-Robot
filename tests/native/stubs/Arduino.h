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
inline int* pins() { static int p[32] = {0}; return p; }
inline int* pwm()  { static int p[32] = {0}; return p; }
inline int& toneHz() { static int f = 0; return f; }
}
inline unsigned long millis() { return stub::now(); }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t pin, uint8_t v) { stub::pins()[pin] = v; }
inline int digitalRead(uint8_t pin) { return stub::pins()[pin]; }
inline void analogWrite(uint8_t pin, int v) { stub::pwm()[pin] = v; }
inline void tone(uint8_t pin, unsigned int f) { stub::toneHz() = (int)f; stub::pins()[pin] = HIGH; }
inline void noTone(uint8_t) { stub::toneHz() = 0; }
inline void delayMicroseconds(unsigned int) {}
#endif
