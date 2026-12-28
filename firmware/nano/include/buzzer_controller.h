#ifndef BUZZER_CONTROLLER_H
#define BUZZER_CONTROLLER_H

#include <Arduino.h>
#include "nano_pins.h"

// Non-blocking buzzer driver.
//  - setAlarm(true)  : pulsed 2 Hz alarm until setAlarm(false)
//  - triggerBeep(ms) : one short beep; does NOT cancel a running alarm
//                      (previously a beep ended the alarm while an obstacle was still present)
class BuzzerController {
public:
    void begin(bool passiveMode = false) {
        passiveMode_ = passiveMode;
        pinMode(PIN_BUZZER, OUTPUT);
        alarm_ = false;
        beeping_ = false;
        silence();
    }

    void setPassiveMode(bool passive) {
        if (passiveMode_ != passive) {
            silence();
            beeping_ = false;
            passiveMode_ = passive;
        }
    }

    void triggerBeep(uint32_t durationMs = 200) {
        if (durationMs == 0) return;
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
                return; // keep the steady beep tone while it lasts
            }
        }
        if (alarm_) {
            // Non-blocking 2 Hz pulsed alert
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

    void driveOn() {
        if (passiveMode_) {
            tone(PIN_BUZZER, 2000);
        } else {
            digitalWrite(PIN_BUZZER, HIGH);
        }
    }

    void silence() {
        if (passiveMode_) {
            noTone(PIN_BUZZER);
        }
        digitalWrite(PIN_BUZZER, LOW);
    }
};

#endif // BUZZER_CONTROLLER_H
