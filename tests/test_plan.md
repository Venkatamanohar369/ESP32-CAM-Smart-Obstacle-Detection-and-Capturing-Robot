# Test Plan — ESP32-CAM Autonomous Surveillance Robot

## 1. Test Categories & Execution Scope
1. **Static Analysis & Secret Scanning (`tests/unit/test_robot_logic.py`, `test_repo_tooling.py`):** Executed locally via Python `unittest`.
2. **Firmware Compilation (`pio run`):** Executed via PlatformIO for V1 (`esp32cam` + `esp32dev`) and optional V2 (`nanoatmega328` / `nanoatmega328new`).
3. **Software & Protocol Unit/Integration Tests (`tests/unit/`, `tests/integration/`):** Executed locally via Python `unittest` (verifies protocol framing, motor/sensor safety state machine invariants, web dashboard HTML/JS, HTTP validation, and Telegram multipart request construction).
4. **Native C++ tests (`tests/native/`):** Compile and run the real shared, V1 (`esp32dev`), and optional V2 (`nano`) headers on the PC with an Arduino stub (run automatically by the Python suite when `g++` is installed).
5. **Physical Hardware Tests:** Real-time end-to-end hardware operation verified (see `docs/TEST_REPORT.md` and `docs/BUILD_GUIDE.md` section 5).

## 2. Reproducible Test Commands
```bash
python3 robot.py build      # V1 default (Windows: robot build)
python3 robot.py build all  # V1 + optional V2 (Windows: robot build all)
python3 robot.py test       # Windows: robot test
```
