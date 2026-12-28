# Optional V2 Variant — Arduino Nano Co-Processor

> **Primary Build (V1):** Uses an **ESP32 Dev Board** (`esp32dev`, `3.3V` direct UART) — see [`hardware/GPIO_MAPPING.md`](../hardware/GPIO_MAPPING.md) and [`hardware/wiring_diagram/WIRING_DIAGRAM.md`](../hardware/wiring_diagram/WIRING_DIAGRAM.md).  
> **Optional V2 Variant:** Replaces the ESP32 Dev Board with an **Arduino Nano (`ATmega328P`, `5V / 16 MHz`)** using [`firmware/nano/`](../firmware/nano/src/main.cpp). Both V1 and V2 share the exact same `38400 bps` `$CMD`/`$TEL` UART protocol and ESP32-CAM web/Telegram firmware.

---

## 1. Extra Components Required for V2

Compared to the V1 BOM ([`hardware/BOM.md`](../hardware/BOM.md)):
1. Replace **ESP32 Dev Board** with **Arduino Nano (`ATmega328P`, `5V / 16 MHz`)**.
2. Add **`74AHCT125` (or `74HCT125`)** 5V-powered TTL buffer to shift `ESP32-CAM GPIO 14 (3.3V TX)` → `Nano D8 (5.0V RX)`.
3. Use a **`1 kΩ + 2 kΩ` voltage divider** on `Nano D9 (5.0V TX)` → `ESP32-CAM GPIO 13 (3.33V RX)` (HC-SR04 `ECHO` connects directly to `Nano D11` at `5V`, so no divider is needed on `ECHO`).
4. Optional `10 kΩ` pull-downs to `GND` on `L298N ENA`/`ENB` (`Nano D5`/`D6`).

---

## 2. V2 Arduino Nano Pinout (`firmware/nano/include/nano_pins.h`)

| Nano Pin | Function | Connected To | Conditioning / Notes |
| :--- | :--- | :--- | :--- |
| `D8` (`ICP1`) | `AltSoftSerial RX` | ESP32-CAM `GPIO 14` | Output of **`74AHCT125`** (`VCC = 5.0V`, `/1OE = GND`, `1A = GPIO 14`, `1Y = D8`) |
| `D9` (`OC1A`) | `AltSoftSerial TX` | ESP32-CAM `GPIO 13` | **`1 kΩ` series + `2 kΩ` to `GND` divider** (`5.0V → 3.33V`) |
| `D5`, `D6` | `ENA`, `ENB` (Timer0 PWM) | L298N PWM | Remove `ENA`/`ENB` jumpers; `10 kΩ` pull-downs recommended |
| `D4`, `D7`, `D2`, `D3` | `IN1`, `IN2`, `IN3`, `IN4` | L298N Dir | `5V` logic |
| `D10`, `D11` | `TRIG`, `ECHO` | HC-SR04 | Direct `5V` digital I/O |
| `D12` | `OUT` | PIR Sensor | Digital motion input (`D13` avoided due to bootloader LED) |
| `A0` (`D14`) | `BUZZER` | 5V Buzzer | `1 kΩ` → NPN (`2N2222`/`BC547`/`S8050`) + `1N4148` diode |
| `D0`, `D1` | USB Serial | Nano USB | Free for flashing & serial monitor (`115200` bps) |

---

## 3. V2 Signal & Level-Shifting Diagram

```mermaid
flowchart LR
    ESP14["ESP32-CAM GPIO 14 (TX)"] -->|"3.3V"| BUF["74AHCT125 (VCC=5.0V)"] -->|"5.0V"| N8["Nano D8 (RX)"]
    N9["Nano D9 (TX)"] -->|"5.0V"| DIV["1k + 2k Divider"] -->|"3.33V"| ESP13["ESP32-CAM GPIO 13 (RX)"]
    N56["Nano D5/D6 (ENA/ENB)<br/>D4/D7/D2/D3 (IN1-4)"] --> L298N["L298N (5V-EN Removed)"]
    N1011["Nano D10 (TRIG) / D11 (ECHO)"] <--> US["HC-SR04 (5V)"]
    PIR["PIR (5V)"] --> N12["Nano D12"]
    NA0["Nano A0"] -->|"1k + NPN + 1N4148"| BUZ["5V Buzzer"]
```

---

## 4. Building & Flashing V2

> **SAFETY:** Disconnect the `12V` supply and unplug the `5.0V` buck wire from the Nano `5V` pin before connecting USB to the Nano.

```bash
# Build ESP32-CAM + Arduino Nano (V2)
python3 robot.py build v2          # Windows: robot build v2
# Or plain PlatformIO:
pio run -e esp32cam -e nanoatmega328

# Flash both boards
python3 robot.py flash-cam         # Windows: robot flash-cam
python3 robot.py flash-nano        # Add --new-bootloader if clone uses 115200 baud
```
