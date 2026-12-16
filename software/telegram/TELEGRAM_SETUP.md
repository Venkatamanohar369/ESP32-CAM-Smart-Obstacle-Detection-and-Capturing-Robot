# Telegram Bot API Setup Guide

## 1. Create a Bot with `@BotFather`
1. Open Telegram and message **`@BotFather`**.
2. Send `/newbot`, choose a display name and a username ending in `bot`.
3. Copy the **Bot Token** (format: `123456789:ABCdef...`). Treat it like a password.

## 2. Get Your Chat ID
1. Open your new bot in Telegram and press **Start** (or send `hi`). Bots cannot message you before you do this.
2. Run `python3 robot.py telegram-chat` (Windows: `robot telegram-chat`) and enter/paste the token when it is in `config/config.h`, or run `python3 scripts/telegram_check.py --token <TOKEN> --find-chat-id`. It prints the numeric chat id (groups are negative numbers).

## 3. Configure Locally (Never Commit Secrets)
Easiest: `python3 robot.py config` (Windows: `robot config`) and answer *yes* to Telegram. Manually, in `config/config.h`:
```cpp
#define TELEGRAM_ENABLED    true
#define TELEGRAM_BOT_TOKEN  "YOUR_REAL_BOT_TOKEN"
#define TELEGRAM_CHAT_ID    "YOUR_REAL_CHAT_ID"
```
Test from your PC before flashing: `python3 robot.py telegram-test` (sends a message to your chat).

## 4. How It Works
- Uploads run asynchronously on Core 0 with `TELEGRAM_COOLDOWN_MS` (default `15000 ms`) and `TELEGRAM_TIMEOUT_MS` (`10000 ms`), so streaming and motor control are never blocked.
- **TLS is verified** against embedded root certificates (`TELEGRAM_ROOT_CA` in `firmware/esp32cam/include/telegram_notifier.h`: *Go Daddy Root Certificate Authority - G2* and *Starfield Services Root CA - G2*, both valid to 2037).
- Certificate validation needs the correct date, so the robot syncs time via NTP after joining Wi-Fi. The dashboard badge shows `TG: Waiting for NTP time` until it has it.
- The dashboard badge shows the result of the last send (`Sent OK (200)`, `HTTP 401: check bot token`, `HTTP 400/403: check chat id`, ...). See [`docs/TROUBLESHOOTING.md`](../../docs/TROUBLESHOOTING.md).

> **History note:** earlier versions of this repository shipped a placeholder (invalid) root certificate, so strict TLS could never succeed. v1.1.0 embeds the real roots; a test (`tests/unit/test_repo_tooling.py`) verifies they parse and match the published SHA-256 fingerprints.

## 5. Updating the Root Certificate
If Telegram changes its certificate authority you will see `TG: TLS connect failed` while your internet works. To update:
1. From a computer, show the chain: `openssl s_client -showcerts -servername api.telegram.org -connect api.telegram.org:443 </dev/null`
2. Note the *issuer* of the last certificate shown (the root, or the CA that signed the last certificate).
3. Get that root's PEM from your OS/browser trust store or the CA's website, verify its SHA-256 fingerprint against the CA's published value, and add it as another `"...\n"` block inside `TELEGRAM_ROOT_CA`.
4. Rebuild and flash the ESP32-CAM, and update the fingerprint list in `tests/unit/test_repo_tooling.py`.

For a *temporary* diagnosis only, set `TELEGRAM_ALLOW_INSECURE_TLS true` (no certificate check, the token is then exposed to man-in-the-middle attacks on your network). Set it back to `false` afterwards.
