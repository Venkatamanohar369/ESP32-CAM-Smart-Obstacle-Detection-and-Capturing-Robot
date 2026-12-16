# Troubleshooting

Start with `python3 robot.py doctor` (Windows: `robot doctor`), then find your symptom below. Read the ESP32-CAM serial log with `python3 robot.py monitor` (115200 baud) and press `RST`.

## Build & flash

| Symptom | Likely cause / fix |
| :--- | :--- |
| `pio: command not found` / "PlatformIO not installed" | Run `python3 robot.py setup` (Windows: `robot setup`). |
| `python3-venv` / `ensurepip` error on Debian/Ubuntu | `sudo apt install python3-venv`, run `setup` again. |
| Compiler warning *config/config.h not found* | You have not run `config` yet. The build works, but uses placeholders. |
| Build fails right after pulling an update | `python3 robot.py clean` (Windows: `robot clean`), build again. |
| *Permission denied: /dev/ttyUSB0* (Linux) | `sudo usermod -aG dialout $USER`, log out and in. |
| No serial port appears | Charge-only USB cable; missing CH340 driver (Windows/macOS); try another port. |
| ESP32: `Connecting......_____` never finishes | Hold `IO0`, tap `RST`, release `IO0`. Use a short cable. Make sure the 5V rail/12V are disconnected. |
| ESP32: `A fatal error occurred: Failed to connect` | Same as above; also try a lower speed: add `upload_speed = 115200` to `[env:esp32cam]` in `platformio.ini`. |
| Nano: `stk500_getsync() not in sync` | Wrong bootloader: use `flash-nano --new-bootloader` (or drop the flag). Check the board is a 5V/16 MHz Nano. |
| Nano: upload works but nothing happens | You flashed the wrong board/COM port, or the buck rail and USB are both connected (disconnect one). |

## Boot & network

| Symptom | Likely cause / fix |
| :--- | :--- |
| Boot loop / brown-out (`Brownout detector was triggered`) | Power: the 5V rail sags when the camera starts. Check the buck converter (>= 2 A), add `470 uF` close to the ESP32-CAM, use thicker/shorter wires. A USB-only supply from a weak port also does this. |
| `[CAM] Init failed: 0x105` / `Camera: ERROR` | Camera ribbon cable not fully seated / reversed, or a loose ESP32-CAM-to-power wire. Re-seat the FPC (lock the latch). |
| `NO PSRAM (low-res mode)` in the dashboard footer | Board without PSRAM (or a clone with a defective chip). Works, but at QVGA and with limited gallery. |
| Robot never joins Wi-Fi | The ESP32 only supports **2.4 GHz** (not 5 GHz-only SSIDs), WPA2 passwords are case-sensitive; check `config.h`; keep the robot in range. The log prints the reason. |
| Dashboard address unknown | `monitor` prints it at boot; or `python3 robot.py open` / `find`; or `http://esp32cam-robot.local/` (Android may not resolve `.local`; use the IP). |
| Wi-Fi not configured / failed | Join the hotspot **ESP32CAM-Robot** (default password `robot1234`) and open `http://192.168.4.1/`. |
| Router blocks device-to-device traffic | Turn off *AP/client isolation* (guest-network mode) on the router. |
| Video is choppy / lags | Weak signal (see RSSI badge, keep above about -70 dBm), too many viewers, or heat: let the camera cool, reduce the frame size in `camera_manager.h`. |
| Second browser tab shows no video | Only one MJPEG client is served at a time; close the other tab. |

## Nano link ("Nano: OFFLINE")

| Check | Detail |
| :--- | :--- |
| Wiring | ESP32 `GPIO14` -> `74AHCT125` -> Nano `D8`; Nano `D9` -> `1k` + `2k` divider -> ESP32 `GPIO13`. A common ground is required. |
| Both boards flashed with matching versions | Flash **both** after every update (shared protocol). |
| Baud | Both sides use `38400`. Do not change one side only. |
| 74AHCT125 | `VCC` = 5 V, pin 1 (`/1OE`) and pin 7 (GND) tied to GND, unused inputs to GND. |
| Nano serial log | USB serial monitor at 115200 should show `[NANO] Safe startup complete`. |

## Driving & sensors

| Symptom | Likely cause / fix |
| :--- | :--- |
| Motors do not move | Is the Nano online? `5V-EN` jumper removed *and* the `ENA/ENB` jumpers removed (PWM pins must reach `ENA/ENB`)? `12V` on the L298N? Speed slider too low (below about 90 the motors stall). |
| Forward goes backwards | Swap that motor's two wires (or swap `IN` pins in `nano_pins.h`). |
| Robot turns the wrong way | Swap left/right motor wires. |
| Robot stops by itself | Normal when the obstacle brake is active or the browser stopped sending commands (watchdog 1.2 s). |
| *Distance: Timeout* all the time | HC-SR04 wiring (`TRIG D10`, `ECHO D11`), 5 V on the sensor, object closer than 2 cm / further than 4 m, or a soft angled surface. |
| False obstacle stops | Noise on the 5V rail, sensor looking at the floor (tilt it up), threshold too high (`OBSTACLE_STOP_CM`). |
| Buzzer silent | Active vs passive mismatch: set `BUZZER_PASSIVE_MODE` (passive = needs a tone). Check the NPN wiring. |
| Buzzer constantly on | Active buzzer configured as passive, or an obstacle is within the threshold. |
| PIR triggers constantly | Warm-up (about 60 s after power-on), sunlight/heater in view, PIR `OUT` voltage, jumper/pot settings. |
| PIR never triggers | PIR `OUT` to Nano `D12`, 5 V supply, capture cooldown (`PIR_CAPTURE_COOLDOWN_MS`). |
| Picture upside-down / mirrored | Set `CAMERA_VFLIP` / `CAMERA_HMIRROR` in `config.h`. |

## Telegram

Test from your computer first: `python3 robot.py telegram-test`. Find your chat id: `python3 robot.py telegram-chat`.

| Dashboard badge / serial | Meaning |
| :--- | :--- |
| `TG: Disabled` | `TELEGRAM_ENABLED` is false or token/chat id are placeholders. |
| `TG: Waiting for NTP time` | Strict TLS needs the real date; the robot syncs it from the internet. If it stays, outbound UDP/123 (NTP) is blocked or there is no internet. |
| `TG: TLS connect failed` | DNS/firewall (outbound `443`), wrong clock, or Telegram changed its certificate authority: see "Updating the root certificate" in [`TELEGRAM_SETUP.md`](../software/telegram/TELEGRAM_SETUP.md). Temporary test only: `TELEGRAM_ALLOW_INSECURE_TLS true`. |
| `TG: HTTP 401/404: check bot token` | Wrong or revoked token. |
| `TG: HTTP 400/403: check chat id` | Wrong chat id, or you never pressed *Start* in the bot's chat. |
| `TG: HTTP 429: rate limited` | Too many photos: raise `TELEGRAM_COOLDOWN_MS`. |

## Still stuck?

Open an issue using the template and include: `python3 robot.py doctor` output, the ESP32-CAM serial log from reset (remove your Wi-Fi password and Telegram token!), what you changed compared to the BOM, and a photo of your wiring.
