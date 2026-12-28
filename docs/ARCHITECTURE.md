# System & Firmware Architecture — ESP32-CAM Autonomous Surveillance Robot

This document details the **V1 Primary** architecture (`AI-Thinker ESP32-CAM` + `ESP32 Dev Board`). The optional **V2** variant (`ESP32-CAM` + `Arduino Nano`) shares the exact same UART protocol and ESP32-CAM firmware ([`docs/V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md)).

---

## 1. Firmware Architecture Diagram (V1 Primary)

```mermaid
flowchart TB
    subgraph ESP_FW["ESP32-CAM Firmware (firmware/esp32cam/)"]
        MAIN_E["main.cpp<br/>Coordinator Loop"]
        CAM["CameraManager<br/>(OV3660 + Mutex)"]
        CAP["CaptureStore<br/>(6-Slot PSRAM Ring)"]
        WEB["RobotWebServer<br/>(:80 API + :81 MJPEG)"]
        WIFI["WifiManager<br/>(Non-blocking Reconnect)"]
        TG["TelegramNotifier<br/>(Core 0 FreeRTOS Task)"]
        UB["UartBridge<br/>(Serial2 GPIO 13/14)"]
    end

    subgraph SHARED["Shared Protocol & Logic (firmware/shared/)"]
        PROTO["uart_protocol.h<br/>($CMD / $TEL + XOR Checksum)"]
        LOGIC["robot_logic.h<br/>(MotorSafetyState, ObstacleDetector, PirCooldown)"]
    end

    subgraph DEV_FW["ESP32 Dev Board Firmware — V1 (firmware/esp32dev/)"]
        MAIN_D["main.cpp<br/>Real-Time Safety Loop (Serial2 GPIO 16/17)"]
        MOT["MotorController<br/>(LEDC PWM Soft-Start + 100ms Dead-Time)"]
        US["UltrasonicSensor<br/>(Bounded 25ms Echo Timeout)"]
        PIR["PirSensor<br/>(GPIO 33 Input)"]
        BUZ["BuzzerController<br/>(Active/Passive LEDC Non-Blocking)"]
    end

    MAIN_E --> CAM & CAP & WEB & WIFI & TG & UB
    UB <-->|"Direct 3.3V 38400 bps UART2"| MAIN_D
    MAIN_D --> MOT & US & PIR & BUZ
    ESP_FW -.-> SHARED
    DEV_FW -.-> SHARED
```

---

## 2. Communication Flow Diagram

```mermaid
sequenceDiagram
    participant Browser as Web Dashboard
    participant ESP as ESP32-CAM
    participant Ctrl as ESP32 Dev Board (V1) / Nano (V2)
    participant TG as Telegram API

    Browser->>ESP: POST /api/move?dir=F&speed=180
    ESP->>Ctrl: $CMD,M,F,180*XX
    Note over Ctrl: Checks ObstacleDetector<br/>Applies 100ms dead-time & PWM ramp
    Ctrl-->>ESP: $TEL,450,0,0,F,180*XX (every 100ms)
    Browser->>ESP: GET /api/status
    ESP-->>Browser: JSON {distMm:450, pir:false, obs:false, ...}

    Note over Ctrl: PIR input goes HIGH
    Ctrl-->>ESP: $TEL,420,1,0,S,0*XX
    Note over ESP: PirCooldown rising-edge trigger
    ESP->>Ctrl: $CMD,Z,1*XX (Beep)
    ESP->>ESP: Capture OV3660 JPEG + store dist=420mm
    ESP->>TG: Core 0 HTTPS POST /sendPhoto
```

---

## 3. Sensor Event & Safety Flowchart

```mermaid
flowchart TD
    START(["Controller 60ms Sensor Tick"]) --> US_READ["Read HC-SR04 (25ms timeout)"]
    US_READ --> FILT{"2 Consecutive Readings <= 200mm?"}
    FILT -- Yes --> OBS_ON["Set Obstacle Active = TRUE<br/>Force Motor STOP + Buzzer Alarm"]
    FILT -- No --> HYST{"2 Consecutive Readings >= 230mm?"}
    HYST -- Yes --> OBS_OFF["Clear Obstacle = FALSE<br/>Silence Alarm"]
    HYST -- No --> KEEP["Keep Current Obstacle State"]

    OBS_ON & OBS_OFF & KEEP --> TEL["Send $TEL Frame to ESP32-CAM"]
    TEL --> PIR_CHK{"ESP32: PIR Rising Edge & Cooldown Elapsed?"}
    PIR_CHK -- Yes --> CAP_IMG["Acquire OV3660 Frame + Attach Distance<br/>Save to PSRAM Gallery + Queue Telegram"]
    PIR_CHK -- No --> IDLE(["Continue Loop"])
```
