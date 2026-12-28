# Web Dashboard

- **Source of truth (edit this):** [`software/web_dashboard/index.html`](index.html).
- **Generated firmware copy (do NOT edit):** [`firmware/esp32cam/include/web_dashboard.h`](../../firmware/esp32cam/include/web_dashboard.h) (stored in `PROGMEM`, served at `GET /` on port `80`). Regenerate with `python3 scripts/sync_dashboard.py`; `robot.py build` does it automatically and a unit test fails if they differ.
- **Live MJPEG Stream:** Served separately on port `81` at `/stream` so video streaming never blocks REST motor commands.
- **Zero Cloud Dependencies:** Runs 100% locally on the ESP32-CAM's LAN IP.

## REST API Endpoints (Port 80)

| Method & Path | Parameters | Validation & Behavior |
| :--- | :--- | :--- |
| `GET /` | — | Serves mobile-friendly HTML dashboard |
| `GET /api/status` | — | Returns JSON telemetry (`camOk`, `psram`, `wifiRssi`, `ctrlOnline`, `nanoOnline`, `distMm`, `pir`, `obs`, `motorDir`, `pwm`, `tgEnabled`, `tgOk`, `tgStatus`, `fw`, `uptimeMs`, `heap`, `ap`, `captures[]`; when the controller is offline the sensor/motor fields are reported as idle/invalid instead of stale values) |
| `POST /api/move` | `dir=F\|B\|L\|R\|S`, `speed=0..255` | Validates direction & speed; forwards `$CMD,M,<dir>,<speed>` to the controller |
| `POST /api/capture` | — | Acquires JPEG frame, saves with current ultrasonic distance, queues Telegram photo |
| `POST /api/buzzer` | `mode=0\|1\|2` | `0`=off, `1`=200 ms beep, `2`=alarm |
| `POST /api/flash` | `on=0\|1` | Toggles onboard `GPIO 4` white Flash LED |
| `GET /api/photo` | `id=<N>` | Serves stored JPEG from PSRAM ring buffer |

## Control safety built into the page
- Driving is hold-to-move; the robot is told to stop when the pointer is released **anywhere**, on pointer-cancel, when the window loses focus or the tab is hidden.
- Arrow/WASD keys are ignored while the speed slider has focus.
- The live-stream image reconnects automatically (every 3 s) if the stream drops.
- There is **no authentication**: use only on a trusted network (see [`docs/SAFETY.md`](../../docs/SAFETY.md)).
