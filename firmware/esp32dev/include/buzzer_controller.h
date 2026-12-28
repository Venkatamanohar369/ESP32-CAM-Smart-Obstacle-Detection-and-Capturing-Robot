#ifndef BUZZER_CONTROLLER_H
#define BUZZER_CONTROLLER_H

#include <Arduino.h>
#include "dev_pins.h"

// Non-blocking buzzer driver for ESP32 Dev Board.
//  - setAlarm(true)  : pulsed 2 Hz alarm until setAlarm(false)
//  - triggerBeep(ms) : one short beep; does NOT cancel a running alarm
class BuzzerController {
public:
    static const uint8_t LEDC_CH_BUZZER = 2;

    void begin(bool passiveMode = false) {
        passiveMode_ = passiveMode;
        alarm_ = false;
        beeping_ = false;
        configurePinMode();
        silence();
    }

    void setPassiveMode(bool passive) {
        if (passiveMode_ != passive) {
            silence();
            passiveMode_ = passive;
            configurePinMode();
        }
    }

    void triggerBeep(uint32_t durationMs = 200) {
        beeping_ = true;
        beepEndMs_ = millis() + durationMs;
        driveOn();
    }

    void setAlarm(bool on) {
        alarm_ = on;
        if (!on && !beeping_) {
            silence();
        }
    }

    void update(uint32_t nowMs) {
        if (beeping_) {
            if (static_cast<int32_t>(nowMs - beepEndMs_) >= 0) {
                beeping_ = false;
                if (!alarm_) silence();
            } else {
                return;
            }
        }
        if (alarm_) {
            bool pulseOn = ((nowMs / 250UL) % 2UL) == 0;
            if (pulseOn) {
                driveOn();
            } else {
                silence();
            }
        }
    }

private:
    bool passiveMode_ = false;
    bool alarm_ = false;
    bool beeping_ = false;
    uint32_t beepEndMs_ = 0;

    void configurePinMode() {
        if (passiveMode_) {
            ledcSetup(LEDC_CH_BUZZER, 2000, 8);
            ledcAttachPin(PIN_BUZZER, LEDC_CH_BUZZER);
            ledcWriteTone(LEDC_CH_BUZZER, 0);
        } else {
            ledcDetachPin(PIN_BUZZER);
            pinMode(PIN_BUZZER, OUTPUT);
            digitalWrite(PIN_BUZZER, LOW);
        }
    }

    void driveOn() {
        if (passiveMode_) {
            ledcWriteTone(LEDC_CH_BUZZER, 2000);
        } else {
            digitalWrite(PIN_BUZZER, HIGH);
        }
    }

    void silence() {
        if (passiveMode_) {
            ledcWriteTone(LEDC_CH_BUZZER, 0);
        } else {
            digitalWrite(PIN_BUZZER, LOW);
        }
    }
};

#endif // BUZZER_CONTROLLER_H
