#include <Arduino.h>

#include "dev_pins.h"
#include "uart_protocol.h"
#include "robot_logic.h"
#include "motor_controller.h"
#include "ultrasonic_sensor.h"
#include "pir_sensor.h"
#include "buzzer_controller.h"

namespace {

MotorController motors(1200);
UltrasonicSensor ultrasonic;
PirSensor pir;
BuzzerController buzzer;
robot_logic::ObstacleDetector obstacleDetector(200, 30);

char rxLine[robot_proto::MAX_FRAME_LEN];
uint8_t rxIdx = 0;

int32_t lastDistMm = -1;
bool lastPir = false;
bool prevObstacle = false;

uint32_t lastSensorMs = 0;
uint32_t lastTelMs = 0;
const uint32_t SENSOR_INTERVAL_MS = 60;
const uint32_t TELEMETRY_INTERVAL_MS = 100;

void handleCommandPayload(const char* payload, uint32_t nowMs) {
    robot_proto::CommandPacket cmd;
    if (!robot_proto::parseCommandPayload(payload, cmd)) return;

    switch (cmd.type) {
        case robot_proto::CmdType::MOVE:
            if (obstacleDetector.isObstacleActive() && cmd.motorDir == robot_proto::MotorDir::FORWARD) {
                motors.emergencyStop();
                buzzer.triggerBeep(150);
            } else {
                motors.setCommand(cmd.motorDir, cmd.speed, nowMs);
            }
            break;
        case robot_proto::CmdType::BUZZER:
            if (cmd.buzzerMode == 0) {
                buzzer.setAlarm(false);
            } else if (cmd.buzzerMode == 1) {
                buzzer.triggerBeep(200);
            } else if (cmd.buzzerMode == 2) {
                buzzer.setAlarm(true);
            }
            break;
        case robot_proto::CmdType::CONFIG:
            obstacleDetector.setThresholdMm(cmd.obstacleCm * 10);
            buzzer.setPassiveMode(cmd.passiveBuzzer);
            break;
        case robot_proto::CmdType::PING:
            // Link heartbeat only: do NOT refresh the motor drive watchdog so
            // browser Wi-Fi drops still stop driving within 1200 ms.
            break;
        default:
            break;
    }
}

void pollUart(uint32_t nowMs) {
    while (Serial2.available() > 0) {
        char c = static_cast<char>(Serial2.read());
        if (c == '\r') continue;
        if (c == '\n') {
            rxLine[rxIdx] = '\0';
            if (rxIdx > 0) {
                char payload[robot_proto::MAX_FRAME_LEN];
                if (robot_proto::parseFrame(rxLine, payload, sizeof(payload))) {
                    handleCommandPayload(payload, nowMs);
                }
            }
            rxIdx = 0;
        } else if (rxIdx < sizeof(rxLine) - 1) {
            rxLine[rxIdx++] = c;
        } else {
            rxIdx = 0;
        }
    }
}

void sendTelemetry() {
    char payload[robot_proto::MAX_FRAME_LEN];
    char frame[robot_proto::MAX_FRAME_LEN];
    snprintf(
        payload,
        sizeof(payload),
        "TEL,%ld,%d,%d,%c,%u",
        static_cast<long>(lastDistMm),
        lastPir ? 1 : 0,
        obstacleDetector.isObstacleActive() ? 1 : 0,
        robot_proto::dirToChar(motors.activeDir()),
        static_cast<unsigned>(motors.currentPwm())
    );
    if (robot_proto::formatFrame(frame, sizeof(frame), payload) > 0) {
        Serial2.print(frame);
    }
}

} // namespace

void setup() {
    Serial.begin(115200);
    Serial2.begin(robot_proto::LINK_BAUD, SERIAL_8N1, PIN_UART_RX, PIN_UART_TX);

    motors.begin();
    ultrasonic.begin();
    pir.begin();
    buzzer.begin(false);

    Serial.println(F("[DEV] Safe startup complete. Motors stopped. (38400 bps UART2 on GPIO16/17)"));
}

void loop() {
    uint32_t nowMs = millis();

    pollUart(nowMs);

    if (nowMs - lastSensorMs >= SENSOR_INTERVAL_MS) {
        lastSensorMs = nowMs;
        lastDistMm = ultrasonic.readDistanceMm();
        lastPir = pir.isMotionDetected();

        bool obs = obstacleDetector.update(lastDistMm);
        if (obs && !prevObstacle) {
            motors.emergencyStop();
            buzzer.setAlarm(true);
        } else if (!obs && prevObstacle) {
            buzzer.setAlarm(false);
        }
        prevObstacle = obs;
    }

    motors.update(nowMs, obstacleDetector.isObstacleActive());
    buzzer.update(nowMs);

    if (nowMs - lastTelMs >= TELEMETRY_INTERVAL_MS) {
        lastTelMs = nowMs;
        sendTelemetry();
    }

    delay(2);
}
