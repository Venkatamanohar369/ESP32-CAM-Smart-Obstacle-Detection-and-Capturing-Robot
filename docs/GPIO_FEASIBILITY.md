# GPIO Feasibility & Final Pin Mapping — V1 (Primary) & V2 (Optional)

> **Primary Build (V1):** `AI-Thinker ESP32-CAM` + **`ESP32 Dev Board`** (`esp32dev`).  
> **Optional Variant (V2):** `AI-Thinker ESP32-CAM` + `Arduino Nano` ([`docs/V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md)).  
> Quick-reference table: [`hardware/GPIO_MAPPING.md`](../hardware/GPIO_MAPPING.md).

---

## 1. AI-Thinker ESP32-CAM Complete Pin Audit

### 1.1 Internal Camera & Memory Allocations

| ESP32 GPIO | Internal Assignment | Header Exposed? | Available for External I/O? | Reason / Constraint |
| :--- | :--- | :--- | :--- | :--- |
| **GPIO 0** | Camera `XCLK` (20 MHz) + Boot Strapping | Yes (P1) | **NO** | Must be HIGH for normal boot, LOW for flash mode, and carries 20 MHz camera clock. |
| **GPIO 5, 18, 19, 21, 22, 23, 25, 26, 27, 32, 34, 35, 36, 39** | OV3660 Camera Bus | No | **NO** | Hardwired to 24-pin FPC camera connector. |
| **GPIO 16** | **PSRAM CS** | Yes (P1) | **NO** | Required for OV3660 PSRAM frame buffers. |
| **GPIO 33** | Onboard Red Status LED (Active LOW) | No | Internal LED only | Wi-Fi status heartbeat LED. |

### 1.2 Exposed Header Pins on ESP32-CAM (`P1` & `P2`)

| Pin | Function | Strapping / Conflict | Role in V1 & V2 |
| :--- | :--- | :--- | :--- |
| `5V` | 5V Power Input | Never feed `12V` | Fed from regulated `5.00V` Buck Converter |
| `GND` | Ground | — | Common Star GND |
| `GPIO 14` | `UART2_TX` | Clean when SD disabled | **V1:** Direct wire to ESP32 Dev `GPIO 16` (`RX2`) · **V2:** Via `74AHCT125` to Nano `D8` |
| `GPIO 13` | `UART2_RX` | Clean when SD disabled | **V1:** Direct wire from ESP32 Dev `GPIO 17` (`TX2`) · **V2:** Via `1kΩ/2kΩ` divider from Nano `D9` |
| `GPIO 4` | Onboard White Flash LED | Shared with SD `DATA1` | Free for dashboard Flash LED toggle (OFF at boot) |
| `GPIO 1, 3` | `UART0` (`TX`, `RX`) | `ESP32-CAM-MB` USB | Reserved for flashing & serial debug |
| `GPIO 2, 12, 15` | Unused SD pins | Boot-strapping rules | Left disconnected (MicroSD disabled) |

---

## 2. V1 Controller Pin Mapping: ESP32 Dev Board (`esp32dev`)

All 12 pins used on the ESP32 Dev Board are available on both **30-pin** and **38-pin** DevKit V1 boards, avoid SPI flash pins (`6–11`) and strapping pins (`0, 2, 5, 12, 15`), and leave `GPIO 1/3` free for USB flashing.

| # | ESP32 Dev Pin | Signal / Direction | Connected To | Conditioning / Notes |
| :---: | :--- | :--- | :--- | :--- |
| **1** | `GPIO 16` (`RX2`) | `Serial2 RX` (`3.3V`) | ESP32-CAM `GPIO 14` (`TX`) | **Direct wire** (both `3.3V`, `38400` bps) |
| **2** | `GPIO 17` (`TX2`) | `Serial2 TX` (`3.3V`) | ESP32-CAM `GPIO 13` (`RX`) | **Direct wire** (both `3.3V`, `38400` bps) |
| **3** | `GPIO 25` | `ENA` (LEDC Ch 0 PWM) | L298N `ENA` | Remove `ENA` jumper; soft-start `0–255` |
| **4** | `GPIO 26` | `ENB` (LEDC Ch 1 PWM) | L298N `ENB` | Remove `ENB` jumper; soft-start `0–255` |
| **5** | `GPIO 27` | `IN1` (Out) | L298N `IN1` | Left motor direction A |
| **6** | `GPIO 18` | `IN2` (Out) | L298N `IN2` | Left motor direction B |
| **7** | `GPIO 19` | `IN3` (Out) | L298N `IN3` | Right motor direction A |
| **8** | `GPIO 21` | `IN4` (Out) | L298N `IN4` | Right motor direction B |
| **9** | `GPIO 22` | `TRIG` (Out) | HC-SR04 `TRIG` | `10 µs` trigger pulse (`3.3V`) |
| **10** | `GPIO 23` | `ECHO` (In) | HC-SR04 `ECHO` | **`1 kΩ` series + `2 kΩ` to `GND` divider (`5.0V → 3.33V`)** |
| **11** | `GPIO 33` | `PIR IN` (In) | PIR `OUT` | `3.3V` motion signal (`HC-SR501`) |
| **12** | `GPIO 32` | `BUZZER` (Out / LEDC Ch 2) | 5V Buzzer (`-`) | `1 kΩ` → NPN (`2N2222`/`BC547`) + `1N4148` diode |

---

## 3. Optional V2 Pin Mapping: Arduino Nano (`ATmega328P`)

See [`docs/V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md) for the full V2 wiring table (`D8`/`D9` with `74AHCT125` + `1kΩ/2kΩ` UART divider, `D5`/`D6` PWM, `D4`/`D7`/`D2`/`D3` dir, `D10`/`D11` HC-SR04, `D12` PIR, `A0` buzzer).
