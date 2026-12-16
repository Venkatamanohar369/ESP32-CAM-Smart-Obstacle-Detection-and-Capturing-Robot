#!/usr/bin/env python3
"""Test your Telegram bot from your PC before flashing the robot.

    python3 scripts/telegram_check.py                 # uses token + chat id from config/config.h
    python3 scripts/telegram_check.py --find-chat-id  # lists chat ids that have messaged the bot
    python3 scripts/telegram_check.py --token 123:ABC --chat 12345

Only the Python standard library is used.
"""
import argparse
import json
import os
import re
import sys
import urllib.error
import urllib.parse
import urllib.request

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
CONFIG = os.path.join(ROOT, "config", "config.h")
TOKEN_RE = re.compile(r"^\d{5,}:[A-Za-z0-9_-]{30,}$")


def read_define(text: str, name: str):
    m = re.search(rf'^\s*#define\s+{name}\s+"([^"\n]*)"', text, re.M)
    return m.group(1) if m else None


def validate_token(token: str) -> str:
    if not token or not TOKEN_RE.match(token):
        raise ValueError("Invalid Telegram bot token format (expected digits:alphanumeric from @BotFather)")
    return token


def api(token: str, method: str, params: dict = None):
    token = validate_token(token)
    url = f"https://api.telegram.org/bot{token}/{method}"
    data = urllib.parse.urlencode(params).encode() if params else None
    try:
        with urllib.request.urlopen(urllib.request.Request(url, data=data), timeout=15) as r:
            return json.load(r)
    except urllib.error.HTTPError as e:
        try:
            return json.load(e)
        except Exception:
            return {"ok": False, "error_code": e.code, "description": str(e.reason)}
    except (urllib.error.URLError, OSError) as e:
        reason = getattr(e, "reason", e)
        raise SystemExit(f"Cannot reach api.telegram.org ({reason}). Check this computer's internet connection/firewall.")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--token")
    ap.add_argument("--chat")
    ap.add_argument("--find-chat-id", action="store_true", help="show chat ids from recent messages to the bot")
    args = ap.parse_args()

    token, chat = args.token, args.chat
    if (not token or not chat) and os.path.exists(CONFIG):
        with open(CONFIG, encoding="utf-8") as f:
            text = f.read()
        token = token or read_define(text, "TELEGRAM_BOT_TOKEN")
        chat = chat or read_define(text, "TELEGRAM_CHAT_ID")
    if not token or token.startswith("YOUR_"):
        print("No bot token. Run 'python3 robot.py config' (or 'robot config') or pass --token (get one from @BotFather).")
        return 2
    try:
        validate_token(token)
    except ValueError as e:
        print(f"FAIL  {e}")
        return 2

    me = api(token, "getMe")
    if not me.get("ok"):
        print(f"FAIL  getMe: {me.get('description')}  -> the bot token is wrong or revoked.")
        return 1
    print(f"OK    bot is @{me['result']['username']}")

    if args.find_chat_id:
        print("\nSend any message to your bot in Telegram first, then look below:")
        upd = api(token, "getUpdates")
        seen = {}
        for u in upd.get("result", []):
            m = u.get("message") or u.get("channel_post") or {}
            c = m.get("chat")
            if c:
                seen[c["id"]] = c.get("title") or c.get("username") or c.get("first_name") or ""
        if not seen:
            print("  (nothing yet - open your bot in Telegram, press Start / send 'hi', run this again)")
            return 1
        for cid, name in seen.items():
            print(f"  chat id {cid}   {name}")
        return 0

    if not chat or chat.startswith("YOUR_"):
        print("No chat id. Use --find-chat-id, then put it in config/config.h.")
        return 2
    res = api(token, "sendMessage", {"chat_id": chat, "text": "ESP32-CAM robot: Telegram test message OK"})
    if res.get("ok"):
        print("OK    test message sent - check Telegram. Your credentials are good.")
        return 0
    code = res.get("error_code")
    hint = {400: "chat id is wrong (or you never pressed Start on the bot)",
            403: "the bot is blocked / not allowed to message this chat",
            404: "bot token is wrong"}.get(code, "")
    print(f"FAIL  sendMessage: {code} {res.get('description')}  {('-> ' + hint) if hint else ''}")
    return 1


if __name__ == "__main__":
    sys.exit(main())
