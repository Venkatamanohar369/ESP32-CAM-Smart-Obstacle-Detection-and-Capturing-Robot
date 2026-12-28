# Hardware Architecture & Design — ESP32-CAM Autonomous Surveillance Robot

> **Primary Build (V1):** **`AI-Thinker ESP32-CAM` + `ESP32 Dev Board`** (`3.3V` direct UART, minimal parts).  
> **Optional Variant (V2):** `AI-Thinker ESP32-CAM` + `Arduino Nano` ([`docs/V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md)).  
> **Safety Notice:** Always verify `5.0V` buck regulator output with a multimeter before connecting logic boards. Never feed `12V` to any `5V` or `3.3V` pin.

---

## 1. Hardware Overview

1. **Core Components ([`source_material/PROJECT_BRIEF.md`](../source_material/PROJECT_BRIEF.md)):**
   - Camera & Wi-Fi Coordinator: **AI-Thinker ESP32-CAM** with **OV3660** 3MP camera
   - Motor & Sensor Controller (V1): **ESP32 Dev Board** (`esp32dev`, `3.3V` logic)
   - Sensors: **PIR** (`HC-SR501`, human motion detection), **HC-SR04** (ultrasonic distance measurement)
   - Motor subsystem: **L298N** dual H-bridge motor driver, **2 single-shaft BO motors (rated 6–12V)**
   - Alerting: **Small 5V buzzer** (driven via `1kΩ + NPN + 1N4148`)
   - Power parts: **12V, 3A adapter**, **buck converter (`5.00V`)**, **capacitors, resistors, and `3.0A` fuse**
   - Communication: **Wi-Fi**, browser web interface, **Telegram Bot API**

2. **Chassis & Mechanical Layout ([`docs/images/esp32-cam-robot-project.jpg`](images/esp32-cam-robot-project.jpg)):**
   - Double-deck yellow robot chassis with four wheels supporting the 2-motor differential drive layout (2 driven BO motors + 2 passive support wheels).
   - Front-mounted **PIR motion sensor** (white Fresnel dome on front-left), **AI-Thinker ESP32-CAM** module mounted upright in the center-front, and **HC-SR04** ultrasonic sensor on front-center-right.
   - Top-mounted **12V adapter** feed with internal buck converter and motor driver mounted cleanly between decks.

---

## 2. Controller Specifications: AI-Thinker ESP32-CAM & ESP32 Dev Board

### 2.1 AI-Thinker ESP32-CAM
- **SoC / Memory:** ESP32-S dual-core LX6 up to 240 MHz, 4 MB Flash + 4 MB PSRAM (`GPIO 16`).
- **USB-UART Interface:** Uses **ESP32-CAM-MB** (CH340C wired to `GPIO 1` / `GPIO 3`).
- **Onboard Pins Used:** 24-pin camera FPC (`GPIO 0, 5, 18, 19, 21, 22, 23, 25, 26, 27, 32, 34, 35, 36, 39`), PSRAM (`GPIO 16`), Flash LED (`GPIO 4`), Red Status LED (`GPIO 33`).
- **Why Dual-Controller?** Separating the camera/Wi-Fi/HTTP/TLS workload (`ESP32-CAM`) from motor PWM, ultrasonic timing, PIR, and buzzer control (`ESP32 Dev Board` in V1, or `Arduino Nano` in optional V2) keeps `UART0` (`GPIO 1/3`) and `GPIO 4` Flash LED free while guaranteeing deterministic `<30 ms` obstacle braking.

### 2.2 Why V1 Uses an ESP32 Dev Board
- **Native `3.3V` UART:** Both the `ESP32-CAM` (`GPIO 13/14`) and `ESP32 Dev Board` (`GPIO 16/17`) operate at `3.3V`, eliminating the `74AHCT125` level-shifter IC and UART voltage divider required by 5V microcontrollers.
- **Hardware LEDC PWM & Hardware `Serial2`:** Clean 8-bit LEDC PWM for `ENA`/`ENB` and passive buzzer tones, plus hardware `Serial2` with zero timer conflicts.
- **Minimal Conditioning:** Only the `5V` `HC-SR04 ECHO` line needs a simple `1kΩ + 2kΩ` resistor divider (`5.0V → 3.33V`) into `GPIO 23`.

---

## 3. OV3660 Camera Notes
1. **Mandatory PSRAM:** `BOARD_HAS_PSRAM` and `-mfix-esp32-psram-cache-issue` build flags are enabled for VGA (`640×480`) dual-buffered MJPEG (`fb_count = 2`).
2. **Image Orientation:** Configurable via `CAMERA_VFLIP` and `CAMERA_HMIRROR` in `config/config.h`.
3. **Thermal Management:** Streaming is capped at ~25 fps (`35 ms` delay) and VGA resolution to prevent OV3660 overheating during long sessions.

---

## 4. Peripheral & Actuator Summary (V1)

| Component | Interface on V1 (`ESP32 Dev Board`) | Logic Level | Key Design Note |
| :--- | :--- | :--- | :--- |
| **PIR Motion Sensor** | `GPIO 33` (Digital In) | `3.3V` (`HC-SR501` output) | Rising-edge capture with `8000 ms` cooldown |
| **HC-SR04 Ultrasonic** | `GPIO 22` (`TRIG`), `GPIO 23` (`ECHO`) | `3.3V` TRIG, **`5V` ECHO → `1k/2k` divider (`3.33V`)** | `25 ms` bounded `pulseIn` timeout |
| **L298N Motor Driver** | `GPIO 25/26` (`ENA`/`ENB`), `27/18/19/21` (`IN1–4`) | `3.3V` (`VIH ≥ 2.3V`) | `5V-EN`, `ENA`, `ENB` jumpers removed |
| **2× BO Motors (6–12V)** | L298N `OUT1–4` | `~9–10V` effective | `100 nF` cap across each motor; soft-start PWM |
| **Small 5V Buzzer** | `GPIO 32` (`1kΩ` + NPN + `1N4148`) | `5V` coil/piezo | Supports active (`HIGH/LOW`) and passive (`ledcWriteTone`) |

---

## 5. V1 vs Optional V2 Comparison

| Aspect | V1 (Primary Build) | V2 (Optional Variant) |
| :--- | :--- | :--- |
| **Motor/Sensor MCU** | **ESP32 Dev Board** (`esp32dev`, `3.3V`) | **Arduino Nano** (`ATmega328P`, `5V`) |
| **UART Link** | **Direct `3.3V` wires** (`GPIO 13/14 ↔ GPIO 17/16`) | `74AHCT125` buffer + `1kΩ/2kΩ` divider (`GPIO 13/14 ↔ D9/D8`) |
| **HC-SR04 ECHO** | `1kΩ + 2kΩ` divider (`5V → 3.33V`) to `GPIO 23` | Direct `5V` to `Nano D11` |
| **PlatformIO Build** | `python3 robot.py build` (`esp32cam` + `esp32dev`) | `python3 robot.py build v2` (`esp32cam` + `nanoatmega328`) |
| **Documentation** | Main README, `hardware/`, `docs/` | [`docs/V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md) |
