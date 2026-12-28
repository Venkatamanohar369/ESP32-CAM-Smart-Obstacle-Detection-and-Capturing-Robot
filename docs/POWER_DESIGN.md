# Power & Electrical Safety Design — ESP32-CAM Autonomous Surveillance Robot

> **Primary Build (V1):** `12V 3A` Motor Bus + Regulated `5.0V` Buck Rail (`ESP32-CAM` + `ESP32 Dev Board`).  
> **Optional V2:** Same `12V` and `5.0V` architecture powering an `Arduino Nano` + `74AHCT125` ([`docs/V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md)).  
> **CRITICAL SAFETY WARNING:**  
> 1. **NEVER connect the 12V adapter directly to any ESP32-CAM or ESP32 Dev Board pin (`5V`/`VIN`, `3V3`, or GPIO).**  
> 2. **Verify Buck Converter output (`5.00V ± 0.10V`)** with a multimeter before connecting any logic boards.

---

## 1. Supply, Motor Load & 12V Adapter Budget

| Parameter | Nominal Spec | Operating Range | Notes |
| :--- | :--- | :--- | :--- |
| **Main Adapter** | `12.0 V DC`, `3.0 A` max (`36.0 W`) | `12.0 V` regulated | Center-positive feed via `3.0 A` fuse + switch |
| **2× BO Motors (6–12V)** | Rated `6–12 V` | Running: `150–350 mA` each; Stall: `0.8–2.5 A` peak | Soft-start PWM ramping limits inrush spikes |
| **L298N H-Bridge Drop** | Datasheet $V_{CE(\text{sat})}$ sum: `~1.8 V` (typ @ 0.5A) to `3.2–4.9 V` (max @ 2A) | `~8.8–10.2 V` to motors at light/medium load | Standard BJT H-bridge voltage drop |

### 12V Adapter Headroom
- **Logic System Load on 12V Bus:** At `~770 mA` peak 5V load (`3.85 W`, Flash LED OFF) and conservative `80%` Buck efficiency, the Buck draws `3.85 / (0.80 × 12) ≈ 0.40 A` from the 12V bus.
- **Remaining 12V Budget for Motors:** `3.00 A − 0.40 A = 2.60 A`, giving `>1.9 A` headroom during normal driving (`0.3–0.7 A` combined motor draw).
- **Stall / Reversal Protection:** Firmware enforces PWM soft-start ramping, `100 ms` coast dead-time before reversal, and ultrasonic emergency stop (`≤ 20 cm`).

---

## 2. Buck Converter & 5.0V Power Budget (V1)

- **Required Specification:** **Regulated `5.00 V` DC-DC Buck Converter rated ≥ `2.0 A` continuous** (e.g., `LM2596S` 3A or `MP1584EN` 3A).

| Subsystem | Rail | Typical | Peak | Notes |
| :--- | :---: | :---: | :---: | :--- |
| **AI-Thinker ESP32-CAM + OV3660** | `5.0V` | `180–260 mA` | `400–550 mA` | Wi-Fi TX + JPEG; +`150–300 mA` if Flash LED ON |
| **ESP32 Dev Board (V1, Wi-Fi/BT OFF)** | `5.0V` | `45–70 mA` | `100 mA` | Runs motor/sensor/UART2 loop cleanly without radio TX |
| **L298N Logic (`+5V` / `VSS`)** | `5.0V` | `36 mA` | `50 mA` | `5V-EN` jumper **REMOVED** |
| **HC-SR04 Ultrasonic** | `5.0V` | `15 mA` | `20 mA` | 60 ms ping duty cycle |
| **PIR Motion Sensor** | `5.0V` | `<1 mA` | `3 mA` | Standby / trigger |
| **5V Buzzer (via NPN Switch)** | `5.0V` | `15–30 mA` | `35 mA` | Active or passive 5V buzzer |
| **Total 5.0V Rail** | **`5.0V`** | **`~292–412 mA`** | **`~608–758 mA`** | **`2.0 A` Buck has `>2.6×` margin** |
| **Buck Draw from 12V (@ 80% eff.)** | `12.0V` | `~152–215 mA` | `~317–395 mA` | `P_5V / (0.80 × 12V)` |
| **2× BO Motors (via L298N)** | `12.0V` | `300–700 mA` | `Up to 2.60 A max` | Protected by PWM ramping + ultrasonic brake |
| **Total 12V Adapter Bus** | **`12.0V`** | **`~0.45–0.92 A`** | **`≤ 3.00 A` adapter limit** | **Protected by `3.0 A` main fuse** |

---

## 3. L298N Module Configuration & Fuse Selection

1. **Remove the L298N `5V-EN` jumper** so the onboard `78M05` is disabled and `+5V` (`VSS`) receives clean `5.00V` from the Buck Converter. Also remove `ENA`/`ENB` jumpers so PWM pins control motor speed.
2. **Selected Fuse:** **`3.0 A` Fast-Blow Fuse** in series with the `12V` adapter `+` wire before the star bus.

---

## 4. Power Distribution Diagram (V1)

```mermaid
flowchart TB
    PSU["12V 3A DC Adapter<br/>(+12V / GND)"] --> FUSE["3A Fast-Blow Fuse + SPST Power Switch"]
    FUSE --> STAR_12V["12V Star Bus<br/>C1: 470uF-1000uF 25V Electrolytic<br/>C2: 100nF Ceramic"]

    STAR_12V -->|"+12V & GND"| L298N["L298N Motor Driver<br/>(5V-EN Jumper REMOVED)"]
    STAR_12V -->|"+12V & GND"| BUCK["DC-DC Buck Converter (>= 2.0A Continuous)<br/>LM2596S/MP1584EN Tuned = 5.00V +/- 0.10V"]

    L298N -->|"OUT1/OUT2 (~8.8-10.2V)<br/>+ 100nF EMI Cap"| M1["Left BO Motor (6-12V)"]
    L298N -->|"OUT3/OUT4 (~8.8-10.2V)<br/>+ 100nF EMI Cap"| M2["Right BO Motor (6-12V)"]

    BUCK -->|"5.00V Star Rail"| STAR_5V["5V Logic Rail<br/>C3: 470uF 16V Electrolytic<br/>C4: 100nF Ceramic"]

    STAR_5V -->|"5V + GND<br/>+ Local 470uF + 100nF"| ESP["AI-Thinker ESP32-CAM<br/>(5V Pin ONLY - NEVER 12V!)"]
    STAR_5V -->|"5V/VIN Pin (Unplug 5V during USB)"| DEV["ESP32 Dev Board (V1 Primary)<br/>(Direct 3.3V UART2 to ESP32-CAM)"]
    STAR_5V -->|"5V Logic Input (+5V Terminal)"| L298N
    STAR_5V -->|"5V VCC"| US["HC-SR04 Ultrasonic<br/>(ECHO -> 1k/2k Div -> GPIO 23)"]
    STAR_5V -->|"5V VCC"| PIR["PIR Motion Sensor<br/>(OUT -> GPIO 33)"]
    STAR_5V -->|"5V via NPN + 1N4148 (GPIO 32)"| BUZ["5V Buzzer"]
```

---

## 5. Pre-Power-Up Safety Checklist

1. [ ] Verify **12V adapter polarity** and unloaded voltage (`~12.0V`) with a multimeter.
2. [ ] Power **ONLY** the Buck Converter from 12V and tune output to **`5.00V ± 0.10V`** unloaded. Power off.
3. [ ] Confirm **L298N `5V-EN` jumper is REMOVED** and L298N `+5V` terminal connects to the `5.0V` Buck rail.
4. [ ] Verify **zero short circuit** between `12V`, `5V`, `3.3V`, and `GND`, and **zero 12V connection** to ESP32-CAM, ESP32 Dev Board, or sensors.
5. [ ] Keep wheels elevated during initial motor direction checks.
6. [ ] Never plug USB into the ESP32 Dev Board (or Nano) while the external `5.0V` Buck rail is connected to its `5V`/`VIN` pin.
