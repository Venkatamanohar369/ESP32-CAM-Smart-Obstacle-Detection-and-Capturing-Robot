# GPIO Mapping Reference — V1 (Primary) & V2 (Optional)

> **Primary Build (V1):** `AI-Thinker ESP32-CAM` + **`ESP32 Dev Board`** (`3.3V` direct UART2 at `38400 bps`).  
> **Optional Build (V2):** `AI-Thinker ESP32-CAM` + `Arduino Nano` (see Section 3 & [`docs/V2_ARDUINO_NANO.md`](../docs/V2_ARDUINO_NANO.md)).

---

## 1. AI-Thinker ESP32-CAM Pin Mapping (V1 & V2)

| Pin | Function | Direction | V1 Connection (`ESP32 Dev`) | V2 Optional (`Nano`) |
| :--- | :--- | :---: | :--- | :--- |
| `GPIO 14` | `UART2_TX` | Out (`3.3V`) | **Direct wire** → ESP32 Dev `GPIO 16` (`RX2`) | Via `74AHCT125` → Nano `D8` (`RX`) |
| `GPIO 13` | `UART2_RX` | In (`3.3V`) | **Direct wire** ← ESP32 Dev `GPIO 17` (`TX2`) | Via `1kΩ/2kΩ` divider ← Nano `D9` (`TX`) |
| `GPIO 4` | Onboard White Flash LED | Out | Kept free; OFF at startup; dashboard toggle | Same |
| `GPIO 33` | Onboard Red Status LED | Out | Active LOW Wi-Fi heartbeat | Same |
| `GPIO 1, 3` | `UART0` (`TX`, `RX`) | I/O | Reserved for `ESP32-CAM-MB` flashing & debug | Same |
| `GPIO 0` | Camera `XCLK` / Boot Strapping | Out/In | Reserved for OV3660 & `ESP32-CAM-MB` download mode | Same |
| `GPIO 16` | PSRAM `CS` | Out | Reserved for onboard PSRAM (OV3660 buffers) | Same |
| `GPIO 5,18,19,21,22,23,25,26,27,32,34,35,36,39` | OV3660 Camera Bus | I/O | Reserved for 24-pin FPC camera | Same |
| `GPIO 2, 12, 15` | Unused | — | MicroSD disabled (`SD_MMC` not initialized) | Same |

---

## 2. ESP32 Dev Board Pin Mapping — V1 Primary (`firmware/esp32dev/include/dev_pins.h`)

All selected pins work on both **30-pin** and **38-pin** `ESP32-WROOM-32` DevKit boards (`esp32dev`), avoid boot-strapping pins (`0, 2, 5, 12, 15`), avoid SPI flash pins (`6–11`), and leave `GPIO 1/3` (`UART0`) free for USB flashing and debugging.

| Pin | Function | Peripheral | Conditioning / Notes |
| :--- | :--- | :--- | :--- |
| `GPIO 16` (`RX2`) | `Serial2 RX` | ESP32-CAM `GPIO 14` | **Direct `3.3V` wire** (no level shifter needed) |
| `GPIO 17` (`TX2`) | `Serial2 TX` | ESP32-CAM `GPIO 13` | **Direct `3.3V` wire** (no divider needed) |
| `GPIO 25` | `ENA` (LEDC Ch 0 PWM) | L298N Left PWM | Remove `ENA` jumper; `3.3V` meets L298N `VIH ≥ 2.3V` |
| `GPIO 26` | `ENB` (LEDC Ch 1 PWM) | L298N Right PWM | Remove `ENB` jumper; `3.3V` meets L298N `VIH ≥ 2.3V` |
| `GPIO 27`, `GPIO 18` | `IN1`, `IN2` | L298N Left Dir | `3.3V` logic |
| `GPIO 19`, `GPIO 21` | `IN3`, `IN4` | L298N Right Dir | `3.3V` logic |
| `GPIO 22` | `TRIG` | HC-SR04 | `3.3V` digital trigger output |
| `GPIO 23` | `ECHO` | HC-SR04 | **Via `1 kΩ` + `2 kΩ` voltage divider (`5.0V → 3.33V`)** |
| `GPIO 33` | `OUT` | PIR Sensor | Digital motion input (`3.3V` `HC-SR501` output) |
| `GPIO 32` | `BUZZER` (LEDC Ch 2 / Digital) | 5V Buzzer | `1 kΩ` → NPN (`2N2222`/`BC547`/`S8050`) + `1N4148` diode |
| `GPIO 1`, `GPIO 3` | USB Serial (`UART0`) | Dev Board USB | Reserved for flashing & serial debug (`115200` bps) |

---

## 3. Optional V2: Arduino Nano Pin Mapping (`firmware/nano/include/nano_pins.h`)

If building the optional V2 `Arduino Nano` (`ATmega328P`, `5V`) variant: `D8` (`RX` via `74AHCT125`), `D9` (`TX` via `1kΩ/2kΩ` divider), `D5`/`D6` (`ENA`/`ENB`), `D4`/`D7`/`D2`/`D3` (`IN1–IN4`), `D10`/`D11` (`HC-SR04`), `D12` (`PIR`), `A0` (`Buzzer`). Full details: [`docs/V2_ARDUINO_NANO.md`](../docs/V2_ARDUINO_NANO.md).
