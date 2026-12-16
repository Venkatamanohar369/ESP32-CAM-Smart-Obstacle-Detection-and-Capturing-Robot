#!/usr/bin/env python3
"""Create config/config.h (your private Wi-Fi / Telegram settings) from config/config.example.h.

Interactive:       python3 scripts/make_config.py
Non-interactive:   python3 scripts/make_config.py --ssid MyWifi --password secret123 --yes

config/config.h is git-ignored, so your credentials are never committed.
Only the Python standard library is used.
"""
import argparse
import getpass
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
EXAMPLE = os.path.join(ROOT, "config", "config.example.h")
DEFAULT_OUT = os.path.join(ROOT, "config", "config.h")

TOKEN_RE = re.compile(r"^\d{5,}:[A-Za-z0-9_-]{30,}$")
CHAT_RE = re.compile(r"^(-?\d{3,}|@[A-Za-z][A-Za-z0-9_]{3,})$")
HOST_RE = re.compile(r"^[a-z0-9]([a-z0-9-]{0,30}[a-z0-9])?$")


class ConfigError(ValueError):
    pass


def c_string(value: str) -> str:
    """Return value as a safe C string literal (quotes included)."""
    if any(ord(ch) < 32 or ord(ch) == 127 for ch in value):
        raise ConfigError("control characters (newlines, tabs...) are not allowed")
    return '"' + value.replace("\\", "\\\\").replace('"', '\\"').replace("?", "\\?") + '"'


def validate(values: dict) -> None:
    ssid = values.get("WIFI_SSID")
    if ssid is not None:
        if not 1 <= len(ssid.encode("utf-8")) <= 32:
            raise ConfigError("Wi-Fi name (SSID) must be 1-32 bytes long")
    pw = values.get("WIFI_PASSWORD")
    if pw:
        if not 8 <= len(pw) <= 63:
            raise ConfigError("Wi-Fi password must be 8-63 characters (or empty for an open network)")
    host = values.get("ROBOT_HOSTNAME")
    if host is not None and not HOST_RE.match(host):
        raise ConfigError("hostname: use only a-z, 0-9 and '-' (max 32 chars, no leading/trailing '-')")
    ap_pw = values.get("WIFI_AP_PASSWORD")
    if ap_pw is not None and not 8 <= len(ap_pw) <= 63:
        raise ConfigError("setup-hotspot password must be 8-63 characters")
    token = values.get("TELEGRAM_BOT_TOKEN")
    if token and not TOKEN_RE.match(token):
        raise ConfigError("Telegram bot token looks wrong. It should look like 123456789:AAE... (from @BotFather)")
    chat = values.get("TELEGRAM_CHAT_ID")
    if chat and not CHAT_RE.match(chat):
        raise ConfigError("Telegram chat id must be a number (e.g. 123456789 or -1001234567890) or @channelname")


def apply_values(template: str, values: dict) -> str:
    """Replace the value of `#define NAME value` lines, keeping comments/spacing."""
    seen = set()
    out = []
    for line in template.splitlines():
        m = re.match(r"^(\s*#define\s+)([A-Z0-9_]+)(\s+)(.*?)(\s*//.*)?$", line)
        if m and m.group(2) in values:
            name = m.group(2)
            seen.add(name)
            line = f"{m.group(1)}{name}{m.group(3)}{values[name]}{m.group(5) or ''}"
        out.append(line)
    missing = set(values) - seen
    if missing:
        raise ConfigError("config.example.h has no #define for: " + ", ".join(sorted(missing)))
    return "\n".join(out) + "\n"


def ask(prompt, default=None, secret=False, required=False, validator=None):
    while True:
        suffix = f" [{default}]" if default not in (None, "") else ""
        try:
            raw = (getpass.getpass if secret else input)(f"{prompt}{suffix}: ")
        except EOFError:
            raise SystemExit("\nInput ended - nothing written.")
        raw = raw.strip("\r\n")
        if raw == "" and default is not None:
            raw = default
        if raw == "" and required:
            print("  This value is required.")
            continue
        if validator and raw != "":
            try:
                validator(raw)
            except ConfigError as e:
                print(f"  ! {e}")
                continue
        return raw


def yes_no(prompt, default=False):
    d = "Y/n" if default else "y/N"
    while True:
        a = input(f"{prompt} [{d}]: ").strip().lower()
        if a == "":
            return default
        if a in ("y", "yes"):
            return True
        if a in ("n", "no"):
            return False


def build_values(args) -> dict:
    """Collect settings (prompting where no command line value was given)."""
    interactive = not args.yes
    v = {}

    ssid = args.ssid
    if ssid is None and interactive:
        print("\n-- Wi-Fi (the ESP32 only supports 2.4 GHz networks) --")
        ssid = ask("Wi-Fi name (SSID), blank = skip and use the robot's own hotspot", default="")
    if ssid:
        pw = args.password
        if pw is None and interactive:
            pw = ask("Wi-Fi password (hidden while typing)", secret=True, default="")
        v["WIFI_SSID"] = c_string(ssid)
        v["WIFI_PASSWORD"] = c_string(pw or "")
        validate({"WIFI_SSID": ssid, "WIFI_PASSWORD": pw or ""})

    host = args.hostname
    if host is None and interactive:
        host = ask("Robot network name (dashboard at http://NAME.local/)", default="esp32cam-robot",
                   validator=lambda x: validate({"ROBOT_HOSTNAME": x}))
    if host:
        validate({"ROBOT_HOSTNAME": host})
        v["ROBOT_HOSTNAME"] = c_string(host)

    token, chat = args.telegram_token, args.telegram_chat
    if token is None and interactive:
        print("\n-- Telegram photo alerts (optional, see software/telegram/TELEGRAM_SETUP.md) --")
        if yes_no("Enable Telegram alerts?", default=False):
            token = ask("Bot token from @BotFather", required=True,
                        validator=lambda x: validate({"TELEGRAM_BOT_TOKEN": x}))
            chat = ask("Your chat id (run 'python3 robot.py telegram-chat' if you do not know it)", required=True,
                       validator=lambda x: validate({"TELEGRAM_CHAT_ID": x}))
    if token:
        validate({"TELEGRAM_BOT_TOKEN": token, "TELEGRAM_CHAT_ID": chat or ""})
        if not chat:
            raise ConfigError("--telegram-chat is required together with --telegram-token")
        v["TELEGRAM_ENABLED"] = "true"
        v["TELEGRAM_BOT_TOKEN"] = c_string(token)
        v["TELEGRAM_CHAT_ID"] = c_string(chat)

    if interactive:
        print("\n-- Hardware options --")
        if args.passive_buzzer is None:
            args.passive_buzzer = yes_no("Is your buzzer PASSIVE (needs a tone; stays silent on plain 5V)?", default=False)
        if args.vflip is None:
            args.vflip = yes_no("Is the camera image upside down (flip vertically)?", default=True)
        if args.hmirror is None:
            args.hmirror = yes_no("Is the camera image mirrored left/right?", default=False)
    if args.passive_buzzer is not None:
        v["BUZZER_PASSIVE_MODE"] = "true" if args.passive_buzzer else "false"
    if args.vflip is not None:
        v["CAMERA_VFLIP"] = "1" if args.vflip else "0"
    if args.hmirror is not None:
        v["CAMERA_HMIRROR"] = "1" if args.hmirror else "0"
    if args.obstacle_cm is not None:
        if not 5 <= args.obstacle_cm <= 200:
            raise ConfigError("obstacle distance must be between 5 and 200 cm")
        v["OBSTACLE_STOP_CM"] = f"{args.obstacle_cm:.1f}f"
    return v


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=DEFAULT_OUT, help="output file (default: config/config.h)")
    ap.add_argument("--yes", "-y", action="store_true", help="non-interactive; never prompt (overwrites existing file)")
    ap.add_argument("--ssid")
    ap.add_argument("--password")
    ap.add_argument("--hostname")
    ap.add_argument("--telegram-token")
    ap.add_argument("--telegram-chat")
    ap.add_argument("--obstacle-cm", type=float)
    ap.add_argument("--passive-buzzer", dest="passive_buzzer", action="store_true", default=None)
    ap.add_argument("--active-buzzer", dest="passive_buzzer", action="store_false")
    ap.add_argument("--vflip", dest="vflip", action="store_true", default=None)
    ap.add_argument("--no-vflip", dest="vflip", action="store_false")
    ap.add_argument("--hmirror", dest="hmirror", action="store_true", default=None)
    ap.add_argument("--no-hmirror", dest="hmirror", action="store_false")
    args = ap.parse_args(argv)

    try:
        with open(EXAMPLE, "r", encoding="utf-8") as f:
            template = f.read()
    except OSError as e:
        print(f"Cannot read {EXAMPLE}: {e}", file=sys.stderr)
        return 2

    out = os.path.abspath(args.out)
    if os.path.exists(out) and not args.yes:
        print(f"{os.path.relpath(out, ROOT)} already exists.")
        if not yes_no("Overwrite it (a backup is kept as config.h.bak)?", default=False):
            print("Nothing changed.")
            return 0

    try:
        values = build_values(args)
        text = apply_values(template, values)
    except ConfigError as e:
        print(f"Error: {e}", file=sys.stderr)
        return 1

    if os.path.exists(out):
        try:
            os.replace(out, out + ".bak")
        except OSError:
            pass
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    try:
        os.chmod(out, 0o600)
    except OSError:
        pass

    try:
        shown_out = os.path.relpath(out, ROOT)
    except ValueError:
        shown_out = out
    print(f"\nWrote {shown_out}  (private - it is listed in .gitignore).")
    if "WIFI_SSID" not in values:
        print("No Wi-Fi given: after flashing, join the 'ESP32CAM-Robot' hotspot and open http://192.168.4.1/")
    print("Next:  build + flash with  python3 robot.py build  /  flash-cam  /  flash-nano  (Windows: robot <cmd>)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
