# STATUS.md

Last updated: 2026-04-21
Replaces: BUILD_STATUS.md, COMPILATION_STATUS.md, OPERATOR_DELIVERABLES.md (all deleted)

---

## Build status

| Build type | Status | Last verified |
|---|---|---|
| Host build (DISABLE_TARGET_MCAL=ON) | PASSES | 2026-02-09 (24 unit tests pass) |
| Target cross-compile (TriCore GCC / Tasking) | NEVER DEMONSTRATED | — |
| Target flash + smoke on HITEX TC377 TriBoard | NEVER DEMONSTRATED | — |

The repo has never demonstrably built and executed on physical TC377 hardware.
All 24 passing unit tests run in host mode with MCAL mocks.

---

## Cleanup sprint progress (2026-04-21)

Priority 1 items completed:

- [x] P1.1 — Deduped 8 broken-link files (separate commits per file)
- [x] P1.2 — Deleted 3 orphan source files (src/Crypto.c, src/Can/Can.h, src/CanTrcv_Types.h)
- [x] P1.3 — Fixed sil-ci.yml: removed || true from ctest (was silently passing on failure)
- [x] P1.4 — Added CI symbol-dedup gate (fails if any TU has >1 _Init definition)
- [x] P1.5 — Fixed CanIf.c:268: wrong API ID (TRANSMIT reported from RxIndication)
- [x] P1.6 — Replaced file(GLOB_RECURSE) with explicit source lists in CMakeLists.txt
- [x] P1.7 — Archived 154 placeholder SRS/SWAD/SWDD/SWUT files to docs/_archive/2026-04-templates/
- [x] P1.8 — Rewrote PRODUCT_SCOPE.md to reflect reality
- [x] P1.9 — Deleted stale status docs, wrote this honest STATUS.md
- [x] P1.10 — Wrote HERE_BE_DRAGONS.md (see below)

---

## What works

- Host build: cmake + gcc + ctest, 24 passing unit tests
- BSW skeleton for: Det, EcuM, BswM, Com, PduR, CanIf, CanSM, CanNm, WdgM, CanTp, Nm, ComM
- Build pipeline: quality_gates.py, traceability_lint.py, evidence_pack_lint.py, cppcheck
- Config toolchain: generate_config.py, validate_config.py (custom schema, not AUTOSAR ARXML)

## What does NOT work

- CAN MCAL: targets TC27x MultiCAN registers, not TC377 M_CAN — cannot drive hardware
- OS: cooperative only (no preemption, no MPU) — plan requires SC3 minimum
- Crypto/Csm/CryIf/SecOC: compilable stubs, zero real implementation
- RTE: 4-signal hand-coded glue, not an AUTOSAR RTE
- ARXML tooling: custom flat XML schema, not AUTOSAR 4.x ECUC
- ISO 26262 evidence: meta-templates only, zero product-specific content

## What is missing entirely

- NvM, MemIf, Fee (memory stack)
- Dcm (UDS diagnostics)
- Ethernet stack: EthIf, TcpIp, SoAd, SomeIpXf
- Real AUTOSAR RTE generator
- Real AUTOSAR ARXML schema + tooling
- OS SC3: preemptive scheduler + MPU-based memory protection

---

## Next up

Priority 2: ADR-001 MCAL strategy (verify TC377 manual, decide iLLD vs in-house M_CAN)
Priority 3: TARGET_VERIFICATION_CHECKLIST.md
Priority 4: ADR-002 toolchain (HighTec vs Tasking)
Priority 5: Design partner email (deadline 2026-04-30)
