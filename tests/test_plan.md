# Test Plan — ESP32-CAM Autonomous Surveillance Robot

## 1. Test Categories & Execution Scope
1. **Static Analysis & Secret Scanning (`tests/unit/test_robot_logic.py`):** Executed locally via Python `unittest`.
2. **Firmware Compilation (`pio run`):** Executed locally via PlatformIO Core `6.2.0` for `esp32cam` and `nanoatmega328` / `nanoatmega328new`.
3. **Software & Protocol Unit/Integration Tests (`tests/unit/`, `tests/integration/`):** Executed locally via Python `unittest` (verifies protocol framing, motor/sensor safety state machine invariants, web dashboard HTML/JS, HTTP validation, and Telegram multipart request construction).
4. **Native C++ tests (`tests/native/`):** compile and run the real shared/Nano headers on the PC with an Arduino stub (run automatically by the Python suite when `g++` exists).
5. **Physical Hardware Tests:** v1.0.0 user-verified `2026-11-27`; every firmware change must be re-checked on the robot (see `docs/BUILD_GUIDE.md` section 5).

## 2. Reproducible Test Commands
```bash
./scripts/robot.sh build      # Windows: scripts\robot.bat build
./scripts/robot.sh test       # Windows: scripts\robot.bat test
```
