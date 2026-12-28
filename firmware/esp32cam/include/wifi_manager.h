#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <time.h>
#include "app_config.h"

class WifiManager {
public:
    void begin() {
        WiFi.persistent(false);               // do not wear out flash with credential writes
        WiFi.setHostname(ROBOT_HOSTNAME);
        WiFi.mode(WIFI_STA);
        WiFi.setSleep(false); // Prevent Wi-Fi power-save latency spikes during MJPEG streaming

        if (strcmp(WIFI_SSID, "YOUR_WIFI_SSID") == 0 || strlen(WIFI_SSID) == 0) {
            Serial.println(F("[WIFI] WARNING: Placeholder WIFI_SSID in config. Run 'python3 robot.py config'."));
            configured_ = false;
            startFallbackAp();
            return;
        }
        configured_ = true;
        connectBlockingLimited();
        if (WiFi.status() != WL_CONNECTED) {
            startFallbackAp();
        } else {
            onConnected();
        }
    }

    void update(uint32_t nowMs) {
        if (!configured_) return;

        if (WiFi.status() == WL_CONNECTED) {
            if (!wasConnected_) {
                wasConnected_ = true;
                onConnected();
            }
            return;
        }
        wasConnected_ = false;

        const uint32_t retryInterval = apActive_ ? 30000UL : WIFI_RECONNECT_MS;
        if (nowMs - lastReconnectMs_ >= retryInterval) {
            lastReconnectMs_ = nowMs;
            Serial.println(F("[WIFI] Reconnecting..."));
            WiFi.disconnect();
            WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        }
    }

    bool isConnected() const { return WiFi.status() == WL_CONNECTED; }
    bool isConfigured() const { return configured_; }
    bool isApActive() const { return apActive_; }
    bool isTimeSynced() const { return time(nullptr) > 1700000000L; }

private:
    bool configured_ = false;
    bool wasConnected_ = false;
    bool apActive_ = false;
    bool mdnsStarted_ = false;
    uint32_t lastReconnectMs_ = 0;

    void connectBlockingLimited() {
        Serial.printf("[WIFI] Connecting to %s", WIFI_SSID);
        WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
        uint32_t start = millis();
        while (WiFi.status() != WL_CONNECTED && (millis() - start) < WIFI_CONNECT_TIMEOUT_MS) {
            delay(250);
            Serial.print('.');
        }
        Serial.println();
        if (WiFi.status() == WL_CONNECTED) {
            wasConnected_ = true;
        } else {
            Serial.println(F("[WIFI] Initial connect timed out; will keep retrying in the background."));
            Serial.println(F("[WIFI] Check: 2.4 GHz network? correct SSID/password? router in range?"));
        }
    }

    void onConnected() {
        Serial.printf("[WIFI] Connected! IP: %s  RSSI: %d dBm\n",
                      WiFi.localIP().toString().c_str(), WiFi.RSSI());
        // NTP is needed for strict TLS (Telegram) because certificates have validity dates.
        configTime(0, 0, "pool.ntp.org", "time.google.com", "time.cloudflare.com");
        if (!mdnsStarted_ && MDNS.begin(ROBOT_HOSTNAME)) {
            MDNS.addService("http", "tcp", 80);
            mdnsStarted_ = true;
        }
        Serial.println(F("[WIFI] ------------------------------------------------------"));
        Serial.printf("[WIFI]  Dashboard : http://%s/\n", WiFi.localIP().toString().c_str());
        if (mdnsStarted_) Serial.printf("[WIFI]  Or        : http://%s.local/\n", ROBOT_HOSTNAME);
        Serial.printf("[WIFI]  Stream    : http://%s:81/stream\n", WiFi.localIP().toString().c_str());
        Serial.println(F("[WIFI] ------------------------------------------------------"));
    }

    // Setup hotspot so a first-time builder can still reach the dashboard and test
    // the camera/motors even with no (or wrong) Wi-Fi credentials.
    void startFallbackAp() {
#if WIFI_FALLBACK_AP
        WiFi.mode(WIFI_AP_STA);
        WiFi.setSleep(false);
        if (WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASSWORD)) {
            apActive_ = true;
            if (!mdnsStarted_ && MDNS.begin(ROBOT_HOSTNAME)) {
                MDNS.addService("http", "tcp", 80);
                mdnsStarted_ = true;
            }
            Serial.printf("[WIFI] Fallback hotspot '%s' started (password: %s).\n", WIFI_AP_SSID, WIFI_AP_PASSWORD);
            Serial.printf("[WIFI]  Join it, then open http://%s/\n", WiFi.softAPIP().toString().c_str());
        } else {
            Serial.println(F("[WIFI] Fallback hotspot failed to start (password must be 8+ chars)."));
        }
#endif
    }
};

#endif // WIFI_MANAGER_H
