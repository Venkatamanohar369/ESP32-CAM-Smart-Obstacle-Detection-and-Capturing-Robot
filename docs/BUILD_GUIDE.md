# Build & Flashing Guide

The short version is in the [README quick start](../README.md#quick-start-cli-or-github-zip). This page explains each step across **Git CLI**, **GitHub ZIP download**, and the manual (**plain PlatformIO**) route.

## 0. Get the code (CLI or GitHub ZIP)

- **Method 1 — Git CLI:**
  ```bash
  git clone https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot.git
  cd ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot
  ```
- **Method 2 — GitHub ZIP Download (no Git needed):**
  1. Click **`<> Code`** -> **`Download ZIP`** on GitHub and extract the archive.
  2. Open a terminal inside the extracted folder (or on Windows, double-click `robot.bat` for the interactive menu).
  3. On Linux/macOS, ZIP downloads may not preserve execute bits — run commands with `bash robot.sh <cmd>` or `python3 robot.py <cmd>`.

## 1. Prerequisites

| Need | Notes |
| :--- | :--- |
| **Python 3.8+** | Windows: install from python.org and tick *Add python.exe to PATH*. Debian/Ubuntu: `sudo apt install python3 python3-venv`. |
| **Internet** (first build only) | PlatformIO downloads the ESP32 and AVR toolchains (about 1 GB, cached in `~/.platformio`). |
| **USB cables (data, not charge-only)** | `ESP32-CAM-MB` (micro-USB) and Arduino Nano (mini-USB / USB-C). |
| **USB drivers** | The `ESP32-CAM-MB` and most Nano clones use a **CH340** chip. Windows/macOS may need the CH340 driver; Linux has it built in. |
| **Linux only** | Add yourself to the serial group once: `sudo usermod -aG dialout $USER`, then log out and in. |

Supported way to build: **PlatformIO** (used by the helper scripts). The Arduino IDE is *not* supported because the project has several include folders and two targets.

## 2. Install tooling and create your settings

```bash
python3 robot.py setup     # Windows: robot setup
python3 robot.py config    # Windows: robot config
```

`config` writes `config/config.h` (git-ignored). You can also copy `config/config.example.h` to `config/config.h` and edit it by hand. Without a `config.h` the firmware still builds (it prints a compiler warning), uses placeholders, and the robot opens its own hotspot.

Manual PlatformIO install instead of the script: `pip install platformio` (any virtualenv).

## 3. Compile

```bash
python3 robot.py build            # both targets (Windows: robot build)
python3 robot.py build cam        # ESP32-CAM only
python3 robot.py build nano       # Arduino Nano only
```

Equivalent PlatformIO commands: `pio run`, `pio run -e esp32cam`, `pio run -e nanoatmega328`.
The dashboard header (`web_dashboard.h`) is generated from `software/web_dashboard/index.html`; the helper does that automatically (`python3 scripts/sync_dashboard.py`).

## 4. Flash

> **SAFETY:** Disconnect the robot's `12V` supply and unplug the `5V` buck-converter wire from the board you are flashing before connecting USB. Never power a Nano or the ESP32-CAM from USB *and* the 5V rail at the same time.

### ESP32-CAM (via `ESP32-CAM-MB`)
1. Dock the ESP32-CAM on the `ESP32-CAM-MB` board and plug in USB.
2. `python3 robot.py flash-cam` (Windows: `robot flash-cam`; add the port if there are several: `/dev/ttyUSB0`, `COM5`...).
3. If it stops at `Connecting......`: hold `IO0` (BOOT), tap `RST`, release `IO0`.
4. `python3 robot.py open` to find the robot and open the dashboard (or `python3 robot.py monitor` and press `RST` to print the address).

> **GPIO 13/14 and flashing:** the UART link to the Nano uses GPIO 13/14, *not* the USB UART (GPIO 1/3), so flashing is unaffected by the Nano wiring.

### Arduino Nano
1. Make sure the buck-converter `5V` wire is **off** the Nano `5V` pin.
2. `python3 robot.py flash-nano` (Windows: `robot flash-nano`)
3. If you see `avrdude: stk500_getsync() not in sync`, your clone has the other bootloader: `python3 robot.py flash-nano --new-bootloader` (115200 baud) - or without the flag for the old 57600 one.
4. Unplug USB, then reconnect the robot's `5V` rail.

## 5. First power-up checklist

1. Complete the pre-power checklist in [`POWER_DESIGN.md`](POWER_DESIGN.md) and [`SAFETY.md`](SAFETY.md).
2. Put the robot on a stand (wheels in the air).
3. Power on. Dashboard: `Camera: OV3660 OK`, `Nano: ONLINE`. If *Nano: OFFLINE*, see [`TROUBLESHOOTING.md`](TROUBLESHOOTING.md).
4. Press *Forward*: both wheels must turn forward. Swap the two wires of any motor that spins backwards.
5. Hold your hand 10 cm in front of the ultrasonic sensor: the *Obstacle* banner and buzzer must trigger and *Forward* must stop.
6. Wave in front of the PIR: a photo appears in the gallery (and in Telegram if enabled).

## 6. Updating later

```bash
git pull
python3 robot.py build && python3 robot.py flash-cam && python3 robot.py flash-nano
```
*(If you downloaded a ZIP instead of using Git, download the newer ZIP, extract it, and copy your old `config/config.h` into the new `config/` folder before building.)*
Flash **both** boards after an update: the UART protocol is shared between them. `config/config.h` is never overwritten by `git pull`.
