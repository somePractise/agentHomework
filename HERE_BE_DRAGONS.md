# HERE_BE_DRAGONS.md

Written: 2026-04-21
For: any new engineer, contractor, or partner looking at this repo for the first time.

This document exists so you do not waste a week thinking the code is further along than it is.
Read it before touching anything.

---

## The short version

This repo is a v0.0 prototype. It looks like a complete AUTOSAR stack from a distance.
It is not. The host build passes 24 unit tests. The hardware has never been touched by this code.
Several modules will not link in a full build. The safety documentation is templates with no content.
The CAN driver targets the wrong silicon.

The cleanup sprint on 2026-04-21 fixed the most acute issues (duplicate Init symbols, orphan files,
CI gaps). What remains below is real and not fixed yet.

---

## Dragon #1 — MCAL TC377 hardware correctness is unverified (CRITICAL)

The legacy in-house CAN MCAL (`mcal/TC3xx/Can/Can.c` + `Can_Reg.h`) targeted the **TC27x MultiCAN**
IP at `0xF0000000` (NCR/NSR/NBTR/MOAR/MOFCR). That was the wrong silicon for the HITEX TriBoard's
**TC377** (Bosch M_CAN at `0xF0200000`, registers CCCR/NBTP/DBTP/RXF0C/TXBC).

Per ADR-001 the stack migrated to the Infineon iLLD hybrid: `mcal/TC3xx/Can/Can_iLLD_Adapter.c`
implements the R24-11 Can API on top of the iLLD M_CAN driver. The TC27x skeleton and its
`Can_Reg.h` were removed in Phase 4a + Phase 5 cleanup. CAN base addresses now come from iLLD
SFR headers at build time, not from repo-local constants.

What is still NOT proven:
- The iLLD adapter has never been cross-compiled for TriCore on this PC
  (Phase 1.5b blocked on HighTec install — see `docs/TARGET_VERIFICATION_CHECKLIST.md`).
- No step in `TARGET_VERIFICATION_CHECKLIST.md` past Phase 1.5a has been executed on real TC377
  hardware. Steps 1–10 (cross-compile through CAN FD loopback + bus-off recovery) are all unrun.
- Port, Mcu, Adc, Pwm, Dma adapters have not been audited end-to-end against the TC377 User Manual.

Do not claim "runs on TC377" on the basis of the host-mock build. Host tests prove API wiring
and logic, not silicon behavior.

---

## Dragon #2 — OS is cooperative, not preemptive

`src/Os/Os.c` (1076 lines) has tasks, alarms, events, resources, counters, and schedule tables.
It does NOT have:
- A real context switch (it calls task entry functions inline)
- MPU-based memory protection
- OS Applications (Trusted/Non-Trusted)
- Protection Hook
- Timing protection that terminates tasks (it reports to Det and continues)

AUTOSAR OS SC3 (the minimum the plan commits to) requires preemption + MPU.
The OS is closer to SC1 with instrumentation.

Do not build any freedom-from-interference arguments on top of the current OS.

---

## Dragon #3 — Crypto stack is stubs, not missing

Files exist under src/Csm/, src/CryIf/, src/Crypto/, src/KeyM/, src/SecOC/, src/StbM/.
They compiled before the 2026-04-21 dedup. They will compile now.
They do nothing:
- SecOC.c: 9 lines, stores TRUE
- Csm.c: stores TRUE, has one stub API
- CryIf.c: 18 lines, returns OK without routing anything
- Crypto.c: stores TRUE
- KeyM.c: stores TRUE, has one stub API

No crypto primitive has ever been called. No MAC has been generated.
No SecOC-authenticated message has been transmitted or verified.
The product story depends on SecOC — this is the largest gap vs what the stack claims to do.

---

## Dragon #4 — RTE is not an AUTOSAR RTE

`src/Rte/Rte.c` (183 lines) has Rte_Write_TempC, Rte_Write_Vbatt, Rte_Read_LedCommand,
and three other hand-written signal buffers.

There is no:
- SWC concept
- Port, connector, runnable abstraction
- Sender-receiver or client-server type system
- E2E wrapping
- Mode ports
- ARXML-driven generator

The plan requires a real AUTOSAR RTE generator for v0.1. The current file is not a starting point
for that work — it is a demo glue layer that will be replaced entirely.

---

## Dragon #5 — ARXML is custom XML, not AUTOSAR ARXML

`config/modules/*.arxml` uses a custom flat schema:
```xml
<MODULE SHORT-NAME="Can">
  <CONTROLLERS>
    <CONTROLLER ID="0" BAUDRATE="500000" .../>
  </CONTROLLERS>
</MODULE>
```

Real AUTOSAR ARXML uses `<AR-PACKAGES>`, `<ECUC-MODULE-CONFIGURATION-VALUES>`,
`<ECUC-CONTAINER-VALUE>`, `<DEFINITION-REF>`, namespaces. No DaVinci/tresos/EB/CANoe tool
will consume what is in this repo. The config generator (`tools/generate_config.py`) will
be scrapped and replaced with a real AUTOSAR 4.x schema-driven tool in v0.1.

Do not write tooling that depends on the current ARXML schema.

---

## Dragon #6 — ISO 26262 evidence is templates with no content

`process/03_ISO26262/` has ~1500 lines of meta-text describing how a HARA should be done.
There is no:
- Item Definition for this stack
- HARA
- Safety goals
- ASIL assignment
- Assumptions of Use (mandatory for SEooC)
- Technical Safety Concept
- Functional Safety Concept
- Safety Case

`docs/_archive/2026-04-templates/` has 154 SRS/SWAD/SWDD/SWUT files with 8 generic requirements
each. They have been archived. They were never valid qualification content.

`evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv` has 340+ rows all marked DRAFT
with blank SWRS_ID columns. It traces nothing.

A TUV assessor would not engage against this artifact. Safety content authoring starts from
Item Definition — nothing in the process docs tree is usable until that exists.

---

## Dragon #7 — CI has never been cleanly green on this repo

The full CI pipeline (`ci.yml`) invokes ~8 Python quality gate scripts. Several of these
were written by the agent scaffolding cycle and audit against documents that are themselves
templates, so they pass by vacuous truth. The cppcheck step runs with `--error-exitcode=2`
which will fail on any warning — this may explain why CI has not been run visibly post-commit.

After the 2026-04-21 cleanup, the most acute CI issues are fixed. The symbol-dedup gate
is now in place. The `|| true` escape on ctest has been removed. CI should be run and
made green before any new feature work proceeds.

---

## Dragon #8 — The host tests cover ~15% of in-scope modules

24 unit tests pass. They cover: Com/PduR, CanIf, ComM, Rte, Port, Pwm, Can (simulated),
and one Com smoke test.

No tests for: EcuM, BswM, Det, Dem, Os, Adc, Dma, Dio, Mcu, CanNm, CanSM, CanTp, CanTrcv,
Crypto, Csm, CryIf, KeyM, StbM, SecOC, Xcp, WdgM, WdgIf, SchM, Nm — 22+ modules untested.

Do not interpret "CI is green" as "the stack is validated." It means one specific narrow
host-mode build passes 24 specific tests. Nothing more.

---

## What IS solid (build on this)

- Module directory layout and header/source split pattern — consistent, follow it
- Std_Types.h — single authoritative type header
- Det reporting pattern in EcuM, Com, CanIf, BswM, WdgM — correct, maintain it
- CMake build system bones — now with explicit source lists (post-2026-04-21 fix)
- ctest integration — real micro-framework, add tests per this pattern
- quality_gates.py, traceability_lint.py, evidence_pack_lint.py — real scaffolding
- Det, EcuM, BswM, Com, PduR, CanIf, CanSM, CanNm, WdgM — substantive starting points

---

Last updated: 2026-04-21 (post-cleanup-sprint)
