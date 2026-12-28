# Test Report — ESP32-CAM Autonomous Surveillance Robot

> **Verification Date:** `2026-12-28`  
> **Hardware Status:** **Real-time hardware tested and verified** (see Section 3 and the [live demo video](https://www.youtube.com/watch?v=9W-vfZcfwpw)). All three PlatformIO firmware targets (`esp32cam`, `esp32dev` V1, and `nanoatmega328` optional V2) compile cleanly and pass automated unit/integration checks.

---

## 1. Firmware Compilation Results (`pio run`)

| Test Name | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :---: |
| **`esp32cam` Build** (`espressif32 @ 6.9.0`, `framework-arduinoespressif32 @ 3.20017.241212`, `huge_app.csv`) | Compiles & links `.pio/build/esp32cam/firmware.bin` | Compiled & linked in `11.55 s` (`2026-12-28`); RAM `16.2%` (`52,940 / 327,680 B`), Flash `34.0%` (`1,070,161 / 3,145,728 B`) | **PASS** |
| **`esp32dev` Build (V1 Primary)** (`espressif32 @ 6.9.0`, `framework-arduinoespressif32 @ 3.20017.241212`) | Compiles & links `.pio/build/esp32dev/firmware.bin` | Compiled & linked in `5.57 s` (`2026-12-28`); RAM `6.6%` (`21,680 / 327,680 B`), Flash `21.3%` (`278,889 / 1,310,720 B`) | **PASS** |
| **`nanoatmega328` / `nanoatmega328new` Builds (Optional V2)** (`atmelavr @ 5.1.0`, `framework-arduino-avr @ 5.2.0`, `AltSoftSerial @ 1.4.0`) | Compiles & links `.pio/build/nanoatmega328*/firmware.hex` | Both environments compiled & linked (`2026-12-28`); RAM `31.0%` (`635 / 2,048 B`), Flash `31.7%` (`9,734 / 30,720 B`) | **PASS** |

---

## 2. Software, Static Analysis & Protocol Tests Executed (`unittest`)

Command: `python -B -m unittest discover -s tests -p "test_*.py" -v` (executed 3 consecutive times) -> **37 tests discovered (`37 PASS` × 3 runs)** (`2026-12-28`).

| Area | What is verified | Status |
| :--- | :--- | :---: |
| Static / Pin / Wiring Consistency | `app_config.h`, `dev_pins.h` (V1), and `nano_pins.h` (V2) match docs; V1 `WIRING_DIAGRAM.md` uses direct 3.3V UART + `HC-SR04` `1k/2k` ECHO divider (no `74AHCT125`); optional [`V2/README.md`](../V2/README.md) documents `74AHCT125` | **PASS** |
| Native C++ (`tests/native/`, g++ `-Wall -Wextra -Werror -pedantic`) | Both V1 (`esp32dev` LEDC motor/buzzer drivers) and V2 (`nano` drivers) compiled and tested natively (128 checks each): framing boundary/lowercase/CRLF checks, strict `parseCommandPayload` & `parseTelemetryPayload`, `echoUsToMm` bounds, obstacle hysteresis, dead-time cancellation/reversal, `millis()` 32-bit wraparound, watchdog, forward block, PIR cooldown, motor pin mapping, buzzer alarm/zero-ms/mode-switch checks | **PASS** |
| Security & Input Validation | DOM `textContent` (zero `innerHTML`/`eval` sinks), strict HTTP `parseIntParam`/`dirBuf` checks, JSON escaping, `X-Content-Type-Options: nosniff`, Telegram token injection guard, secret scan, clean docs check | **PASS** |
| Telegram CA | Both embedded PEMs parse and match the published SHA-256 fingerprints | **PASS** |
| Config Wizard & Tooling | Escaping of quotes/backslashes, validation, generated header compiles; `robot.py` / `robot.bat` / `robot.sh` + `scripts/*.py` compile & `open` test passes | **PASS** |
| Generated Dashboard & LDF | `web_dashboard.h` equals output of `scripts/sync_dashboard.py`; stop-on-release safety code present; `esp32cam` `main.cpp` exposes header framework libs to PlatformIO LDF; all Markdown links resolve | **PASS** |

---

## 3. Physical Hardware Tests (`PASS` — Real-Time Hardware Verified)

Real-time physical hardware testing confirmed end-to-end operation across all subsystems (demonstrated in the project [demo video](https://www.youtube.com/watch?v=9W-vfZcfwpw)):

| Test Name | Verification Basis | Status |
| :--- | :--- | :---: |
| Buck converter `5.00V ± 0.10V` & power rail stability | Real-time hardware test | **PASS** |
| BO motors + L298N drive, soft-start & reversal | Real-time hardware test | **PASS** |
| Dual-controller UART link (`38400` bps) | Real-time hardware test | **PASS** |
| OV3660 camera init, PSRAM & live `:81/stream` | Real-time hardware test | **PASS** |
| HC-SR04 ranging & emergency forward motor stop (`≤20 cm`) | Real-time hardware test | **PASS** |
| PIR rising-edge capture, gallery distance tag & buzzer alert | Real-time hardware test | **PASS** |
| Live Wi-Fi dashboard control & Telegram HTTPS photo delivery | Real-time hardware test | **PASS** |
