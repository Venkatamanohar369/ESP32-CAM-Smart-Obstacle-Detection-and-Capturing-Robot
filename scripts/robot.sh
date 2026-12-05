#!/usr/bin/env bash
# ESP32-CAM Smart Obstacle Detection & Capturing Robot - one-stop helper (Linux / macOS / WSL / Git-Bash)
#
#   ./scripts/robot.sh setup            install PlatformIO into a private virtualenv (.pio-venv)
#   ./scripts/robot.sh config           create config/config.h (Wi-Fi, Telegram, hardware options)
#   ./scripts/robot.sh build [cam|nano|all]
#   ./scripts/robot.sh flash-cam  [PORT]
#   ./scripts/robot.sh flash-nano [PORT] [--old-bootloader]
#   ./scripts/robot.sh monitor-cam  [PORT]     serial monitor (shows the dashboard IP)
#   ./scripts/robot.sh monitor-nano [PORT]
#   ./scripts/robot.sh find             find the robot on your network
#   ./scripts/robot.sh telegram-test    send a test message with your bot
#   ./scripts/robot.sh telegram-chat    list chat ids that talked to your bot
#   ./scripts/robot.sh test             run the automated tests
#   ./scripts/robot.sh doctor           check your setup and explain what is missing
#   ./scripts/robot.sh clean            delete build output
#
# Add --yes to skip the safety questions.
set -euo pipefail

SELF="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/$(basename "${BASH_SOURCE[0]}")"
ROOT="$(cd "$(dirname "$SELF")/.." && pwd)"
cd "$ROOT"
VENV="$ROOT/.pio-venv"
YES=0

say()  { printf '\033[1;34m==>\033[0m %s\n' "$*"; }
ok()   { printf '\033[1;32m OK \033[0m %s\n' "$*"; }
warn() { printf '\033[1;33mWARN\033[0m %s\n' "$*" >&2; }
die()  { printf '\033[1;31mERROR\033[0m %s\n' "$*" >&2; exit 1; }

find_python() {
  for p in python3 python; do
    if command -v "$p" >/dev/null 2>&1 && "$p" -c 'import sys; sys.exit(0 if sys.version_info >= (3,8) else 1)' 2>/dev/null; then
      echo "$p"; return 0
    fi
  done
  return 1
}

pio_cmd() {
  if [ -x "$VENV/bin/pio" ]; then echo "$VENV/bin/pio"
  elif [ -x "$VENV/Scripts/pio.exe" ]; then echo "$VENV/Scripts/pio.exe"   # Git-Bash on Windows
  elif command -v pio >/dev/null 2>&1; then command -v pio
  elif command -v platformio >/dev/null 2>&1; then command -v platformio
  else return 1; fi
}

need_pio() { PIO="$(pio_cmd)" || die "PlatformIO not installed. Run:  ./scripts/robot.sh setup"; }

confirm() {  # confirm "question"
  [ "$YES" = 1 ] && return 0
  read -r -p "$1 [y/N] " a
  case "$a" in y|Y|yes|YES) return 0 ;; *) return 1 ;; esac
}

cmd_setup() {
  local PY; PY="$(find_python)" || die "Python 3.8+ is required. Install it from https://www.python.org/downloads/ (Linux: sudo apt install python3 python3-venv)"
  if pio_cmd >/dev/null 2>&1; then ok "PlatformIO already available: $(pio_cmd)"; return 0; fi
  say "Creating virtualenv in .pio-venv ..."
  "$PY" -m venv "$VENV" || die "Could not create a virtualenv. On Debian/Ubuntu: sudo apt install python3-venv"
  local VPY="$VENV/bin/python"; [ -x "$VPY" ] || VPY="$VENV/Scripts/python.exe"
  say "Installing PlatformIO (needs internet, ~1-2 minutes) ..."
  "$VPY" -m pip install --upgrade pip >/dev/null
  "$VPY" -m pip install "platformio>=6.1,<7"
  ok "PlatformIO installed. The first build downloads the ESP32 and AVR toolchains (~1 GB, once)."
  if [ "$(uname -s)" = "Linux" ] && ! id -nG | tr ' ' '\n' | grep -qxE 'dialout|uucp'; then
    warn "Linux: your user is not in the 'dialout' group, so USB flashing may say 'permission denied'."
    warn "      Fix:  sudo usermod -aG dialout \$USER   then log out and back in."
  fi
  [ -f config/config.h ] || say "Next step:  ./scripts/robot.sh config"
}

cmd_config() { "$(find_python)" scripts/make_config.py "$@"; }

cmd_build() {
  need_pio
  local which="${1:-all}"
  [ -f config/config.h ] || warn "config/config.h missing - building with placeholders. Run: ./scripts/robot.sh config"
  "$(find_python)" scripts/sync_dashboard.py --check || "$(find_python)" scripts/sync_dashboard.py
  case "$which" in
    cam)  "$PIO" run -e esp32cam ;;
    nano) "$PIO" run -e nanoatmega328 ;;
    all)  "$PIO" run ;;
    *) die "build target must be cam, nano or all" ;;
  esac
}

cmd_flash_cam() {
  need_pio
  local port="${1:-}"
  echo "Flashing the ESP32-CAM. Before you continue:"
  echo "  * dock the ESP32-CAM on the ESP32-CAM-MB board and connect it via USB"
  echo "  * disconnect the robot's 12V supply and the 5V buck rail from the ESP32-CAM"
  confirm "Power from the robot is disconnected?" || die "Aborted."
  [ -f config/config.h ] || warn "config/config.h missing - flashing placeholders (robot will start its own hotspot)."
  "$(find_python)" scripts/sync_dashboard.py --check || "$(find_python)" scripts/sync_dashboard.py
  local args=(run -e esp32cam -t upload)
  [ -n "$port" ] && args+=(--upload-port "$port")
  "$PIO" "${args[@]}"
  ok "Done. Open the serial monitor to see the IP:  ./scripts/robot.sh monitor-cam"
  echo "     (if upload hangs at 'Connecting...': hold IO0 (BOOT), tap RST, release IO0)"
}

cmd_flash_nano() {
  need_pio
  local port="" env="nanoatmega328"
  for a in "$@"; do
    case "$a" in
      --old-bootloader) env="nanoatmega328" ;;
      --new-bootloader) env="nanoatmega328new" ;;
      *) port="$a" ;;
    esac
  done
  echo "Flashing the Arduino Nano ($env). Before you continue:"
  echo "  * unplug the 5V buck-converter wire from the Nano 5V pin (never USB + buck together!)"
  echo "  * disconnect the 12V supply"
  confirm "Nano is powered ONLY from USB now?" || die "Aborted."
  local args=(run -e "$env" -t upload)
  [ -n "$port" ] && args+=(--upload-port "$port")
  if ! "$PIO" "${args[@]}"; then
    warn "Upload failed. Nano clones come with two bootloaders - try the other one:"
    warn "  ./scripts/robot.sh flash-nano --new-bootloader     (or without it for the old one)"
    exit 1
  fi
  ok "Nano flashed. Reconnect the buck rail ONLY after unplugging USB."
}

cmd_monitor() {
  need_pio
  local port="${1:-}"
  local args=(device monitor -b 115200)
  [ -n "$port" ] && args+=(-p "$port")
  "$PIO" "${args[@]}"
}

cmd_test() {
  local PY; PY="$(find_python)" || die "Python 3.8+ required"
  "$PY" -B -m unittest discover -s tests -p "test_*.py" -v
}

cmd_doctor() {
  local bad=0
  say "Checking your setup"
  if PY="$(find_python)"; then ok "Python: $($PY --version 2>&1)"; else warn "Python 3.8+ missing"; bad=1; fi
  if PIO="$(pio_cmd)"; then ok "PlatformIO: $("$PIO" --version 2>&1 | head -1)"; else warn "PlatformIO missing -> ./scripts/robot.sh setup"; bad=1; fi
  if [ -f config/config.h ]; then
    ok "config/config.h exists"
    grep -q 'YOUR_WIFI_SSID' config/config.h && warn "config.h still has the placeholder Wi-Fi name (robot will use its own hotspot)"
    grep -q 'TELEGRAM_ENABLED *true' config/config.h && ok "Telegram enabled" || echo "     Telegram alerts are disabled (optional)."
  else
    warn "config/config.h missing -> ./scripts/robot.sh config"; bad=1
  fi
  "${PY:-python3}" scripts/sync_dashboard.py --check >/dev/null 2>&1 && ok "web_dashboard.h matches index.html" || warn "web_dashboard.h is stale -> python3 scripts/sync_dashboard.py"
  if [ -n "${PIO:-}" ]; then
    local devs; devs="$("$PIO" device list 2>/dev/null | grep -E '^(/dev/|COM)' || true)"
    if [ -n "$devs" ]; then ok "Serial ports found:"; echo "$devs" | sed 's/^/       /'; else warn "No USB serial ports found. Plug in the board / try another cable (many cables are charge-only)."; fi
  fi
  if [ "$(uname -s)" = "Linux" ] && ! id -nG | tr ' ' '\n' | grep -qxE 'dialout|uucp'; then
    warn "Linux: add yourself to 'dialout':  sudo usermod -aG dialout \$USER  (then log out/in)"
  fi
  [ "$bad" = 0 ] && ok "Looks good." || { warn "Fix the items above and run doctor again."; return 1; }
}

cmd_clean() { rm -rf .pio; ok "Removed .pio build output"; }

usage() { sed -n '2,20p' "$SELF" | sed 's/^# \{0,1\}//'; }

args=()
for a in "$@"; do if [ "$a" = "--yes" ] || [ "$a" = "-y" ]; then YES=1; else args+=("$a"); fi; done
set -- ${args[@]+"${args[@]}"}
cmd="${1:-help}"; shift || true

case "$cmd" in
  setup)         cmd_setup ;;
  config)        if [ "$YES" = 1 ]; then cmd_config --yes "$@"; else cmd_config "$@"; fi ;;
  build)         cmd_build "$@" ;;
  flash-cam)     cmd_flash_cam "$@" ;;
  flash-nano)    cmd_flash_nano "$@" ;;
  monitor-cam|monitor-nano|monitor) cmd_monitor "$@" ;;
  find)          "$(find_python)" scripts/find_robot.py "$@" ;;
  telegram-test) "$(find_python)" scripts/telegram_check.py "$@" ;;
  telegram-chat) "$(find_python)" scripts/telegram_check.py --find-chat-id "$@" ;;
  test)          cmd_test ;;
  doctor)        cmd_doctor ;;
  clean)         cmd_clean ;;
  help|-h|--help) usage ;;
  *) usage; die "unknown command: $cmd" ;;
esac
