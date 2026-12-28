# PROJECT_MASTER.md — ESP32-CAM Autonomous Surveillance Robot

> **SINGLE SOURCE OF TRUTH** for the complete project state. Maintained continuously per [`AGENTS.md`](AGENTS.md).  
> **Last Updated:** 2026-12-28 (V1 Primary + Optional V2)

---

## 1. Project Identity
- **Project Name:** ESP32-CAM Smart Obstacle Detection and Capturing Robot (ESP32-CAM Autonomous Surveillance Robot)
- **Author:** Venkata Manohar Goplar
- **Demo Video:** [Esp32 cam based obstacle detection and capturing robot](https://www.youtube.com/watch?v=9W-vfZcfwpw)
- **Purpose:** Browser-controlled wireless surveillance robot with live MJPEG video streaming, PIR human-motion image capture, ultrasonic distance measurement, emergency forward obstacle braking, buzzer alerts, and Telegram photo notifications.
- **Architectures:**
  - **V1 (Primary Build):** `AI-Thinker ESP32-CAM` + **`ESP32 Dev Board`** (`esp32dev`, direct `3.3V` UART2, minimal external parts).
  - **V2 (Optional Variant):** `AI-Thinker ESP32-CAM` + **`Arduino Nano`** (`ATmega328P`, `5V`, using `74AHCT125` + `1kΩ/2kΩ` UART conditioning; see [`V2/README.md`](V2/README.md)).
- **Current Stage:** **Complete — V1 Primary + Optional V2 Firmware Built, Automated Tests Passed, Hardware Tested & Verified.**
- **Repository Structure:** See Section 16.

---

## 2. Complete Project Overview
1. **Startup:** The secondary controller (`ESP32 Dev Board` in V1, or `Arduino Nano` in optional V2) initializes all motor pins (`ENA`, `ENB`, `IN1–IN4`) to `STOP` (`0` PWM, `LOW`) and opens UART at `38400 bps`. ESP32-CAM keeps `GPIO 4` Flash LED `OFF`, initializes `CaptureStore` (6-slot PSRAM ring buffer), `Serial2` (`GPIO 13`/`14`), OV3660 camera, Wi-Fi STA (with fallback AP), async Core-0 `TelegramNotifier`, and dual HTTP servers (port `80` API/dashboard, port `81` MJPEG).
2. **Normal Operation:**
   - The controller polls HC-SR04 every `60 ms` (bounded `25 ms` echo timeout) and reads PIR, streaming `$TEL` packets to ESP32-CAM every `100 ms`.
   - Browser users view live MJPEG (`:81/stream`) and control motion (`F/B/L/R/S`) via REST `/api/move`, which forwards `$CMD,M,...` over UART.
   - The controller applies `100 ms` direction-reversal dead-time, PWM soft-start ramping, and a `1200 ms` command watchdog timeout.
3. **Obstacle Emergency Stop:** Two consecutive ultrasonic readings `≤ OBSTACLE_STOP_CM` (`20 cm` default) trigger emergency stop (`FORWARD` blocked, `BACKWARD`/`LEFT`/`RIGHT`/`STOP` allowed) and a pulsed 2 Hz buzzer alarm until cleared with hysteresis (`≥ 23 cm`).
4. **Motion Capture & Telegram:** On a PIR rising edge (outside `8000 ms` cooldown), ESP32-CAM triggers a short buzzer beep, captures an OV3660 JPEG frame paired with the latest ultrasonic distance, stores it in the PSRAM gallery, and queues an async Core-0 HTTPS `POST /sendPhoto` to Telegram (when enabled).

---

## 3. Hardware Inventory (V1 Primary)

| Component | Qty | Confirmed Specs | Implementation Notes |
| :--- | :---: | :--- | :--- |
| **AI-Thinker ESP32-CAM** | 1 | ESP32-S, 24-pin FPC, `3.3V` logic, `5.0V` in | PSRAM enabled (`4 MB` typical) |
| **OV3660 Camera** | 1 | 3MP 24-pin 0.5 mm FPC, SCCB + DVP | Configurable `vflip`/`hmirror` |
| **ESP32-CAM-MB** | 1 | CH340C USB-UART + `IO0`/`RST` buttons | Flashing & `UART0` debug console |
| **ESP32 Dev Board (V1)** | 1 | `ESP32-WROOM-32` DevKit (`esp32dev`, `3.3V` logic) | Direct `3.3V` UART2 link to ESP32-CAM (no level-shifter IC needed) |
| **PIR Motion Sensor** | 1 | Digital motion detector (`HC-SR501`, `3.3V` output) | Connected to `GPIO 33` (V1) |
| **HC-SR04 Ultrasonic** | 1 | `5V` ultrasonic distance sensor | `TRIG` (`GPIO 22`), `ECHO` via `1kΩ + 2kΩ` divider (`GPIO 23`) |
| **L298N Motor Driver** | 1 | Dual H-bridge, `2 A/ch` DC max, onboard `78M05` | `5V-EN`, `ENA`, `ENB` jumpers removed |
| **Single-Shaft BO Motors** | 2 | Rated `6–12 V` | Driven with soft-start PWM ramping |
| **Small 5V Buzzer** | 1 | `5V` nominal | Active or passive (`BUZZER_PASSIVE_MODE` configurable) |
| **12V, 3A DC Adapter** | 1 | `12.0 V`, `3.0 A` (`36 W`) | Main motor & buck input supply |
| **Buck Converter** | 1 | Step-down DC-DC (`≥ 2.0 A` continuous) | Regulated `5.00V ± 0.10V` logic rail |
| **Minimal Safety Passives** | Set | `1kΩ/2kΩ` (`ECHO` divider), `1kΩ` + NPN + `1N4148` (buzzer), `470–1000µF 25V`, `470µF 16V`, `100nF`, `3A` fuse, switch | See [`hardware/BOM.md`](hardware/BOM.md) |

*(Optional V2 replaces the ESP32 Dev Board with an Arduino Nano + `74AHCT125` + UART divider; see [`V2/README.md`](V2/README.md).)*

---

## 4. System Architecture
- **ESP32-CAM Responsibilities:** OV3660 DVP/PSRAM capture (`CameraManager`), 6-slot PSRAM gallery (`CaptureStore`), Wi-Fi STA + non-blocking reconnect (`WifiManager`), HTTP REST API `:80` + MJPEG `:81` (`RobotWebServer`), async Core-0 HTTPS photo alerts (`TelegramNotifier`), and `Serial2` link (`UartBridge`).
- **Secondary Controller Responsibilities (`firmware/esp32dev/` V1, or `firmware/nano/` V2):** Real-time HC-SR04 ranging (`UltrasonicSensor`), 2-sample obstacle hysteresis (`ObstacleDetector`), emergency forward motor stop, `100 ms` reversal dead-time + PWM ramping (`MotorController`), PIR digital input (`PirSensor`), active/passive buzzer (`BuzzerController`), and UART telemetry/command loop.
- **System Block Diagram:** See [`hardware/block_diagram/SYSTEM_BLOCK_DIAGRAM.md`](hardware/block_diagram/SYSTEM_BLOCK_DIAGRAM.md) and [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md).

---

## 5. GPIO Mapping (V1 Primary & Optional V2)
Authoritative tables: [`docs/GPIO_FEASIBILITY.md`](docs/GPIO_FEASIBILITY.md) and [`hardware/GPIO_MAPPING.md`](hardware/GPIO_MAPPING.md).

- **ESP32-CAM:** `GPIO 14` (`UART2_TX` → V1 ESP32 Dev `GPIO 16` direct), `GPIO 13` (`UART2_RX` ← V1 ESP32 Dev `GPIO 17` direct), `GPIO 4` (Flash LED, kept OFF at boot), `GPIO 33` (Red LED heartbeat), `GPIO 1/3` (`UART0` reserved for `ESP32-CAM-MB`), `GPIO 0` (Camera `XCLK`/Boot), `GPIO 16` (PSRAM `CS`), `GPIO 5,18,19,21,22,23,25,26,27,32,34,35,36,39` (OV3660), MicroSD disabled.
- **ESP32 Dev Board (V1 Primary):** `GPIO 16` (`Serial2 RX2`), `GPIO 17` (`Serial2 TX2`), `GPIO 25` (`ENA` LEDC Ch 0), `GPIO 26` (`ENB` LEDC Ch 1), `GPIO 27`/`18` (`IN1`/`IN2`), `GPIO 19`/`21` (`IN3`/`IN4`), `GPIO 22` (`HC-SR04 TRIG`), `GPIO 23` (`HC-SR04 ECHO` via `1kΩ + 2kΩ` divider), `GPIO 33` (`PIR OUT`), `GPIO 32` (`Buzzer` via `1kΩ` + NPN + `1N4148`, LEDC Ch 2 for passive mode).
- **Arduino Nano (Optional V2):** `D8` (`RX` via `74AHCT125`), `D9` (`TX` via `1kΩ/2kΩ` divider), `D5`/`D6` (`ENA`/`ENB`), `D4`/`D7`/`D2`/`D3` (`IN1–IN4`), `D10`/`D11` (`HC-SR04`), `D12` (`PIR`), `A0` (`Buzzer`).

---

## 6. Wiring and Power Design
Detailed specs & diagrams: [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md), [`hardware/wiring_diagram/WIRING_DIAGRAM.md`](hardware/wiring_diagram/WIRING_DIAGRAM.md), [`hardware/power_distribution/POWER_DISTRIBUTION.md`](hardware/power_distribution/POWER_DISTRIBUTION.md).
- **12V Bus:** `12V 3A` adapter → **`3.0 A` Fast-Blow Fuse** → SPST Switch → `470–1000 µF 25V` + `100 nF` → L298N `+12V` (`5V-EN` jumper **REMOVED**) & Buck Converter (`≥ 2.0 A` continuous, tuned to `5.00V ± 0.10V` unloaded).
- **5.0V Star Rail:** `~292–412 mA` typical / `~608–758 mA` peak (excl. Flash LED) → ESP32-CAM `5V` (+ local `470 µF 16V` + `100 nF`), ESP32 Dev Board `5V/VIN` (unplug during USB!), L298N `+5V` (`VSS`), PIR `VCC`, HC-SR04 `VCC`, Buzzer `+`.
- **Safety Rule:** Never connect `12V` to ESP32-CAM, ESP32 Dev Board, Nano, or 5V sensors. Complete the Pre-Power-Up Checklist in [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md) before energizing.

---

## 7. Firmware Architecture

| Module | File | Responsibility | Interfaces |
| :--- | :--- | :--- | :--- |
| Shared Protocol | [`firmware/shared/include/uart_protocol.h`](firmware/shared/include/uart_protocol.h) | `$CMD`/`$TEL` XOR-checksummed framing & parsing | Inter-MCU UART |
| Shared Logic | [`firmware/shared/include/robot_logic.h`](firmware/shared/include/robot_logic.h) | `ObstacleDetector`, `MotorSafetyState`, `PirCooldown`, `echoUsToMm` | All controllers |
| ESP32-CAM Main | [`firmware/esp32cam/src/main.cpp`](firmware/esp32cam/src/main.cpp) | System coordinator, PIR capture trigger, heartbeat | All ESP32-CAM modules |
| Camera & Gallery | [`camera_manager.h`](firmware/esp32cam/include/camera_manager.h), [`capture_store.h`](firmware/esp32cam/include/capture_store.h) | OV3660 init, PSRAM config, 6-slot JPEG ring buffer | `esp_camera.h` |
| Web Server & UI | [`web_server.h`](firmware/esp32cam/include/web_server.h), [`web_dashboard.h`](firmware/esp32cam/include/web_dashboard.h) | `:80` REST API + `PROGMEM` UI, `:81` MJPEG stream | Browser LAN |
| Telegram, Wi-Fi, UART | [`telegram_notifier.h`](firmware/esp32cam/include/telegram_notifier.h), [`wifi_manager.h`](firmware/esp32cam/include/wifi_manager.h), [`uart_bridge.h`](firmware/esp32cam/include/uart_bridge.h) | Core-0 HTTPS `/sendPhoto`, Wi-Fi/AP/mDNS, `Serial2` (`13`/`14`) | Router / Controller |
| V1 ESP32 Dev Main & Drivers | [`firmware/esp32dev/src/main.cpp`](firmware/esp32dev/src/main.cpp), [`dev_pins.h`](firmware/esp32dev/include/dev_pins.h), [`motor_controller.h`](firmware/esp32dev/include/motor_controller.h), [`ultrasonic_sensor.h`](firmware/esp32dev/include/ultrasonic_sensor.h), [`pir_sensor.h`](firmware/esp32dev/include/pir_sensor.h), [`buzzer_controller.h`](firmware/esp32dev/include/buzzer_controller.h) | `60 ms` sensor loop, `100 ms` `$TEL`, LEDC PWM/buzzer, `Serial2` (`16`/`17`) | V1 Dev Board GPIOs |
| V2 Nano Main & Drivers *(Optional)* | [`firmware/nano/src/main.cpp`](firmware/nano/src/main.cpp), [`nano_pins.h`](firmware/nano/include/nano_pins.h) | Optional V2 AVR implementation (`AltSoftSerial` `D8`/`D9`) | Nano GPIOs |

---

## 8. Communication Protocol (`38400` bps UART, `$<payload>*<XX>\n`)
- **Validation:** 8-bit XOR checksum over payload bytes (`$` to `*`); malformed or checksum-mismatched frames are discarded.
- **ESP32-CAM → Controller:** `$CMD,M,<F|B|L|R|S>,<0..255>*XX`, `$CMD,Z,<0|1|2>*XX`, `$CMD,CFG,<obs_cm>,<passive_buz>*XX`, `$CMD,PING*XX` (every `500 ms`).
- **Controller → ESP32-CAM (every `100 ms`):** `$TEL,<dist_mm>,<pir_0|1>,<obs_0|1>,<F|B|L|R|S>,<pwm_0..255>*XX` (`dist_mm = -1` on echo timeout/out-of-range).

---

## 9. Software & Dependencies
- **PlatformIO Core:** `6.x` (managed via `robot.py setup` into `.pio-venv`).
- **ESP32 Platform:** `espressif32 @ 6.9.0` (`framework-arduinoespressif32 @ 3.20017.241212`, `esp_camera`, `esp_http_server`, `WiFi`, `WiFiClientSecure`, `ESPmDNS`) — used by both `esp32cam` and V1 `esp32dev`.
- **AVR Platform (Optional V2):** `atmelavr @ 5.1.0` (`framework-arduino-avr @ 5.2.0`), `paulstoffregen/AltSoftSerial @ ^1.4` (`1.4.0`).
- **Dashboard & Tests:** Vanilla HTML5/CSS3/JS (zero external CDNs; `index.html` is the source, `web_dashboard.h` is generated by `scripts/sync_dashboard.py`), Python 3 `unittest` + native C++ tests (`tests/native/`, g++).
- **Tooling:** Root launcher `robot.py` / `robot.bat` / `robot.sh` + helpers in `scripts/`; CI in `.github/workflows/ci.yml`.

---

## 10. Implemented Features
- OV3660 MJPEG streaming (`:81/stream`) and mobile-friendly dashboard (`:80/`)
- Wireless `F/B/L/R/S` + speed slider control with input validation (`400`/`404` checks)
- Real-time HC-SR04 ranging + 2-sample hysteresis emergency forward stop
- Motor `100 ms` reversal dead-time, PWM soft-start, and `1200 ms` watchdog timeout
- PIR rising-edge capture with `8000 ms` cooldown, 6-slot PSRAM gallery with distance & uptime labels
- Non-blocking active/passive 5V buzzer driver (alarm survives short beeps) & asynchronous Core-0 Telegram photo upload with verified TLS (Go Daddy G2 + Starfield Services G2 roots, NTP clock sync, HTTP-status diagnostics)
- Fallback hotspot (`WIFI_FALLBACK_AP`), mDNS hostname (`http://esp32cam-robot.local/`), stale-telemetry masking, stop-on-release/blur dashboard safety, stream auto-reconnect, `/api/status` fields `ctrlOnline`, `nanoOnline`, `fw`, `uptimeMs`, `heap`, `ap`

---

## 11. Planned Features (NOT Implemented)
- 3S LiPo battery + BMS untethered power pack
- Captive-portal Wi-Fi/threshold provisioning in NVS (`Preferences`)
- MOSFET motor driver upgrade (`TB6612FNG`)

---

## 12. Installation, Build & Test Instructions
See [`docs/BUILD_GUIDE.md`](docs/BUILD_GUIDE.md) and [`tests/test_plan.md`](tests/test_plan.md):
```bash
python3 robot.py setup && python3 robot.py config
python3 robot.py build && python3 robot.py test
python3 robot.py flash-cam && python3 robot.py flash-dev   # V1 (Windows: robot <cmd>)
python3 robot.py open                                      # open web dashboard in browser
```

---

## 13. Configuration
Copy [`config/config.example.h`](config/config.example.h) to `config/config.h` (gitignored) or run `python3 robot.py config` to set `WIFI_SSID`, `WIFI_PASSWORD`, `TELEGRAM_ENABLED`, `TELEGRAM_BOT_TOKEN`, `TELEGRAM_CHAT_ID`, `CAMERA_VFLIP`/`HMIRROR`, `OBSTACLE_STOP_CM`, `BUZZER_PASSIVE_MODE`. See [`software/telegram/TELEGRAM_SETUP.md`](software/telegram/TELEGRAM_SETUP.md).

---

## 14. Testing & Validation
Full details in [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md):
- **Firmware Builds (`pio run`, `2026-12-28`):**
  - `esp32cam`: `PASS` (RAM `16.2%`, `52,940 B`; Flash `34.0%`, `1,070,161 B`)
  - `esp32dev` (V1): `PASS` (RAM `6.6%`, `21,680 B`; Flash `21.3%`, `278,889 B`)
  - `nanoatmega328` / `nanoatmega328new` (Optional V2): `PASS` (RAM `31.0%`, `635 B`; Flash `31.7%`, `9,734 B`)
- **Automated Tests (`unittest`):** `37` tests (`37 PASS` × 3 consecutive runs, `2026-12-28`; covers V1 `esp32dev` & V2 `nano` pin/wiring checks, drive-watchdog isolation check, root CLI `robot.py` build-target & `open` dispatch, config trigraph/bounds checks, README badge checks, DOM-XSS, strict HTTP input/JSON-escape, Telegram token injection & secret-scan checks, `ESPmDNS`/LDF include check, merge-conflict marker check, native C++ `-Wall -Wextra -Werror -pedantic` tests (`128` checks each for V1 & V2), CA certificate validation, `platformio.ini` parse check, generated-file sync, docs link check).
- **Physical Hardware Tests:** **`PASS`** — real-time hardware tested and verified across all subsystems (see Demo Video and [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md)).

---

## 15. Known Limitations & Safety Boundaries
- MicroSD card slot is disabled (`GPIO 13`/`14` used for `Serial2`).
- Dashboard/API have no authentication (trusted LAN only); one MJPEG viewer at a time; a missed ultrasonic echo reads as "clear".

---

## 16. Repository File Structure
- Root — `robot.py`, `robot.bat`, `robot.sh` (unified CLI & interactive launcher), `platformio.ini`, `README.md`, `PROJECT_MASTER.md`, `AGENTS.md`, `CHANGELOG.md`, `CONTRIBUTING.md`, `CODE_OF_CONDUCT.md`, `SECURITY.md`, `LICENSE`
- `config/` — `config.example.h` (safe template)
- `scripts/` — `make_config.py`, `sync_dashboard.py`, `telegram_check.py`, `find_robot.py`
- `.github/` — CI workflow, PR checklist, issue templates (`bug_report.md`, `feature_request.md`, `hardware_build.md`, `config.yml`)
- `V2/` — Dedicated `V2/README.md` with full Arduino Nano variant details, pinout, and wiring
- `docs/` — Architecture, hardware design, GPIO feasibility, power design, build guide, `SAFETY.md`, `TROUBLESHOOTING.md`, `ROADMAP.md`, test report, `images/`
- `firmware/` — `shared/include/`, `esp32cam/`, `esp32dev/` (V1), `nano/` (optional V2)
- `hardware/` — `BOM.md`, `GPIO_MAPPING.md`, `block_diagram/`, `power_distribution/`, `wiring_diagram/`
- `software/` — `web_dashboard/` reference UI & `telegram/` setup guide
- `source_material/` — `PROJECT_BRIEF.md`
- `tests/` — `unit/`, `integration/`, `native/` (C++ + Arduino stub), `test_plan.md`, `test_results/`

---

## 17. Development Roadmap
- **V1 (Primary):** `AI-Thinker ESP32-CAM` + `ESP32 Dev Board` firmware, minimal wiring, web dashboard, Telegram alerts, CLI tooling, automated tests, and hardware verification.
- **V2 (Optional):** `Arduino Nano` co-processor variant (`nanoatmega328`) sharing the same UART protocol and ESP32-CAM software.
- **Future:** See Section 11 and [`docs/ROADMAP.md`](docs/ROADMAP.md).

---

## 18. Change History

| Date | Files Changed | Summary of Change | Reason | Build / Test Impact | Docs Updated |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 2026-12-28 | `V2/README.md`, removed `docs/V2_ARDUINO_NANO.md`, `README.md`, `LICENSE`, `CODE_OF_CONDUCT.md`, `docs/*`, `hardware/*`, `tests/unit/test_robot_logic.py`, `PROJECT_MASTER.md` | Moved full V2 (`Arduino Nano`) documentation into dedicated `V2/README.md`; simplified main `README.md` to focus on V1 with a concise V2 summary/link while preserving badges; updated `LICENSE` and `CODE_OF_CONDUCT.md` to credit only Venkata Manohar Goplar | Keep main repo clean and simple, isolate V2 docs in `V2/`, and ensure sole author credit | `unittest` 37/37 PASS; `pio run` 4/4 PASS | `README.md`, `V2/README.md`, `LICENSE`, `CODE_OF_CONDUCT.md`, `docs/*`, `hardware/*`, `PROJECT_MASTER.md` |
| 2026-12-28 | `robot.py`, `scripts/find_robot.py`, `firmware/esp32cam/include/web_server.h`, `tests/unit/test_repo_tooling.py`, `PROJECT_MASTER.md` | Normalized URL host arguments in `find_robot.py`, added `--port` flag parsing/validation in `robot.py`, and added `Cache-Control: no-store` + `X-Content-Type-Options: nosniff` headers on `/stream` | Minor CLI and HTTP header polish | `pio run` 4/4 PASS; `unittest` 37/37 PASS | `PROJECT_MASTER.md` |
| 2026-12-28 | `README.md`, `CONTRIBUTING.md`, `.github/ISSUE_TEMPLATE/bug_report.md`, `tests/native/test_firmware_logic.cpp`, `tests/unit/test_repo_tooling.py`, `tests/integration/test_dashboard_and_protocol.py`, `docs/TEST_REPORT.md`, `tests/test_results/latest_results.json`, `PROJECT_MASTER.md` | Preserved original README badges alongside V1 ESP32 Dev Board badge; aligned contributor/issue template text; expanded adversarial native C++ tests (`128` checks each for V1 and V2 under `-pedantic`) and Python CLI/config/badge tests; verified `37/37` tests × 3 consecutive runs and `4/4` PlatformIO targets | Complete strict adversarial verification across V1 and V2 and finalize repo state | `pio run` 4/4 (`esp32cam`, `esp32dev`, `nanoatmega328`, `nanoatmega328new`) PASS; `unittest` 37/37 × 3 PASS | `README.md`, `CONTRIBUTING.md`, `docs/TEST_REPORT.md`, `PROJECT_MASTER.md` |
| 2026-12-28 | `firmware/shared/include/{uart_protocol.h,robot_logic.h}`, `firmware/esp32dev/*`, `firmware/nano/*`, `firmware/esp32cam/*`, `software/web_dashboard/index.html`, `tests/*`, `docs/TEST_REPORT.md`, `README.md`, `PROJECT_MASTER.md` | Hardened firmware across V1 (`esp32dev`), optional V2 (`nano`), and `esp32cam`: fixed `CMD,PING` resetting motor watchdog (so Wi-Fi browser drops still trigger `1200 ms` stop), added strict `parseStrictInt`/`parseCommandPayload`, guarded `PirCooldown` wraparound, tracked `ledcAttached_` & zero-ms beep in `BuzzerController`, capped non-PSRAM `CaptureStore` to 2 slots, added Telegram write checks + bounded status-line read + 30 s offline drop, added mDNS in AP mode + 30 s AP STA-retry backoff, and added `nosniff` JSON helper | Eliminate subtle runtime, safety, memory, and wraparound hazards across V1, V2, and ESP32-CAM | `pio run` 3/3 (`esp32cam`, `esp32dev`, `nanoatmega328`) PASS; `unittest` 34/34 PASS | `README.md`, `docs/TEST_REPORT.md`, `PROJECT_MASTER.md` |
| 2026-12-28 | `firmware/esp32dev/*`, `firmware/esp32cam/*`, `platformio.ini`, `robot.py`, `scripts/*`, `software/web_dashboard/index.html`, `hardware/*`, `docs/*`, `tests/*`, `README.md`, `CHANGELOG.md`, `PROJECT_MASTER.md` | Established V1 (`ESP32-CAM` + `ESP32 Dev Board`) as primary architecture with direct `3.3V` UART and minimal safety hardware (`1k/2k` ECHO divider, buck `5V`, caps, `3A` fuse); moved `Arduino Nano` (`74AHCT125` + UART divider) to optional V2 (`docs/V2_ARDUINO_NANO.md`); updated dashboard, CLI (`flash-dev`), CI, and native/Python tests | Align repository, setup, and images with V1 (`ESP32-CAM` + `ESP32 Dev Board`) and keep V2 (`Arduino Nano`) optional | `pio run` 3/3 (`esp32cam`, `esp32dev`, `nanoatmega328`) PASS; `unittest` 33/33 PASS | `README.md`, `CHANGELOG.md`, `PROJECT_MASTER.md`, `docs/*`, `hardware/*`, `tests/*` |
