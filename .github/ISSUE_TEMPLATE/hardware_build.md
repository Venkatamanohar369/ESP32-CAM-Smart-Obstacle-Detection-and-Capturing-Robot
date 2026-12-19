---
name: Hardware build / bench test report
about: Share your build, photos, or v1.1.0 bench-test measurements
labels: hardware
---

**Firmware version tested**
(Shown in the dashboard footer or `[BOOT]` serial line, e.g. `1.1.0`)

**Hardware used**
- ESP32-CAM / camera sensor:
- Arduino Nano variant (old/new bootloader):
- Power supply & buck converter (measured output voltage):
- Motors / driver:
- Buzzer type (active / passive):
- Any substitutions from `hardware/BOM.md`:

**Checks performed** (only tick what you actually tested on hardware!)
- [ ] `5.0V` rail measured with multimeter before wiring (`5.00 V ± 0.10 V`)
- [ ] L298N `5V-EN` jumper removed
- [ ] Both firmware targets compiled and flashed (`python3 robot.py build` / `flash-*`)
- [ ] Live MJPEG stream works on `:81/stream`
- [ ] Hold-to-move drive & stop-on-release safety works
- [ ] Ultrasonic obstacle stop triggers at threshold & blocks forward only
- [ ] PIR motion capture stores photo + distance in gallery
- [ ] Buzzer alarm & short beep work together without silencing alarm
- [ ] Fallback hotspot (`ESP32CAM-Robot`) / mDNS (`esp32cam-robot.local`) works
- [ ] Telegram HTTPS photo alert delivered

**Measured notes / photos (optional)**
(Remove Wi-Fi passwords and Telegram tokens before pasting logs or photos.)
