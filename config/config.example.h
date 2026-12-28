#ifndef ROBOT_CONFIG_H
#define ROBOT_CONFIG_H

// ============================================================================
// COPY THIS FILE TO `config/config.h` AND FILL IN YOUR REAL CREDENTIALS.
// NEVER COMMIT `config/config.h` TO GIT.
//
// Easiest way:   python3 robot.py config        (Linux / macOS)
//                robot config                   (Windows)
// ...which asks you a few questions and writes config/config.h for you.
// ============================================================================

// --- Wi-Fi Configuration (2.4 GHz required for ESP32) ---
#define WIFI_SSID               "YOUR_WIFI_SSID"
#define WIFI_PASSWORD           "YOUR_WIFI_PASSWORD"
#define WIFI_CONNECT_TIMEOUT_MS 15000UL
#define WIFI_RECONNECT_MS       10000UL

// Name used on your network: the dashboard is then reachable at
// http://<ROBOT_HOSTNAME>.local/ (works on Windows 10+, macOS, iOS, Linux/Avahi;
// some Android versions need the IP address instead).
#define ROBOT_HOSTNAME          "esp32cam-robot"

// If Wi-Fi is not configured (or cannot connect at boot) the robot opens its own
// hotspot so you can still reach the dashboard at http://192.168.4.1/ .
// Set WIFI_FALLBACK_AP to 0 to disable. CHANGE THE PASSWORD (8+ characters).
#define WIFI_FALLBACK_AP        1
#define WIFI_AP_SSID            "ESP32CAM-Robot"
#define WIFI_AP_PASSWORD        "robot1234"

// --- Telegram Bot API Configuration ---
#define TELEGRAM_ENABLED        false
#define TELEGRAM_BOT_TOKEN      "YOUR_TELEGRAM_BOT_TOKEN"
#define TELEGRAM_CHAT_ID        "YOUR_TELEGRAM_CHAT_ID"
#define TELEGRAM_COOLDOWN_MS    15000UL
#define TELEGRAM_TIMEOUT_MS     10000UL

// Set to false to validate api.telegram.org against the embedded root CAs
// (needs working internet time: the robot syncs it via NTP automatically).
// Set to true only for temporary local TLS troubleshooting.
#define TELEGRAM_ALLOW_INSECURE_TLS false

// --- OV3660 Camera Orientation & Quality ---
// Adjust vflip/hmirror (0 or 1) to match your physical camera mounting.
#define CAMERA_VFLIP            1
#define CAMERA_HMIRROR          0

// --- Robot Safety & Sensor Parameters ---
#define OBSTACLE_STOP_CM        20.0f   // pushed to the controller every 5 s (valid range 5..200)
#define PIR_CAPTURE_COOLDOWN_MS 8000UL
#define DEFAULT_MOTOR_SPEED     180     // 0..255 PWM used when the API call gives no speed

// NOTE: the ESP32-CAM <-> controller UART speed (38400 bps) and the motor command
// watchdog (1200 ms) are compiled into BOTH firmwares (see uart_protocol.h,
// firmware/esp32dev/src/main.cpp, and optional V2 firmware/nano/src/main.cpp).
// Do not change them here alone; the two boards would silently stop talking.

// --- Buzzer Mode ---
// true  = passive buzzer driven with tone() (2 kHz)
// false = active 5V DC buzzer driven HIGH/LOW
#define BUZZER_PASSIVE_MODE     false

#endif // ROBOT_CONFIG_H
