// Host-side strict unit & adversarial tests for shared firmware logic and controller drivers.
// V1 (ESP32 Dev): g++ -std=c++17 -Wall -Wextra -Werror -pedantic -Itests/native/stubs -Ifirmware/shared/include -Ifirmware/esp32dev/include tests/native/test_firmware_logic.cpp -o /tmp/t && /tmp/t
// V2 (Nano):      g++ -std=c++17 -Wall -Wextra -Werror -pedantic -DUSE_V2_NANO -Itests/native/stubs -Ifirmware/shared/include -Ifirmware/nano/include tests/native/test_firmware_logic.cpp -o /tmp/t && /tmp/t
#include <Arduino.h>
#include "uart_protocol.h"
#include "robot_logic.h"
#ifdef USE_V2_NANO
#include "nano_pins.h"
#else
#include "dev_pins.h"
#endif
#include "buzzer_controller.h"
#include "motor_controller.h"

static int g_fail = 0, g_run = 0;
#define CHECK(cond) do { ++g_run; if (!(cond)) { ++g_fail; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

using namespace robot_proto;
using namespace robot_logic;

static void test_protocol() {
    char frame[MAX_FRAME_LEN], payload[MAX_FRAME_LEN];
    CHECK(formatFrame(frame, sizeof frame, "TEL,450,1,0,F,180") > 0);
    CHECK(parseFrame(frame, payload, sizeof payload));
    CHECK(strcmp(payload, "TEL,450,1,0,F,180") == 0);

    // Accept \r\n and no trailing newline, and lowercase hex checksum
    char crlf[MAX_FRAME_LEN];
    snprintf(crlf, sizeof crlf, "%s", frame);
    size_t flen = strlen(crlf);
    crlf[flen - 1] = '\r';
    crlf[flen] = '\n';
    crlf[flen + 1] = '\0';
    CHECK(parseFrame(crlf, payload, sizeof payload));
    crlf[flen - 1] = '\0'; // strip trailing \r so no newline
    CHECK(parseFrame(crlf, payload, sizeof payload));

    char lower[MAX_FRAME_LEN];
    strcpy(lower, frame);
    for (size_t i = 0; lower[i]; ++i) {
        if (lower[i] >= 'A' && lower[i] <= 'F' && i >= strlen(lower) - 4) {
            lower[i] = static_cast<char>(lower[i] - 'A' + 'a');
        }
    }
    CHECK(parseFrame(lower, payload, sizeof payload));

    // Reject corrupted checksum, invalid hex, missing '$', empty payload, nullptrs
    char bad[MAX_FRAME_LEN]; strcpy(bad, frame);
    size_t n = strlen(bad);
    bad[n - 2] = (bad[n - 2] == '0') ? '1' : '0';
    CHECK(!parseFrame(bad, payload, sizeof payload));
    CHECK(!parseFrame("NO_DOLLAR*00", payload, sizeof payload));
    CHECK(!parseFrame("$A*ZZ", payload, sizeof payload));
    CHECK(!parseFrame("$A*G0", payload, sizeof payload));
    CHECK(!parseFrame("$*00", payload, sizeof payload));
    CHECK(!parseFrame("", payload, sizeof payload));
    CHECK(!parseFrame(nullptr, payload, sizeof payload));
    CHECK(!parseFrame(frame, nullptr, sizeof payload));
    CHECK(!parseFrame(frame, payload, 1));

    // Exact buffer boundary: MAX_FRAME_LEN - 6 payload fits, MAX_FRAME_LEN - 5 overflows
    char fit[MAX_FRAME_LEN];
    memset(fit, 'A', MAX_FRAME_LEN - 6);
    fit[MAX_FRAME_LEN - 6] = '\0';
    char out[MAX_FRAME_LEN];
    CHECK(formatFrame(out, sizeof out, fit) == MAX_FRAME_LEN - 1);
    CHECK(parseFrame(out, payload, sizeof payload));

    char over[MAX_FRAME_LEN];
    memset(over, 'A', MAX_FRAME_LEN - 5);
    over[MAX_FRAME_LEN - 5] = '\0';
    CHECK(formatFrame(out, sizeof out, over) == 0);

    TelemetryPacket t{};
    CHECK(parseTelemetryPayload("TEL,450,1,0,F,180", t));
    CHECK(t.distanceMm == 450 && t.pirTriggered && !t.obstacleActive && t.motorDir == MotorDir::FORWARD && t.currentPwm == 180);
    CHECK(parseTelemetryPayload("TEL,-1,0,1,S,0", t));
    CHECK(t.distanceMm == -1 && t.obstacleActive && t.motorDir == MotorDir::STOP);
    CHECK(parseTelemetryPayload("TEL,100,0,0,L,999", t) && t.currentPwm == 255); // clamped
    CHECK(!parseTelemetryPayload("TEL,1,2,3", t));
    CHECK(!parseTelemetryPayload("TEL,,0,0,S,0", t));      // empty distance must NOT become 0 mm
    CHECK(!parseTelemetryPayload("TEL,10x,0,0,S,0", t));   // trailing garbage rejected
    CHECK(!parseTelemetryPayload("TEL, 10,0,0,S,0", t));   // leading whitespace rejected
    CHECK(!parseTelemetryPayload("TEL,100,0,0,FX,0", t));  // multi-char dir rejected
    CHECK(!parseTelemetryPayload("TEL,100,0,0,?,0", t));   // invalid dir rejected
    CHECK(!parseTelemetryPayload("CMD,PING", t));
    CHECK(LINK_BAUD == 38400UL);
    CHECK(dirToChar(charToDir('f')) == 'F');
    CHECK(charToDir('?') == MotorDir::STOP);

    // Command payload parser (shared by V1 esp32dev and V2 nano)
    CommandPacket cmd{};
    CHECK(parseCommandPayload("CMD,M,F,180", cmd) && cmd.type == CmdType::MOVE && cmd.motorDir == MotorDir::FORWARD && cmd.speed == 180);
    CHECK(parseCommandPayload("CMD,M,b,0", cmd) && cmd.type == CmdType::MOVE && cmd.motorDir == MotorDir::BACKWARD && cmd.speed == 0);
    CHECK(parseCommandPayload("CMD,Z,0", cmd) && cmd.type == CmdType::BUZZER && cmd.buzzerMode == 0);
    CHECK(parseCommandPayload("CMD,Z,2", cmd) && cmd.type == CmdType::BUZZER && cmd.buzzerMode == 2);
    CHECK(parseCommandPayload("CMD,CFG,5,0", cmd) && cmd.type == CmdType::CONFIG && cmd.obstacleCm == 5 && !cmd.passiveBuzzer);
    CHECK(parseCommandPayload("CMD,CFG,200,1", cmd) && cmd.type == CmdType::CONFIG && cmd.obstacleCm == 200 && cmd.passiveBuzzer);
    CHECK(parseCommandPayload("CMD,PING", cmd) && cmd.type == CmdType::PING);
    CHECK(!parseCommandPayload("CMD,M,F,-1", cmd));
    CHECK(!parseCommandPayload("CMD,M,F,256", cmd));
    CHECK(!parseCommandPayload("CMD,M,F,", cmd));
    CHECK(!parseCommandPayload("CMD,M,?,100", cmd));
    CHECK(!parseCommandPayload("CMD,M,FX,100", cmd));
    CHECK(!parseCommandPayload("CMD,Z,-1", cmd));
    CHECK(!parseCommandPayload("CMD,Z,3", cmd));
    CHECK(!parseCommandPayload("CMD,CFG,4,0", cmd));
    CHECK(!parseCommandPayload("CMD,CFG,201,0", cmd));
    CHECK(!parseCommandPayload("CMD,CFG,20,2", cmd));
    CHECK(!parseCommandPayload("CMD,CFG,20,abc", cmd));
    CHECK(!parseCommandPayload("CMD,UNKNOWN", cmd));
    CHECK(!parseCommandPayload(nullptr, cmd));
}

static void test_echo_conversion() {
    CHECK(echoUsToMm(0) == -1);
    CHECK(echoUsToMm(115) == -1);       // 19 mm (< 20 mm)
    CHECK(echoUsToMm(116) == 20);       // exact 20 mm lower bound
    CHECK(echoUsToMm(1160) == 200);     // 20.0 cm
    CHECK(echoUsToMm(5800) == 1000);    // 1 m
    CHECK(echoUsToMm(23200) == 4000);   // exact 4000 mm upper bound
    CHECK(echoUsToMm(23258) == -1);     // > 4000 mm
    CHECK(echoUsToMm(30000) == -1);
}

static void test_obstacle_detector() {
    ObstacleDetector d(200, 30);
    CHECK(!d.update(201));              // just above threshold -> stays clear
    CHECK(!d.update(200));              // 1st hit at exact threshold
    CHECK(d.update(200));               // 2nd hit -> active
    CHECK(d.update(-1));                // missed echo must NOT clear
    CHECK(d.update(229));               // just below 230 mm hysteresis -> stays active
    CHECK(d.update(230));               // 1st clear hit at exact hysteresis bound
    CHECK(!d.update(230));              // 2nd clear hit -> cleared
    CHECK(!d.update(150));              // single close reading alone does not trigger
    CHECK(!d.update(500));              // ...and resets counter
    CHECK(!d.update(150));
    d.setThresholdMm(50);
    CHECK(d.thresholdMm() == 50);
    d.setThresholdMm(2000);
    CHECK(d.thresholdMm() == 2000);
    d.setThresholdMm(49);               // out of range ignored
    d.setThresholdMm(2001);             // out of range ignored
    CHECK(d.thresholdMm() == 2000);
}

static void test_motor_state() {
    MotorSafetyState m(1200);
    uint32_t t = 1000;
    m.setCommand(MotorDir::FORWARD, 200, t);
    m.update(t, false);
    CHECK(m.activeDir() == MotorDir::FORWARD);
    for (int i = 0; i < 20; ++i) { t += 20; m.refreshWatchdog(t); m.update(t, false); }
    CHECK(m.currentPwm() == 200);       // soft-start reached target

    // reducing speed drops PWM immediately on next ramp tick
    m.setCommand(MotorDir::FORWARD, 110, t);
    m.update(t + 20, false);
    CHECK(m.currentPwm() == 110);

    // direction reversal enforces coast dead-time
    m.setCommand(MotorDir::BACKWARD, 200, t);
    CHECK(m.activeDir() == MotorDir::STOP && m.isInDeadtime());
    m.update(t + 50, false);
    CHECK(m.activeDir() == MotorDir::STOP);
    // STOP during dead-time cancels dead-time immediately
    m.setCommand(MotorDir::STOP, 0, t + 60);
    CHECK(m.activeDir() == MotorDir::STOP && !m.isInDeadtime());

    // Re-enter reversal dead-time and let it complete
    m.setCommand(MotorDir::FORWARD, 180, t + 70);
    m.update(t + 70, false);
    CHECK(m.activeDir() == MotorDir::FORWARD);
    m.setCommand(MotorDir::BACKWARD, 200, t + 80);
    CHECK(m.isInDeadtime());
    m.refreshWatchdog(t + 180);
    m.update(t + 180, false);
    CHECK(!m.isInDeadtime() && m.activeDir() == MotorDir::BACKWARD);

    // watchdog stops motors when commands stop arriving
    uint32_t last = t + 180;
    m.update(last + 1199, false);
    CHECK(m.activeDir() == MotorDir::BACKWARD);
    m.update(last + 1200, false);
    CHECK(m.activeDir() == MotorDir::STOP && m.currentPwm() == 0);

    // speed=0 behaves as STOP even with direction=FORWARD
    m.setCommand(MotorDir::FORWARD, 0, last + 1210);
    CHECK(m.activeDir() == MotorDir::STOP && m.currentPwm() == 0);

    // obstacle blocks FORWARD both from STOP and when switching from LEFT -> FORWARD
    MotorSafetyState o(1200);
    o.setCommand(MotorDir::FORWARD, 200, 5000);
    o.update(5000, true);
    CHECK(o.activeDir() == MotorDir::STOP);
    o.setCommand(MotorDir::LEFT, 200, 5010);
    o.update(5010, true);
    CHECK(o.activeDir() == MotorDir::LEFT);
    o.setCommand(MotorDir::FORWARD, 200, 5020);
    o.update(5020, true);
    CHECK(o.activeDir() == MotorDir::STOP && o.currentPwm() == 0);

    // millis() 32-bit wraparound safety
    MotorSafetyState w(1200);
    uint32_t wt = 0xFFFFFF00UL;
    w.setCommand(MotorDir::FORWARD, 180, wt);
    w.update(wt + 300U, false);
    CHECK(w.activeDir() == MotorDir::FORWARD);
    w.update(wt + 1200U, false);
    CHECK(w.activeDir() == MotorDir::STOP && w.currentPwm() == 0);
}

static void test_pir_cooldown() {
    PirCooldown p(8000);
    CHECK(!p.update(false, 0));
    CHECK(p.update(true, 100));         // rising edge fires
    CHECK(!p.update(true, 200));        // held high: no re-fire
    CHECK(!p.update(false, 300));
    CHECK(!p.update(true, 8099));       // 1 ms before cooldown ends
    CHECK(!p.update(false, 8100));
    CHECK(p.update(true, 8100));        // exact cooldown boundary fires

    // 32-bit millis() wraparound safety
    PirCooldown pw(8000);
    uint32_t pt = 0xFFFFFF00UL;
    CHECK(pw.update(true, pt));
    CHECK(!pw.update(false, pt + 100U));
    CHECK(!pw.update(true, pt + 500U));
    CHECK(!pw.update(false, pt + 600U));
    CHECK(pw.update(true, pt + 9000U));
}

static void test_buzzer() {
    BuzzerController b;
    stub::now() = 0;
    b.begin(false);
    CHECK(digitalRead(PIN_BUZZER) == LOW);

    // Alarm pulse ON (0-250 ms) & OFF (250-500 ms); beep does not cancel alarm
    b.setAlarm(true);
    stub::now() = 0;   b.update(0);      CHECK(digitalRead(PIN_BUZZER) == HIGH);
    stub::now() = 300; b.update(300);    CHECK(digitalRead(PIN_BUZZER) == LOW);
    b.triggerBeep(100);                  CHECK(digitalRead(PIN_BUZZER) == HIGH);
    stub::now() = 450; b.update(450);
    stub::now() = 600; b.update(600);    CHECK(digitalRead(PIN_BUZZER) == HIGH);
    b.setAlarm(false);                   CHECK(digitalRead(PIN_BUZZER) == LOW);
    stub::now() = 750; b.update(750);    CHECK(digitalRead(PIN_BUZZER) == LOW);

    // zero-duration beep is a no-op
    b.triggerBeep(0);
    CHECK(digitalRead(PIN_BUZZER) == LOW);

    // passive mode uses tone() / ledcWriteTone() and mode switching silences cleanly
    BuzzerController p; p.begin(true);
    stub::now() = 1000; p.triggerBeep(50);
    CHECK(stub::toneHz() == 2000);
    stub::now() = 1100; p.update(1100);
    CHECK(stub::toneHz() == 0 && digitalRead(PIN_BUZZER) == LOW);
    p.triggerBeep(200);
    p.setPassiveMode(false);
    CHECK(stub::toneHz() == 0 && digitalRead(PIN_BUZZER) == LOW);
}

static void test_motor_outputs() {
    MotorController mc(1200);
    mc.begin();
    CHECK(digitalRead(PIN_L298N_IN1) == LOW && digitalRead(PIN_L298N_IN2) == LOW);
    CHECK(digitalRead(PIN_L298N_IN3) == LOW && digitalRead(PIN_L298N_IN4) == LOW);

    auto stepTo = [&](MotorDir d, uint8_t spd, uint32_t& t) {
        mc.setCommand(d, spd, t);
        for (int i = 0; i < 20; ++i) { t += 20; mc.setCommand(d, spd, t); mc.update(t, false); }
    };

    uint32_t t = 100;
    stepTo(MotorDir::FORWARD, 255, t);
    CHECK(digitalRead(PIN_L298N_IN1) == HIGH && digitalRead(PIN_L298N_IN2) == LOW);
    CHECK(digitalRead(PIN_L298N_IN3) == HIGH && digitalRead(PIN_L298N_IN4) == LOW);
    CHECK(stub::pwm()[PIN_L298N_ENA] == 255 && stub::pwm()[PIN_L298N_ENB] == 255);

    stepTo(MotorDir::BACKWARD, 180, t);
    CHECK(digitalRead(PIN_L298N_IN1) == LOW && digitalRead(PIN_L298N_IN2) == HIGH);
    CHECK(digitalRead(PIN_L298N_IN3) == LOW && digitalRead(PIN_L298N_IN4) == HIGH);
    CHECK(stub::pwm()[PIN_L298N_ENA] == 180 && stub::pwm()[PIN_L298N_ENB] == 180);

    stepTo(MotorDir::LEFT, 150, t);
    CHECK(digitalRead(PIN_L298N_IN1) == LOW && digitalRead(PIN_L298N_IN2) == HIGH);
    CHECK(digitalRead(PIN_L298N_IN3) == HIGH && digitalRead(PIN_L298N_IN4) == LOW);

    stepTo(MotorDir::RIGHT, 150, t);
    CHECK(digitalRead(PIN_L298N_IN1) == HIGH && digitalRead(PIN_L298N_IN2) == LOW);
    CHECK(digitalRead(PIN_L298N_IN3) == LOW && digitalRead(PIN_L298N_IN4) == HIGH);

    mc.emergencyStop();
    CHECK(digitalRead(PIN_L298N_IN1) == LOW && digitalRead(PIN_L298N_IN3) == LOW);
    CHECK(stub::pwm()[PIN_L298N_ENA] == 0 && stub::pwm()[PIN_L298N_ENB] == 0);
}

int main() {
    test_protocol();
    test_echo_conversion();
    test_obstacle_detector();
    test_motor_state();
    test_pir_cooldown();
    test_buzzer();
    test_motor_outputs();
    printf("%d checks, %d failed\n", g_run, g_fail);
    return g_fail ? 1 : 0;
}
