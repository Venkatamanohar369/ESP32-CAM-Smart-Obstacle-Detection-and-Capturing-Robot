# System Block Diagram — ESP32-CAM Autonomous Surveillance Robot (V1 Primary)

```mermaid
flowchart TB
    USER["User Browser / Mobile Device<br/>(Wi-Fi 2.4 GHz)"] <-->|"HTTP Port 80 (Dashboard & REST API)<br/>Port 81 (MJPEG Live Stream)"| ESP["AI-Thinker ESP32-CAM<br/>(Coordinator + OV3660 + PSRAM)"]

    CAM["OV3660 3MP Camera<br/>(24-pin FPC + PSRAM)"] -->|"DVP Parallel + SCCB"| ESP
    ESP -->|"HTTPS POST /sendPhoto<br/>(WiFiClientSecure)"| TG["Telegram Bot API<br/>(api.telegram.org:443)"]

    ESP <-->|"Direct 3.3V UART2 (38400 bps)<br/>TX: GPIO14 -> GPIO16 (RX2)<br/>RX: GPIO17 (TX2) -> GPIO13"| DEV["ESP32 Dev Board (V1 Primary)<br/>(Real-Time Sensor & Motor Controller)"]

    PIR["PIR Motion Sensor<br/>(GPIO 33)"] --> DEV
    US["HC-SR04 Ultrasonic<br/>(GPIO 22 TRIG / GPIO 23 ECHO via 1k+2k Div)"] <--> DEV
    DEV -->|"GPIO 32 -> NPN Driver"| BUZ["5V Buzzer"]
    DEV -->|"ENA/ENB (GPIO 25/26 PWM)<br/>IN1-4 (GPIO 27/18/19/21)"| L298N["L298N Dual H-Bridge<br/>(5V-EN Jumper REMOVED)"]
    L298N --> M["2x BO Motors (6-12V)"]
```

> **Optional V2 Variant:** Replaces `ESP32 Dev Board` with an `Arduino Nano (5V)` using a `74AHCT125` buffer + `1kΩ/2kΩ` UART divider — see [`docs/V2_ARDUINO_NANO.md`](../../docs/V2_ARDUINO_NANO.md).
