# Project Roadmap

This roadmap tracks where the **ESP32-CAM Autonomous Surveillance Robot** is today and where contributors can make the biggest impact.

> **Honesty rule:** Items are only marked **Completed** once implemented and verified. Hardware-only items stay **Pending Bench Test** until measured on physical boards (see [`../AGENTS.md`](../AGENTS.md) and [`TEST_REPORT.md`](TEST_REPORT.md)).

---

## Released & Current Status

### v1.0.0 — Completed & Bench-Tested (`2026-11-27`)
- [x] Dual-controller architecture (`AI-Thinker ESP32-CAM` + `Arduino Nano ATmega328P`)
- [x] Level-shifted, XOR-checksummed `38400 bps` UART protocol (`$CMD` / `$TEL`)
- [x] Live OV3660 MJPEG video streaming (`:81/stream`) and zero-CDN mobile dashboard (`:80/`)
- [x] HC-SR04 ultrasonic ranging with 2-sample hysteresis emergency forward braking (`≤ 20 cm`)
- [x] PIR motion-triggered image capture with `8000 ms` cooldown and 6-slot PSRAM gallery
- [x] Non-blocking active/passive 5V buzzer alerts and async Core-0 Telegram photo notifications
- [x] Physical hardware bench test completed and verified by project owner (`2026-11-27`)

### v1.1.0 — Compiled & Software-Tested (Hardware Re-Flash Pending)
- [x] Real embedded Telegram root CA certificates (Go Daddy G2 + Starfield Services G2) + NTP time sync
- [x] Dashboard driving safety (stop on pointer release anywhere, blur, or tab switch) & stream auto-reconnect
- [x] Buzzer alarm-survives-short-beep fix and stale-telemetry masking when Nano is offline
- [x] Fallback Wi-Fi hotspot (`ESP32CAM-Robot`) and mDNS hostname (`http://esp32cam-robot.local/`)
- [x] Unified root CLI launcher (`robot.py` / `robot.bat` / `robot.sh`) with interactive menu & `open` command
- [x] Security hardening (DOM `textContent` rendering, strict HTTP parsing, JSON escaping, `nosniff`, secret scan)
- [x] Automated Python + native C++ unit tests (`tests/native/`) and GitHub Actions CI
- [ ] **Help wanted:** Flash and bench-test `v1.1.0` on physical hardware and report results using the [Hardware Build / Bench Test](https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/issues/new?template=hardware_build.md) issue template

---

## Welcome Contributions (Great Places to Start)

### Good First Issues (No Hardware Required)
- [ ] **Clean up `CHANGELOG.md` launcher names:** Update the `v1.1.0` notes mentioning removed `scripts/robot.sh`, `robot.ps1`, and `Makefile` to point clearly to the unified root `robot.py` / `robot.bat` / `robot.sh`.
- [ ] **Add dashboard screenshots:** Capture clean mobile and desktop screenshots of the live dashboard (or an offline demo screenshot) and link them in `README.md` and `software/web_dashboard/README.md`.
- [ ] **Translations / beginner guides:** Add concise wiring walkthroughs for common kit variants (e.g., `HC-SR501` vs `AM312` PIR, `L298N` mini clones, active vs passive buzzers).
- [ ] **Static GitHub Pages demo:** Build a standalone, read-only HTML simulation/demo page showcasing the dashboard controls with sample telemetry so visitors can click through the UI before building the hardware (with `robots.txt` and `sitemap.xml`).
- [ ] **More unit tests:** Expand `tests/native/test_firmware_logic.cpp` edge cases (wraparound `millis()`, extreme PWM values, partial/corrupted UART frames).

### Intermediate Enhancements (Firmware & Software)
- [ ] **Optional dashboard authentication:** Add an optional local PIN / bearer token for `/api/*` and `/stream` (disabled by default or configurable in `config.h`) while keeping zero-CDN LAN operation.
- [ ] **Configurable thresholds via NVS:** Store `OBSTACLE_STOP_CM`, `PIR_CAPTURE_COOLDOWN_MS`, and camera orientation in ESP32 `Preferences` (NVS) so builders can tune them from the browser without reflashing.
- [ ] **Captive-portal Wi-Fi provisioning:** Let first-time builders enter their 2.4 GHz Wi-Fi credentials from the fallback hotspot (`192.168.4.1`) instead of editing `config.h`.
- [ ] **Improved obstacle telemetry:** Surface echo-timeout rate and configurable 3-sample median filtering for noisy ultrasonic environments.
- [ ] **Home Assistant / MQTT integration (optional):** Publish distance, PIR state, and obstacle alarms to an optional local MQTT broker (behind an `#ifdef` config flag).
- [ ] **Unit-tested Nano build checks:** Verify SRAM/flash headroom and keep zero dynamic allocation on `ATmega328P`.

### Hardware & Mechanical Upgrades
- [ ] **Untethered 3S LiPo + BMS power pack:** Document a verified battery + charging + low-voltage cutoff design (marked `PROPOSED` until bench-tested) to replace the tethered `12V 3A` adapter.
- [ ] **MOSFET motor driver variant (`TB6612FNG`):** Provide an alternate wiring diagram and BOM option eliminating the L298N's `~1.8–3.2 V` voltage drop.
- [ ] **Servo pan/tilt camera mount:** Optional SG90/MG90S mount design (3D-printable STL + pin budget note so it does not collide with `AltSoftSerial` timers on the Nano).
- [ ] **3D-printable chassis / enclosure:** Publish STEP/STL mounts for the ESP32-CAM, OV3660, HC-SR04, and PIR sensor with wire strain relief.
- [ ] **Logged bench measurements:** Fill in the exact multimeter/oscilloscope readings listed in [`KNOWN_UNKNOWNS.md`](KNOWN_UNKNOWNS.md) (BO motor stall current, buck converter thermal load, fuse time-current check).

---

## Out of Scope / Not Planned in Core
- Connecting `12V` directly to any 5V or 3.3V logic board (strict safety boundary in [`SAFETY.md`](SAFETY.md)).
- Cloud-dependent telemetry or mandatory external servers — the robot stays **local-first** by design.
- Claiming AI object detection, face recognition, or SLAM unless actually implemented and benchmarked.

---

## How to Pick an Item
1. Comment on an existing issue or open a [Feature Request](https://github.com/Venkatamanohar369/ESP32-CAM-Smart-Obstacle-Detection-and-Capturing-Robot/issues/new?template=feature_request.md) to align on scope.
2. Read [`../CONTRIBUTING.md`](../CONTRIBUTING.md) and [`../AGENTS.md`](../AGENTS.md) before making changes.
3. Run `python3 robot.py test` (Windows: `robot test`) and `python3 robot.py build` where available.
4. Open a focused pull request — mark any unverified hardware wiring as `PROPOSED`.
