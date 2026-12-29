# Wiring Diagram — V1 Primary (`ESP32-CAM` + `ESP32 Dev Board`)

> **SAFETY:** Verify polarity and `5.0V` buck converter output before powering on.  
> **NEVER** connect `12V` to ESP32-CAM, ESP32 Dev Board, PIR, HC-SR04, or the buzzer.  
> **NEVER** power the ESP32 Dev Board or ESP32-CAM from the `5.0V` Buck rail and USB cable simultaneously.  
> **Optional V2 (Arduino Nano):** See [`V2/README.md`](../../V2/README.md) for the Arduino Nano level-shifted wiring.

---

## 1. Signal Wiring & Discrete Conditioning Schematics (V1)

![V1 Wiring & Signal Conditioning Schematics](../../docs/diagrams/v1-wiring-and-conditioning.svg)

## 2. Discrete Circuit Reference Summary (V1)

- **A. Direct 3.3V UART Link:** `ESP32-CAM GPIO 14 (TX)` → `ESP32 Dev GPIO 16 (RX2)`, `ESP32 Dev GPIO 17 (TX2)` → `ESP32-CAM GPIO 13 (RX)`, with a shared `Star GND` (no level shifter required).
- **B. HC-SR04 `ECHO` Voltage Divider (`5.0V → 3.33V`, `1k/2k Div`):** `HC-SR04 ECHO` → `1 kΩ` series resistor → tap to `ESP32 Dev GPIO 23` → `2 kΩ` (or `1.8 kΩ` for `3.21V`) to `Star GND`.
- **C. 5V Buzzer Low-Side NPN Driver (`GPIO 32`):** `5.0V Buck` → `Buzzer (+)` and `1N4148` cathode; `Buzzer (-)` and `1N4148` anode → NPN (`2N2222`/`BC547`/`S8050`) Collector; `GPIO 32` → `1 kΩ` → NPN Base; NPN Emitter → `Star GND`.
