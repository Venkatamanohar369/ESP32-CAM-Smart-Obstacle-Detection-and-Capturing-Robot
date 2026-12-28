<div align="center">

# ESP32-CAM Autonomous Surveillance Robot

**Open-source dual-controller Wi-Fi robot (`V1: ESP32-CAM + ESP32 Dev Board`, `V2 optional: ESP32-CAM + Arduino Nano`) with live MJPEG streaming, PIR motion-triggered capture, HC-SR04 emergency obstacle braking, mobile web dashboard, and Telegram photo alerts.**

<p>
  <a href="https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/actions/workflows/ci.yml"><img src="https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/actions/workflows/ci.yml/badge.svg" alt="CI Status" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot?color=blue" alt="MIT License" /></a>
  <a href="https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/stargazers"><img src="https://img.shields.io/github/stars/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot?style=flat&amp;color=gold" alt="GitHub Stars" /></a>
  <a href="https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/network/members"><img src="https://img.shields.io/github/forks/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot?style=flat" alt="GitHub Forks" /></a>
  <a href="https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/issues"><img src="https://img.shields.io/github/issues/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot" alt="Open Issues" /></a>
</p>

<p>
  <img src="https://img.shields.io/badge/PlatformIO-Dual_Target-orange?logo=platformio&amp;logoColor=white" alt="PlatformIO Dual Target" />
  <img src="https://img.shields.io/badge/ESP32--CAM-OV3660_PSRAM-red?logo=espressif&amp;logoColor=white" alt="ESP32-CAM OV3660" />
  <img src="https://img.shields.io/badge/V1_Primary-ESP32_Dev_Board-0ea5e9?logo=espressif&amp;logoColor=white" alt="V1 ESP32 Dev Board" />
  <img src="https://img.shields.io/badge/Arduino_Nano-ATmega328P-00979D?logo=arduino&amp;logoColor=white" alt="Arduino Nano ATmega328P" />
  <img src="https://img.shields.io/badge/Telegram-Bot_API_TLS-26A5E4?logo=telegram&amp;logoColor=white" alt="Telegram Bot API" />
  <img src="https://img.shields.io/badge/Web_UI-Zero_CDN_PROGMEM-16A34A" alt="Zero-CDN Web UI" />
</p>

<p>
  <a href="https://www.youtube.com/watch?v=9W-vfZcfwpw"><strong>Watch Demo Video</strong></a> ·
  <a href="#quick-start-v1--cli-or-github-zip"><strong>Quick Start (V1)</strong></a> ·
  <a href="hardware/wiring_diagram/WIRING_DIAGRAM.md"><strong>V1 Wiring Diagram</strong></a> ·
  <a href="docs/V2_ARDUINO_NANO.md"><strong>Optional V2 (Nano)</strong></a> ·
  <a href="docs/SAFETY.md"><strong>Safety Rules</strong></a> ·
  <a href="docs/ROADMAP.md"><strong>Roadmap</strong></a>
</p>

<a href="https://www.youtube.com/watch?v=9W-vfZcfwpw">
  <img src="docs/images/esp32-cam-robot-project.jpg" alt="ESP32-CAM Autonomous Surveillance Robot V1 with ESP32 Dev Board, PIR, HC-SR04 ultrasonic sensor, and live web dashboard" width="760" />
</a>

<sub><em>V1 Hardware Build &amp; Demo — Click the image above to watch the full hardware demo: <a href="https://www.youtube.com/watch?v=9W-vfZcfwpw">ESP32-CAM Based Obstacle Detection and Capturing Robot (YouTube)</a></em></sub>

<p>
  <a href="#at-a-glance">At a Glance</a> ·
  <a href="#use-cases--domain-applications">Use Cases</a> ·
  <a href="#quick-start-v1--cli-or-github-zip">Quick Start (V1)</a> ·
  <a href="#key-features">Features</a> ·
  <a href="#architecture--working-principle-v1">Architecture</a> ·
  <a href="#what-you-need-v1-primary">Hardware (V1)</a> ·
  <a href="#optional-v2-variant-arduino-nano">Optional V2</a> ·
  <a href="#project-layout--docs">Docs</a> ·
  <a href="#testing">Testing</a>
</p>

</div>

---

Designed and built by **Venkata Manohar Goplar** as an open-source dual-controller surveillance rover:
- **V1 (Primary Build — Featured in the photos &amp; demo):** `AI-Thinker ESP32-CAM` + **`ESP32 Dev Board`** over a direct `3.3V` UART link (minimal external parts — no UART level-shifter IC needed).
- **V2 (Optional Variant):** `AI-Thinker ESP32-CAM` + **`Arduino Nano`** (`ATmega328P`, `5V`) using the exact same ESP32-CAM web/Telegram firmware and UART protocol (see [`docs/V2_ARDUINO_NANO.md`](docs/V2_ARDUINO_NANO.md)).

---

## At a Glance

Every metric below is backed by the repository source, PlatformIO build outputs, and [`tests/test_results/latest_results.json`](tests/test_results/latest_results.json).

| Metric / Aspect | Verified Detail |
| :--- | :--- |
| **V1 Primary Architecture** | `AI-Thinker ESP32-CAM` (`OV3660` + PSRAM) + **`ESP32 Dev Board`** (`esp32dev`, `3.3V` direct UART2) |
| **Optional V2 Architecture** | `AI-Thinker ESP32-CAM` + `Arduino Nano` (`ATmega328P`, `5V / 16 MHz`, `74AHCT125` + divider) |
| **ESP32-CAM Footprint** | RAM: `16.2%` (`52,940 B`) · Flash: `34.0%` (`1,070,161 B`) — `pio run` |
| **V1 ESP32 Dev Footprint** | RAM: `6.6%` (`21,680 B`) · Flash: `21.3%` (`278,889 B`) — `pio run` |
| **V2 Nano Footprint (Optional)** | RAM: `31.0%` (`635 B`) · Flash: `31.7%` (`9,734 B`) — `pio run -e nanoatmega328` |
| **Inter-MCU UART Link** | `38400 bps`, 8-bit XOR-checksummed `$CMD` / `$TEL` (V1 direct `3.3V` `GPIO 13/14 ↔ GPIO 17/16`) |
| **Video & Web Dashboard** | Port `81` MJPEG (`/stream`) + Port `80` zero-CDN `PROGMEM` UI + `6`-slot PSRAM capture gallery |
| **Drive & Obstacle Safety** | `20 cm` default 2-sample hysteresis stop · `100 ms` reversal dead-time · `1200 ms` motor watchdog |
| **Motion & Alerts** | `PIR` (`GPIO 33`) rising-edge capture · `8000 ms` cooldown · active/passive buzzer · async Core-0 HTTPS Telegram |
| **Automated Verification** | `37/37` `unittest` checks PASS (3x runs) + `128` native C++ checks each for V1 & V2 (`-pedantic -Werror`); `4/4` PlatformIO envs compile |
| **Onboarding & License** | Single-command CLI (`robot.py` / `robot.bat` / `robot.sh`) · Fallback AP + mDNS · **MIT License** |

---

## Use Cases & Domain Applications

- **DIY Home & Indoor Monitoring:** Build a low-cost **local-only Wi-Fi surveillance rover** with live browser video, PIR human-motion image capture, ultrasonic distance tagging, and **Telegram Bot API photo alerts** without cloud subscriptions.
- **Embedded Systems & Dual-ESP32 Robotics:** Study a clean **ESP32-CAM + ESP32 Dev Board UART architecture** featuring XOR packet checksums, watchdog motor safety, LEDC soft-start PWM, non-blocking state machines, and multi-target **PlatformIO** builds.
- **Wireless Teleoperation & FPV Rover Prototyping:** Drive a mobile rover from any phone or laptop over LAN or the built-in setup hotspot (`ESP32CAM-Robot`) with hold-to-move keyboard/touch controls (`W/A/S/D`, arrow keys, `Space` stop) and automatic stop-on-blur safety.
- **Sensor-Driven Obstacle Avoidance & Alerting:** Combine **HC-SR04 ultrasonic emergency braking** (`≤ 20 cm` hysteresis blocking forward drive while allowing reverse/turns) with **PIR motion detection** and pulsed buzzer alarms.

---

## Quick Start (V1 — CLI or GitHub ZIP)

You do **not** need the Arduino IDE. One root launcher (`robot.py` / `robot.bat` / `robot.sh`) sets up PlatformIO, configures your Wi-Fi, builds **V1** (`esp32cam` + `esp32dev`), flashes both boards, and opens the web interface.

### Step 0 — Get the project

- **Option A — Git CLI (recommended):**
  ```bash
  git clone https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot.git
  cd ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot
  ```
  *(Or with GitHub CLI: `gh repo clone Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot`)*

- **Option B — GitHub ZIP download (no Git needed):**
  1. Click **`<> Code`** -> **`Download ZIP`** at the top of this page and extract the folder.
  2. **Windows:** Double-click **`robot.bat`** for the interactive menu, or open a terminal in the extracted folder.
  3. **Linux / macOS:** Open a terminal in the extracted folder and run `python3 robot.py` (or `bash robot.sh`).

### Steps 1–6 — Build, flash & open the V1 web interface

| OS | Run commands as (or omit the command for the interactive menu) |
| :--- | :--- |
| Windows (CMD / PowerShell) | `robot <command>` (or double-click `robot.bat`) |
| Linux / macOS / WSL / Git-Bash | `python3 robot.py <command>` (or `bash robot.sh <command>`) |

```bash
# 1. Wire V1 following hardware/wiring_diagram/WIRING_DIAGRAM.md and docs/SAFETY.md
# 2. Install the tooling once (needs internet, Python 3.8+ required)
python3 robot.py setup            # Windows: robot setup

# 3. Answer a few questions: Wi-Fi, Telegram (optional), buzzer type, camera flip
python3 robot.py config           # Windows: robot config

# 4. Compile V1 firmwares (esp32cam + esp32dev)
python3 robot.py build            # Windows: robot build

# 5. Flash the two V1 boards one at a time (walks you through power safety steps)
python3 robot.py flash-cam        # ESP32-CAM       (add port e.g. COM5 or /dev/ttyUSB0 if needed)
python3 robot.py flash-dev        # ESP32 Dev Board (V1 controller)

# 6. Power the robot and open the live web dashboard in your browser
python3 robot.py open             # Windows: robot open
```

*(Building optional **V2 with Arduino Nano** instead? Run `python3 robot.py build v2` and `python3 robot.py flash-nano` — see [`docs/V2_ARDUINO_NANO.md`](docs/V2_ARDUINO_NANO.md).)*

Not sure what is wrong? Run **`python3 robot.py doctor`** (Windows: **`robot doctor`**) — it checks Python, PlatformIO, your config and USB ports and tells you what to fix. More help: [`docs/TROUBLESHOOTING.md`](docs/TROUBLESHOOTING.md).

> **No Wi-Fi yet?** Skip the Wi-Fi question. The robot opens its own hotspot **`ESP32CAM-Robot`** (password `robot1234` unless you changed it) — join it and open `http://192.168.4.1/`.

---

## What You Need (V1 Primary)

Full list with specs: [`hardware/BOM.md`](hardware/BOM.md).

- **Camera & Wi-Fi controller:** AI-Thinker ESP32-CAM + **OV3660** camera (24-pin FPC) + `ESP32-CAM-MB` USB programmer
- **Motor & sensor controller (V1):** **ESP32 Dev Board** (`esp32dev`, 30-pin or 38-pin DevKit V1, `3.3V` logic — connects directly to ESP32-CAM UART2 with **no** level-shifter IC)
- **Sensors & alerting:** PIR motion sensor (`HC-SR501`), HC-SR04 ultrasonic sensor, small 5V buzzer (active **or** passive — set in config)
- **Actuation:** L298N dual H-bridge (`5V-EN`, `ENA`, `ENB` jumpers **REMOVED**), 2× single-shaft BO motors (`6–12V`)
- **Power & minimal safety parts:** `12V, 3A` adapter, DC-DC buck converter (`>= 2.0 A`, set to `5.00V +/- 0.10V` **before** connecting anything), `1 kΩ + 2 kΩ` divider (for 5V `HC-SR04 ECHO` -> `GPIO 23`), `1 kΩ` + NPN + `1N4148` (for 5V buzzer), `470µF`/`100nF` decoupling caps, `3.0 A` fast-blow fuse + switch
- **Your computer:** Windows / macOS / Linux with Python 3.8+, a **data** USB cable, and the CH340/CP2102 USB driver if your OS does not include it

---

## Optional V2 Variant (Arduino Nano)

Want to build with an **Arduino Nano (`ATmega328P`, `5V`)** instead of the **ESP32 Dev Board**?
- **V2 (`ESP32-CAM` + `Arduino Nano`)** is included as an optional build target and uses the exact same `ESP32-CAM` firmware, web dashboard, Telegram notifier, and `38400 bps` UART protocol.
- Because the Nano runs at `5V`, V2 adds a `74AHCT125` level buffer (`GPIO 14 -> Nano D8`) and a `1 kΩ + 2 kΩ` UART divider (`Nano D9 -> GPIO 13`).
- Build & flash commands: `python3 robot.py build v2`, `python3 robot.py flash-cam`, `python3 robot.py flash-nano`.
- Full V2 wiring & pinout guide: [`docs/V2_ARDUINO_NANO.md`](docs/V2_ARDUINO_NANO.md).

---

## Helper Commands

`robot.py`, `robot.bat`, and `robot.sh` accept the same commands (run with no command for an interactive menu). Add `--yes` (or `-y`) to skip safety questions.

| Command | What it does |
| :--- | :--- |
| `setup` | Installs PlatformIO into a private virtualenv (`.pio-venv`) |
| `config` | Creates `config/config.h` interactively (validated, safely escaped, git-ignored) |
| `build [v1\|cam\|dev\|nano\|v2\|all]` | Compiles firmware (defaults to **V1**: `esp32cam` + `esp32dev`) |
| `flash-cam [PORT]` | Uploads the ESP32-CAM firmware (V1 & V2) |
| `flash-dev [PORT]` | Uploads the ESP32 Dev Board firmware (**V1 primary**) |
| `flash-nano [PORT] [--new-bootloader]` | Uploads the Arduino Nano firmware (**optional V2**) |
| `open [--host IP]` | Finds the robot on Wi-Fi/hotspot and opens the web interface in your browser |
| `find [--host IP]` | Finds the robot on your network and prints its URL & status |
| `monitor [PORT]` | Serial monitor at 115200 baud: shows boot log and the dashboard URL |
| `telegram-chat` | Lists the chat IDs that talked to your bot |
| `telegram-test` | Sends a test message with your token + chat ID, from your PC |
| `test` | Runs all automated tests (Python + native C++) |
| `doctor` | Diagnoses your setup |
| `clean` | Deletes build output |

Prefer plain PlatformIO? `pio run` builds V1 (`esp32cam` + `esp32dev`), and `pio run -e nanoatmega328` builds optional V2 ([`docs/BUILD_GUIDE.md`](docs/BUILD_GUIDE.md)).

---

## Settings (`config/config.h`)

Created by `python3 robot.py config` (Windows: `robot config`); **never commit it** (it is in `.gitignore`). Every option is documented in [`config/config.example.h`](config/config.example.h).

| Setting | Default | Meaning |
| :--- | :--- | :--- |
| `WIFI_SSID` / `WIFI_PASSWORD` | Set via `robot.py config` | **2.4 GHz** network (ESP32 has no 5 GHz) |
| `ROBOT_HOSTNAME` | `esp32cam-robot` | Dashboard also at `http://esp32cam-robot.local/` |
| `WIFI_FALLBACK_AP`, `WIFI_AP_SSID`, `WIFI_AP_PASSWORD` | on, `ESP32CAM-Robot`, `robot1234` | Own hotspot when Wi-Fi is missing/unreachable. **Change the password.** |
| `TELEGRAM_ENABLED`, `TELEGRAM_BOT_TOKEN`, `TELEGRAM_CHAT_ID` | off | Photo alerts ([`software/telegram/TELEGRAM_SETUP.md`](software/telegram/TELEGRAM_SETUP.md)) |
| `CAMERA_VFLIP`, `CAMERA_HMIRROR` | `1`, `0` | Fix an upside-down or mirrored picture |
| `OBSTACLE_STOP_CM` | `20.0f` | Forward motion is blocked at/below this distance (5–200 cm) |
| `PIR_CAPTURE_COOLDOWN_MS` | `8000` | Minimum time between motion captures |
| `BUZZER_PASSIVE_MODE` | `false` | `true` for a passive buzzer (needs a tone) |

---

## Using the Robot

- **Dashboard:** `http://<robot-ip>/` — live video, distance, PIR state, drive buttons, speed slider, photo capture, flash LED, gallery of the last 6 captures. On a PC use **W/A/S/D** or the arrow keys (`Space` = stop).
- **Driving is "hold to move":** the robot stops when you release the button/key, when the page loses focus, and by itself after `1200 ms` without commands (watchdog).
- **Obstacle brake:** two consecutive readings at/below the threshold block *forward* motion and sound the buzzer; backing up and turning stay possible.
- **Status LED (red, on the ESP32-CAM):** slow blink = Wi-Fi OK, fast blink = Wi-Fi down.
- **One video viewer at a time** on port `81` is the practical limit of this simple server; a second browser tab waits until the first closes.

---

## Safety Rules (Please Read)

1. **Power first.** Never connect `12V` to the ESP32-CAM, ESP32 Dev Board, Nano, PIR, HC-SR04 or buzzer. Set the buck converter to **5.00 V with a multimeter before** wiring it to anything. Details: [`docs/SAFETY.md`](docs/SAFETY.md), [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md).
2. **USB *or* robot power, never both** on the ESP32 Dev Board / Nano / ESP32-CAM-MB. Flash with the 12 V supply and buck rail disconnected.
3. **First drive test with the wheels off the ground.** Check that "Forward" really moves both motors forward; swap a motor's two wires if not.
4. **Fuse the adapter line** and keep the `5V-EN` jumper off the L298N (otherwise its 5 V regulator back-feeds your rail).
5. **Do not put the dashboard on the public internet** (no port-forwarding, no cloud tunnels). It has **no login**: anyone who reaches it can watch the camera and drive the robot.
6. **Never commit secrets.** `config/config.h` stays local.
7. **Respect privacy and law.** Only record where permitted.
8. **Keep the UART speed matching on both boards** (`38400 bps`, V1 `GPIO 13/14 ↔ GPIO 17/16`). See [`hardware/GPIO_MAPPING.md`](hardware/GPIO_MAPPING.md).
9. **Edit `software/web_dashboard/index.html`, not `web_dashboard.h`.** The header is generated (`python3 scripts/sync_dashboard.py`; the build scripts do it for you).
10. **Test before you trust.** The ultrasonic brake has physical limits (soft/angled/thin objects, drops, missed echoes).

---

## Key Features

| Feature | Implementation | Status |
| :--- | :--- | :--- |
| Live camera streaming in browser | OV3660 JPEG MJPEG stream on HTTP port `81` (`/stream`) | **Verified (Hardware Tested)** |
| Wireless forward/back/left/right/stop | Mobile-friendly web dashboard + REST `/api/move` + UART | **Verified (Hardware Tested)** |
| PIR human motion detection | `GPIO 33` (V1) / `D12` (V2) -> `$TEL` -> ESP32 rising-edge trigger | **Verified (Hardware Tested)** |
| Ultrasonic distance measurement | HC-SR04 with 25 ms echo timeout (`20–4000 mm`) | **Verified (Hardware Tested)** |
| Obstacle emergency motor stop | Real-time 2-sample hysteresis (`<= 20 cm`) blocks `FORWARD` | **Verified (Hardware Tested)** |
| Motion-triggered image capture | `CameraManager` acquires OV3660 frame on PIR rising edge | **Verified (Hardware Tested)** |
| Web image display & gallery | 6-slot PSRAM ring buffer (`/api/photo?id=...`) | **Verified (Hardware Tested)** |
| Distance associated with captures | Each captured photo stores & displays ultrasonic `distMm` | **Verified (Hardware Tested)** |
| Buzzer alert functionality | Non-blocking active/passive 5V buzzer driver (`GPIO 32` V1 / `A0` V2) | **Verified (Hardware Tested)** |
| Telegram image notifications | Async Core-0 `WiFiClientSecure` multipart `/sendPhoto` | **Verified (Hardware Tested)** |
| Mobile-friendly web dashboard | Responsive zero-CDN HTML5/CSS3/JS served from `PROGMEM` | **Verified (Hardware Tested)** |
| CLI & setup tooling | `robot.py`/`robot.bat`/`robot.sh`, config wizard, `open`/`find`, Telegram test, doctor, fallback hotspot, mDNS | **Included** |

---

## Architecture & Working Principle (V1)

```mermaid
flowchart TB
    Browser["Mobile / Desktop Browser"] <-->|"Port 80 (UI/API) & Port 81 (MJPEG)"| ESP["AI-Thinker ESP32-CAM<br/>OV3660 + PSRAM + Wi-Fi + Telegram"]
    ESP <-->|"Direct 3.3V UART2 (38400 bps)<br/>TX: GPIO14 -> GPIO16 (RX2)<br/>RX: GPIO17 (TX2) -> GPIO13"| DEV["ESP32 Dev Board (V1 Primary)<br/>Real-Time Safety & Sensors"]
    DEV --> Motors["L298N + 2x BO Motors"]
    DEV <--> Sensors["HC-SR04 (1k/2k Echo Div) + PIR + 5V Buzzer"]
    ESP -->|"HTTPS :443"| TG["Telegram Bot API"]
```

1. **ESP32 Dev Board (V1)** (or optional **V2 Arduino Nano**) polls the HC-SR04 every `60 ms` and reads the PIR (`GPIO 33` in V1). If two consecutive ultrasonic readings fall at or below `OBSTACLE_STOP_CM` (`20 cm`), it cuts forward motor drive, starts the pulsed buzzer alarm, and reports `obs=1` over UART2.
2. **Motor safety:** direction changes enforce a `100 ms` coast dead-time, PWM ramps smoothly (`ENA`/`ENB`), and motors stop if the ESP32-CAM heartbeat times out (`1200 ms`).
3. **ESP32-CAM** streams live OV3660 MJPEG on port `81`, serves the dashboard and JSON API on port `80`, captures a JPEG paired with the latest distance on PIR rising-edge events (`8000 ms` cooldown), and queues Telegram photo alerts asynchronously on Core 0.

More: [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md), [`docs/V2_ARDUINO_NANO.md`](docs/V2_ARDUINO_NANO.md), [`PROJECT_MASTER.md`](PROJECT_MASTER.md).

---

## Project Layout & Docs

```text
├── robot.py / robot.bat / robot.sh   # Single launcher: setup, config, build, flash, open UI
├── platformio.ini                    # Multi-target PlatformIO build (V1: esp32cam+esp32dev; V2: nanoatmega328)
├── config/                           # config.example.h -> local config.h (git-ignored)
├── firmware/                         # esp32cam/, esp32dev/ (V1), nano/ (optional V2), shared/
├── software/                         # Web dashboard (index.html) & Telegram setup guide
├── hardware/                         # V1 BOM, GPIO mapping, wiring & power diagrams
├── scripts/                          # Python helpers (config, find, dashboard sync, telegram)
├── docs/                             # Build guide, safety, V2 Nano guide, architecture, roadmap, troubleshooting
├── .github/                          # CI workflow, issue templates, PR checklist
└── tests/                            # Automated Python & native C++ tests
```

| I want to... | Read |
| :--- | :--- |
| Wire V1 safely (`ESP32-CAM` + `ESP32 Dev Board`) | [`hardware/wiring_diagram/WIRING_DIAGRAM.md`](hardware/wiring_diagram/WIRING_DIAGRAM.md), [`hardware/GPIO_MAPPING.md`](hardware/GPIO_MAPPING.md), [`docs/SAFETY.md`](docs/SAFETY.md), [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md) |
| Build optional V2 (`Arduino Nano`) | [`docs/V2_ARDUINO_NANO.md`](docs/V2_ARDUINO_NANO.md) |
| Buy parts (V1 BOM) | [`hardware/BOM.md`](hardware/BOM.md) |
| Build & flash | [`docs/BUILD_GUIDE.md`](docs/BUILD_GUIDE.md) |
| Fix a problem | [`docs/TROUBLESHOOTING.md`](docs/TROUBLESHOOTING.md) |
| Set up Telegram | [`software/telegram/TELEGRAM_SETUP.md`](software/telegram/TELEGRAM_SETUP.md) |
| Use the HTTP API | [`software/web_dashboard/README.md`](software/web_dashboard/README.md) |
| Understand the design | [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md), [`docs/GPIO_FEASIBILITY.md`](docs/GPIO_FEASIBILITY.md), [`docs/HARDWARE_AUDIT.md`](docs/HARDWARE_AUDIT.md) |
| See what's next | [`docs/ROADMAP.md`](docs/ROADMAP.md), [`CHANGELOG.md`](CHANGELOG.md) |
| Contribute | [`CONTRIBUTING.md`](CONTRIBUTING.md), [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md), [`AGENTS.md`](AGENTS.md) |

---

## Testing

```bash
python3 robot.py test            # Windows: robot test
# same as: python -B -m unittest discover -s tests -p "test_*.py" -v
```

Covers protocol framing, obstacle/motor/PIR logic (compiled natively from the real firmware headers for both V1 `esp32dev` and V2 `nano`), buzzer and motor-output drivers, Telegram CA certificates, DOM/HTTP/token security checks, config wizard, generated dashboard sync, docs links, and `platformio.ini` syntax. Details: [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md), [`tests/test_plan.md`](tests/test_plan.md). GitHub Actions CI runs both the test suite and `pio run` across all firmware targets.

---

## Known Limitations & Future Improvements

- **Known limitations**
  - MicroSD slot on ESP32-CAM is unused because `GPIO 13` & `GPIO 14` carry `Serial2`.
  - No login on the dashboard (use on a trusted LAN or VPN). One MJPEG viewer at a time.
  - A missed ultrasonic echo (soft/angled object, `> ~4 m`) reads as "no obstacle".
  - Tethered `12V 3A` adapter limits travel range.
  - The Arduino IDE is not supported (multi-folder PlatformIO project); use the helper scripts or PlatformIO.
- **Planned improvements:** See [`docs/ROADMAP.md`](docs/ROADMAP.md) — highlights include a 3S LiPo + BMS battery pack, captive-portal Wi-Fi & NVS settings, optional dashboard auth, and a `TB6612FNG` MOSFET motor driver variant.

---

## Community, Roadmap & Support

<div align="center">

If this project helped you build, learn, or debug an ESP32-CAM robot, **please consider giving it a [star](https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/stargazers)** — it helps other makers find it!

</div>

- **Report a bug or build issue:** [Open a Bug Report](https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/issues/new?template=bug_report.md) (include `python3 robot.py doctor` output with secrets removed).
- **Suggest a feature:** [Open a Feature Request](https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/issues/new?template=feature_request.md).
- **Share your build:** [Submit a Hardware Build Report](https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/issues/new?template=hardware_build.md).
- **Contribute code, docs, or CAD:** Fork the repo, check [`docs/ROADMAP.md`](docs/ROADMAP.md), and follow [`CONTRIBUTING.md`](CONTRIBUTING.md) and [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md).
- **Security:** Please read [`SECURITY.md`](SECURITY.md) before reporting vulnerabilities privately.

Released under the [MIT License](LICENSE).
