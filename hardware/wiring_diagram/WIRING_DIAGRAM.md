# Wiring Diagram — V1 Primary (`ESP32-CAM` + `ESP32 Dev Board`)

> **SAFETY:** Verify polarity and `5.0V` buck converter output before powering on.  
> **NEVER** connect `12V` to ESP32-CAM, ESP32 Dev Board, PIR, HC-SR04, or the buzzer.  
> **NEVER** power the ESP32 Dev Board or ESP32-CAM from the `5.0V` Buck rail and USB cable simultaneously.  
> **Optional V2 (Arduino Nano):** See [`docs/V2_ARDUINO_NANO.md`](../../docs/V2_ARDUINO_NANO.md) for the Arduino Nano level-shifted wiring.

---

## 1. Signal & Minimal Level Conditioning Diagram (V1)

```mermaid
flowchart LR
    subgraph ESP["AI-Thinker ESP32-CAM (3.3V Logic)"]
        E14["GPIO 14 (UART2_TX)"]
        E13["GPIO 13 (UART2_RX)"]
    end

    subgraph DEV["ESP32 Dev Board (3.3V Logic)"]
        D16["GPIO 16 (Serial2 RX2)"]
        D17["GPIO 17 (Serial2 TX2)"]
        D2526["GPIO 25 (ENA), GPIO 26 (ENB)"]
        D_IN["GPIO 27/18 (IN1/IN2)<br/>GPIO 19/21 (IN3/IN4)"]
        D22["GPIO 22 (TRIG)"]
        D23["GPIO 23 (ECHO)"]
        D33["GPIO 33 (PIR OUT)"]
        D32["GPIO 32 (Buzzer Ctrl)"]
    end

    E14 -->|"Direct 3.3V"| D16
    D17 -->|"Direct 3.3V"| E13

    D2526 --> L298N["L298N Motor Driver<br/>(5V-EN, ENA, ENB Jumpers REMOVED)"]
    D_IN --> L298N
    L298N -->|"OUT1/2 + 100nF"| ML["Left BO Motor"]
    L298N -->|"OUT3/4 + 100nF"| MR["Right BO Motor"]

    D22 -->|"3.3V TRIG"| US["HC-SR04 (5V VCC)"]
    US -->|"5.0V ECHO -> 1k/2k Div (3.33V)"| D23
    PIR["PIR Sensor (HC-SR501, 3.3V OUT)"] --> D33
    D32 -->|"1kOhm + NPN + 1N4148"| BUZ["5V Buzzer"]
```

---

## 2. Discrete Circuit Details (V1)

### A. Direct 3.3V UART Link (No Level Shifter Needed)
```text
  ESP32-CAM GPIO 14 (TX) ────────────────────────── ESP32 Dev GPIO 16 (RX2)
  ESP32-CAM GPIO 13 (RX) ────────────────────────── ESP32 Dev GPIO 17 (TX2)
  Common Star GND        ────────────────────────── ESP32 Dev GND
```

### B. HC-SR04 `ECHO` Resistor Voltage Divider (`5.0V → 3.33V`)
```text
  HC-SR04 ECHO (5.0V) ────[ 1 kΩ ]────┬──── ESP32 Dev GPIO 23 (3.33V)
                                      │
                                   [ 2 kΩ ] (or 1.8 kΩ -> 3.21V)
                                      │
                                   Star GND
```

### C. 5V Buzzer Low-Side NPN Driver (`ESP32 Dev GPIO 32`)
```text
  5.0V Buck ────┬──── Buzzer (+)
                │
             [1N4148] (Cathode to 5.0V, Anode to Collector)
                │
                ├──── Buzzer (-)
                │
             Collector
  GPIO 32 ──[ 1 kΩ ]── Base (NPN: 2N2222 / BC547 / S8050)
             Emitter
                │
             Star GND
```
