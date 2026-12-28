#!/usr/bin/env python3
"""ESP32-CAM Smart Obstacle Detection & Capturing Robot - unified CLI & launcher.

Works on Windows, macOS, and Linux using only the Python 3.8+ standard library.

Usage:
  python3 robot.py                  # Interactive quick-start menu
  python3 robot.py setup            # Install PlatformIO into .pio-venv
  python3 robot.py config           # Interactive Wi-Fi / Telegram / hardware setup
  python3 robot.py build [target]   # Compile firmware: v1 (default), cam, dev, nano, v2, all
  python3 robot.py flash-cam [PORT] # Flash ESP32-CAM via USB (V1 & V2)
  python3 robot.py flash-dev [PORT] # Flash ESP32 Dev Board via USB (V1 primary)
  python3 robot.py flash-nano [PORT] [--new-bootloader]  # Flash Arduino Nano (optional V2)
  python3 robot.py open [--host IP] # Find robot on Wi-Fi & open web interface
  python3 robot.py find [--host IP] # Print robot address & status
  python3 robot.py monitor [PORT]   # Serial monitor at 115200 baud
  python3 robot.py telegram-chat    # List chat IDs that messaged your bot
  python3 robot.py telegram-test    # Send a Telegram test message
  python3 robot.py test             # Run automated Python + native C++ tests
  python3 robot.py doctor           # Check Python, PlatformIO, config & USB ports
  python3 robot.py clean            # Remove .pio build output

Add --yes (-y) to skip safety confirmation prompts.
"""
import os
import re
import shutil
import subprocess
import sys
import webbrowser

ROOT = os.path.dirname(os.path.abspath(__file__))
VENV = os.path.join(ROOT, ".pio-venv")


def say(msg: str) -> None:
    print(f"==> {msg}")


def ok(msg: str) -> None:
    print(f" OK  {msg}")


def warn(msg: str) -> None:
    print(f"WARN {msg}", file=sys.stderr)


def die(msg: str, code: int = 1) -> int:
    print(f"ERROR {msg}", file=sys.stderr)
    return code


def run_py(script_rel: str, args=None) -> int:
    cmd = [sys.executable, os.path.join(ROOT, script_rel)] + list(args or [])
    return subprocess.run(cmd, cwd=ROOT).returncode


def venv_python() -> str:
    for rel in (os.path.join("Scripts", "python.exe"), os.path.join("bin", "python")):
        p = os.path.join(VENV, rel)
        if os.path.isfile(p):
            return p
    return ""


def find_pio() -> str:
    for rel in (os.path.join("Scripts", "pio.exe"), os.path.join("bin", "pio")):
        p = os.path.join(VENV, rel)
        if os.path.isfile(p):
            return p
    return shutil.which("pio") or shutil.which("platformio") or ""


def confirm(question: str, yes: bool = False) -> bool:
    if yes:
        return True
    try:
        ans = input(f"{question} [y/N] ").strip().lower()
    except EOFError:
        return False
    return ans in ("y", "yes")


def sync_dashboard() -> int:
    check = subprocess.run(
        [sys.executable, os.path.join(ROOT, "scripts", "sync_dashboard.py"), "--check"],
        cwd=ROOT,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )
    if check.returncode == 0:
        return 0
    return run_py(os.path.join("scripts", "sync_dashboard.py"))


def check_linux_serial_group() -> None:
    if not sys.platform.startswith("linux"):
        return
    try:
        import grp
        names = {grp.getgrgid(g).gr_name for g in os.getgroups()}
    except Exception:
        return
    if not names & {"dialout", "uucp"}:
        warn("Linux: your user is not in the 'dialout' group, so USB flashing may say 'permission denied'.")
        warn("      Fix:  sudo usermod -aG dialout $USER   then log out and back in.")


def cmd_setup() -> int:
    if sys.version_info < (3, 8):
        return die("Python 3.8+ is required: https://www.python.org/downloads/")
    existing = find_pio()
    if existing:
        ok(f"PlatformIO already available: {existing}")
        return 0
    say("Creating virtualenv in .pio-venv ...")
    r = subprocess.run([sys.executable, "-m", "venv", VENV], cwd=ROOT)
    if r.returncode != 0:
        return die("Could not create virtualenv. On Debian/Ubuntu: sudo apt install python3-venv")
    vpy = venv_python()
    if not vpy:
        return die("Virtualenv created, but its Python executable was not found.")
    say("Installing PlatformIO (needs internet, ~1-2 minutes) ...")
    subprocess.run([vpy, "-m", "pip", "install", "--upgrade", "pip"], cwd=ROOT, stdout=subprocess.DEVNULL)
    r = subprocess.run([vpy, "-m", "pip", "install", "platformio>=6.1,<7"], cwd=ROOT)
    if r.returncode != 0:
        return die("pip install platformio failed.")
    ok("PlatformIO installed. The first build downloads the ESP32 toolchain (~1 GB, once).")
    check_linux_serial_group()
    if not os.path.exists(os.path.join(ROOT, "config", "config.h")):
        say("Next step:  config")
    return 0


def cmd_build(rest, yes: bool = False) -> int:
    pio = find_pio()
    if not pio:
        return die("PlatformIO not installed. Run: setup")
    if not os.path.exists(os.path.join(ROOT, "config", "config.h")):
        warn("config/config.h missing - building with placeholders. Run: config")
    if sync_dashboard() != 0:
        return 1
    target = rest[0] if rest else "v1"
    env_map = {
        "v1": [],  # default_envs = esp32cam, esp32dev
        "cam": ["-e", "esp32cam"],
        "dev": ["-e", "esp32dev"],
        "nano": ["-e", "nanoatmega328"],
        "v2": ["-e", "esp32cam", "-e", "nanoatmega328"],
        "all": ["-e", "esp32cam", "-e", "esp32dev", "-e", "nanoatmega328"],
    }
    if target not in env_map:
        return die("build target must be v1, cam, dev, nano, v2, or all")
    return subprocess.run([pio, "run"] + env_map[target], cwd=ROOT).returncode


def parse_port_arg(rest, allow_bootloader_flags: bool = False):
    env = "nanoatmega328"
    port = None
    i = 0
    while i < len(rest):
        arg = rest[i]
        if allow_bootloader_flags and arg == "--new-bootloader":
            env = "nanoatmega328new"
        elif allow_bootloader_flags and arg == "--old-bootloader":
            env = "nanoatmega328"
        elif arg == "--port" and i + 1 < len(rest):
            port = rest[i + 1]
            i += 1
        elif arg.startswith("-"):
            raise ValueError(f"Unknown option: {arg}")
        else:
            port = arg
        i += 1
    return env, port


def cmd_flash_cam(rest, yes: bool = False) -> int:
    pio = find_pio()
    if not pio:
        return die("PlatformIO not installed. Run: setup")
    try:
        _, port = parse_port_arg(rest)
    except ValueError as e:
        return die(str(e))
    print("Flashing the ESP32-CAM. Before you continue:")
    print("  * Dock the ESP32-CAM on the ESP32-CAM-MB board and connect via USB")
    print("  * Disconnect the robot's 12V supply and the 5V buck rail from the ESP32-CAM")
    if not confirm("Power from the robot is disconnected?", yes=yes):
        return die("Aborted.")
    if not os.path.exists(os.path.join(ROOT, "config", "config.h")):
        warn("config/config.h missing - flashing placeholders (robot will start its own hotspot).")
    if sync_dashboard() != 0:
        return 1
    cmd = [pio, "run", "-e", "esp32cam", "-t", "upload"]
    if port:
        cmd += ["--upload-port", port]
    rc = subprocess.run(cmd, cwd=ROOT).returncode
    if rc != 0:
        warn('If upload hangs at "Connecting...": hold IO0 (BOOT), tap RST, release IO0. Check CH340 driver.')
        return rc
    ok("ESP32-CAM flashed. Next: run 'open' (or 'monitor' to see the IP address).")
    return 0


def cmd_flash_dev(rest, yes: bool = False) -> int:
    pio = find_pio()
    if not pio:
        return die("PlatformIO not installed. Run: setup")
    try:
        _, port = parse_port_arg(rest)
    except ValueError as e:
        return die(str(e))
    print("Flashing the ESP32 Dev Board (V1 controller). Before you continue:")
    print("  * Unplug the 5V buck-converter wire from the ESP32 Dev Board 5V/VIN pin")
    print("  * Disconnect the robot's 12V supply")
    if not confirm("ESP32 Dev Board is powered ONLY from USB now?", yes=yes):
        return die("Aborted.")
    cmd = [pio, "run", "-e", "esp32dev", "-t", "upload"]
    if port:
        cmd += ["--upload-port", port]
    rc = subprocess.run(cmd, cwd=ROOT).returncode
    if rc != 0:
        warn('If upload hangs at "Connecting...": hold BOOT, tap EN/RST, release BOOT. Check USB driver (CP2102/CH340).')
        return rc
    ok("ESP32 Dev Board flashed. Reconnect the 5V buck rail ONLY after unplugging USB.")
    return 0


def cmd_flash_nano(rest, yes: bool = False) -> int:
    pio = find_pio()
    if not pio:
        return die("PlatformIO not installed. Run: setup")
    try:
        env, port = parse_port_arg(rest, allow_bootloader_flags=True)
    except ValueError as e:
        return die(str(e))
    print(f"Flashing the Arduino Nano ({env}, optional V2). Before you continue:")
    print("  * Unplug the 5V buck-converter wire from the Nano 5V pin (never USB + buck together!)")
    print("  * Disconnect the 12V supply")
    if not confirm("Nano is powered ONLY from USB now?", yes=yes):
        return die("Aborted.")
    cmd = [pio, "run", "-e", env, "-t", "upload"]
    if port:
        cmd += ["--upload-port", port]
    rc = subprocess.run(cmd, cwd=ROOT).returncode
    if rc != 0:
        warn("Upload failed. Nano clones use one of two bootloaders: retry with --new-bootloader (or without it).")
        return rc
    ok("Nano flashed. Reconnect the 5V buck rail ONLY after unplugging USB.")
    return 0


def cmd_monitor(rest) -> int:
    pio = find_pio()
    if not pio:
        return die("PlatformIO not installed. Run: setup")
    cmd = [pio, "device", "monitor", "-b", "115200"]
    if rest and rest[0]:
        cmd += ["-p", rest[0]]
    return subprocess.run(cmd, cwd=ROOT).returncode


def cmd_open(rest) -> int:
    host_arg = None
    i = 0
    while i < len(rest):
        if rest[i] == "--host" and i + 1 < len(rest):
            host_arg = rest[i + 1]
            i += 2
        elif not rest[i].startswith("-"):
            host_arg = rest[i]
            i += 1
        else:
            return die(f"Unknown option for open: {rest[i]}")

    if ROOT not in sys.path:
        sys.path.insert(0, ROOT)
    from scripts import find_robot

    host, st = find_robot.discover(host_arg)
    if not st:
        warn("Robot not found on Wi-Fi or 192.168.4.1.")
        print("  * Check it is powered on and on the same 2.4 GHz Wi-Fi.")
        print("  * Or join the robot's hotspot 'ESP32CAM-Robot' and open http://192.168.4.1/")
        return 1
    find_robot.report(host, st)
    url = f"http://{host}/"
    say(f"Opening dashboard: {url}")
    if not webbrowser.open(url):
        print(f"Open this URL in your browser: {url}")
    return 0


def cmd_doctor() -> int:
    say("Checking your setup")
    bad = False
    if sys.version_info >= (3, 8):
        ok(f"Python {sys.version.split()[0]}")
    else:
        warn("Python 3.8+ missing")
        bad = True

    pio = find_pio()
    if pio:
        ver = subprocess.run([pio, "--version"], cwd=ROOT, capture_output=True, text=True)
        line = (ver.stdout or "").strip().splitlines()[0] if ver.returncode == 0 else pio
        ok(f"PlatformIO: {line}")
    else:
        warn("PlatformIO missing -> run: setup")
        bad = True

    cfg = os.path.join(ROOT, "config", "config.h")
    if os.path.exists(cfg):
        ok("config/config.h exists")
        with open(cfg, encoding="utf-8") as fh:
            text = fh.read()
        if "YOUR_WIFI_SSID" in text:
            warn("config.h still has the placeholder Wi-Fi name (robot will use its own hotspot)")
        if re.search(r"#define\s+TELEGRAM_ENABLED\s+true\b", text):
            ok("Telegram enabled")
        else:
            print("     Telegram alerts are disabled (optional).")
    else:
        warn("config/config.h missing -> run: config")
        bad = True

    chk = subprocess.run(
        [sys.executable, os.path.join(ROOT, "scripts", "sync_dashboard.py"), "--check"],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    if chk.returncode == 0:
        ok("web_dashboard.h matches index.html")
    else:
        warn("web_dashboard.h is stale -> python3 scripts/sync_dashboard.py")

    if pio:
        devs = subprocess.run([pio, "device", "list"], cwd=ROOT, capture_output=True, text=True)
        ports = [ln for ln in (devs.stdout or "").splitlines() if ln.startswith(("/dev/", "COM"))]
        if ports:
            ok("Serial ports found:")
            for p in ports:
                print(f"       {p}")
        else:
            warn("No USB serial ports found. Use a DATA USB cable (not charge-only) and check CH340 driver.")

    check_linux_serial_group()
    if bad:
        warn("Fix the items above and run doctor again.")
        return 1
    ok("Looks good.")
    return 0


def cmd_clean() -> int:
    pio_dir = os.path.join(ROOT, ".pio")
    if os.path.exists(pio_dir):
        shutil.rmtree(pio_dir)
    ok("Removed .pio build output")
    return 0


def dispatch(cmd: str, rest, yes: bool = False) -> int:
    if cmd in ("help", "-h", "--help"):
        print(__doc__.strip())
        return 0
    if cmd == "setup":
        return cmd_setup()
    if cmd == "config":
        args = (["--yes"] if yes else []) + list(rest)
        return run_py(os.path.join("scripts", "make_config.py"), args)
    if cmd == "build":
        return cmd_build(rest, yes=yes)
    if cmd == "flash-cam":
        return cmd_flash_cam(rest, yes=yes)
    if cmd == "flash-dev":
        return cmd_flash_dev(rest, yes=yes)
    if cmd == "flash-nano":
        return cmd_flash_nano(rest, yes=yes)
    if cmd in ("monitor", "monitor-cam", "monitor-dev", "monitor-nano"):
        return cmd_monitor(rest)
    if cmd == "find":
        return run_py(os.path.join("scripts", "find_robot.py"), rest)
    if cmd == "open":
        return cmd_open(rest)
    if cmd == "telegram-test":
        return run_py(os.path.join("scripts", "telegram_check.py"), rest)
    if cmd == "telegram-chat":
        return run_py(os.path.join("scripts", "telegram_check.py"), ["--find-chat-id"] + list(rest))
    if cmd == "test":
        return subprocess.run(
            [sys.executable, "-B", "-m", "unittest", "discover", "-s", "tests", "-p", "test_*.py", "-v"],
            cwd=ROOT,
        ).returncode
    if cmd == "doctor":
        return cmd_doctor()
    if cmd == "clean":
        return cmd_clean()
    print(__doc__.strip(), file=sys.stderr)
    return die(f"unknown command: {cmd}")


def interactive_menu() -> int:
    while True:
        print("\n============================================================")
        print("  ESP32-CAM Smart Obstacle Detection & Capturing Robot")
        print("============================================================")
        print("  1) setup       Install PlatformIO (once)")
        print("  2) config      Configure Wi-Fi, Telegram & hardware options")
        print("  3) build       Compile V1 firmwares (ESP32-CAM + ESP32 Dev Board)")
        print("  4) flash-cam   Flash ESP32-CAM via USB")
        print("  5) flash-dev   Flash ESP32 Dev Board via USB (V1 primary)")
        print("  6) flash-nano  Flash Arduino Nano via USB (optional V2)")
        print("  7) open        Find robot & open web dashboard in browser")
        print("  8) monitor     Serial monitor (115200 baud)")
        print("  9) doctor      Check setup & USB ports")
        print("  t) test        Run automated tests")
        print("  0) exit")
        try:
            choice = input("\nSelect an option [0-9/t]: ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            return 0
        if choice == "0" or choice.lower() in ("q", "quit", "exit"):
            return 0
        if choice == "1":
            dispatch("setup", [])
        elif choice == "2":
            dispatch("config", [])
        elif choice == "3":
            dispatch("build", [])
        elif choice == "4":
            port = input("Serial port (blank = auto-detect, e.g. COM5 or /dev/ttyUSB0): ").strip()
            dispatch("flash-cam", [port] if port else [])
        elif choice == "5":
            port = input("Serial port (blank = auto-detect, e.g. COM6 or /dev/ttyUSB1): ").strip()
            dispatch("flash-dev", [port] if port else [])
        elif choice == "6":
            port = input("Serial port (blank = auto-detect, e.g. COM6 or /dev/ttyUSB1): ").strip()
            new_bl = confirm("Use --new-bootloader (try if default upload fails)?")
            args = ([port] if port else []) + (["--new-bootloader"] if new_bl else [])
            dispatch("flash-nano", args)
        elif choice == "7":
            dispatch("open", [])
        elif choice == "8":
            port = input("Serial port (blank = auto-detect): ").strip()
            dispatch("monitor", [port] if port else [])
        elif choice == "9":
            dispatch("doctor", [])
        elif choice.lower() == "t":
            dispatch("test", [])
        else:
            warn(f"Invalid choice: {choice}")


def main(argv=None) -> int:
    raw = list(sys.argv[1:] if argv is None else argv)
    yes = False
    args = []
    for a in raw:
        if a in ("--yes", "-y", "-Yes"):
            yes = True
        else:
            args.append(a)

    try:
        if not args:
            if sys.stdin.isatty():
                return interactive_menu()
            print(__doc__.strip())
            return 0
        return dispatch(args[0], args[1:], yes=yes)
    except KeyboardInterrupt:
        print("\nInterrupted.")
        return 130


if __name__ == "__main__":
    sys.exit(main())
