# Build & Flashing Guide

The short version is in the [README quick start](../README.md#quick-start-v1--cli-or-github-zip). This page explains each step for **V1 (`ESP32-CAM` + `ESP32 Dev Board`)** and optional **V2 (`ESP32-CAM` + `Arduino Nano`)** across **Git CLI**, **GitHub ZIP download**, and plain **PlatformIO**.

## 0. Get the code (CLI or GitHub ZIP)

- **Method 1 — Git CLI:**
  ```bash
  git clone https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot.git
  cd ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot
  ```
- **Method 2 — GitHub ZIP Download (no Git needed):**
  1. Click **`<> Code`** -> **`Download ZIP`** on GitHub and extract the archive.
  2. Open a terminal inside the extracted folder (or on Windows, double-click `robot.bat` for the interactive menu).
  3. On Linux/macOS, run commands with `bash robot.sh <cmd>` or `python3 robot.py <cmd>`.

## 1. Prerequisites

| Need | Notes |
| :--- | :--- |
| **Python 3.8+** | Windows: install from python.org and tick *Add python.exe to PATH*. Debian/Ubuntu: `sudo apt install python3 python3-venv`. |
| **Internet** (first build only) | PlatformIO downloads the ESP32 toolchain (and AVR toolchain if building optional V2), cached in `~/.platformio`. |
| **USB cables (data, not charge-only)** | `ESP32-CAM-MB` (micro-USB) and `ESP32 Dev Board` (micro-USB / USB-C). |
| **USB drivers** | `ESP32-CAM-MB` uses **CH340**; ESP32 Dev Boards use **CP2102** or **CH340**. Windows/macOS may need the driver; Linux has them built in. |
| **Linux only** | Add yourself to the serial group once: `sudo usermod -aG dialout $USER`, then log out and in. |

Supported way to build: **PlatformIO** (used by `robot.py`). The Arduino IDE is *not* supported because the project has multiple include folders and firmware targets.

## 2. Install tooling and create your settings

```bash
python3 robot.py setup     # Windows: robot setup
python3 robot.py config    # Windows: robot config
```

`config` writes `config/config.h` (git-ignored). Without a `config.h` the firmware still builds (printing a compiler warning), uses placeholders, and opens its own hotspot.

## 3. Compile

```bash
python3 robot.py build            # V1 default: esp32cam + esp32dev (Windows: robot build)
python3 robot.py build cam        # ESP32-CAM only
python3 robot.py build dev        # ESP32 Dev Board only (V1)
python3 robot.py build v2         # Optional V2: esp32cam + nanoatmega328
python3 robot.py build all        # All 3 targets (esp32cam + esp32dev + nanoatmega328)
```

Equivalent PlatformIO commands: `pio run` (V1), `pio run -e esp32cam`, `pio run -e esp32dev`, `pio run -e nanoatmega328` (optional V2).  
The dashboard header (`web_dashboard.h`) is generated from `software/web_dashboard/index.html`; the helper syncs it automatically (`python3 scripts/sync_dashboard.py`).

## 4. Flash (V1 Primary)

> **SAFETY:** Disconnect the robot's `12V` supply and unplug the `5V` buck-converter wire from the board you are flashing before connecting USB. Never power either board from USB *and* the 5V rail at the same time.

### ESP32-CAM (via `ESP32-CAM-MB`)
1. Dock the ESP32-CAM on the `ESP32-CAM-MB` board and plug in USB.
2. `python3 robot.py flash-cam` (Windows: `robot flash-cam`; add the port if there are several: `/dev/ttyUSB0`, `COM5`...).
3. If it stops at `Connecting......`: hold `IO0` (BOOT), tap `RST`, release `IO0`.
4. `python3 robot.py open` to find the robot and open the dashboard (or `python3 robot.py monitor` and press `RST` to print the address).

> **GPIO 13/14 and flashing:** the UART2 link uses `GPIO 13/14`, *not* the USB UART (`GPIO 1/3`), so flashing is unaffected.

### ESP32 Dev Board (V1 Controller)
1. Make sure the buck-converter `5V` wire is **off** the ESP32 Dev Board `5V`/`VIN` pin.
2. `python3 robot.py flash-dev` (Windows: `robot flash-dev`).
3. If it stops at `Connecting......`: hold `BOOT`, tap `EN/RST`, release `BOOT`.
4. Unplug USB, then reconnect the robot's `5V` rail.

### Optional V2: Arduino Nano
If you are building the optional V2 variant instead of the ESP32 Dev Board, run `python3 robot.py flash-nano` (`--new-bootloader` if needed) — see [`docs/V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md).

## 5. First power-up checklist

1. Complete the pre-power checklist in [`POWER_DESIGN.md`](POWER_DESIGN.md) and [`SAFETY.md`](SAFETY.md).
2. Put the robot on a stand (wheels in the air).
3. Power on. Dashboard: `Camera: OV3660 OK`, `Controller: ONLINE`. If *Controller: OFFLINE*, see [`TROUBLESHOOTING.md`](TROUBLESHOOTING.md).
4. Press *Forward*: both wheels must turn forward. Swap the two wires of any motor that spins backwards.
5. Hold your hand 10 cm in front of the ultrasonic sensor: the *Obstacle* banner and buzzer must trigger and *Forward* must stop.
6. Wave in front of the PIR: a photo appears in the gallery (and in Telegram if enabled).

## 6. Updating later

```bash
git pull
python3 robot.py build && python3 robot.py flash-cam && python3 robot.py flash-dev
```
Flash **both** boards after an update: the UART protocol is shared between them. `config/config.h` is never overwritten by `git pull`.
