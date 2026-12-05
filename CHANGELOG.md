# Changelog

## 1.1.0 - 2026-12-04  (software-tested only; not yet re-flashed on hardware)

### Fixed
- **Telegram TLS:** the embedded root certificate was an invalid placeholder, so verified TLS could never work. Now embeds the real Go Daddy Root G2 and Starfield Services Root G2 certificates (fingerprint-checked by a test).
- **Telegram + clock:** strict TLS needs a valid date; the robot now syncs NTP after joining Wi-Fi and waits for it. HTTP status is parsed properly and shown with a hint (bad token / bad chat id / rate limit).
- **Dashboard driving safety:** releasing the mouse outside a button, switching tabs or losing window focus no longer leaves the robot driving; arrow keys no longer drive while the speed slider is focused; the video stream auto-reconnects.
- **Buzzer:** a short beep (e.g. the "blocked forward" beep) cancelled the running obstacle alarm; the alarm now survives beeps.
- **Stale data:** when the Nano stops reporting, the dashboard shows idle/invalid values and the PIR cannot keep re-triggering from old data.
- **Stream task:** the MJPEG handler gives up if the camera keeps failing instead of spinning forever; stale HTTP sockets are purged (`lru_purge_enable`).
- `web_dashboard.h` and `index.html` had drifted apart; the header is now generated from `index.html`.
- UART speed is a shared constant (`robot_proto::LINK_BAUD`) instead of two hard-coded values; dead config options (`UART_BAUD_RATE`, `MOTOR_CMD_TIMEOUT_MS`) removed from the template (old `config.h` files still compile).
- Docs: unified bench-test date (`2026-11-27`), removed contradictory "NOT RUN"/"Power-Up Blocked" statements.

### Added
- `scripts/robot.sh`, `robot.ps1`/`robot.bat`, `Makefile`: setup, config wizard, build, flash (with power-safety prompts), monitor, find, telegram-test/chat, test, doctor, clean.
- Fallback Wi-Fi hotspot, mDNS name (`http://esp32cam-robot.local/`), printed dashboard URL, firmware/uptime/heap in the dashboard footer and `/api/status`.
- Native C++ unit tests of the real firmware headers (with an Arduino stub), repo tooling tests, markdown link checker, CI workflow, issue/PR templates.
- Docs: `docs/SAFETY.md`, `docs/TROUBLESHOOTING.md`, `CONTRIBUTING.md`, `SECURITY.md`, rewritten README and build guide.

## 1.0.0 - 2026-11-27
Initial release: dual-MCU firmware, dashboard, Telegram, hardware docs; hardware bench-tested by the owner.
