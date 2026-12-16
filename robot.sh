#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
for py in python3 python; do
  if command -v "$py" >/dev/null 2>&1 && "$py" -c 'import sys; sys.exit(0 if sys.version_info >= (3,8) else 1)' 2>/dev/null; then
    exec "$py" "$ROOT/robot.py" "$@"
  fi
done
echo "ERROR: Python 3.8+ is required (Linux: sudo apt install python3 python3-venv)." >&2
exit 1
