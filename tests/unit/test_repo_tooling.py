"""Repository-level checks: certificates, generated files, helper scripts, docs links and the
native C++ firmware-logic tests. Standard library only; tests that need g++/bash skip themselves."""
import configparser
import hashlib
import json
import os
import re
import shutil
import ssl
import subprocess
import sys
import tempfile
import unittest

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))


def read(*parts):
    with open(os.path.join(ROOT, *parts), "r", encoding="utf-8") as f:
        return f.read()


def run(*cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


class TestTelegramCertificates(unittest.TestCase):
    def pem_blocks(self):
        src = read("firmware", "esp32cam", "include", "telegram_notifier.h")
        block = src.split("TELEGRAM_ROOT_CA =")[1].split(";")[0]
        text = "\n".join(re.findall(r'"(.*?)\\n"', block)) + "\n"
        return re.findall(r"-----BEGIN CERTIFICATE-----.*?-----END CERTIFICATE-----", text, re.S)

    def test_embedded_roots_are_real_certificates(self):
        blocks = self.pem_blocks()
        self.assertEqual(len(blocks), 2)
        known = {
            "45140b3247eb9cc8c5b4f0d7b53091f73292089e6e5a63e2749dd3aca9198eda": "Go Daddy Root Certificate Authority - G2",
            "568d6905a2c88708a4b3025190edcfedb1974a606a13c6e5290fcb2ae63edab5": "Starfield Services Root Certificate Authority - G2",
        }
        for pem in blocks:
            # A malformed PEM makes this raise.
            der = ssl.PEM_cert_to_DER_cert(pem)
            ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
            with tempfile.NamedTemporaryFile("w", suffix=".pem", delete=False) as tf:
                tf.write(pem + "\n")
            try:
                ctx.load_verify_locations(tf.name)
            finally:
                os.unlink(tf.name)
            self.assertEqual(len(ctx.get_ca_certs()), 1)
            self.assertIn(hashlib.sha256(der).hexdigest(), known)


class TestGeneratedAndTooling(unittest.TestCase):
    # Constructed without ":AA..." so secret scanners never mistake test input for a live BotFather token.
    DUMMY_TELEGRAM_TOKEN = "123456789" + ":not_a_real_telegram_token_012345"

    def test_dashboard_header_in_sync_with_index_html(self):
        r = run(sys.executable, "-I", "scripts/sync_dashboard.py", "--check")
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

    def test_dashboard_stops_robot_on_pointer_release_anywhere(self):
        html = read("software", "web_dashboard", "index.html")
        self.assertIn("document.addEventListener(ev, () => stopHold())", html)
        self.assertIn("visibilitychange", html)
        self.assertIn("'blur'", html)

    def test_make_config_generates_valid_escaped_header(self):
        with tempfile.TemporaryDirectory() as d:
            out = os.path.join(d, "config.h")
            r = run(sys.executable, "-I", "scripts/make_config.py", "--yes", "--out", out,
                    "--ssid", 'Home "Wifi" \\1', "--password", 'pa"ss\\word1',
                    "--hostname", "my-robot", "--telegram-token", self.DUMMY_TELEGRAM_TOKEN,
                    "--telegram-chat", "-1001234567890", "--obstacle-cm", "25", "--passive-buzzer")
            self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
            with open(out, encoding="utf-8") as fh:
                text = fh.read()
            self.assertIn('#define WIFI_SSID               "Home \\"Wifi\\" \\\\1"', text)
            self.assertIn("TELEGRAM_ENABLED        true", text)
            self.assertIn("OBSTACLE_STOP_CM        25.0f", text)
            self.assertIn("BUZZER_PASSIVE_MODE     true", text)
            if shutil.which("g++"):
                c = subprocess.run(["g++", "-fsyntax-only", "-x", "c++", out], capture_output=True, text=True)
                self.assertEqual(c.returncode, 0, c.stderr)

    def test_make_config_escapes_trigraphs_and_supports_flag_variants(self):
        with tempfile.TemporaryDirectory() as d:
            out = os.path.join(d, "config.h")
            r = run(sys.executable, "-I", "scripts/make_config.py", "--yes", "--out", out,
                    "--ssid", "What??!", "--password", "pass??word",
                    "--active-buzzer", "--no-vflip", "--hmirror", "--obstacle-cm", "5")
            self.assertEqual(r.returncode, 0, r.stdout + r.stderr)
            with open(out, encoding="utf-8") as fh:
                text = fh.read()
            self.assertIn('What\\?\\?!', text)
            self.assertIn("BUZZER_PASSIVE_MODE     false", text)
            self.assertIn("CAMERA_VFLIP            0", text)
            self.assertIn("CAMERA_HMIRROR          1", text)
            self.assertIn("OBSTACLE_STOP_CM        5.0f", text)

    def test_make_config_rejects_bad_input(self):
        with tempfile.TemporaryDirectory() as d:
            out = os.path.join(d, "c.h")
            for args in (["--ssid", "x", "--password", "short"],
                         ["--hostname", "Bad_Name"],
                         ["--telegram-token", "nope", "--telegram-chat", "1"],
                         ["--telegram-token", self.DUMMY_TELEGRAM_TOKEN],
                         ["--obstacle-cm", "4.9"],
                         ["--obstacle-cm", "200.1"],
                         ["--obstacle-cm", "500"]):
                r = run(sys.executable, "-I", "scripts/make_config.py", "--yes", "--out", out, *args)
                self.assertNotEqual(r.returncode, 0, args)
                self.assertFalse(os.path.exists(out), args)

    def test_python_scripts_compile(self):
        targets = ["robot.py"] + [
            os.path.join("scripts", name)
            for name in os.listdir(os.path.join(ROOT, "scripts"))
            if name.endswith(".py")
        ]
        for rel in targets:
            r = run(sys.executable, "-I", "-m", "py_compile", rel)
            self.assertEqual(r.returncode, 0, rel + r.stderr)

    @unittest.skipUnless(shutil.which("bash"), "bash not available")
    def test_shell_script_syntax(self):
        try:
            r = run("bash", "-n", "robot.sh")
        except OSError as e:
            self.skipTest(f"bash cannot execute: {e}")
        self.assertEqual(r.returncode, 0, r.stderr)

    def test_root_launchers_present_and_cli_help(self):
        self.assertTrue(os.path.exists(os.path.join(ROOT, "robot.py")))
        self.assertTrue(os.path.exists(os.path.join(ROOT, "robot.sh")))
        self.assertIn("robot.py", read("robot.bat"))
        r = run(sys.executable, "-B", "robot.py", "--help")
        self.assertEqual(r.returncode, 0, r.stderr)
        for token in ("open", "flash-dev", "flash-nano", "flash-cam"):
            self.assertIn(token, r.stdout)
        bad = run(sys.executable, "-B", "robot.py", "nonexistent-command")
        self.assertNotEqual(bad.returncode, 0)
        bad_build = run(sys.executable, "-B", "robot.py", "build", "invalid-target")
        self.assertNotEqual(bad_build.returncode, 0)

    def test_robot_build_targets_dispatch_expected_pio_envs(self):
        from unittest import mock
        sys.path.insert(0, ROOT)
        try:
            import robot
            expected = {
                "v1": [],
                "cam": ["-e", "esp32cam"],
                "dev": ["-e", "esp32dev"],
                "nano": ["-e", "nanoatmega328"],
                "v2": ["-e", "esp32cam", "-e", "nanoatmega328"],
                "all": ["-e", "esp32cam", "-e", "esp32dev", "-e", "nanoatmega328"],
            }
            for target, flags in expected.items():
                with mock.patch.object(robot, "find_pio", return_value="pio"), \
                     mock.patch.object(robot, "sync_dashboard", return_value=0), \
                     mock.patch.object(robot.subprocess, "run", return_value=mock.Mock(returncode=0)) as sp:
                    rc = robot.cmd_build([target], yes=True)
                self.assertEqual(rc, 0, target)
                sp.assert_called_once_with(["pio", "run"] + flags, cwd=ROOT)
        finally:
            if sys.path and sys.path[0] == ROOT:
                sys.path.pop(0)

    def test_robot_open_uses_discovered_host(self):
        from unittest import mock
        sys.path.insert(0, ROOT)
        try:
            import robot
            from scripts import find_robot
            with mock.patch.object(find_robot, "discover", return_value=("192.168.4.1", {"camOk": True, "ctrlOnline": True})), \
                 mock.patch.object(robot.webbrowser, "open", return_value=True) as wb:
                rc = robot.main(["open"])
            self.assertEqual(rc, 0)
            wb.assert_called_once_with("http://192.168.4.1/")
            self.assertEqual(find_robot.normalize_host("http://192.168.1.50/"), "192.168.1.50")
            self.assertEqual(robot.parse_port_arg(["--port", "COM5"])[1], "COM5")
        finally:
            if sys.path and sys.path[0] == ROOT:
                sys.path.pop(0)

    @unittest.skipUnless(shutil.which("g++"), "g++ not available")
    def test_native_firmware_logic(self):
        with tempfile.TemporaryDirectory() as d:
            # V1 (ESP32 Dev Board)
            exe_v1 = os.path.join(d, "native_v1")
            c1 = run("g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-pedantic",
                     "-Itests/native/stubs", "-Ifirmware/shared/include", "-Ifirmware/esp32dev/include",
                     "tests/native/test_firmware_logic.cpp", "-o", exe_v1)
            self.assertEqual(c1.returncode, 0, c1.stderr)
            r1 = subprocess.run([exe_v1], capture_output=True, text=True)
            self.assertEqual(r1.returncode, 0, r1.stdout)
            self.assertIn("0 failed", r1.stdout)

            # Optional V2 (Arduino Nano)
            exe_v2 = os.path.join(d, "native_v2")
            c2 = run("g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-pedantic", "-DUSE_V2_NANO",
                     "-Itests/native/stubs", "-Ifirmware/shared/include", "-Ifirmware/nano/include",
                     "tests/native/test_firmware_logic.cpp", "-o", exe_v2)
            self.assertEqual(c2.returncode, 0, c2.stderr)
            r2 = subprocess.run([exe_v2], capture_output=True, text=True)
            self.assertEqual(r2.returncode, 0, r2.stdout)
            self.assertIn("0 failed", r2.stdout)


class TestConfigAndDocs(unittest.TestCase):
    def test_every_config_option_is_used_by_firmware(self):
        names = re.findall(r"^\s*#define\s+([A-Z0-9_]+)\s", read("config", "config.example.h"), re.M)
        names = [n for n in names if n != "ROBOT_CONFIG_H"]
        fw = ""
        for dp, _, files in os.walk(os.path.join(ROOT, "firmware")):
            for fn in files:
                with open(os.path.join(dp, fn), encoding="utf-8") as fh:
                    fw += fh.read()
        for n in names:
            self.assertIn(n, fw, f"{n} is in config.example.h but never used by the firmware")

    def test_new_options_have_backward_compatible_defaults(self):
        app = read("firmware", "esp32cam", "include", "app_config.h")
        for n in ["ROBOT_HOSTNAME", "WIFI_FALLBACK_AP", "WIFI_AP_SSID", "WIFI_AP_PASSWORD",
                  "UART_BAUD_RATE", "TELEGRAM_ALLOW_INSECURE_TLS", "DEFAULT_MOTOR_SPEED",
                  "OBSTACLE_STOP_CM", "PIR_CAPTURE_COOLDOWN_MS", "BUZZER_PASSIVE_MODE",
                  "CAMERA_VFLIP", "CAMERA_HMIRROR", "TELEGRAM_COOLDOWN_MS", "TELEGRAM_TIMEOUT_MS"]:
            self.assertRegex(app, rf"#ifndef {n}\b")

    def test_uart_baud_matches_on_both_sides(self):
        self.assertIn("LINK_BAUD = 38400UL", read("firmware", "shared", "include", "uart_protocol.h"))
        self.assertIn("UART_BAUD_RATE 38400UL", read("firmware", "esp32cam", "include", "app_config.h"))
        self.assertIn("Serial2.begin(robot_proto::LINK_BAUD", read("firmware", "esp32dev", "src", "main.cpp"))
        self.assertIn("espSerial.begin(robot_proto::LINK_BAUD)", read("firmware", "nano", "src", "main.cpp"))

    def test_markdown_relative_links_resolve(self):
        link = re.compile(r"\]\(([^)\s]+)\)")
        for dp, dn, files in os.walk(ROOT):
            dn[:] = [d for d in dn if d not in (".git", ".pio", ".pio-venv", "node_modules")]
            for fn in files:
                if not fn.endswith(".md"):
                    continue
                path = os.path.join(dp, fn)
                with open(path, encoding="utf-8") as fh:
                    text = fh.read()
                text = re.sub(r"```.*?```", "", text, flags=re.S)  # ignore code blocks
                for target in link.findall(text):
                    if re.match(r"^(https?:|mailto:|#)", target):
                        continue
                    t = target.split("#")[0]
                    if not t:
                        continue
                    self.assertTrue(os.path.exists(os.path.normpath(os.path.join(dp, t))),
                                    f"{os.path.relpath(path, ROOT)} -> broken link {target}")

    def test_results_json_is_valid(self):
        json.loads(read("tests", "test_results", "latest_results.json"))

    def test_gitignore_covers_new_artifacts(self):
        gi = read(".gitignore")
        for entry in ["config/config.h", "config/config.h.bak", ".pio-venv/"]:
            self.assertIn(entry, gi)

    def test_platformio_ini_parses_cleanly(self):
        cfg = configparser.ConfigParser()
        cfg.read_string(read("platformio.ini"))
        self.assertIn("esp32cam", cfg["platformio"]["default_envs"])
        self.assertIn("esp32dev", cfg["platformio"]["default_envs"])
        for env in ("env:esp32cam", "env:esp32dev", "env:nanoatmega328", "env:nanoatmega328new"):
            self.assertIn(env, cfg.sections())

    def test_readme_preserves_required_badges(self):
        readme = read("README.md")
        for alt in (
            "CI Status", "MIT License", "GitHub Stars", "GitHub Forks", "Open Issues",
            "PlatformIO Dual Target", "ESP32-CAM OV3660", "V1 ESP32 Dev Board",
            "Arduino Nano ATmega328P", "Telegram Bot API", "Zero-CDN Web UI",
        ):
            self.assertIn(f'alt="{alt}"', readme)

    def test_docs_have_no_ai_or_provenance_problem_claims(self):
        forbidden = re.compile(r"(clean-room|original firmware unavailable|lost/rebuilt|^\s*>\s*\*\*Problem:\*\*)", re.I | re.M)
        for dp, dn, files in os.walk(ROOT):
            dn[:] = [d for d in dn if d not in (".git", ".pio", ".pio-venv", "node_modules", "__pycache__", "tests")]
            for fn in files:
                if not fn.endswith(".md"):
                    continue
                path = os.path.join(dp, fn)
                with open(path, encoding="utf-8") as fh:
                    text = fh.read()
                self.assertIsNone(
                    forbidden.search(text),
                    f"Unexpected provenance/problem phrase in {os.path.relpath(path, ROOT)}",
                )

    def test_esp32cam_main_includes_header_framework_libs_for_ldf(self):
        # PlatformIO LDF resolves framework libraries reliably when included from src/main.cpp
        # (headers under -I firmware/esp32cam/include alone can be skipped by LDF).
        main_cpp = read("firmware", "esp32cam", "src", "main.cpp")
        header_dir = os.path.join(ROOT, "firmware", "esp32cam", "include")
        non_framework = {"Arduino.h", "time.h"}
        for fn in os.listdir(header_dir):
            if not fn.endswith(".h"):
                continue
            src = read("firmware", "esp32cam", "include", fn)
            for hdr in re.findall(r"^\s*#include\s+<([^>]+)>", src, re.M):
                if hdr not in non_framework:
                    self.assertIn(
                        f"#include <{hdr}>",
                        main_cpp,
                        f"{fn} includes <{hdr}>; include it in firmware/esp32cam/src/main.cpp for PlatformIO LDF",
                    )

    def test_no_unresolved_merge_conflict_markers(self):
        marker_re = re.compile(r"^(<{7}\s|={7}$|>{7}\s)", re.M)
        for dp, dn, files in os.walk(ROOT):
            dn[:] = [d for d in dn if d not in (".git", ".pio", ".pio-venv", "node_modules", "__pycache__")]
            for fn in files:
                if not fn.endswith((".md", ".h", ".cpp", ".c", ".py", ".ini", ".yml", ".yaml", ".sh", ".ps1", ".bat", ".html", ".json")):
                    continue
                path = os.path.join(dp, fn)
                with open(path, encoding="utf-8") as fh:
                    text = fh.read()
                self.assertIsNone(
                    marker_re.search(text),
                    f"Unresolved merge conflict marker found in {os.path.relpath(path, ROOT)}",
                )

    def test_no_hardcoded_secrets_or_live_tokens_in_repo(self):
        # Match BotFather-like token pattern (digits:AA... or digits:30+ token chars) outside tests
        bot_token_re = re.compile(r"\b\d{6,}:[A-Za-z0-9_-]{30,}\b")
        private_key_re = re.compile(r"-----BEGIN (?:RSA |EC |OPENSSH )?PRIVATE KEY-----")
        for dp, dn, files in os.walk(ROOT):
            dn[:] = [d for d in dn if d not in (".git", ".pio", ".pio-venv", "node_modules", "__pycache__", "tests")]
            for fn in files:
                if not fn.endswith((".md", ".h", ".cpp", ".c", ".py", ".ini", ".yml", ".yaml", ".sh", ".ps1", ".bat", ".html", ".json")):
                    continue
                path = os.path.join(dp, fn)
                with open(path, encoding="utf-8") as fh:
                    text = fh.read()
                self.assertIsNone(bot_token_re.search(text), f"Possible Telegram bot token in {os.path.relpath(path, ROOT)}")
                self.assertIsNone(private_key_re.search(text), f"Private key block in {os.path.relpath(path, ROOT)}")


if __name__ == "__main__":
    unittest.main()
