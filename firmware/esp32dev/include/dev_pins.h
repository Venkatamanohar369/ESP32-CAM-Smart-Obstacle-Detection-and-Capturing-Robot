#ifndef DEV_PINS_H
#define DEV_PINS_H

#include <stdint.h>

// ============================================================================
// ESP32 Dev Board (V1 Primary Controller) Pin Assignments
// Direct 3.3V UART2 link to AI-Thinker ESP32-CAM (no level shifter required)
// ============================================================================

// UART2 link to ESP32-CAM (Serial2: GPIO 16 = RX2, GPIO 17 = TX2)
// - GPIO 16 (RX2) connects directly to ESP32-CAM GPIO 14 (TX)
// - GPIO 17 (TX2) connects directly to ESP32-CAM GPIO 13 (RX)
static const uint8_t PIN_UART_RX = 16;
static const uint8_t PIN_UART_TX = 17;

// L298N Dual H-Bridge Motor Driver (5V-EN, ENA, ENB jumpers REMOVED)
static const uint8_t PIN_L298N_ENA = 25; // LEDC Channel 0 PWM
static const uint8_t PIN_L298N_ENB = 26; // LEDC Channel 1 PWM
static const uint8_t PIN_L298N_IN1 = 27; // Left motor A
static const uint8_t PIN_L298N_IN2 = 18; // Left motor B
static const uint8_t PIN_L298N_IN3 = 19; // Right motor A
static const uint8_t PIN_L298N_IN4 = 21; // Right motor B

// HC-SR04 Ultrasonic Distance Sensor (5V VCC; ECHO stepped down via 1k + 2k divider)
static const uint8_t PIN_US_TRIG = 22;   // 3.3V digital trigger output
static const uint8_t PIN_US_ECHO = 23;   // 3.33V divided echo input

// PIR Motion Sensor (3.3V output from HC-SR501)
static const uint8_t PIN_PIR_OUT = 33;   // Digital motion input

// 5V Buzzer (via 1k resistor + NPN transistor + 1N4148 flyback diode)
static const uint8_t PIN_BUZZER  = 32;   // Supports digitalWrite (active) & LEDC tone (passive)

#endif // DEV_PINS_H
