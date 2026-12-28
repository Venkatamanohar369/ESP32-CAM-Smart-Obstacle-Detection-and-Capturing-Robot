<div align="center">

# ESP32-CAM Autonomous Surveillance Robot

**Open-source dual-controller Wi-Fi surveillance robot (`ESP32-CAM` + `ESP32 Dev Board`) with live MJPEG streaming, PIR motion-triggered capture, HC-SR04 emergency obstacle braking, mobile web dashboard, and Telegram photo alerts.**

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
  <a href="#quick-start-v1"><strong>Quick Start (V1)</strong></a> ·
  <a href="hardware/wiring_diagram/WIRING_DIAGRAM.md"><strong>Wiring Diagram</strong></a> ·
  <a href="V2/README.md"><strong>V2 (Arduino Nano)</strong></a> ·
  <a href="docs/SAFETY.md"><strong>Safety</strong></a>
</p>

<a href="https://www.youtube.com/watch?v=9W-vfZcfwpw">
  <img src="docs/images/esp32-cam-robot-project.jpg" alt="ESP32-CAM Autonomous Surveillance Robot V1 with ESP32 Dev Board, PIR, HC-SR04 ultrasonic sensor, and live web dashboard" width="760" />
</a>

<sub><em>V1 Hardware Build &amp; Live Demo by <strong>Venkata Manohar Goplar</strong> — <a href="https://www.youtube.com/watch?v=9W-vfZcfwpw">Watch on YouTube</a></em></sub>

</div>

---

Designed and built by **Venkata Manohar Goplar**.  
This repository documents **V1** (`AI-Thinker ESP32-CAM` + `ESP32 Dev Board` over direct `3.3V` UART) as the main build, with an optional **V2** (`Arduino Nano`) variant stored separately in [`V2/`](V2/README.md).

---

## At a Glance (V1)

| Aspect | Detail |
| :--- | :--- |
| **Controllers** | `AI-Thinker ESP32-CAM` (`OV3660` + PSRAM) + **`ESP32 Dev Board`** (`esp32dev`, `3.3V` direct UART2) |
| **Footprint (`pio run`)** | `esp32cam`: RAM `16.2%` (`52,940 B`), Flash `34.0%` (`1,070,185 B`) · `esp32dev`: RAM `6.6%` (`21,680 B`), Flash `21.3%` (`278,889 B`) |
| **UART Link** | `38400 bps` XOR-checksummed `$CMD` / `$TEL` (`GPIO 13/14 ↔ GPIO 17/16`) |
| **Video & Web UI** | Port `81` MJPEG (`/stream`) + Port `80` zero-CDN `PROGMEM` dashboard + `6`-slot PSRAM gallery |
| **Safety & Sensors** | `20 cm` 2-sample hysteresis brake · `100 ms` reversal dead-time · `1200 ms` watchdog · `PIR` (`8000 ms` cooldown) · active/passive buzzer |
| **Telegram & Network** | Async Core-0 verified TLS `/sendPhoto` · Fallback hotspot (`ESP32CAM-Robot`) · mDNS (`esp32cam-robot.local`) |
| **Verification** | `37/37` `unittest` checks PASS (3 consecutive runs) · `128` native C++ checks (`-pedantic -Werror`) · `4/4` PlatformIO envs build |

---

## Quick Start (V1)

No Arduino IDE needed — a single launcher (`robot.py` / `robot.bat` / `robot.sh`) handles setup, configuration, compilation, flashing, and opening the dashboard.

### 1. Get the code
- **Git CLI:**
  ```bash
  git clone https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot.git
  cd ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot
  ```
- **GitHub ZIP:** Click **`<> Code`** -> **`Download ZIP`**, extract, and run `robot.bat` (Windows) or `python3 robot.py` (Linux/macOS).

### 2. Setup, build, flash & run (V1)
```bash
# Wire V1 first following hardware/wiring_diagram/WIRING_DIAGRAM.md and docs/SAFETY.md
python3 robot.py setup            # Windows: robot setup (installs PlatformIO once)
python3 robot.py config           # Windows: robot config (Wi-Fi, Telegram, buzzer, camera)
python3 robot.py build            # Windows: robot build (compiles esp32cam + esp32dev)
python3 robot.py flash-cam        # Flash ESP32-CAM (USB only, robot power disconnected)
python3 robot.py flash-dev        # Flash ESP32 Dev Board (USB only, 5V rail unplugged)
python3 robot.py open             # Find robot on Wi-Fi/hotspot and open dashboard
```

> **No Wi-Fi yet?** Skip Wi-Fi during `config` — the robot starts its own hotspot **`ESP32CAM-Robot`** (password `robot1234`) at `http://192.168.4.1/`.

---

## Architecture & Key Features

```mermaid
flowchart TB
    Browser["Browser (Phone / PC)"] <-->|":80 UI/API & :81 MJPEG"| ESP["AI-Thinker ESP32-CAM<br/>OV3660 + PSRAM + Wi-Fi + Telegram"]
    ESP <-->|"Direct 3.3V UART2 (38400 bps)<br/>GPIO 13/14 <-> GPIO 17/16"| DEV["ESP32 Dev Board (V1)<br/>Real-Time Safety & Sensors"]
    DEV --> Motors["L298N + 2x BO Motors"]
    DEV <--> Sensors["HC-SR04 (1k/2k Echo Div) + PIR + 5V Buzzer"]
    ESP -->|"HTTPS :443"| TG["Telegram Bot API"]
```

- **Live MJPEG + Mobile UI:** Smooth `640×480` streaming on port `81`, responsive hold-to-move controls (`W/A/S/D`, arrows, `Space` stop) on port `80`, and automatic stop on release/blur/disconnect.
- **Obstacle Emergency Stop:** `HC-SR04` (`GPIO 22/23` via `1kΩ+2kΩ` divider) blocks forward drive at `≤ 20 cm` with `3 cm` hysteresis and sounds a pulsed buzzer alarm while allowing reverse/turns.
- **Motion Capture & Telegram:** `PIR` (`GPIO 33`) rising edges capture a JPEG tagged with live distance into a 6-slot PSRAM gallery and send Telegram photo alerts asynchronously on Core 0.

---

## What You Need (V1)

- **Controllers:** `AI-Thinker ESP32-CAM` (`OV3660` + `ESP32-CAM-MB`) + **`ESP32 Dev Board`** (`esp32dev`, direct `3.3V` UART)
- **Drive & Sensors:** `L298N` driver (`5V-EN`, `ENA`, `ENB` jumpers removed), `2× BO motors` (`6–12V`), `HC-SR04`, `PIR` (`HC-SR501`), `5V buzzer`
- **Power & Minimal Passives:** `12V 3A` adapter, `5.00V` buck converter (`≥ 2A`), `1kΩ+2kΩ` divider (`HC-SR04 ECHO`), `1kΩ` + NPN + `1N4148` (buzzer), decoupling caps, `3A` fuse + switch
- Full list & diagrams: [`hardware/BOM.md`](hardware/BOM.md), [`hardware/GPIO_MAPPING.md`](hardware/GPIO_MAPPING.md), [`hardware/wiring_diagram/WIRING_DIAGRAM.md`](hardware/wiring_diagram/WIRING_DIAGRAM.md), [`docs/SAFETY.md`](docs/SAFETY.md).

---

## V2 Variant (Optional)

**V2** is an optional hardware variant built by **Venkata Manohar Goplar** that replaces the V1 `ESP32 Dev Board` with a `5V` **`Arduino Nano`** (`ATmega328P`), adding a `74AHCT125` level shifter (`ESP32 → Nano`) and `1kΩ/2kΩ` UART divider (`Nano → ESP32`) while keeping the same ESP32-CAM firmware and protocol.

- Full V2 pinout, wiring diagram, BOM differences, and flash guide: **[`V2/README.md`](V2/README.md)**

---

## Commands & Settings

| Command (`python3 robot.py <cmd>`) | Purpose |
| :--- | :--- |
| `setup` / `config` | Install PlatformIO (`.pio-venv`) / generate git-ignored `config/config.h` |
| `build [v1\|cam\|dev\|nano\|v2\|all]` | Compile firmware (defaults to **V1**: `esp32cam` + `esp32dev`) |
| `flash-cam` / `flash-dev` / `flash-nano` | Flash ESP32-CAM, V1 ESP32 Dev Board, or optional V2 Nano |
| `open` / `find` / `monitor` | Discover robot URL, open browser dashboard, or read 115200 serial log |
| `telegram-chat` / `telegram-test` | Find Telegram chat ID and test credentials from your PC |
| `test` / `doctor` / `clean` | Run automated tests, check setup/ports, or clean `.pio` |

Key `config/config.h` options ([`config/config.example.h`](config/config.example.h)): `WIFI_SSID`, `WIFI_PASSWORD`, `ROBOT_HOSTNAME` (`esp32cam-robot`), `WIFI_FALLBACK_AP`, `TELEGRAM_ENABLED`, `CAMERA_VFLIP`/`HMIRROR`, `OBSTACLE_STOP_CM` (`20.0f`), `PIR_CAPTURE_COOLDOWN_MS` (`8000`), `BUZZER_PASSIVE_MODE` (`false`).

---

## Project Layout & Docs

```text
├── robot.py / robot.bat / robot.sh   # Unified CLI & interactive launcher
├── platformio.ini                    # PlatformIO envs (V1: esp32cam+esp32dev; V2: nanoatmega328)
├── V2/                               # Dedicated V2 (Arduino Nano) documentation & wiring
├── firmware/                         # esp32cam/, esp32dev/ (V1), nano/ (V2), shared/
├── software/                         # Web dashboard (index.html) & Telegram setup guide
├── hardware/                         # V1 BOM, GPIO mapping, wiring & power diagrams
├── config/ & scripts/                # config.example.h & Python helpers
├── docs/                             # Architecture, build guide, safety, troubleshooting, tests
└── tests/                            # Python unit/integration & native C++ test suites
```

- **Safety Rules:** Never connect `12V` to any logic board or 5V sensor; verify `5.00V` buck output before wiring; never connect USB and the `5V` buck rail simultaneously; keep the dashboard on a trusted LAN (no public port-forwarding); never commit `config/config.h`. See [`docs/SAFETY.md`](docs/SAFETY.md) and [`docs/TROUBLESHOOTING.md`](docs/TROUBLESHOOTING.md).
- **Run Tests:** `python3 robot.py test` (details: [`docs/TEST_REPORT.md`](docs/TEST_REPORT.md)).

---

**Author:** Venkata Manohar Goplar · **License:** [MIT License](LICENSE) (`Copyright (c) 2026 Venkata Manohar Goplar`)
