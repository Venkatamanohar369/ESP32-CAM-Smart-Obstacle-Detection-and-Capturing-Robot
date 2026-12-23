# Power & Electrical Safety Design — ESP32-CAM Autonomous Surveillance Robot

> **Architecture:** Option A (`12V 3A` Motor Bus + Regulated `5.0V` Buck Rail)  
> **CRITICAL SAFETY WARNING:**  
> 1. **NEVER connect the 12V adapter directly to any ESP32-CAM pin (`5V`, `3V3`, or GPIO).**  
> 2. **Verify Buck Converter output (`5.00V ± 0.10V`)** with a multimeter before connecting any 5V or 3.3V logic boards.  
> 3. **Power Design Basis:** Nominal ratings and worst-case power budgets below are derived from component datasheets and design calculations.

---

## 1. Supply, Motor Load & 12V Adapter Budget

| Parameter | Nominal Spec | Operating Range | Notes |
| :--- | :--- | :--- | :--- |
| **Main Adapter** | `12.0 V DC`, `3.0 A` max (`36.0 W`) | `12.0 V` regulated | Center-positive feed via `3.0 A` fuse + switch |
| **2× BO Motors (6–12V)** | Rated `6–12 V` | Running: `150–350 mA` each; Stall: `0.8–2.5 A` peak | Soft-start PWM ramping limits inrush spikes |
| **L298N H-Bridge Drop** | Datasheet $V_{CE(\text{sat})}$ sum: `~1.8 V` (typ @ 0.5A) to `3.2–4.9 V` (max @ 2A) | `~8.8–10.2 V` to motors at light/medium load | Standard BJT H-bridge voltage drop |

### Can the `12V, 3A` Adapter Support Both Motors + Logic System?
- **Logic System Load on 12V Bus:** At `~720 mA` peak 5V load (`3.6 W`, Flash LED OFF) and conservative `80%` Buck Converter efficiency, the Buck draws `3.6 / (0.80 × 12) ≈ 0.38 A` from the 12V bus (or `~0.51 A` if Flash LED is pulsed).
- **Remaining 12V Budget for Both Motors:** `3.00 A − 0.38 A = 2.62 A` (`~2.49 A` with Flash LED).
- **Verdict:**
  - **Normal Rolling Operation:** **SUPPORTED** (`0.3–0.7 A` combined motor draw leaves `>1.9 A` headroom).
  - **Stall / Abrupt Reversal Protection:** Firmware enforces PWM soft-start ramping, `100 ms` coast dead-time before direction reversal, and ultrasonic emergency stop (`≤ 20 cm`) to prevent sustained stall current spikes and ESP32-CAM brownouts.

---

## 2. Buck Converter & 5.0V Power Budget

- **Required Specification:** **Regulated `5.00 V` DC-DC Buck Converter rated ≥ `2.0 A` continuous (`3.0 A` peak)** — such as an **`LM2596S` 3A module** (`4.5–40 V` in, `~150 kHz`, `≥ 2.0 A` continuous) or **`MP1584EN` 3A module** (`4.5–28 V` in, `≥ 1.8–2.0 A` continuous).

### Complete Power Budget (5.0V Rail + 12V Bus)

| Subsystem | Rail | Typical | Peak | Notes |
| :--- | :---: | :---: | :---: | :--- |
| **AI-Thinker ESP32-CAM + OV3660** | `5.0V` | `180–260 mA` | `400–550 mA` | Wi-Fi TX + JPEG; +`150–300 mA` if Flash LED ON |
| **Arduino Nano (`ATmega328P`)** | `5.0V` | `25–50 mA` | `60 mA` | 16 MHz / 5V |
| **L298N Logic (`+5V` / `VSS`)** | `5.0V` | `36 mA` | `50 mA` | L298N datasheet $I_{SS}$ (`5V-EN` jumper REMOVED) |
| **HC-SR04 Ultrasonic** | `5.0V` | `15 mA` | `20 mA` | 60 ms ping duty cycle |
| **PIR Motion Sensor** | `5.0V` | `<1 mA` | `3 mA` | Standby / trigger |
| **5V Buzzer (via NPN Switch)** | `5.0V` | `15–30 mA` | `35 mA` | Active or passive 5V buzzer |
| **`74AHCT125` Level Buffer** | `5.0V` | `<1 mA` | `2 mA` | Quiescent + UART switching |
| **Total 5.0V Rail** | **`5.0V`** | **`272–393 mA` (`1.36–1.97 W`)** | **`570–720 mA` (`2.85–3.60 W`)** | **Up to `~1.0 A` (`5.0 W`) if Flash LED active; `2.0 A` Buck has `2.8×` margin** |
| **Buck Draw from 12V (@ 80% eff.)** | `12.0V` | `142–205 mA` | `297–375 mA` | `P_5V / (0.80 × 12V)` |
| **2× BO Motors (via L298N)** | `12.0V` | `300–700 mA` | `Up to 2.62 A max` | Protected by PWM ramping + ultrasonic brake |
| **Total 12V Adapter Bus** | **`12.0V`** | **`~0.44–0.91 A`** | **`≤ 3.00 A` adapter limit** | **Protected by `3.0 A` main fuse** |

---

## 3. L298N Module Configuration & Thermal Limits

1. **`5V-EN` Jumper Configuration:** **REMOVE the `5V-EN` jumper.**
   - *Installed:* Connects onboard `78M05` linear regulator (`12V → 5V`) to L298N logic and outputs 5V on the `+5V` terminal.
   - *Removed:* Disables the `78M05` completely and configures the L298N `+5V` screw terminal as an **external `5.0V` logic input (`VSS`)** powered by the Buck Converter. This eliminates `78M05` heat dissipation and prevents parallel-regulator conflict.
2. **L298N Datasheet & Thermal Limits:**
   - Logic supply $V_{SS}$: `4.5–7.0 V`; Motor supply $V_S$: up to `46 V`.
   - Output current: **`2.0 A` DC continuous per channel** (`2.5 A` repetitive, `3.0 A` non-repetitive peak); max total package dissipation $P_D = 25\text{ W}$ at $T_{\text{case}} = 75^\circ\text{C}$.
   - **Thermal Design:** With its standard aluminum heatsink, continuous dissipation above ~`4–5 W` warms the heatsink (`>70°C`). At normal `~0.5 A`/ch (`~2.0 V` drop × 2 = `~2.0 W`), it runs cool-warm.

---

## 4. Fuse Selection

- **Selected Fuse:** **`3.0 A` Fast-Blow Fuse** (`5×20 mm` glass or automotive blade) in series with the `12V` adapter `+` wire before the star bus.
- **Justification:** Matches the `3.0 A` continuous rating of the `12V 3A` adapter and protects `20–22 AWG` chassis wiring against short circuits.

---

## 5. Power Distribution Diagram (Option A)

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
    STAR_5V -->|"5V Logic Input (+5V Terminal)"| L298N
    STAR_5V -->|"5V VCC"| US["HC-SR04 Ultrasonic<br/>(ECHO 5V direct to Nano D11)"]
    STAR_5V -->|"5V VCC"| PIR["PIR Motion Sensor<br/>(OUT to Nano D12)"]
    STAR_5V -->|"5V via NPN + 1N4148 (Nano A0)"| BUZ["5V Buzzer"]
    STAR_5V -->|"5V Pin (Unplug 5V during Nano USB)"| ARD["Arduino Nano (ATmega328P 5V)<br/>UART: D8 RX <- 74AHCT125 / D9 TX -> 1k+2k div"]
    STAR_5V -->|"5V VCC"| BUF["74AHCT125 Level Buffer<br/>(ESP32 GPIO 14 TX -> Nano D8 RX)"]
```

---

## 6. Pre-Power-Up Safety Checklist (For New Builds)

1. [ ] Verify **12V adapter polarity** and unloaded voltage (`~12.0V`) with a multimeter.
2. [ ] Confirm Buck Converter IC/model is rated **≥ 2.0 A continuous**.
3. [ ] Power **ONLY** the Buck Converter from 12V and tune output to **`5.00V ± 0.10V`** unloaded. Power off.
4. [ ] Confirm **L298N `5V-EN` jumper is REMOVED** and L298N `+5V` terminal connects to the `5.0V` Buck rail.
5. [ ] Verify **zero short circuit** between `12V`, `5V`, `3.3V`, and `GND`, and **zero 12V connection** to ESP32-CAM, Nano, `74AHCT125`, or sensors.
6. [ ] Keep wheels elevated during initial motor direction checks.
7. [ ] Never plug Nano USB while external `5.0V` Buck rail is connected to Nano `5V`.
