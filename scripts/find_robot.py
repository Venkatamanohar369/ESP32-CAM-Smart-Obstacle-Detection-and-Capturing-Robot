#!/usr/bin/env python3
"""Find the robot on your Wi-Fi.

    python3 scripts/find_robot.py                # tries <hostname>.local, then scans your /24 network
    python3 scripts/find_robot.py --host 192.168.1.50

Only the Python standard library is used.
"""
import argparse
import concurrent.futures as cf
import json
import os
import re
import socket
import sys
import urllib.request

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))


def probe(host: str, timeout: float = 0.7):
    try:
        with urllib.request.urlopen(f"http://{host}/api/status", timeout=timeout) as r:
            data = json.load(r)
        if "camOk" in data and ("ctrlOnline" in data or "nanoOnline" in data):
            return data
    except Exception:
        pass
    return None


def default_hostname() -> str:
    cfg = os.path.join(ROOT, "config", "config.h")
    try:
        with open(cfg, encoding="utf-8") as f:
            m = re.search(r'#define\s+ROBOT_HOSTNAME\s+"([^"]+)"', f.read())
        if m:
            return m.group(1)
    except OSError:
        pass
    return "esp32cam-robot"


def local_prefix():
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    try:
        s.connect(("8.8.8.8", 80))
        ip = s.getsockname()[0]
    except OSError:
        return None
    finally:
        s.close()
    return ".".join(ip.split(".")[:3])


def report(host, st):
    ctrl_on = st.get("ctrlOnline", st.get("nanoOnline"))
    print(f"\nFOUND robot at  http://{host}/   (firmware {st.get('fw', '?')})")
    print(f"  camera: {'OK' if st.get('camOk') else 'ERROR'}   controller: {'online' if ctrl_on else 'OFFLINE'}"
          f"   wifi: {st.get('wifiRssi')} dBm")
    print(f"  live stream:  http://{host.split(':')[0]}:81/stream")


def normalize_host(host: str) -> str:
    h = host.strip()
    for prefix in ("http://", "https://"):
        if h.lower().startswith(prefix):
            h = h[len(prefix):]
            break
    return h.rstrip("/")


def discover(host_arg: str = None):
    """Return (host, status_dict) for the first reachable robot, or (None, None)."""
    clean_host = normalize_host(host_arg) if host_arg else None
    candidates = [clean_host] if clean_host else [f"{default_hostname()}.local", "192.168.4.1"]
    for h in candidates:
        st = probe(h, 2.0)
        if st:
            return h, st
    if host_arg:
        return None, None

    prefix = local_prefix()
    if not prefix:
        return None, None
    print(f"Scanning {prefix}.0/24 ... (takes ~10 s)")
    with cf.ThreadPoolExecutor(max_workers=64) as ex:
        futs = {ex.submit(probe, f"{prefix}.{i}"): f"{prefix}.{i}" for i in range(1, 255)}
        for fut in cf.as_completed(futs):
            st = fut.result()
            if st:
                return futs[fut], st
    return None, None


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--host", help="IP or name to test directly")
    args = ap.parse_args()

    host, st = discover(args.host)
    if st:
        report(host, st)
        return 0
    if args.host:
        print(f"No robot answered at {args.host}.")
        return 1
    if not local_prefix():
        print("Not on a network? Connect this computer to the same Wi-Fi as the robot.")
        return 1
    print("Robot not found. Check: powered? same 2.4 GHz Wi-Fi? read the Serial Monitor for the printed IP "
          "(python3 robot.py monitor). See docs/TROUBLESHOOTING.md")
    return 1


if __name__ == "__main__":
    sys.exit(main())
