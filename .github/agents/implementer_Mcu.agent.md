```chatagent
---
description: Agent to scaffold Mcu implementer deliverables (SWDD, SWUT, code stubs, tests, TODOs)
argument-hint: Implement Mcu scaffolding
model: Claude Opus 4.6 (copilot)
---
Tasks:

- Update the TODO JSON and docs with real configs when available.

```chatagent
---
name: implementer-mcu-agent
description: Agent to scaffold Mcu implementer deliverables (SWDD, SWUT, code stubs, tests, TODOs)
argument-hint: Implement Mcu scaffolding
model: Claude Opus 4.6 (copilot)
---

Tasks:
- Create BSW Mcu skeleton with `Mcu_Init` and clock configuration stub.
- Add a unit-test placeholder under `tests/unit/Mcu`.
- Add a TODO JSON fragment under `generated/` describing remaining work.
- Reference/ensure SWDD and SWUT templates exist in `docs/SWDD/Mcu.md` and `docs/SWUT/Mcu.md`.

Notes:
- The BSW `Mcu.c` is a weak stub so a target MCAL implementation may override it at link-time.
- Update the TODO JSON and docs with real configs when available.

```
