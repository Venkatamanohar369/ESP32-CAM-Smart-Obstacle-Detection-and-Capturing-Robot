# Safety & Responsible-Use Rules

This is a hobby robot with mains-powered supply, motors, and a camera. Following these rules protects you, your hardware and other people.

## Electrical

1. **Never connect `12V` to the ESP32-CAM, ESP32 Dev Board, Arduino Nano (V2), PIR, HC-SR04 or buzzer.** `12V` goes only to the L298N motor supply (and the buck converter input).
2. **Adjust the buck converter to `5.00 V` with a multimeter *before* connecting the ESP32-CAM / ESP32 Dev Board / Nano.** Many modules ship set to 12 V pass-through or 9 V.
3. **Remove the L298N `5V-EN` jumper.** With 12 V supply the onboard regulator would otherwise back-feed your 5 V rail. Also remove the `ENA`/`ENB` jumpers (the controller drives them with PWM).
4. **USB *or* robot power, never both** on the ESP32 Dev Board / Nano / ESP32-CAM-MB. Unplug the 5 V wire when flashing.
5. **Common ground** between all boards, but keep the high-current motor return path separate (star ground) as described in [`POWER_DESIGN.md`](POWER_DESIGN.md).
6. **Fuse the `12V` line** (use a `3 A` fast-blow fuse matched to your motors' stall current and wire gauge) and use a switch you can reach quickly.
7. **Protect 3.3 V inputs from 5 V sensors.** In **V1**, `HC-SR04 ECHO` (`5V`) must go through the `1 kΩ + 2 kΩ` voltage divider (`3.33V`) into `ESP32 Dev GPIO 23` (while the `3.3V` UART between ESP32-CAM and ESP32 Dev connects directly). In **optional V2** (`Arduino Nano`), use the `74AHCT125` + `1kΩ/2kΩ` UART divider as documented in [`V2_ARDUINO_NANO.md`](V2_ARDUINO_NANO.md).
8. **Lithium batteries (future upgrade):** use a 3S pack *with* a BMS, never charge unattended, never puncture, keep away from the camera board's heat.
9. **Heat:** the ESP32-CAM, OV3660 and L298N get hot. Don't enclose them without ventilation; let them cool if the stream degrades.

## First-run test routine

1. Check every wire against the diagram *with the power off*.
2. Power the **5 V rail only** (no 12 V): confirm 5.0 V at the ESP32-CAM and ESP32 Dev Board (or Nano in V2).
3. Flash both boards (see [`BUILD_GUIDE.md`](BUILD_GUIDE.md)).
4. Connect `12V`, wheels **off the ground**, test each direction at low speed.
5. Test the obstacle brake with a flat object at about 15 cm. Test again after any hardware change.

## Software safety behaviour (and its limits)

- Motors stop when you release the control, when the page loses focus, and `1200 ms` after the last command.
- Forward is blocked while two consecutive ultrasonic readings are at/below the threshold.
- **Limits:** the HC-SR04 cannot see thin, soft, very angled or transparent objects, drops and stairs; a missed echo counts as "clear". Do not use the robot where a collision could hurt someone or damage valuables, and never leave it unattended while driving.

## Network & data security

- The dashboard and API have **no authentication**. Anyone on the same network can see the camera and drive the robot. Keep it on a trusted home LAN or behind a VPN; **never port-forward it to the internet.**
- The setup hotspot is protected only by `WIFI_AP_PASSWORD` - change it from the default.
- `config/config.h` contains your Wi-Fi password and Telegram token. It is git-ignored; keep it that way. If you ever publish it by accident, change the Wi-Fi password and revoke the token via `@BotFather` (`/revoke`).
- Telegram photos pass through Telegram's servers. Only enable alerts if you are comfortable with that.

## Privacy & law

Cameras and motion alerts can capture people. Only record where you may, tell people who live with you, and follow your local laws on surveillance. Don't aim the robot at neighbours' property or private spaces.
