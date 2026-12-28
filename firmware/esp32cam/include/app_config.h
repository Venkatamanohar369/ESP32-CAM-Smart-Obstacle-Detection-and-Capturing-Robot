#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#if __has_include("../../../config/config.h")
#include "../../../config/config.h"
#else
#warning "config/config.h not found - building with PLACEHOLDER Wi-Fi/Telegram settings from config.example.h. Run 'python3 robot.py config' (or 'robot config' on Windows) to create it."
#include "../../../config/config.example.h"
#endif

// ============================================================================
// Defaults for options added after the first release. They are only applied when
// your (older) config/config.h does not define them, so existing configs keep
// compiling unchanged.
// ============================================================================
#ifndef FW_VERSION
#define FW_VERSION "1.1.0"
#endif

#ifndef ROBOT_HOSTNAME
#define ROBOT_HOSTNAME "esp32cam-robot"   // reachable as http://esp32cam-robot.local/
#endif

#ifndef WIFI_FALLBACK_AP
#define WIFI_FALLBACK_AP 1                // 1 = start a setup hotspot if Wi-Fi is missing/unreachable
#endif

#ifndef WIFI_AP_SSID
#define WIFI_AP_SSID "ESP32CAM-Robot"
#endif

#ifndef WIFI_AP_PASSWORD
#define WIFI_AP_PASSWORD "robot1234"      // WPA2 needs >= 8 characters; change it!
#endif

#ifndef UART_BAUD_RATE
#define UART_BAUD_RATE 38400UL            // MUST match controller firmware (robot_proto::LINK_BAUD)
#endif

#ifndef TELEGRAM_ALLOW_INSECURE_TLS
#define TELEGRAM_ALLOW_INSECURE_TLS false
#endif

#ifndef DEFAULT_MOTOR_SPEED
#define DEFAULT_MOTOR_SPEED 180
#endif

#ifndef OBSTACLE_STOP_CM
#define OBSTACLE_STOP_CM 20.0f
#endif

#ifndef PIR_CAPTURE_COOLDOWN_MS
#define PIR_CAPTURE_COOLDOWN_MS 8000UL
#endif

#ifndef BUZZER_PASSIVE_MODE
#define BUZZER_PASSIVE_MODE false
#endif

#ifndef CAMERA_VFLIP
#define CAMERA_VFLIP 1
#endif

#ifndef CAMERA_HMIRROR
#define CAMERA_HMIRROR 0
#endif

#ifndef TELEGRAM_COOLDOWN_MS
#define TELEGRAM_COOLDOWN_MS 15000UL
#endif

#ifndef TELEGRAM_TIMEOUT_MS
#define TELEGRAM_TIMEOUT_MS 10000UL
#endif

// ============================================================================
// AI-Thinker ESP32-CAM Camera Pin Map (OV3660 / OV2640 24-pin FPC)
// Source: AI-Thinker ESP32-CAM Schematic & Espressif esp32-camera
// ============================================================================
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ============================================================================
// External UART & Onboard Pins (V1 ESP32 Dev Board direct / V2 Nano shifted)
// ============================================================================
#define PIN_UART2_RX      13  // V1: direct from ESP32 Dev GPIO 17 (TX2); V2: Nano D9 via 1k+2k divider
#define PIN_UART2_TX      14  // V1: direct to ESP32 Dev GPIO 16 (RX2); V2: Nano D8 via 74AHCT125 buffer
#define PIN_FLASH_LED      4  // Onboard white Flash LED (kept free / off at boot)
#define PIN_STATUS_LED    33  // Onboard red LED (active LOW)

#endif // APP_CONFIG_H
