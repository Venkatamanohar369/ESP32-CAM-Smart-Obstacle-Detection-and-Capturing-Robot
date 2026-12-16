# ESP32-CAM Autonomous Surveillance Robot

> **Demo Video:** [Esp32 cam based obstacle detection and capturing robot](https://www.youtube.com/watch?v=9W-vfZcfwpw)

[![Esp32 cam based obstacle detection and capturing robot](docs/images/esp32-cam-robot-project.jpg)](https://www.youtube.com/watch?v=9W-vfZcfwpw)

A modular, dual-controller (**AI-Thinker ESP32-CAM + Arduino Nano**) autonomous surveillance and obstacle-avoiding robot featuring live browser MJPEG streaming, wireless motor control, PIR motion-triggered image capture, ultrasonic distance measurement, emergency obstacle braking, buzzer alerts, and Telegram Bot API photo notifications.

> **Problem:** Deliver live video streaming, motion-triggered alerts, real-time obstacle braking, and wireless drive control on a low-cost ESP32-CAM despite its severe GPIO and real-time timing constraints.

> **Built:** A dual-controller surveillance robot where an ESP32-CAM handles Wi-Fi MJPEG streaming, the web dashboard, and Telegram alerts, while an Arduino Nano co-processor manages real-time HC-SR04 obstacle safety, PIR sensing, buzzer alerts, and L298N motor control over level-shifted UART.

> **Outcome:** Live stream, motion-triggered image capture, ultrasonic distance measurement, emergency braking, and wireless control across two synchronized firmware targets.

> The hardware was bench-tested by the project owner on `2026-11-27` (see [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md); exact meter readings were not logged).

---

## Contents

1. [Quick start (CLI or GitHub ZIP)](#quick-start-cli-or-github-zip)
2. [What you need](#what-you-need)
3. [Helper commands](#helper-commands)
4. [Settings (`config/config.h`)](#settings-configconfigh)
5. [Using the robot](#using-the-robot)
6. [Hobbyist rules (please read)](#hobbyist-rules-please-read)
7. [Key features](#key-features)
8. [Architecture & working principle](#architecture--working-principle)
9. [Project layout & docs](#project-layout--docs)
10. [Testing](#testing)
11. [Known limitations & ideas](#known-limitations--future-improvements)
12. [Contributing & license](#contributing--license)

---

## Quick start (CLI or GitHub ZIP)

You do **not** need the Arduino IDE. One root launcher (`robot.py` / `robot.bat` / `robot.sh`) sets up PlatformIO, configures your Wi-Fi, builds, flashes, and opens the robot's web interface.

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

### Steps 1–6 — Build, flash & open the web interface

| OS | Run commands as (or omit the command for the interactive menu) |
| :--- | :--- |
| Windows (CMD / PowerShell) | `robot <command>` (or double-click `robot.bat`) |
| Linux / macOS / WSL / Git-Bash | `python3 robot.py <command>` (or `bash robot.sh <command>`) |

```bash
# 1. Wire the robot first - follow hardware/wiring_diagram/WIRING_DIAGRAM.md and docs/SAFETY.md
# 2. Install the tooling once (needs internet, Python 3.8+ required)
python3 robot.py setup            # Windows: robot setup

# 3. Answer a few questions: Wi-Fi, Telegram (optional), buzzer type, camera flip
python3 robot.py config           # Windows: robot config

# 4. Compile both firmwares (first run downloads ~1 GB of toolchains)
python3 robot.py build            # Windows: robot build

# 5. Flash the two boards one at a time (walks you through power safety steps)
python3 robot.py flash-cam        # ESP32-CAM  (add port e.g. COM5 or /dev/ttyUSB0 if needed)
python3 robot.py flash-nano       # Arduino Nano (add --new-bootloader if upload fails)

# 6. Power the robot and open the live web dashboard in your browser
python3 robot.py open             # Windows: robot open
```

Not sure what is wrong? Run **`python3 robot.py doctor`** (Windows: **`robot doctor`**) - it checks Python, PlatformIO, your config and USB ports and tells you what to fix. Problems after that: [`docs/TROUBLESHOOTING.md`](docs/TROUBLESHOOTING.md).

> **No Wi-Fi yet?** Skip the Wi-Fi question. The robot opens its own hotspot **`ESP32CAM-Robot`** (password `robot1234` unless you changed it) - join it and open `http://192.168.4.1/`.

---

## What you need

Full list with alternatives: [`hardware/BOM.md`](hardware/BOM.md).

- **Primary controller:** AI-Thinker ESP32-CAM + **OV3660** camera (24-pin FPC) + `ESP32-CAM-MB` USB programmer
- **Real-time co-processor:** Arduino Nano (`ATmega328P`, `5V / 16 MHz`)
- **Sensors & alerting:** PIR motion sensor, HC-SR04 ultrasonic sensor, small 5V buzzer (active **or** passive - set in config)
- **Actuation:** L298N dual H-bridge (`5V-EN` jumper **REMOVED**), 2x single-shaft BO motors (`6-12V`)
- **Power:** `12V, 3A` adapter, DC-DC buck converter (`>= 2.0 A`, set to `5.00V +/- 0.10V` **before** connecting anything), capacitors, resistors, `3.0 A` fuse (**provisional**)
- **Level shifting:** `74AHCT125`/`74HCT125` buffer (ESP32 -> Nano) and a `1 kOhm + 2 kOhm` divider (Nano -> ESP32)
- **Your computer:** Windows / macOS / Linux with Python 3.8+, a **data** USB cable (many cables are charge-only), the CH340 driver for the programmer/Nano clone if the OS does not include it

---

## Helper commands

`robot.py`, `robot.bat`, and `robot.sh` accept the same commands (run with no command for an interactive menu). Add `--yes` (or `-y`) to skip safety questions.

| Command | What it does |
| :--- | :--- |
| `setup` | Installs PlatformIO into a private virtualenv (`.pio-venv`) |
| `config` | Creates `config/config.h` interactively (validated, safely escaped, git-ignored) |
| `build [cam\|nano\|all]` | Compiles the firmware |
| `flash-cam [PORT]` | Uploads the ESP32-CAM firmware |
| `flash-nano [PORT] [--new-bootloader]` | Uploads the Arduino Nano firmware |
| `open [--host IP]` | Finds the robot on Wi-Fi/hotspot and opens the web interface in your browser |
| `find [--host IP]` | Finds the robot on your network and prints its URL & status |
| `monitor [PORT]` | Serial monitor at 115200 baud: shows boot log and the dashboard URL |
| `telegram-chat` | Lists the chat IDs that talked to your bot |
| `telegram-test` | Sends a test message with your token + chat ID, from your PC |
| `test` | Runs all automated tests (Python + native C++) |
| `doctor` | Diagnoses your setup |
| `clean` | Deletes build output |

Prefer plain PlatformIO? `pio run`, `pio run -e esp32cam -t upload`, `pio run -e nanoatmega328 -t upload` work as usual ([`docs/BUILD_GUIDE.md`](docs/BUILD_GUIDE.md)).

---

## Settings (`config/config.h`)

Created by `python3 robot.py config` (Windows: `robot config`); **never commit it** (it is in `.gitignore`). Every option is documented in [`config/config.example.h`](config/config.example.h).

| Setting | Default | Meaning |
| :--- | :--- | :--- |
| `WIFI_SSID` / `WIFI_PASSWORD` | placeholders | **2.4 GHz** network (ESP32 has no 5 GHz) |
| `ROBOT_HOSTNAME` | `esp32cam-robot` | Dashboard also at `http://esp32cam-robot.local/` |
| `WIFI_FALLBACK_AP`, `WIFI_AP_SSID`, `WIFI_AP_PASSWORD` | on, `ESP32CAM-Robot`, `robot1234` | Own hotspot when Wi-Fi is missing/unreachable. **Change the password.** |
| `TELEGRAM_ENABLED`, `TELEGRAM_BOT_TOKEN`, `TELEGRAM_CHAT_ID` | off | Photo alerts ([`software/telegram/TELEGRAM_SETUP.md`](software/telegram/TELEGRAM_SETUP.md)) |
| `CAMERA_VFLIP`, `CAMERA_HMIRROR` | `1`, `0` | Fix an upside-down or mirrored picture |
| `OBSTACLE_STOP_CM` | `20.0f` | Forward motion is blocked at/below this distance (5-200 cm) |
| `PIR_CAPTURE_COOLDOWN_MS` | `8000` | Minimum time between motion captures |
| `BUZZER_PASSIVE_MODE` | `false` | `true` for a passive buzzer (needs a tone) |

---

## Using the robot

- **Dashboard:** `http://<robot-ip>/` - live video, distance, PIR state, drive buttons, speed slider, photo capture, flash LED, gallery of the last 6 captures. On a PC use **W/A/S/D** or the arrow keys (Space = stop).
- **Driving is "hold to move":** the robot stops when you release the button/key, when the page loses focus, and by itself after `1200 ms` without commands (watchdog).
- **Obstacle brake:** two consecutive readings at/below the threshold block *forward* motion and sound the buzzer; backing up and turning stay possible.
- **Status LED (red, on the ESP32-CAM):** slow blink = Wi-Fi OK, fast blink = Wi-Fi down.
- **One video viewer at a time** on port 81 is the practical limit of this simple server; a second browser tab waits until the first closes.

---

## Hobbyist rules (please read)

1. **Power first.** Never connect `12V` to the ESP32-CAM, Nano, `74AHCT125`, PIR, HC-SR04 or buzzer. Set the buck converter to **5.00 V with a multimeter before** wiring it to anything. Details: [`docs/SAFETY.md`](docs/SAFETY.md), [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md).
2. **USB *or* robot power, never both** on the Nano / ESP32-CAM-MB. Flash with the 12 V supply and buck rail disconnected.
3. **First drive test with the wheels off the ground.** Check that "Forward" really moves both motors forward; swap a motor's two wires if not.
4. **Fuse the battery/adapter line** and keep the `5V-EN` jumper off the L298N (otherwise its 5 V regulator back-feeds your rail).
5. **Do not put the dashboard on the public internet** (no port-forwarding, no cloud tunnels). It has **no login**: anyone who reaches it can watch the camera and drive the robot. Use it on a trusted home network or behind a VPN.
6. **Never commit secrets.** `config/config.h` stays local. If a Wi-Fi password or Telegram token ever lands in Git, treat it as leaked: change the password / revoke the token in `@BotFather` (`/revoke`).
7. **Respect privacy and law.** Don't point a camera or PIR alert at people who haven't agreed to it; check your local rules on recording.
8. **Don't change the UART speed or pins on one side only.** The ESP32 and Nano must agree (`38400 bps`, GPIO13/14 <-> D8/D9). See [`hardware/GPIO_MAPPING.md`](hardware/GPIO_MAPPING.md).
9. **Edit `software/web_dashboard/index.html`, not `web_dashboard.h`.** The header is generated (`python3 scripts/sync_dashboard.py`; the build scripts do it for you).
10. **Test before you trust.** The ultrasonic brake has limits (soft/angled surfaces, thin objects, anything above/below the sensor beam are *not* detected and a missed echo does not stop the robot). Never rely on it to protect people, pets or property.
11. **Report what you actually measured.** If you open an issue or PR, include `python3 robot.py doctor` output and the serial log (remove passwords/tokens first).

---

## Key features

| Feature | Implementation | Status |
| :--- | :--- | :--- |
| Live camera streaming in browser | OV3660 JPEG MJPEG stream on HTTP port `81` (`/stream`) | **Verified (User Bench-Tested)** |
| Wireless forward/back/left/right/stop | Mobile-friendly web dashboard + REST `/api/move` + UART | **Verified (User Bench-Tested)** |
| PIR human motion detection | Arduino Nano `D12` input -> `$TEL` -> ESP32 rising-edge trigger | **Verified (User Bench-Tested)** |
| Ultrasonic distance measurement | HC-SR04 (`D10`/`D11`) with 25 ms echo timeout (`20-4000 mm`) | **Verified (User Bench-Tested)** |
| Obstacle emergency motor stop | Real-time Nano 2-sample hysteresis (`<= 20 cm`) blocks `FORWARD` | **Verified (User Bench-Tested)** |
| Motion-triggered image capture | `CameraManager` acquires OV3660 frame on PIR rising edge | **Verified (User Bench-Tested)** |
| Web image display & gallery | 6-slot PSRAM ring buffer (`/api/photo?id=...`) | **Verified (User Bench-Tested)** |
| Distance associated with captures | Each captured photo stores & displays ultrasonic `distMm` | **Verified (User Bench-Tested)** |
| Buzzer alert functionality | Non-blocking active/passive 5V buzzer driver (`Nano A0`) | **Verified (User Bench-Tested)** |
| Telegram image notifications | Async Core-0 `WiFiClientSecure` `POST /sendPhoto` | **Verified (User Bench-Tested)** - see note below |
| Mobile-friendly web dashboard | Responsive zero-CDN HTML5/CSS3/JS served from `PROGMEM` | **Verified (User Bench-Tested)** |
| Setup helpers (since v1.1.0) | `robot.py`/`robot.bat`/`robot.sh`, config wizard, `open`/`find`, Telegram test, doctor, fallback hotspot, mDNS name | **New - software-tested only** |

> **v1.1.0 changes are not yet bench-tested on hardware.** They are covered by automated tests (see [Testing](#testing)) but the firmware could not be compiled or flashed in the environment where they were written. Please run `python3 robot.py build` (Windows: `robot build`) and test on your robot, then report back. See [`CHANGELOG.md`](CHANGELOG.md).

*(No AI object detection or face recognition is implemented; motion detection uses the hardware PIR sensor.)*

---

## Architecture & working principle

```mermaid
flowchart TB
    Browser["Mobile / Desktop Browser"] <-->|"Port 80 (UI/API) & Port 81 (MJPEG)"| ESP["AI-Thinker ESP32-CAM<br/>OV3660 + PSRAM + Wi-Fi + Telegram"]
    ESP <-->|"38400 bps Checksummed UART<br/>TX: GPIO14 -> 74AHCT125 -> D8<br/>RX: D9 -> 1k/2k Div -> GPIO13"| Nano["Arduino Nano (ATmega328P)<br/>Real-Time Safety & Sensors"]
    Nano --> Motors["L298N + 2x BO Motors"]
    Nano <--> Sensors["HC-SR04 + PIR + 5V Buzzer"]
    ESP -->|"HTTPS :443"| TG["Telegram Bot API"]
```

1. **Arduino Nano** polls the HC-SR04 every `60 ms` and reads the PIR (`D12`). If two consecutive ultrasonic readings fall at or below `OBSTACLE_STOP_CM` (`20 cm`), it cuts forward motor drive, starts the pulsed buzzer alarm and reports `obs=1` over UART.
2. **Motor safety:** direction changes enforce a `100 ms` coast dead-time, PWM ramps smoothly (`ENA`/`ENB`), and motors stop if the ESP32-CAM heartbeat times out (`1200 ms`).
3. **ESP32-CAM** streams live OV3660 MJPEG on port `81`, serves the dashboard and JSON API on port `80`, captures a JPEG paired with the latest distance on PIR rising-edge events (`8000 ms` cooldown) and queues Telegram photo alerts asynchronously on Core 0.

More: [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md), [`PROJECT_MASTER.md`](PROJECT_MASTER.md).

---

## Project layout & docs

```text
├── robot.py / robot.bat / robot.sh   # Single launcher: setup, config, build, flash, open UI
├── platformio.ini                    # Dual-target PlatformIO build (esp32cam + nanoatmega328)
├── config/                           # config.example.h -> local config.h (git-ignored)
├── firmware/                         # esp32cam/, nano/, and shared/ UART & safety logic
├── software/                         # Web dashboard (index.html) & Telegram setup guide
├── hardware/                         # BOM, GPIO mapping, wiring & power diagrams
├── scripts/                          # Python helpers (config, find, dashboard sync, telegram)
├── docs/                             # Build guide, safety, architecture, troubleshooting
└── tests/                            # Automated Python & native C++ tests
```

| I want to... | Read |
| :--- | :--- |
| Wire it up safely | [`hardware/wiring_diagram/WIRING_DIAGRAM.md`](hardware/wiring_diagram/WIRING_DIAGRAM.md), [`hardware/GPIO_MAPPING.md`](hardware/GPIO_MAPPING.md), [`docs/SAFETY.md`](docs/SAFETY.md), [`docs/POWER_DESIGN.md`](docs/POWER_DESIGN.md) |
| Buy parts | [`hardware/BOM.md`](hardware/BOM.md), [`docs/KNOWN_UNKNOWNS.md`](docs/KNOWN_UNKNOWNS.md) |
| Build & flash | [`docs/BUILD_GUIDE.md`](docs/BUILD_GUIDE.md) |
| Fix a problem | [`docs/TROUBLESHOOTING.md`](docs/TROUBLESHOOTING.md) |
| Set up Telegram | [`software/telegram/TELEGRAM_SETUP.md`](software/telegram/TELEGRAM_SETUP.md) |
| Use the HTTP API | [`software/web_dashboard/README.md`](software/web_dashboard/README.md) |
| Understand the design | [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md), [`docs/GPIO_FEASIBILITY.md`](docs/GPIO_FEASIBILITY.md), [`docs/HARDWARE_AUDIT.md`](docs/HARDWARE_AUDIT.md) |
| Contribute | [`CONTRIBUTING.md`](CONTRIBUTING.md), [`AGENTS.md`](AGENTS.md) |

---

## Testing

```bash
python3 robot.py test            # Windows: robot test
# same as: python -B -m unittest discover -s tests -p "test_*.py" -v
```

Covers protocol framing, obstacle/motor/PIR logic (compiled natively from the real firmware headers), buzzer and motor-output drivers, Telegram CA certificates, config wizard, generated dashboard sync, docs links and static security checks. Details and honest limits: [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md), [`tests/test_plan.md`](tests/test_plan.md). CI runs the tests and a full `pio run` on every push.

---

## Known Limitations & Future Improvements

- **Known limitations**
  - MicroSD slot is unusable because `GPIO 13` & `GPIO 14` carry `Serial2`.
  - No login on the dashboard (see rule 5). One MJPEG viewer at a time.
  - A missed ultrasonic echo (soft/angled object, > ~4 m) reads as "no obstacle".
  - Dual-motor stall current, buck-converter rating and buzzer type depend on *your* parts ([`docs/KNOWN_UNKNOWNS.md`](docs/KNOWN_UNKNOWNS.md)).
  - Tethered `12V 3A` adapter limits travel range.
  - The Arduino IDE is not supported (multi-folder PlatformIO project); use the helper scripts or PlatformIO.
- **Future improvements**
  - 3S LiPo + BMS battery pack for untethered operation.
  - Web-configurable thresholds & Wi-Fi captive portal (`Preferences` NVS storage).
  - Optional dashboard password / token.
  - MOSFET motor driver (`TB6612FNG`) to eliminate L298N voltage drop.

---

## Contributing & license

Pull requests from hobbyists are welcome - start with [`CONTRIBUTING.md`](CONTRIBUTING.md).
MIT License - see [`LICENSE`](LICENSE).
