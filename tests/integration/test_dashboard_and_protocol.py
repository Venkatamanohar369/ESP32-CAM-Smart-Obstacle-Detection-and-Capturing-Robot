import os
import unittest

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))


class TestDashboardAndHttpIntegration(unittest.TestCase):
    def test_dashboard_html_contains_required_controls_and_no_cloud_deps(self):
        path = os.path.join(REPO_ROOT, "software", "web_dashboard", "index.html")
        with open(path, "r", encoding="utf-8") as f:
            html = f.read()
        for required in [
            "LIVE STREAM", "CAPTURED IMAGE", "CAPTURED IMAGE GALLERY",
            'data-dir="F"', 'data-dir="L"', 'data-dir="S"', 'data-dir="R"', 'data-dir="B"',
            "Ultrasonic Distance", "PIR Motion", "OBSTACLE EMERGENCY STOP ACTIVE",
            "/api/status", "/api/move", "/api/capture", "/api/photo", ":81/stream",
        ]:
            self.assertIn(required, html)
        self.assertNotIn("https://cdn.", html)
        self.assertNotIn("http://cdn.", html)

    def test_webserver_validates_inputs(self):
        path = os.path.join(REPO_ROOT, "firmware", "esp32cam", "include", "web_server.h")
        with open(path, "r", encoding="utf-8") as f:
            srv = f.read()
        for ep in ['"/"', '"/api/status"', '"/api/move"', '"/api/capture"', '"/api/buzzer"', '"/api/flash"', '"/api/photo"', '"/stream"']:
            self.assertIn(ep, srv)
        self.assertIn("HTTPD_400_BAD_REQUEST", srv)
        self.assertIn("HTTPD_404_NOT_FOUND", srv)
        self.assertIn("parseIntParam", srv)
        self.assertIn("dirBuf[1] != '\\0'", srv)
        self.assertIn("appendJsonEscaped", srv)
        self.assertIn("X-Content-Type-Options", srv)
        self.assertIn("sendJsonOk", srv)
        self.assertIn('\\"ctrlOnline\\"', srv)

    def test_dashboard_has_no_dom_xss_sinks(self):
        path = os.path.join(REPO_ROOT, "software", "web_dashboard", "index.html")
        with open(path, "r", encoding="utf-8") as f:
            html = f.read()
        for sink in ["innerHTML", "outerHTML", "document.write", "insertAdjacentHTML", "eval("]:
            self.assertNotIn(sink, html)
        self.assertIn("textContent", html)
        self.assertIn("Number.isInteger", html)

    def test_telegram_uses_tls_and_placeholder_guard(self):
        path = os.path.join(REPO_ROOT, "firmware", "esp32cam", "include", "telegram_notifier.h")
        with open(path, "r", encoding="utf-8") as f:
            tg = f.read()
        self.assertIn("WiFiClientSecure", tg)
        self.assertIn("setCACert(TELEGRAM_ROOT_CA)", tg)
        self.assertIn("YOUR_TELEGRAM_BOT_TOKEN", tg)
        self.assertIn("multipart/form-data", tg)
        self.assertIn("timeoutSec > 0 ? timeoutSec : 1", tg)

    def test_telegram_check_rejects_injected_tokens(self):
        import subprocess
        import sys
        for bad_tok in ["123:bad/../getUpdates", "123456:short", "abc:123456789012345678901234567890"]:
            r = subprocess.run(
                [sys.executable, "-B", "scripts/telegram_check.py", "--token", bad_tok, "--chat", "12345"],
                cwd=REPO_ROOT,
                capture_output=True,
                text=True,
            )
            self.assertEqual(r.returncode, 2, bad_tok)
            self.assertIn("Invalid Telegram bot token format", r.stdout)


if __name__ == "__main__":
    unittest.main()
