#ifndef TELEGRAM_NOTIFIER_H
#define TELEGRAM_NOTIFIER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <time.h>
#include "app_config.h"

// ============================================================================
// TLS trust anchors for api.telegram.org
//
// api.telegram.org is served with a "Go Daddy Secure Certificate Authority - G2"
// intermediate that chains to "Go Daddy Root Certificate Authority - G2".
// The Starfield Services Root G2 (the cross-sign partner of that root) is
// bundled as well so either validation path works. Both are real, publicly
// published roots, valid until 2037-12-31 (SHA-256 fingerprints):
//   GoDaddy G2    45:14:0B:32:47:EB:9C:C8:C5:B4:F0:D7:B5:30:91:F7:32:92:08:9E:6E:5A:63:E2:74:9D:D3:AC:A9:19:8E:DA
//   Starfield G2  56:8D:69:05:A2:C8:87:08:A4:B3:02:51:90:ED:CF:ED:B1:97:4A:60:6A:13:C6:E5:29:0F:CB:2A:E6:3E:DA:B5
//
// If Telegram ever moves to another CA, TLS will fail with "TLS connect failed".
// See software/telegram/TELEGRAM_SETUP.md ("Updating the root certificate").
// ============================================================================
static const char* TELEGRAM_ROOT_CA =
"-----BEGIN CERTIFICATE-----\n"
"MIIDxTCCAq2gAwIBAgIBADANBgkqhkiG9w0BAQsFADCBgzELMAkGA1UEBhMCVVMx\n"
"EDAOBgNVBAgTB0FyaXpvbmExEzARBgNVBAcTClNjb3R0c2RhbGUxGjAYBgNVBAoT\n"
"EUdvRGFkZHkuY29tLCBJbmMuMTEwLwYDVQQDEyhHbyBEYWRkeSBSb290IENlcnRp\n"
"ZmljYXRlIEF1dGhvcml0eSAtIEcyMB4XDTA5MDkwMTAwMDAwMFoXDTM3MTIzMTIz\n"
"NTk1OVowgYMxCzAJBgNVBAYTAlVTMRAwDgYDVQQIEwdBcml6b25hMRMwEQYDVQQH\n"
"EwpTY290dHNkYWxlMRowGAYDVQQKExFHb0RhZGR5LmNvbSwgSW5jLjExMC8GA1UE\n"
"AxMoR28gRGFkZHkgUm9vdCBDZXJ0aWZpY2F0ZSBBdXRob3JpdHkgLSBHMjCCASIw\n"
"DQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAL9xYgjx+lk09xvJGKP3gElY6SKD\n"
"E6bFIEMBO4Tx5oVJnyfq9oQbTqC023CYxzIBsQU+B07u9PpPL1kwIuerGVZr4oAH\n"
"/PMWdYA5UXvl+TW2dE6pjYIT5LY/qQOD+qK+ihVqf94Lw7YZFAXK6sOoBJQ7Rnwy\n"
"DfMAZiLIjWltNowRGLfTshxgtDj6AozO091GB94KPutdfMh8+7ArU6SSYmlRJQVh\n"
"GkSBjCypQ5Yj36w6gZoOKcUcqeldHraenjAKOc7xiID7S13MMuyFYkMlNAJWJwGR\n"
"tDtwKj9useiciAF9n9T521NtYJ2/LOdYq7hfRvzOxBsDPAnrSTFcaUaz4EcCAwEA\n"
"AaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMCAQYwHQYDVR0OBBYE\n"
"FDqahQcQZyi27/a9BUFuIMGU2g/eMA0GCSqGSIb3DQEBCwUAA4IBAQCZ21151fmX\n"
"WWcDYfF+OwYxdS2hII5PZYe096acvNjpL9DbWu7PdIxztDhC2gV7+AJ1uP2lsdeu\n"
"9tfeE8tTEH6KRtGX+rcuKxGrkLAngPnon1rpN5+r5N9ss4UXnT3ZJE95kTXWXwTr\n"
"gIOrmgIttRD02JDHBHNA7XIloKmf7J6raBKZV8aPEjoJpL1E/QYVN8Gb5DKj7Tjo\n"
"2GTzLH4U/ALqn83/B2gX2yKQOC16jdFU8WnjXzPKej17CuPKf1855eJ1usV2GDPO\n"
"LPAvTK33sefOT6jEm0pUBsV/fdUID+Ic/n4XuKxe9tQWskMJDE32p2u0mYRlynqI\n"
"4uJEvlz36hz1\n"
"-----END CERTIFICATE-----\n"
"-----BEGIN CERTIFICATE-----\n"
"MIID7zCCAtegAwIBAgIBADANBgkqhkiG9w0BAQsFADCBmDELMAkGA1UEBhMCVVMx\n"
"EDAOBgNVBAgTB0FyaXpvbmExEzARBgNVBAcTClNjb3R0c2RhbGUxJTAjBgNVBAoT\n"
"HFN0YXJmaWVsZCBUZWNobm9sb2dpZXMsIEluYy4xOzA5BgNVBAMTMlN0YXJmaWVs\n"
"ZCBTZXJ2aWNlcyBSb290IENlcnRpZmljYXRlIEF1dGhvcml0eSAtIEcyMB4XDTA5\n"
"MDkwMTAwMDAwMFoXDTM3MTIzMTIzNTk1OVowgZgxCzAJBgNVBAYTAlVTMRAwDgYD\n"
"VQQIEwdBcml6b25hMRMwEQYDVQQHEwpTY290dHNkYWxlMSUwIwYDVQQKExxTdGFy\n"
"ZmllbGQgVGVjaG5vbG9naWVzLCBJbmMuMTswOQYDVQQDEzJTdGFyZmllbGQgU2Vy\n"
"dmljZXMgUm9vdCBDZXJ0aWZpY2F0ZSBBdXRob3JpdHkgLSBHMjCCASIwDQYJKoZI\n"
"hvcNAQEBBQADggEPADCCAQoCggEBANUMOsQq+U7i9b4Zl1+OiFOxHz/Lz58gE20p\n"
"OsgPfTz3a3Y4Y9k2YKibXlwAgLIvWX/2h/klQ4bnaRtSmpDhcePYLQ1Ob/bISdm2\n"
"8xpWriu2dBTrz/sm4xq6HZYuajtYlIlHVv8loJNwU4PahHQUw2eeBGg6345AWh1K\n"
"Ts9DkTvnVtYAcMtS7nt9rjrnvDH5RfbCYM8TWQIrgMw0R9+53pBlbQLPLJGmpufe\n"
"hRhJfGZOozptqbXuNC66DQO4M99H67FrjSXZm86B0UVGMpZwh94CDklDhbZsc7tk\n"
"6mFBrMnUVN+HL8cisibMn1lUaJ/8viovxFUcdUBgF4UCVTmLfwUCAwEAAaNCMEAw\n"
"DwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMCAQYwHQYDVR0OBBYEFJxfAN+q\n"
"AdcwKziIorhtSpzyEZGDMA0GCSqGSIb3DQEBCwUAA4IBAQBLNqaEd2ndOxmfZyMI\n"
"bw5hyf2E3F/YNoHN2BtBLZ9g3ccaaNnRbobhiCPPE95Dz+I0swSdHynVv/heyNXB\n"
"ve6SbzJ08pGCL72CQnqtKrcgfU28elUSwhXqvfdqlS5sdJ/PHLTyxQGjhdByPq1z\n"
"qwubdQxtRbeOlKyWN7Wg0I8VRw7j6IPdj/3vQQF3zCepYoUz8jcI73HPdwbeyBkd\n"
"iEDPfUYd/x7H4c7/I9vG+o1VTqkC50cRRj70/b17KSa7qWFiNyi2LSr2EIZkyXCn\n"
"0q23KXB56jzaYyWf/Wi3MOxw+3WKt21gZ7IeyLnp2KhvAotnDU0mV3HaIPzBSlCN\n"
"sSi6\n"
"-----END CERTIFICATE-----\n";

class TelegramNotifier {
public:
    void begin() {
        configured_ = TELEGRAM_ENABLED &&
                      (strcmp(TELEGRAM_BOT_TOKEN, "YOUR_TELEGRAM_BOT_TOKEN") != 0) &&
                      (strcmp(TELEGRAM_CHAT_ID, "YOUR_TELEGRAM_CHAT_ID") != 0) &&
                      (strlen(TELEGRAM_BOT_TOKEN) > 10) &&
                      (strlen(TELEGRAM_CHAT_ID) > 0);
        mutex_ = xSemaphoreCreateMutex();
        if (configured_) {
            snprintf(lastStatus_, sizeof(lastStatus_), "Ready");
            xTaskCreatePinnedToCore(taskEntry, "tg_task", 8192, this, 1, &taskHandle_, 0);
        } else {
            snprintf(lastStatus_, sizeof(lastStatus_), "Disabled");
            Serial.println(F("[TG] Telegram disabled or placeholder credentials."));
        }
    }

    bool queuePhoto(const uint8_t* jpgData, size_t jpgLen, int32_t distMm, const char* reason, uint32_t nowMs) {
        if (!configured_ || !jpgData || jpgLen == 0 || !mutex_) return false;
        if (hasPending_ && (nowMs - lastAttemptMs_) < TELEGRAM_COOLDOWN_MS) return false;
        if (hasQueued_) return false; // Drop if previous upload still in flight

        if (xSemaphoreTake(mutex_, pdMS_TO_TICKS(50)) != pdTRUE) return false;
        uint8_t* buf = static_cast<uint8_t*>(
            psramFound() ? ps_malloc(jpgLen) : malloc(jpgLen)
        );
        if (!buf) {
            xSemaphoreGive(mutex_);
            return false;
        }
        memcpy(buf, jpgData, jpgLen);
        pendingBuf_ = buf;
        pendingLen_ = jpgLen;
        pendingDistMm_ = distMm;
        strncpy(pendingReason_, reason ? reason : "PIR", sizeof(pendingReason_) - 1);
        pendingReason_[sizeof(pendingReason_) - 1] = '\0';
        hasQueued_ = true;
        hasPending_ = true;
        lastAttemptMs_ = nowMs;
        xSemaphoreGive(mutex_);
        return true;
    }

    bool isEnabled() const { return configured_; }
    bool lastSendOk() const { return lastOk_; }
    const char* lastStatus() const { return lastStatus_; }

private:
    // Anything after Nov 2023 means SNTP has set the clock. TLS certificate
    // validation needs a real clock: without it every certificate looks "not yet valid".
    static bool clockIsSet() { return time(nullptr) > 1700000000L; }

    bool configured_ = false;
    SemaphoreHandle_t mutex_ = nullptr;
    TaskHandle_t taskHandle_ = nullptr;

    uint8_t* pendingBuf_ = nullptr;
    size_t pendingLen_ = 0;
    int32_t pendingDistMm_ = -1;
    char pendingReason_[12] = {0};
    volatile bool hasQueued_ = false;
    bool hasPending_ = false;
    uint32_t lastAttemptMs_ = 0;
    volatile bool lastOk_ = false;
    char lastStatus_[48] = "Idle";

    static void taskEntry(void* arg) {
        static_cast<TelegramNotifier*>(arg)->workerLoop();
    }

    void workerLoop() {
        for (;;) {
            if (hasQueued_) {
                // Drop stale queued photos if offline/unsynced for >30 s so PSRAM and
                // future notifications do not wedge indefinitely.
                if (static_cast<uint32_t>(millis() - lastAttemptMs_) >= 30000UL) {
                    if (xSemaphoreTake(mutex_, pdMS_TO_TICKS(100)) == pdTRUE) {
                        free(pendingBuf_);
                        pendingBuf_ = nullptr;
                        pendingLen_ = 0;
                        hasQueued_ = false;
                        xSemaphoreGive(mutex_);
                    }
                    snprintf(lastStatus_, sizeof(lastStatus_), "Timed out offline");
                    vTaskDelay(pdMS_TO_TICKS(150));
                    continue;
                }

                if (WiFi.status() == WL_CONNECTED) {
                    // Strict TLS needs a valid clock. Wait (bounded by the 30 s drop
                    // timeout above) instead of failing with a confusing TLS error.
                    if (!TELEGRAM_ALLOW_INSECURE_TLS && !clockIsSet()) {
                        snprintf(lastStatus_, sizeof(lastStatus_), "Waiting for NTP time");
                        vTaskDelay(pdMS_TO_TICKS(500));
                        continue;
                    }

                    uint8_t* buf = nullptr;
                    size_t len = 0;
                    int32_t distMm = -1;
                    char reason[12] = {0};

                    if (xSemaphoreTake(mutex_, pdMS_TO_TICKS(100)) == pdTRUE) {
                        buf = pendingBuf_;
                        len = pendingLen_;
                        distMm = pendingDistMm_;
                        strncpy(reason, pendingReason_, sizeof(reason) - 1);
                        pendingBuf_ = nullptr;
                        pendingLen_ = 0;
                        hasQueued_ = false;
                        xSemaphoreGive(mutex_);
                    }

                    if (buf && len > 0) {
                        snprintf(lastStatus_, sizeof(lastStatus_), "Sending...");
                        bool ok = sendPhotoHttps(buf, len, distMm, reason);
                        lastOk_ = ok;
                        free(buf);
                    }
                }
            }
            vTaskDelay(pdMS_TO_TICKS(150));
        }
    }

    bool sendPhotoHttps(const uint8_t* jpg, size_t jpgLen, int32_t distMm, const char* reason) {
        WiFiClientSecure client;
        uint32_t timeoutSec = (TELEGRAM_TIMEOUT_MS + 999UL) / 1000UL;
        client.setTimeout(timeoutSec > 0 ? timeoutSec : 1);
        if (TELEGRAM_ALLOW_INSECURE_TLS) {
            client.setInsecure();
        } else {
            client.setCACert(TELEGRAM_ROOT_CA);
        }

        if (!client.connect("api.telegram.org", 443)) {
            snprintf(lastStatus_, sizeof(lastStatus_), "TLS connect failed");
            Serial.println(F("[TG] HTTPS connect to api.telegram.org failed (DNS, firewall, clock or CA)."));
            return false;
        }

        const char* boundary = "----ESP32CamBoundary7MA4YWxkTrZu0gW";
        char caption[96];
        if (distMm >= 0) {
            snprintf(caption, sizeof(caption), "Alert (%s) - Distance: %.1f cm", reason, distMm / 10.0f);
        } else {
            snprintf(caption, sizeof(caption), "Alert (%s) - Distance: N/A", reason);
        }

        String head = "";
        head += "--" + String(boundary) + "\r\n";
        head += "Content-Disposition: form-data; name=\"chat_id\"\r\n\r\n";
        head += String(TELEGRAM_CHAT_ID) + "\r\n";
        head += "--" + String(boundary) + "\r\n";
        head += "Content-Disposition: form-data; name=\"caption\"\r\n\r\n";
        head += String(caption) + "\r\n";
        head += "--" + String(boundary) + "\r\n";
        head += "Content-Disposition: form-data; name=\"photo\"; filename=\"capture.jpg\"\r\n";
        head += "Content-Type: image/jpeg\r\n\r\n";

        String tail = "\r\n--" + String(boundary) + "--\r\n";
        size_t totalLen = head.length() + jpgLen + tail.length();

        client.printf("POST /bot%s/sendPhoto HTTP/1.1\r\n", TELEGRAM_BOT_TOKEN);
        client.println(F("Host: api.telegram.org"));
        client.printf("Content-Length: %u\r\n", static_cast<unsigned>(totalLen));
        client.printf("Content-Type: multipart/form-data; boundary=%s\r\n", boundary);
        client.println(F("Connection: close\r\n"));

        if (client.print(head) != head.length()) {
            client.stop();
            snprintf(lastStatus_, sizeof(lastStatus_), "TLS write failed");
            return false;
        }
        const size_t CHUNK = 1024;
        for (size_t offset = 0; offset < jpgLen; offset += CHUNK) {
            size_t n = (jpgLen - offset < CHUNK) ? (jpgLen - offset) : CHUNK;
            if (client.write(jpg + offset, n) != n) {
                client.stop();
                snprintf(lastStatus_, sizeof(lastStatus_), "TLS write failed");
                return false;
            }
        }
        if (client.print(tail) != tail.length()) {
            client.stop();
            snprintf(lastStatus_, sizeof(lastStatus_), "TLS write failed");
            return false;
        }

        uint32_t waitStart = millis();
        String statusLine = "";
        while ((millis() - waitStart) < TELEGRAM_TIMEOUT_MS) {
            if (client.available()) {
                char c = static_cast<char>(client.read());
                if (c == '\n') break;
                if (c != '\r' && statusLine.length() < 96) statusLine += c;
            } else if (!client.connected()) {
                break;
            } else {
                vTaskDelay(pdMS_TO_TICKS(20));
            }
        }
        client.stop();

        // Status line looks like "HTTP/1.1 200 OK". Parse the numeric code
        // (a bare indexOf("200") would also match e.g. "HTTP/1.1 400 ... 200").
        int httpCode = 0;
        int sp = statusLine.indexOf(' ');
        if (sp > 0) httpCode = statusLine.substring(sp + 1).toInt();
        bool ok = (httpCode == 200);

        if (ok) {
            snprintf(lastStatus_, sizeof(lastStatus_), "Sent OK (200)");
        } else if (httpCode == 401 || httpCode == 404) {
            snprintf(lastStatus_, sizeof(lastStatus_), "HTTP %d: check bot token", httpCode);
        } else if (httpCode == 400 || httpCode == 403) {
            snprintf(lastStatus_, sizeof(lastStatus_), "HTTP %d: check chat id", httpCode);
        } else if (httpCode == 429) {
            snprintf(lastStatus_, sizeof(lastStatus_), "HTTP 429: rate limited");
        } else if (httpCode > 0) {
            snprintf(lastStatus_, sizeof(lastStatus_), "HTTP error %d", httpCode);
        } else {
            snprintf(lastStatus_, sizeof(lastStatus_), "No/invalid HTTP reply");
        }
        Serial.printf("[TG] Response: %s\n", statusLine.c_str());
        return ok;
    }
};

#endif // TELEGRAM_NOTIFIER_H
