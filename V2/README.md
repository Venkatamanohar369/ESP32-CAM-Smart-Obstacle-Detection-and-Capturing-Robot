# V2 Variant — ESP32-CAM + Arduino Nano

> **Author:** Venkata Manohar Goplar  
> **Primary Build (V1):** [`README.md`](../README.md) (`AI-Thinker ESP32-CAM` + `ESP32 Dev Board`, direct `3.3V` UART)  
> **Optional Variant (V2):** `AI-Thinker ESP32-CAM` + **`Arduino Nano` (`ATmega328P`, `5V / 16 MHz`)**

Both V1 and V2 share the exact same [`firmware/esp32cam/`](../firmware/esp32cam/src/main.cpp) camera/dashboard/Telegram software and `38400 bps` `$CMD`/`$TEL` UART protocol ([`uart_protocol.h`](../firmware/shared/include/uart_protocol.h)). V2 swaps the V1 `ESP32 Dev Board` for a `5V` `Arduino Nano` co-processor.

---

## 1. Key Differences Compared to V1

| Aspect | V1 (Primary — Root `README.md`) | V2 (Optional — This Folder) |
| :--- | :--- | :--- |
| **Motor & Sensor Controller** | `ESP32 Dev Board` (`3.3V`) | **`Arduino Nano`** (`ATmega328P`, `5V / 16 MHz`) |
| **UART Link Conditioning** | Direct `3.3V` wires (`GPIO 13/14 ↔ GPIO 17/16`) | **`74AHCT125` buffer** (`3.3V → 5.0V`) + **`1 kΩ / 2 kΩ` divider** (`5.0V → 3.33V`) |
| **HC-SR04 `ECHO`** | `1 kΩ + 2 kΩ` divider (`5.0V → 3.33V`) to `GPIO 23` | **Direct `5V`** connection to `Nano D11` |
| **L298N `ENA`/`ENB` Pull-Downs** | Not required | Optional `10 kΩ` pull-downs to `GND` on `D5`/`D6` |
| **Controller Firmware** | [`firmware/esp32dev/`](../firmware/esp32dev/src/main.cpp) (`esp32dev`) | [`firmware/nano/`](../firmware/nano/src/main.cpp) (`nanoatmega328` / `nanoatmega328new`) |

---

## 2. Extra Hardware Required for V2

Starting from the V1 [`hardware/BOM.md`](../hardware/BOM.md):
1. Replace **ESP32 Dev Board** with **Arduino Nano (`ATmega328P`, `5V / 16 MHz`)**.
2. Add **`74AHCT125` (or `74HCT125`)** 5V-powered TTL buffer (`VIH ≥ 2.0V`) for `ESP32-CAM GPIO 14 (3.3V TX) → Nano D8 (5.0V RX)`.
3. Move the **`1 kΩ + 2 kΩ` voltage divider** onto `Nano D9 (5.0V TX) → ESP32-CAM GPIO 13 (3.33V RX)` (HC-SR04 `ECHO` wires directly to `Nano D11`).
4. Keep the `1 kΩ` + NPN (`2N2222`/`BC547`/`S8050`) + `1N4148` driver for the 5V buzzer on `Nano A0`.

---

## 3. V2 Pin Mapping (`firmware/nano/include/nano_pins.h`)

| Nano Pin | Function | Connected To | Conditioning / Notes |
| :--- | :--- | :--- | :--- |
| `D8` (`ICP1`) | `AltSoftSerial RX` | ESP32-CAM `GPIO 14` | Output of **`74AHCT125`** (`VCC = 5.0V`, `/1OE = GND`, `1A = GPIO 14`, `1Y = D8`) |
| `D9` (`OC1A`) | `AltSoftSerial TX` | ESP32-CAM `GPIO 13` | **`1 kΩ` series + `2 kΩ` to `GND` divider** (`5.0V → 3.33V`) |
| `D5`, `D6` | `ENA`, `ENB` (Timer0 PWM) | L298N PWM | Remove `ENA`/`ENB` jumpers (`10 kΩ` pull-downs recommended) |
| `D4`, `D7`, `D2`, `D3` | `IN1`, `IN2`, `IN3`, `IN4` | L298N Dir | `5V` logic |
| `D10`, `D11` | `TRIG`, `ECHO` | HC-SR04 | Direct `5V` digital I/O |
| `D12` | `OUT` | PIR Sensor | Digital motion input (`D13` avoided due to bootloader LED) |
| `A0` (`D14`) | `BUZZER` | 5V Buzzer | `1 kΩ` → NPN (`2N2222`/`BC547`/`S8050`) + `1N4148` diode |
| `D0`, `D1` | USB Serial | Nano USB | Free for flashing & serial debug (`115200` bps) |

---

## 4. V2 Wiring & Level-Shifting Diagram

```mermaid
flowchart LR
    ESP14["ESP32-CAM GPIO 14 (TX)"] -->|"3.3V"| BUF["74AHCT125 (VCC=5.0V)"] -->|"5.0V"| N8["Nano D8 (RX)"]
    N9["Nano D9 (TX)"] -->|"5.0V"| DIV["1k + 2k Divider"] -->|"3.33V"| ESP13["ESP32-CAM GPIO 13 (RX)"]
    N56["Nano D5/D6 (ENA/ENB)<br/>D4/D7/D2/D3 (IN1-4)"] --> L298N["L298N (5V-EN Removed)"]
    N1011["Nano D10 (TRIG) / D11 (ECHO)"] <--> US["HC-SR04 (5V)"]
    PIR["PIR (5V)"] --> N12["Nano D12"]
    NA0["Nano A0"] -->|"1k + NPN + 1N4148"| BUZ["5V Buzzer"]
```

### `74AHCT125` Connections
```text
  5.0V Buck ────┬──── Pin 14 (VCC)
  ESP32 GPIO14 ─┼──── Pin 2  (1A Input)
  Nano D8 ──────┼──── Pin 3  (1Y Output, 5.0V)
  Star GND ─────┼──── Pin 1  (/1OE Enable) & Pin 7 (GND)
                └──── Unused inputs (Pin 5, 9, 12) + unused /OE tied to GND
```

---

## 5. V2 Power Notes

- **5.0V Rail:** Regulated `5.00V ± 0.10V` from the Buck Converter feeds ESP32-CAM `5V`, Nano `5V`, `74AHCT125 VCC`, L298N `+5V` (`5V-EN` jumper **REMOVED**), HC-SR04, PIR, and 5V buzzer.
- **Safety:** Never connect `12V` to the Nano, ESP32-CAM, `74AHCT125`, or 5V sensors, and never plug USB into the Nano while the external `5.0V` Buck rail is wired to `5V`.

---

## 6. Build & Flash V2

```bash
# 1. Configure Wi-Fi / Telegram / camera options (once)
python3 robot.py config           # Windows: robot config

# 2. Build ESP32-CAM + Arduino Nano (V2)
python3 robot.py build v2         # Windows: robot build v2
# Or plain PlatformIO:
pio run -e esp32cam -e nanoatmega328

# 3. Flash both boards (disconnect 12V and 5V buck rail first!)
python3 robot.py flash-cam        # Windows: robot flash-cam
python3 robot.py flash-nano       # Add --new-bootloader if clone uses 115200 baud

# 4. Open dashboard
python3 robot.py open             # Windows: robot open
```

- **Verified Footprint (`nanoatmega328` / `nanoatmega328new`):** RAM `31.0%` (`635 / 2,048 B`), Flash `31.7%` (`9,734 / 30,720 B`), zero dynamic allocation, `AltSoftSerial` on Timer1 (`38400 bps`), `1200 ms` motor watchdog, `100 ms` reversal dead-time, and 2-sample ultrasonic obstacle hysteresis.
