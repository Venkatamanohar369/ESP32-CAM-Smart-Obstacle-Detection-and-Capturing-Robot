# Bill of Materials (BOM) — ESP32-CAM Autonomous Surveillance Robot

> **Primary Build (V1):** `AI-Thinker ESP32-CAM` + `ESP32 Dev Board` (`3.3V` direct UART — no UART level-shifter IC required).  
> **Optional V2 Variant:** Uses an `Arduino Nano` (`5V`) instead of the `ESP32 Dev Board` (see [`docs/V2_ARDUINO_NANO.md`](../docs/V2_ARDUINO_NANO.md) for the extra `74AHCT125` + UART divider).

---

## 1. Core Modules & Power Components (V1)

| # | Component | Qty | Specification | Builder Notes | Purpose |
| :---: | :--- | :---: | :--- | :--- | :--- |
| **1** | **AI-Thinker ESP32-CAM** | 1 | ESP32-S, 24-pin FPC, `3.3V` logic / `5.0V` power in | PSRAM enabled (`4 MB` typical) | Camera streaming, web dashboard, Wi-Fi, Telegram |
| **2** | **OV3660 Camera Module** | 1 | 3MP 24-pin 0.5 mm FPC | Orientation configurable via `CAMERA_VFLIP`/`HMIRROR` | Video streaming & motion-triggered capture |
| **3** | **ESP32-CAM-MB Programmer** | 1 | CH340C USB-UART + `IO0`/`RST` buttons | Data USB cable required | Firmware flashing & `UART0` debug console |
| **4** | **ESP32 Dev Board** | 1 | `ESP32-WROOM-32` DevKit (30-pin or 38-pin, `esp32dev`, `3.3V` logic) | Connects directly to ESP32-CAM over `3.3V` UART2 | Real-time motor PWM, ultrasonic, PIR, buzzer |
| **5** | **PIR Motion Sensor** | 1 | Digital motion detector (`HC-SR501`, `3.3V` output) | Output connected to `ESP32 Dev GPIO 33` | Human motion detection |
| **6** | **HC-SR04 Ultrasonic Sensor** | 1 | `5V` ultrasonic distance sensor | `TRIG` (`GPIO 22`), `ECHO` via `1kΩ + 2kΩ` divider (`GPIO 23`) | Distance measurement & emergency stop |
| **7** | **L298N Dual H-Bridge Module** | 1 | Dual H-bridge, `2 A/ch` DC max, onboard `78M05` | Remove `5V-EN`, `ENA`, and `ENB` jumpers | Drives 2× BO motors (`5V-EN` jumper **REMOVED**) |
| **8** | **Single-Shaft BO Motors** | 2 | Geared DC motor, rated `6–12 V` | Driven with soft-start PWM ramping | Left & right differential drive |
| **9** | **Small 5V Buzzer** | 1 | `5V` nominal (active or passive) | Set `BUZZER_PASSIVE_MODE` in `config.h` | Obstacle & motion audio alert (`GPIO 32` via NPN) |
| **10** | **12V, 3A DC Adapter** | 1 | `12.0 V`, `3.0 A` (`36 W`) | Center-positive barrel / screw terminal | Main robot power supply |
| **11** | **Buck Converter** | 1 | Step-down DC-DC (`≥ 2.0 A` continuous, e.g. `LM2596S`/`MP1584EN`) | Tune output to `5.00V ± 0.10V` before connecting logic | Steps `12V → 5.00V` for logic rail |
| **12** | **Robot Chassis & Wires** | 1 set | 2 driven motor mounts + passive support wheels/caster | Verify free-spinning passive wheels or ball caster | Mechanical platform & signal wiring |

---

## 2. Minimal Safety & Conditioning Parts (V1)

| # | Component | Qty | Exact Specification & Rating | Category | Purpose |
| :---: | :--- | :---: | :--- | :--- | :--- |
| **P1** | **ECHO Voltage Divider Resistors** | 2 | **`1 kΩ`** (1/4 W) + **`2 kΩ`** (or `1.8 kΩ`, 1/4 W) | Level Conditioning | Steps `5.0V` HC-SR04 `ECHO` down to `3.33V` for `ESP32 Dev GPIO 23` |
| **P2** | **NPN Transistor** | 1 | **`2N2222`**, **`BC547`**, or **`S8050`** (`≥ 30V`, `≥ 200 mA`) | Driver | Low-side switch isolating 5V buzzer load from `ESP32 Dev GPIO 32` |
| **P3** | **Flyback Diode** | 1 | **`1N4148`** (fast signal) or **`1N4007`** | Protection | Clamps inductive flyback across 5V buzzer |
| **P4** | **Base Resistor** | 1 | **`1 kΩ`** (1/4 W) | Bias | Base current-limiting resistor for buzzer NPN transistor |
| **P5** | **12V Bus Bulk Capacitor** | 1 | **`470 µF – 1000 µF` Electrolytic, ≥ `25 V`** | Decoupling | Buffers motor inrush & inductive spikes at L298N `+12V` |
| **P6** | **5V Rail / ESP32 Bulk Cap** | 1–2 | **`470 µF` Low-ESR Electrolytic, ≥ `10 V` (`16 V` pref.)** | Decoupling | Prevents ESP32-CAM brownouts during Wi-Fi TX + OV3660 capture |
| **P7** | **Ceramic Decoupling Caps** | 5 | **`100 nF` (`0.1 µF`) Ceramic, ≥ `25 V`** | Decoupling | 1× 12V bus, 1× ESP32-CAM `5V`, 1× ESP32 Dev `5V`, 1× across each BO motor |
| **P8** | **Inline Fuse + Holder** | 1 | **`3.0 A` Fast-Blow Fuse** (`5×20 mm` or blade) + inline holder | Protection | Overcurrent protection for `12V 3A` supply & wiring |
| **P9** | **Main Power Switch** | 1 | **SPST Toggle / Rocker Switch, ≥ `12 V / 5 A`** | Protection | Clean manual power cut-off on `12V` input |
| **P10** | **Power Hookup Wire** | 1–2 m | **`20–22 AWG` Stranded Copper** (Red/Black) | Wiring | Low-drop star power & star ground distribution |
| **P11** | **Swivel / Ball Caster Wheel** | 1 | Standard chassis ball caster | Conditional | Required if chassis uses only 2 wheels without passive support |

---

## 3. Optional V2 Differences (Arduino Nano Variant)

If you choose to build the optional **V2** variant using an **Arduino Nano (`ATmega328P`, `5V`)** instead of the **ESP32 Dev Board**:
- Replace **#4 (ESP32 Dev Board)** with **Arduino Nano (`5V / 16 MHz`)**.
- Add **`74AHCT125` / `74HCT125`** level buffer (`ESP32-CAM GPIO 14 → Nano D8`) and a **`1 kΩ + 2 kΩ` UART divider** (`Nano D9 → ESP32-CAM GPIO 13`).
- Move the `1 kΩ + 2 kΩ` divider from HC-SR04 `ECHO` (Nano `D11` accepts `5V` directly).
- See [`docs/V2_ARDUINO_NANO.md`](../docs/V2_ARDUINO_NANO.md) for the complete V2 pinout and wiring.
