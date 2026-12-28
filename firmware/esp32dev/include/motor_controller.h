#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>
#include "dev_pins.h"
#include "robot_logic.h"

class MotorController {
public:
    static const uint8_t  LEDC_CH_ENA  = 0;
    static const uint8_t  LEDC_CH_ENB  = 1;
    static const uint32_t PWM_FREQ_HZ  = 1000;
    static const uint8_t  PWM_RES_BITS = 8;

    explicit MotorController(uint32_t cmdTimeoutMs = 1200)
        : state_(cmdTimeoutMs) {}

    void begin() {
        pinMode(PIN_L298N_IN1, OUTPUT);
        pinMode(PIN_L298N_IN2, OUTPUT);
        pinMode(PIN_L298N_IN3, OUTPUT);
        pinMode(PIN_L298N_IN4, OUTPUT);

        ledcSetup(LEDC_CH_ENA, PWM_FREQ_HZ, PWM_RES_BITS);
        ledcSetup(LEDC_CH_ENB, PWM_FREQ_HZ, PWM_RES_BITS);
        ledcAttachPin(PIN_L298N_ENA, LEDC_CH_ENA);
        ledcAttachPin(PIN_L298N_ENB, LEDC_CH_ENB);

        applyOutputs(robot_proto::MotorDir::STOP, 0);
    }

    void setCommand(robot_proto::MotorDir dir, uint8_t speed, uint32_t nowMs) {
        state_.setCommand(dir, speed, nowMs);
    }

    void refreshWatchdog(uint32_t nowMs) {
        state_.refreshWatchdog(nowMs);
    }

    void emergencyStop() {
        state_.emergencyStop();
        applyOutputs(robot_proto::MotorDir::STOP, 0);
    }

    void update(uint32_t nowMs, bool obstacleActive) {
        state_.update(nowMs, obstacleActive);
        applyOutputs(state_.activeDir(), state_.currentPwm());
    }

    robot_proto::MotorDir activeDir() const { return state_.activeDir(); }
    uint8_t currentPwm() const { return state_.currentPwm(); }

private:
    robot_logic::MotorSafetyState state_;

    void applyOutputs(robot_proto::MotorDir dir, uint8_t pwm) {
        switch (dir) {
            case robot_proto::MotorDir::FORWARD:
                digitalWrite(PIN_L298N_IN1, HIGH);
                digitalWrite(PIN_L298N_IN2, LOW);
                digitalWrite(PIN_L298N_IN3, HIGH);
                digitalWrite(PIN_L298N_IN4, LOW);
                break;
            case robot_proto::MotorDir::BACKWARD:
                digitalWrite(PIN_L298N_IN1, LOW);
                digitalWrite(PIN_L298N_IN2, HIGH);
                digitalWrite(PIN_L298N_IN3, LOW);
                digitalWrite(PIN_L298N_IN4, HIGH);
                break;
            case robot_proto::MotorDir::LEFT:
                digitalWrite(PIN_L298N_IN1, LOW);
                digitalWrite(PIN_L298N_IN2, HIGH);
                digitalWrite(PIN_L298N_IN3, HIGH);
                digitalWrite(PIN_L298N_IN4, LOW);
                break;
            case robot_proto::MotorDir::RIGHT:
                digitalWrite(PIN_L298N_IN1, HIGH);
                digitalWrite(PIN_L298N_IN2, LOW);
                digitalWrite(PIN_L298N_IN3, LOW);
                digitalWrite(PIN_L298N_IN4, HIGH);
                break;
            case robot_proto::MotorDir::STOP:
            default:
                digitalWrite(PIN_L298N_IN1, LOW);
                digitalWrite(PIN_L298N_IN2, LOW);
                digitalWrite(PIN_L298N_IN3, LOW);
                digitalWrite(PIN_L298N_IN4, LOW);
                pwm = 0;
                break;
        }
        ledcWrite(LEDC_CH_ENA, pwm);
        ledcWrite(LEDC_CH_ENB, pwm);
    }
};

#endif // MOTOR_CONTROLLER_H
