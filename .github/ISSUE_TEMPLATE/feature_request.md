---
name: Feature request / idea
about: Suggest an enhancement to firmware, dashboard, docs, or hardware design
labels: enhancement
---

**Problem or goal**
What would you like to improve or build, and why?

**Proposed solution**
Describe the idea (firmware, web dashboard, CLI launcher, wiring variant, or docs).

**Area**
- [ ] ESP32-CAM firmware (`firmware/esp32cam/`)
- [ ] Arduino Nano firmware (`firmware/nano/`)
- [ ] Shared protocol / safety logic (`firmware/shared/`)
- [ ] Web dashboard (`software/web_dashboard/index.html`)
- [ ] CLI launcher / helper scripts (`robot.py`, `scripts/`)
- [ ] Hardware / wiring / power docs (`hardware/`, `docs/`)
- [ ] Tests / CI

**Safety & compatibility impact**
- Does this change power wiring, GPIO assignments, or UART framing?
- Does it keep backward compatibility with older `config/config.h` files and `AGENTS.md` guardrails?

**Are you interested in opening a PR for this?**
- [ ] Yes, I'd like to work on it
- [ ] Just sharing the idea for now
