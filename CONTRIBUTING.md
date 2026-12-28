# Contributing

Thanks for building on this project! Hobbyist contributions - fixes, hardware variants, docs, translations - are welcome.

## Ground rules

1. **Never commit secrets** (`config/config.h`, Wi-Fi passwords, bot tokens, serial logs containing them).
2. **Don't claim hardware results you did not measure.** Mark new wiring as `PROPOSED` until you have bench-tested it; say what you actually tested in the PR.
3. **Safety first:** never suggest connecting `12V` to logic boards, and keep the safety notes in [`docs/SAFETY.md`](docs/SAFETY.md) intact.
4. **One topic per PR**, small and reviewable.

## Setup

```bash
python3 robot.py setup     # Windows: robot setup
python3 robot.py test      # runs all automated tests
python3 robot.py build     # compiles both firmware targets
```

## Before opening a PR

- `python3 robot.py test` passes (also runs in CI).
- `python3 robot.py build` compiles both targets - or say in the PR why you could not.
- Dashboard changes: edit `software/web_dashboard/index.html` **only**; run `python3 scripts/sync_dashboard.py` to regenerate `firmware/esp32cam/include/web_dashboard.h` (a test fails if they differ).
- New `config/config.example.h` option: give it a default in `firmware/esp32cam/include/app_config.h` (`#ifndef`) so older `config.h` files keep working, use it in the firmware (a test fails for unused options) and document it in the README table.
- Logic that runs on both boards lives in `firmware/shared/include/` and is unit-tested natively in `tests/native/`. Add a test for every bug you fix.
- Changed the UART protocol? Update both firmwares, the tests and `PROJECT_MASTER.md` section 8, and bump `FW_VERSION`.
- Follow [`AGENTS.md`](AGENTS.md): review `PROJECT_MASTER.md`, add a row to its change history, update [`CHANGELOG.md`](CHANGELOG.md).

## Style

C++ with 4-space indentation, no dynamic allocation in the motor/sensor controller firmware (`esp32dev` / `nano`), non-blocking loops (no long `delay()` in anything that drives motors). Markdown links must be relative and valid (a test checks them).

## Reporting bugs

Use the issue template and attach `python3 robot.py doctor` output and the serial log (secrets removed).
