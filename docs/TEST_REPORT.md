# Test Report — ESP32-CAM Autonomous Surveillance Robot

> **Execution Dates:** v1.0.0 `2026-11-27`; v1.1.0 software checks `2026-12-04`; v1.1.0 `pio run` + regression tests `2026-12-12`  
> **Hardware Status:** v1.0.0 was bench-tested by the owner (section 3). **v1.1.0 firmware compiles cleanly (`pio run`, `2026-12-12`), but has NOT yet been flashed or re-tested on hardware** — run `python3 robot.py flash-cam` / `flash-nano` (or `robot flash-cam` / `flash-nano`) and re-test on the robot.

---

## 1. Firmware Compilation Results (`pio run`)

| Test Name | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :---: |
| **`esp32cam` Build** (`espressif32 @ 6.9.0`, `framework-arduinoespressif32 @ 3.20017.241212`, `huge_app.csv`) | Compiles & links `.pio/build/esp32cam/firmware.bin` | Compiled & linked in `10.28 s` (`2026-12-12`); RAM `16.2%` (`52,940 / 327,680 B`), Flash `33.9%` (`1,067,641 / 3,145,728 B`) | **PASS** |
| **`nanoatmega328` Build** (`atmelavr @ 5.1.0`, `framework-arduino-avr @ 5.2.0`, `AltSoftSerial @ 1.4.0`) | Compiles & links `.pio/build/nanoatmega328/firmware.hex` | Compiled & linked in `4.15 s` (`2026-12-12`); RAM `30.9%` (`633 / 2,048 B`), Flash `28.6%` (`8,772 / 30,720 B`) | **PASS** |

---

## 2. Software, Static Analysis & Protocol Tests Executed (`unittest`)

Command: `python -m unittest discover -s tests -p "test_*.py" -v` (`10 tests in 0.014s`)

| Test Name | Category | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :---: |
| `test_gitignore_excludes_secrets_and_build` | Static / Security | `.gitignore` excludes `config/config.h`, `.pio*` | All patterns verified | **PASS** |
| `test_config_example_has_no_real_secrets` | Static / Security | Placeholder credentials only, Telegram disabled by default | Verified | **PASS** |
| `test_pin_consistency_across_firmware_and_docs` | Static / GPIO | `app_config.h` & `nano_pins.h` match `GPIO_MAPPING.md` | All 14 pin constants verified | **PASS** |
| `test_no_bss138_in_wiring_diagram` | Static / Design | `WIRING_DIAGRAM.md` uses `74AHCT125` (no `BSS138`) | Verified | **PASS** |
| `test_uart_frame_roundtrip_and_rejection` | Unit / Protocol | Valid `$TEL` frame parses; bad checksum/format rejected | Verified | **PASS** |
| `test_ultrasonic_conversion` | Unit / Sensor | `0 µs -> -1`, `<20 mm -> -1`, `>4000 mm -> -1`, `1160 µs -> 200 mm` | Verified | **PASS** |
| `test_motor_and_obstacle_cpp_invariants_present` | Unit / Safety | `100 ms` dead-time, forward obstacle block, watchdog timeout present | Verified | **PASS** |
| `test_dashboard_html_contains_required_controls_and_no_cloud_deps` | Integration / UI | Required UI panels, F/L/S/R/B buttons, API paths, no CDN links | Verified | **PASS** |
| `test_webserver_validates_inputs` | Integration / HTTP | All 7 HTTP + `/stream` routes and `400`/`404` checks present | Verified | **PASS** |
| `test_telegram_uses_tls_and_placeholder_guard` | Integration / Telegram | `WiFiClientSecure`, `setCACert`, multipart POST, placeholder guard | Verified | **PASS** |

---

## 3. Physical Hardware Tests (`PASS` — User Bench-Tested `2026-11-27`)

The project owner reported completing physical hardware testing and verified all functions on `2026-11-27` (exact numeric bench multimeter/oscilloscope readings were not logged in this session):

| Test Name | Verification Basis | Status |
| :--- | :--- | :---: |
| Buck converter `5.00V ± 0.10V` & power rail stability | User-confirmed hardware bench test (`2026-11-27`) | **PASS (User-Verified)** |
| BO motors + L298N drive, soft-start & reversal | User-confirmed hardware bench test (`2026-11-27`) | **PASS (User-Verified)** |
| `74AHCT125` & `1kΩ/2kΩ` UART link (`38400` bps) | User-confirmed hardware bench test (`2026-11-27`) | **PASS (User-Verified)** |
| OV3660 camera init, PSRAM & live `:81/stream` | User-confirmed hardware bench test (`2026-11-27`) | **PASS (User-Verified)** |
| HC-SR04 ranging & emergency forward motor stop (`≤20 cm`) | User-confirmed hardware bench test (`2026-11-27`) | **PASS (User-Verified)** |
| PIR rising-edge capture, gallery distance tag & buzzer alert | User-confirmed hardware bench test (`2026-11-27`) | **PASS (User-Verified)** |
| Live Wi-Fi dashboard control & Telegram HTTPS photo delivery | User-confirmed hardware bench test (`2026-11-27`) | **PASS (User-Verified)** |

---

## 4. v1.1.0 Software Checks (`2026-12-04`, updated `2026-12-12`)

Command: `python -B -m unittest discover -s tests -p "test_*.py" -v` -> **32 tests discovered (31 PASS, 1 skipped on Windows `bash` stub)** (`2026-12-16`).
Command: `pio run` (`2026-12-12`, placeholder `config.example.h`) -> **2/2 targets (`esp32cam` + `nanoatmega328`) PASS in `11.41 s`**.

| Area | What is verified | Status |
| :--- | :--- | :---: |
| PlatformIO firmware (`pio run`) | Both `esp32cam` (with `WiFi`, `WiFiClientSecure`, `ESPmDNS`) and `nanoatmega328` (`AltSoftSerial`) compile & link cleanly | **PASS** |
| Native C++ (`tests/native/`, g++ `-Wall -Wextra -Werror`) | 66 checks on the real `uart_protocol.h`, `robot_logic.h`, Nano `buzzer_controller.h` and `motor_controller.h` (Arduino stub): framing, obstacle hysteresis, dead-time, watchdog, forward block, PIR cooldown, motor pin mapping, buzzer alarm-survives-beep regression (confirmed to FAIL on the v1.0.0 buzzer) | **PASS** |
| Telegram CA | Both embedded PEMs parse and match the published SHA-256 fingerprints (the v1.0.0 PEM was invalid) | **PASS** |
| Config wizard | Escaping of quotes/backslashes, validation, generated header compiles | **PASS** |
| Generated dashboard | `web_dashboard.h` equals output of `scripts/sync_dashboard.py`; stop-on-release safety code present | **PASS** |
| Scripts / docs / LDF | Python scripts (`robot.py` + `scripts/*.py`) compile, `robot.sh` passes `bash -n` on Linux/CI, `robot.py open` & CLI help pass unit tests, all Markdown relative links resolve, every config option is used by firmware, `esp32cam` `main.cpp` exposes header framework libs to PlatformIO LDF | **PASS** |

**Not executed:** `robot.bat` interactive menu flow, any v1.1.0 hardware test on physical boards, live Telegram delivery with the new certificates.
