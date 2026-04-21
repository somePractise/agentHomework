# Implementation TODOs (Worklist)

This is the canonical implementation worklist for this repository.

- Rationale: keep TODO tracking human-readable and audit-friendly; avoid proliferating `*_todo.json` files across the repo.

## High priority
- CAN-001 — Implement BSW initialization/state machine
  - Scope: Extend `src/Can/Can_Bsw.c` to initialize controllers, validate `Can_ConfigType`, and maintain runtime state per AUTOSAR SWS.
  - Touchpoints: `src/Can/Can_Bsw.c`, `src/Can/Can.h`, `docs/SWDD/Can.md`, `tests/unit/Can/test_can.c`

- CAN-002 — Map BSW callbacks to MCAL notifications
  - Scope: Register BSW callbacks with MCAL and translate Rx/Tx/BusOff events to upper layers.
  - Touchpoints: `src/Can/`, `mcal/TC3xx/Can/`, `docs/SWDD/Can.md`

- GEN-CanTp-001 — Scaffold CanTp minimal API and unit test
  - Scope: Minimal host-buildable skeleton + unit-test stub; SWDD/SWUT templates.
  - Touchpoints: `src/CanTp/CanTp.c`, `src/CanTp/CanTp.h`, `docs/SWDD/CanTp.md`, `docs/SWUT/CanTp.md`, `tests/unit/CanTp/test_cantp.c`

- GEN-CanSM-001 — Scaffold CanSM minimal API and unit test
  - Scope: Minimal skeleton + unit-test stub; SWDD/SWUT templates.
  - Touchpoints: `src/CanSM/`, `docs/SWDD/CanSM.md`, `tests/unit/CanSM/test_cansm.c`

- GEN-CanNm-001 — Scaffold CanNm minimal API and unit test
  - Scope: Minimal skeleton + unit-test stub; SWDD/SWUT templates.
  - Touchpoints: `src/CanNm/`, `docs/SWDD/CanNm.md`, `tests/unit/CanNm/test_cannm.c`

- GEN-CommonModules-001 — Scaffold remaining Sprint-1 modules
  - Scope: Add SWDD/SWUT templates, unit-test stubs and follow-ups for: CanTrcv, ComM, Crypto, CryIf, Csm, Dma, WdgM, Mcu, Adc, Dio, Xcp, KeyM, StbM, Std_Types.
  - Touchpoints: `docs/SWDD/`, `docs/SWUT/`, `tests/unit/`

## Medium priority
- CAN-003 — Add DET checks for all API entry points
  - Scope: Add `Det_ReportError` for invalid parameters and uninitialized usage across the CAN API.
  - Touchpoints: `src/Can/`, `src/Det/Det.h`

- CAN-004 — Complete unit test coverage
  - Scope: Expand tests under `tests/unit` to exercise BSW behaviors and error conditions.
  - Touchpoints: `tests/unit/Can/*`, `tests/unit/CanIf/*`

## Revision history
| Date | Change | Author |
|---|---|---|
| 2026-02-07 | Initial worklist created. | GitHub Copilot |
