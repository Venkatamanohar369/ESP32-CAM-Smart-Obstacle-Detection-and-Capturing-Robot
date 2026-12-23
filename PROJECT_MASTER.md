# PROJECT_MASTER.md — ESP32-CAM Autonomous Surveillance Robot

> **SINGLE SOURCE OF TRUTH** for the complete project state. Maintained continuously per [`AGENTS.md`](AGENTS.md).  
> **Last Updated:** 2026-12-23 (v1.1.0)

---

## 1. Project Identity
- **Project Name:** ESP32-CAM Smart Obstacle Detection and Capturing Robot (ESP32-CAM Autonomous Surveillance Robot)
- **Demo Video:** [Esp32 cam based obstacle detection and capturing robot](https://www.youtube.com/watch?v=9W-vfZcfwpw)
- **Purpose:** Browser-controlled wireless surveillance robot with live MJPEG video streaming, PIR human-motion image capture, ultrasonic distance measurement, emergency forward obstacle braking, buzzer alerts, and Telegram photo notifications.
- **Problem Statement:** The AI-Thinker ESP32-CAM lacks enough conflict-free GPIOs for 4 L298N direction lines, PIR, HC-SR04, and buzzer without sacrificing `UART0` (`ESP32-CAM-MB`) and `GPIO 4` (1W Flash LED), while also needing deterministic real-time motor safety.
- **Objectives:** Dual-controller implementation (`Option A`: ESP32-CAM + Arduino Nano) with verified software compilation, static/unit/integration tests, safe power/level-shifting design, and reproducible builds.
- **Current Development Stage:** **Complete — Firmware Built, Automated Software Tests Passed, Real-Time Hardware Tested & Verified, and Published to GitHub.**
- **Repository Structure:** See Section 16.

---

## 2. Complete Project Overview
1. **Startup:** Arduino Nano initializes all motor pins (`ENA`, `ENB`, `IN1–IN4`) to `STOP` (`0` PWM, `LOW`) and enables `AltSoftSerial` (`38400` bps on `D8`/`D9`). ESP32-CAM keeps `GPIO 4` Flash LED `OFF`, initializes `CaptureStore` (6-slot PSRAM ring buffer), `Serial2` (`GPIO 13`/`14`), OV3660 camera, Wi-Fi STA, async Core-0 `TelegramNotifier`, and dual HTTP servers (port `80` API/dashboard, port `81` MJPEG).
2. **Normal Operation:**
   - Arduino Nano polls HC-SR04 every `60 ms` (bounded `25 ms` echo timeout) and reads PIR (`D12`), streaming `$TEL` packets to ESP32-CAM every `100 ms`.
   - Browser users view live MJPEG (`:81/stream`) and control motion (`F/B/L/R/S`) via REST `/api/move`, which forwards `$CMD,M,...` over UART.
   - Nano applies `100 ms` direction-reversal dead-time, PWM soft-start ramping, and a `1200 ms` command watchdog timeout.
3. **Obstacle Emergency Stop:** Two consecutive ultrasonic readings `≤ OBSTACLE_STOP_CM` (`20 cm` default) trigger emergency stop (`FORWARD` blocked, `BACKWARD`/`LEFT`/`RIGHT`/`STOP` allowed) and a pulsed 2 Hz buzzer alarm until cleared with hysteresis (`≥ 23 cm`).
4. **Motion Capture & Telegram:** On a PIR rising edge (outside `8000 ms` cooldown), ESP32-CAM triggers a short buzzer beep, captures an OV3660 JPEG frame paired with the latest ultrasonic distance, stores it in the PSRAM gallery, and queues an async Core-0 HTTPS `POST /sendPhoto` to Telegram (when enabled).

---

## 3. Hardware Inventory

| Component | Qty | Confirmed Specs | Implementation Notes |
| :--- | :---: | :--- | :--- |
| **AI-Thinker ESP32-CAM** | 1 | ESP32-S, 24-pin FPC, `3.3V` logic, `5.0V` in | PSRAM enabled (`4 MB` typical) |
| **OV3660 Camera** | 1 | 3MP 24-pin 0.5 mm FPC, SCCB + DVP | Configurable `vflip`/`hmirror` |
| **ESP32-CAM-MB** | 1 | CH340C USB-UART + `IO0`/`RST` buttons | Flashing & `UART0` debug console |
| **Arduino Nano** | 1 | ATmega328P, `5V` / `16 MHz` | Supports `57600` / `115200` bootloaders (`--new-bootloader`) |
| **PIR Motion Sensor** | 1 | Digital motion detector (`HC-SR501` or compatible) | Connected to Nano `D12` |
| **HC-SR04 Ultrasonic** | 1 | `5V` ultrasonic distance sensor | `TRIG` (`D10`), `ECHO` (`D11`) |
| **L298N Motor Driver** | 1 | Dual H-bridge, `2 A/ch` DC max, onboard `78M05` | `5V-EN`, `ENA`, `ENB` jumpers removed |
| **Single-Shaft BO Motors** | 2 | Rated `6–12 V` | Driven via soft-start PWM ramping |
| **Small 5V Buzzer** | 1 | `5V` nominal | Active or passive (`BUZZER_PASSIVE_MODE` configurable) |
| **12V, 3A DC Adapter** | 1 | `12.0 V`, `3.0 A` (`36 W`) | Main motor & buck input supply |
| **Buck Converter** | 1 | Step-down DC-DC (`≥ 2.0 A` continuous) | Regulated `5.00V ± 0.10V` logic rail |
| **74AHCT125 / 74HCT125** | 1 | 5V TTL-input buffer (`VIH ≥ 2.0V`) | Level-shifts `ESP32 GPIO 14 → Nano D8` |
| **Resistors, Caps, NPN, Diode, Fuse, Switch** | Passives & Protection | `1kΩ/2kΩ/10kΩ`, `470–1000µF 25V`, `470µF 16V`, `100nF`, `2N2222`/`BC547`/`S8050`, `1N4148`, `3A` fuse | See [`hardware/BOM.md`](hardware/BOM.md) |

---

## 4. System Architecture
- **ESP32-CAM Responsibilities:** OV3660 DVP/PSRAM capture (`CameraManager`), 6-slot PSRAM gallery (`CaptureStore`), Wi-Fi STA + non-blocking reconnect (`WifiManager`), HTTP REST API `:80` + MJPEG `:81` (`RobotWebServer`), async Core-0 HTTPS photo alerts (`TelegramNotifier`), and `Serial2` link (`UartBridge`).
- **Arduino Nano Responsibilities:** Real-time HC-SR04 ranging (`UltrasonicSensor`), 2-sample obstacle hysteresis (`ObstacleDetector`), emergency forward motor stop, `100 ms` reversal dead-time + PWM ramping (`MotorController`), PIR digital input (`PirSensor`), active/passive buzzer (`BuzzerController`), and `AltSoftSerial` telemetry/command loop.
- **System Block Diagram:** See [`hardware/block_diagram/SYSTEM_BLOCK_DIAGRAM.md`](hardware/block_diagram/SYSTEM_BLOCK_DIAGRAM.md) and [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md).

---

## 5. GPIO Mapping (Verified — Option A Pinout)
Authoritative tables: [`docs/GPIO_FEASIBILITY.md`](docs/GPIO_FEASIBILITY.md) and [`hardware/GPIO_MAPPING.md`](hardware/GPIO_MAPPING.md).

- **ESP32-CAM:** `GPIO 14` (`UART2_TX` → `74AHCT125` → Nano `D8`), `GPIO 13` (`UART2_RX` ← `1kΩ/2kΩ` divider ← Nano `D9`), `GPIO 4` (Flash LED, kept OFF at boot), `GPIO 33` (Red LED heartbeat), `GPIO 1/3` (`UART0` reserved for `ESP32-CAM-MB`), `GPIO 0` (Camera `XCLK`/Boot), `GPIO 16` (PSRAM `CS`), `GPIO 5,18,19,21,22,23,25,26,27,32,34,35,36,39` (OV3660), MicroSD disabled.
- **Arduino Nano:** `D8` (`AltSoftSerial RX`), `D9` (`AltSoftSerial TX`), `D5` (`ENA` PWM + `10kΩ` pull-down), `D6` (`ENB` PWM + `10kΩ` pull-down), `D4`/`D7` (`IN1`/`IN2`), `D2`/`D3` (`IN3`/`IN4`), `D10` (`HC-SR04 TRIG`), `D11` (`HC-SR04 ECHO`), `D12` (`PIR OUT`), `A0` (`Buzzer` via `1kΩ` + NPN + `1N4148`), `D0/D1` (USB Serial), `D13` (unused).

---

## 6. Wiring and Power Design
Detailed specs & diagrams: [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md), [`hardware/wiring_diagram/WIRING_DIAGRAM.md`](hardware/wiring_diagram/WIRING_DIAGRAM.md), [`hardware/power_distribution/POWER_DISTRIBUTION.md`](hardware/power_distribution/POWER_DISTRIBUTION.md).
- **12V Bus:** `12V 3A` adapter → **`3.0 A` Fast-Blow Fuse** → SPST Switch → `470–1000 µF 25V` + `100 nF` → L298N `+12V` (`5V-EN` jumper **REMOVED**) & Buck Converter (`≥ 2.0 A` continuous, tuned to `5.00V ± 0.10V` unloaded).
- **5.0V Star Rail:** `~272–393 mA` typical / `~570–720 mA` peak (excl. Flash LED) → ESP32-CAM `5V` (+ local `470 µF 16V` + `100 nF`), Nano `5V` (unplug during USB!), L298N `+5V` (`VSS`), `74AHCT125 VCC`, PIR `VCC`, HC-SR04 `VCC`, Buzzer `+`.
- **Safety Rule:** Never connect `12V` to ESP32-CAM, Nano, `74AHCT125`, or 5V sensors. Complete the Pre-Power-Up Checklist in [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md) before energizing.

---

## 7. Firmware Architecture

| Module | File | Responsibility | Interfaces |
| :--- | :--- | :--- | :--- |
| Shared Protocol | [`firmware/shared/include/uart_protocol.h`](firmware/shared/include/uart_protocol.h) | `$CMD`/`$TEL` XOR-checksummed framing & parsing | ESP32 ↔ Nano UART |
| Shared Logic | [`firmware/shared/include/robot_logic.h`](firmware/shared/include/robot_logic.h) | `ObstacleDetector`, `MotorSafetyState`, `PirCooldown`, `echoUsToMm` | Both MCUs |
| ESP32 Main | [`firmware/esp32cam/src/main.cpp`](firmware/esp32cam/src/main.cpp) | System coordinator, PIR capture trigger, heartbeat | All ESP32 modules |
| Camera | [`firmware/esp32cam/include/camera_manager.h`](firmware/esp32cam/include/camera_manager.h) | OV3660 init, PSRAM config, mutex-guarded frame grab | `esp_camera.h` |
| Gallery Store | [`firmware/esp32cam/include/capture_store.h`](firmware/esp32cam/include/capture_store.h) | 6-slot PSRAM JPEG ring buffer + distance/timestamp | `RobotWebServer` |
| Web Server & UI | [`web_server.h`](firmware/esp32cam/include/web_server.h), [`web_dashboard.h`](firmware/esp32cam/include/web_dashboard.h) | `:80` REST API + `PROGMEM` UI, `:81` MJPEG stream | Browser LAN |
| Telegram | [`firmware/esp32cam/include/telegram_notifier.h`](firmware/esp32cam/include/telegram_notifier.h) | Core-0 async `WiFiClientSecure` multipart `/sendPhoto` | `api.telegram.org:443` |
| Wi-Fi & UART | [`wifi_manager.h`](firmware/esp32cam/include/wifi_manager.h), [`uart_bridge.h`](firmware/esp32cam/include/uart_bridge.h) | Non-blocking Wi-Fi reconnect & `Serial2` (`13`/`14`) | Router / Nano |
| Nano Main | [`firmware/nano/src/main.cpp`](firmware/nano/src/main.cpp) | `60 ms` sensor loop, `100 ms` `$TEL`, `$CMD` handler | `AltSoftSerial` (`8`/`9`) |
| Nano Drivers | [`motor_controller.h`](firmware/nano/include/motor_controller.h), [`ultrasonic_sensor.h`](firmware/nano/include/ultrasonic_sensor.h), [`pir_sensor.h`](firmware/nano/include/pir_sensor.h), [`buzzer_controller.h`](firmware/nano/include/buzzer_controller.h) | L298N PWM/dir, HC-SR04, PIR, active/passive buzzer | Nano GPIOs |

---

## 8. Communication Protocol (`38400` bps UART, `$<payload>*<XX>\n`)
- **Validation:** 8-bit XOR checksum over payload bytes (`$` to `*`); malformed or checksum-mismatched frames are discarded.
- **ESP32 → Nano:** `$CMD,M,<F|B|L|R|S>,<0..255>*XX`, `$CMD,Z,<0|1|2>*XX`, `$CMD,CFG,<obs_cm>,<passive_buz>*XX`, `$CMD,PING*XX` (every `500 ms`).
- **Nano → ESP32 (every `100 ms`):** `$TEL,<dist_mm>,<pir_0|1>,<obs_0|1>,<F|B|L|R|S>,<pwm_0..255>*XX` (`dist_mm = -1` on echo timeout/out-of-range).

---

## 9. Software & Dependencies
- **PlatformIO Core:** `6.2.0` (recommended in local Python `3.12` venv via `uv`).
- **ESP32 Platform:** `espressif32 @ 6.9.0` (`framework-arduinoespressif32 @ 3.20017.241212`, `esp_camera`, `esp_http_server`, `WiFi`, `WiFiClientSecure`, `ESPmDNS`).
- **AVR Platform:** `atmelavr @ 5.1.0` (`framework-arduino-avr @ 5.2.0`), `paulstoffregen/AltSoftSerial @ ^1.4` (`1.4.0`).
- **Dashboard & Tests:** Vanilla HTML5/CSS3/JS (zero external CDNs; `index.html` is the source, `web_dashboard.h` is generated by `scripts/sync_dashboard.py`), Python 3 `unittest` + native C++ tests (`tests/native/`, g++).
- **Tooling (v1.1.0+):** Root launcher `robot.py` / `robot.bat` / `robot.sh` (with interactive menu, `open`, `find`, `doctor`, `setup`, `config`, `build`, `flash-cam`, `flash-nano`, `monitor`, `test`, `clean`) + helpers in `scripts/` (`make_config.py`, `sync_dashboard.py`, `telegram_check.py`, `find_robot.py`); CI in `.github/workflows/ci.yml`. ESP32 extras: `ESPmDNS`, SNTP (`configTime`).

---

## 10. Implemented Features (Code-Verified)
- OV3660 MJPEG streaming (`:81/stream`) and mobile-friendly dashboard (`:80/`)
- Wireless `F/B/L/R/S` + speed slider control with input validation (`400`/`404` checks)
- Real-time HC-SR04 ranging + 2-sample hysteresis emergency forward stop
- Motor `100 ms` reversal dead-time, PWM soft-start, and `1200 ms` watchdog timeout
- PIR rising-edge capture with `8000 ms` cooldown, 6-slot PSRAM gallery with distance & uptime labels
- Non-blocking active/passive 5V buzzer driver (alarm survives short beeps) & asynchronous Core-0 Telegram photo upload with verified TLS (real Go Daddy G2 + Starfield Services G2 roots, NTP clock sync, HTTP-status diagnostics)
- Fallback hotspot (`WIFI_FALLBACK_AP`), mDNS hostname (`http://esp32cam-robot.local/`), stale-telemetry masking, stop-on-release/blur dashboard safety, stream auto-reconnect, `/api/status` fields `fw`, `uptimeMs`, `heap`, `ap`

---

## 11. Planned Features (NOT Implemented)
- 3S LiPo battery + BMS untethered power pack
- Captive-portal Wi-Fi/threshold provisioning in NVS (`Preferences`)
- MOSFET motor driver upgrade (`TB6612FNG`)
- *(No AI object detection, face recognition, SLAM, cloud storage, or servo tracking is implemented.)*

---

## 12. Installation, Build & Test Instructions
See [`docs/BUILD_GUIDE.md`](docs/BUILD_GUIDE.md) and [`tests/test_plan.md`](tests/test_plan.md):
```bash
python3 robot.py setup && python3 robot.py config
python3 robot.py build && python3 robot.py test
python3 robot.py flash-cam && python3 robot.py flash-nano   # Windows: robot <same commands>
python3 robot.py open                                       # open web dashboard in browser
```

---

## 13. Configuration
Copy [`config/config.example.h`](config/config.example.h) to `config/config.h` (gitignored) to set `WIFI_SSID`, `WIFI_PASSWORD`, `TELEGRAM_ENABLED`, `TELEGRAM_BOT_TOKEN`, `TELEGRAM_CHAT_ID`, `CAMERA_VFLIP`/`HMIRROR`, `OBSTACLE_STOP_CM`, `BUZZER_PASSIVE_MODE`. See [`software/telegram/TELEGRAM_SETUP.md`](software/telegram/TELEGRAM_SETUP.md).

---

## 14. Testing & Validation
Full details in [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md):
- **Firmware Builds:** `esp32cam` (`PASS`, RAM `16.2%`, Flash `33.9%`) & `nanoatmega328` (`PASS`, RAM `30.9%`, Flash `28.6%`) — verified with `pio run` (`2026-12-12`, placeholder config).
- **Automated Tests (`unittest`):** `32` tests (`32 PASS`; covers root CLI `robot.py`/`robot.bat`/`robot.sh` & `open`, DOM-XSS, strict HTTP input/JSON-escape, Telegram token injection & secret-scan checks, `ESPmDNS`/LDF include check, merge-conflict marker check, native C++ firmware-logic tests, CA certificate validation, config wizard, `platformio.ini` parse check, generated-file sync, docs link check).
- **Physical Hardware Tests:** **`PASS`** — real-time hardware tested and verified across all subsystems (see Demo Video and [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md)).

---

## 15. Known Limitations & Safety Boundaries
- Power headroom and `BUZZER_PASSIVE_MODE` depend on the specific BO motors, buck converter (`≥2A`), and buzzer module used ([`hardware/BOM.md`](hardware/BOM.md)).
- MicroSD card slot is disabled (`GPIO 13`/`14` used for `Serial2`).
- Dashboard/API have no authentication (trusted LAN only); one MJPEG viewer at a time; a missed ultrasonic echo reads as "clear".

---

## 16. Repository File Structure
- Root — `robot.py`, `robot.bat`, `robot.sh` (unified CLI & interactive launcher), `platformio.ini`, `README.md`, `PROJECT_MASTER.md`, `AGENTS.md`, `CHANGELOG.md`, `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, `SECURITY.md`, `LICENSE`
- `config/` — `config.example.h` (safe template)
- `scripts/` — `make_config.py`, `sync_dashboard.py`, `telegram_check.py`, `find_robot.py`
- `.github/` — CI workflow, PR checklist, issue templates (`bug_report.md`, `feature_request.md`, `hardware_build.md`, `config.yml`)
- `docs/` — Architecture, hardware design, GPIO feasibility, power design, build guide, `SAFETY.md`, `TROUBLESHOOTING.md`, `ROADMAP.md`, test report, `images/`
- `firmware/` — `shared/include/`, `esp32cam/`, `nano/`
- `hardware/` — `BOM.md`, `GPIO_MAPPING.md`, `block_diagram/`, `power_distribution/`, `wiring_diagram/`
- `software/` — `web_dashboard/` reference UI & `telegram/` setup guide
- `source_material/` — Original `PROJECT_BRIEF.md`
- `tests/` — `unit/`, `integration/`, `native/` (C++ + Arduino stub), `test_plan.md`, `test_results/`

---

## 17. Development Roadmap
- **Completed:** Hardware/GPIO/Power Design, Option A Firmware (`esp32cam` + `nanoatmega328`), Web Dashboard, Telegram Integration, Automated Tests, Root CLI Tooling, GitHub Publication, and Real-Time Hardware Verification.
- **Current:** Project complete, live-demonstrated, and maintained.
- **Future Improvements:** See Section 11 and [`docs/ROADMAP.md`](docs/ROADMAP.md) (3S LiPo + BMS pack, captive-portal NVS provisioning, `TB6612FNG` MOSFET driver, optional dashboard auth, static GitHub Pages demo).

---

## 18. Change History

| Date | Files Changed | Summary of Change | Reason | Build / Test Impact | Docs Updated |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 2026-11-27 | `docs/HARDWARE_AUDIT.md`, `GPIO_FEASIBILITY.md`, `POWER_DESIGN.md`, `hardware/BOM.md` | Completed hardware design, selected Option A (`74AHCT125` + `1k/2k` divider + Buck `5.0V` + `3A` fuse) | Resolve ESP32-CAM GPIO constraints & power safety | PlatformIO `6.2.0` verified | Hardware design docs |
| 2026-11-27 | `platformio.ini`, `config/`, `firmware/*`, `hardware/*`, `software/*`, `tests/*`, `README.md` | Generated complete dual-MCU firmware, dashboard, Telegram notifier, diagrams, and test suite | Initial dual-MCU firmware, dashboard, and hardware design | `esp32cam` & `nanoatmega328` PASS; `10/10` tests PASS | `ARCHITECTURE.md`, `BUILD_GUIDE.md`, `TEST_REPORT.md` |
| 2026-11-27 | `PROJECT_MASTER.md`, `AGENTS.md`, removed `.pio*`/`__pycache__` | Removed `1.83 GB` generated caches; created single-source-of-truth master doc & agent maintenance rules | Optimize repo size & enforce doc sync | Clean re-test `10/10 PASS` | `PROJECT_MASTER.md`, `AGENTS.md` |
| 2026-11-27 | `PROJECT_MASTER.md`, `README.md`, `hardware/GPIO_MAPPING.md`, `docs/TEST_REPORT.md`, `tests/test_results/latest_results.json` | Recorded physical hardware verification (`2026-11-27`) and finalized completion status | Hardware tests verified | `10/10` automated tests PASS; hardware verified | `PROJECT_MASTER.md`, `README.md`, `TEST_REPORT.md`, `GPIO_MAPPING.md` |
| 2026-11-27 | `README.md`, `PROJECT_MASTER.md` | Added YouTube demo video link (`https://www.youtube.com/watch?v=9W-vfZcfwpw`) at top of `README.md` and in `PROJECT_MASTER.md` | Highlight live hardware demo first in repo | `10/10` automated tests PASS | `README.md`, `PROJECT_MASTER.md` |
| 2026-11-27 | `README.md`, `.gitignore`, `PROJECT_MASTER.md` | Added Problem/Built/Outcome engineering summary block to `README.md`; ignored `.vscode/` in `.gitignore` | Highlight problem-statement-driven engineering and keep local IDE files untracked | Docs/gitignore only (no firmware changes) | `README.md`, `PROJECT_MASTER.md` |
| 2026-11-27 | `README.md`, `PROJECT_MASTER.md`, `docs/HARDWARE_AUDIT.md`, `docs/GPIO_FEASIBILITY.md`, `source_material/PROJECT_BRIEF.md` | Streamlined project overview and hardware documentation to focus directly on the final dual-controller design | Keep repository documentation focused on final engineered system | Docs only (no firmware changes) | `README.md`, `PROJECT_MASTER.md`, `docs/*`, `source_material/PROJECT_BRIEF.md` |
| 2026-12-04 | `firmware/esp32cam/*` (telegram_notifier, wifi_manager, web_server, app_config, main), `firmware/nano/include/buzzer_controller.h`, `firmware/shared/include/uart_protocol.h`, `software/web_dashboard/index.html`, `web_dashboard.h` (now generated), `config/config.example.h`, `platformio.ini`, `scripts/*`, `tests/*`, docs, CI | v1.1.0: Telegram root CAs + NTP, buzzer alarm priority fix, dashboard stop-on-release, stale-telemetry handling, fallback hotspot/mDNS, shared `LINK_BAUD`, helper scripts, native tests, safety/troubleshooting docs | Improve reliability, safety, and setup ergonomics | Python+native tests 25/25 PASS | README, BUILD_GUIDE, SAFETY, TROUBLESHOOTING, TELEGRAM_SETUP, TEST_REPORT, CHANGELOG |
| 2026-12-05 | `platformio.ini`, `tests/unit/test_repo_tooling.py`, `scripts/make_config.py`, `PROJECT_MASTER.md` | Fixed `platformio.ini` syntax, added `test_platformio_ini_parses_cleanly`, handled cross-drive `relpath` in `make_config.py` and Windows `bash` handling in `test_shell_script_syntax` | Ensure clean GitHub Actions CI (`pio run` and `unittest`) | `unittest`: 26 discovered (`25 PASS`, `1 skipped` on Windows) | `PROJECT_MASTER.md` |
| 2026-12-12 | `firmware/esp32cam/src/main.cpp`, `tests/unit/test_repo_tooling.py`, `docs/TEST_REPORT.md`, `tests/test_results/latest_results.json`, `PROJECT_MASTER.md` | Added `#include <ESPmDNS.h>` to `firmware/esp32cam/src/main.cpp` for PlatformIO LDF resolution and added `test_esp32cam_main_includes_header_framework_libs_for_ldf` regression test | Ensure reliable PlatformIO LDF resolution for `ESPmDNS.h` | `pio run`: `esp32cam` & `nanoatmega328` `PASS` (`2/2` in `65.15 s`); `unittest`: `27` discovered (`26 PASS`, `1 skipped` on Windows) | `PROJECT_MASTER.md`, `docs/TEST_REPORT.md` |
| 2026-12-12 | `README.md`, `tests/unit/test_repo_tooling.py`, `PROJECT_MASTER.md` | Cleaned `README.md` bench-test note and added `test_no_unresolved_merge_conflict_markers` | Keep documentation clean and prevent merge markers | `unittest`: `28` discovered (`27 PASS`, `1 skipped` on Windows); docs-only change | `README.md`, `PROJECT_MASTER.md` |
| 2026-12-12 | `software/web_dashboard/index.html`, `firmware/esp32cam/include/web_dashboard.h`, `firmware/esp32cam/include/web_server.h`, `firmware/esp32cam/include/telegram_notifier.h`, `scripts/telegram_check.py`, `tests/*`, `docs/TEST_REPORT.md`, `PROJECT_MASTER.md` | Replaced `innerHTML` gallery rendering with DOM `textContent` construction; extracted shared strict `parseIntParam` (`strtol`) + `dirBuf[1] == '\0'` check + `appendJsonEscaped` + `X-Content-Type-Options: nosniff` in `web_server.h`; clamped TLS timeout >=1s in `telegram_notifier.h`; added `TOKEN_RE` path-injection guard & sanitized `URLError` output in `telegram_check.py`; removed local `scripts/__pycache__`; added 3 security tests | Security hardening, duplicate parameter-parsing removal, and cache cleanup | `pio run`: `esp32cam` & `nanoatmega328` `PASS` (`2/2` in `11.41 s`); `unittest`: `31` discovered (`30 PASS`, `1 skipped` on Windows) | `PROJECT_MASTER.md`, `docs/TEST_REPORT.md` |
| 2026-12-16 | `robot.py`, `robot.bat`, `robot.sh`, removed `Makefile` & `scripts/robot.*`, `scripts/*`, `firmware/esp32cam/include/app_config.h` & `wifi_manager.h` (hint strings), `README.md`, `docs/*`, `CONTRIBUTING.md`, `config/config.example.h`, `software/*`, `.github/ISSUE_TEMPLATE/bug_report.md`, `.editorconfig`, `.gitattributes`, `tests/*`, `PROJECT_MASTER.md` | Unified duplicated `Makefile` + `scripts/robot.{sh,ps1,bat}` into single root `robot.py` CLI (with interactive menu & `open` command to launch the web dashboard) + thin `robot.bat`/`robot.sh` wrappers; added Git CLI & GitHub ZIP download onboarding and project layout map to `README.md` and `docs/BUILD_GUIDE.md`; updated stale script hint strings and tooling tests | Simplify root and `scripts/` layout and streamline cloning/ZIP onboarding | `unittest`: `32` discovered (`31 PASS`, `1 skipped` on Windows) | `README.md`, `docs/BUILD_GUIDE.md`, `docs/TROUBLESHOOTING.md`, `docs/TEST_REPORT.md`, `PROJECT_MASTER.md` |
| 2026-12-19 | `README.md`, `CODE_OF_CONDUCT.md`, `docs/ROADMAP.md`, `.github/ISSUE_TEMPLATE/{feature_request.md,hardware_build.md,config.yml}`, `software/web_dashboard/index.html`, `firmware/esp32cam/include/web_dashboard.h`, `PROJECT_MASTER.md` | Added centered README hero/badges/nav bar, At a Glance verified-metrics table, Use Cases, and Community/Roadmap footer; added Contributor Covenant `CODE_OF_CONDUCT.md`, `docs/ROADMAP.md`, feature-request and hardware-build issue templates, and issue chooser `config.yml`; added SEO, Open Graph, and Twitter Card meta tags to `index.html` and regenerated `web_dashboard.h` | Improve GitHub discoverability, visitor onboarding, and contributor readiness | `unittest`: `32` discovered (`31 PASS`, `1 skipped` on Windows); `sync_dashboard.py --check` PASS | `README.md`, `docs/ROADMAP.md`, `PROJECT_MASTER.md` |
| 2026-12-23 | `README.md`, `CHANGELOG.md`, `PROJECT_MASTER.md`, `docs/{HARDWARE_AUDIT.md,GPIO_FEASIBILITY.md,POWER_DESIGN.md,ROADMAP.md,SAFETY.md,TEST_REPORT.md}`, removed `docs/{KNOWN_UNKNOWNS.md,CLEANUP_REPORT.md}`, `hardware/{BOM.md,GPIO_MAPPING.md,power_distribution/POWER_DISTRIBUTION.md,wiring_diagram/WIRING_DIAGRAM.md}`, `software/telegram/TELEGRAM_SETUP.md`, `firmware/nano/include/nano_pins.h`, `.github/{PULL_REQUEST_TEMPLATE.md,ISSUE_TEMPLATE/hardware_build.md}`, `tests/{test_plan.md,test_results/latest_results.json,unit/test_repo_tooling.py}` | Standardized documentation to reflect confirmed real-time hardware verification and YouTube demo; removed outdated Phase 1 pre-verification disclaimers and deleted `docs/KNOWN_UNKNOWNS.md` & `docs/CLEANUP_REPORT.md`; aligned `CHANGELOG.md` launcher names | Ensure portfolio and interview readiness with consistent, accurate project status | `unittest`: `32` discovered (`32 PASS`) | `README.md`, `CHANGELOG.md`, `PROJECT_MASTER.md`, `docs/*`, `hardware/*`, `software/*`, `tests/*` |
