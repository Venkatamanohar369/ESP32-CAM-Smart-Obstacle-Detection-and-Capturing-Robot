# Changelog

## V1 (Primary: ESP32-CAM + ESP32 Dev Board) & Optional V2 (Arduino Nano)

### V1 Architecture & Firmware
- **Primary dual-ESP32 build:** `AI-Thinker ESP32-CAM` (`OV3660` + PSRAM) paired with an `ESP32 Dev Board` (`esp32dev`, `3.3V` direct `Serial2` on `GPIO 16`/`17`, LEDC PWM motor & passive buzzer drivers, `GPIO 22`/`23` HC-SR04 with `1kΩ + 2kΩ` ECHO divider, `GPIO 33` PIR).
- **Minimal hardware setup:** Eliminated the `74AHCT125` level shifter IC and UART voltage divider required only by 5V controllers.
- **Live streaming & dashboard:** OV3660 MJPEG stream (`:81/stream`), zero-CDN `PROGMEM` mobile UI (`:80/`), 6-slot PSRAM gallery with distance metadata, hold-to-move drive safety, and stream auto-reconnect.
- **Telegram & reliability:** Embedded Go Daddy Root G2 & Starfield Services Root G2 trust anchors with NTP sync, async Core-0 HTTPS photo alerts, fallback Wi-Fi hotspot (`ESP32CAM-Robot`), mDNS (`esp32cam-robot.local`), and buzzer alarm priority handling.
- **Tooling & tests:** Unified CLI (`robot.py`, `robot.bat`, `robot.sh`) with `flash-dev` (V1), `flash-cam`, `flash-nano` (optional V2), `open`/`find`, `config`, `doctor`, Python `unittest` suite, and native C++ host tests.

### Optional V2 Variant (`Arduino Nano`)
- Optional `Arduino Nano` (`ATmega328P`, `5V`) co-processor target (`nanoatmega328` / `nanoatmega328new`) using the shared `38400 bps` `$CMD`/`$TEL` UART protocol ([`V2/README.md`](V2/README.md)).
