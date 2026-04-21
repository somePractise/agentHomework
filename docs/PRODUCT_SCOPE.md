# PRODUCT_SCOPE.md

Last updated: 2026-04-21
Status: ACTIVE — reflects reality after 2026-04-19 audit and cleanup sprint.

---

## Purpose

Single source of truth for which modules are in scope, what their current state is,
and what is required before a module can be submitted to a TUV assessor.

## Declared baseline

- AUTOSAR Classic Platform: R24-11
- Target silicon: Infineon TC377 (HITEX KIT_A2G_TC377_5V_TRB_S TriBoard)
- Safety standard: ISO 26262 ASIL B SEooC + IEC 61508 SIL 2 (dual qualification)
- Process: Automotive SPICE 4.0

## Status legend

| Status | Meaning |
|---|---|
| YES | Real implementation. SWS coverage C+ or better. Qualifiable with work product authoring. |
| STUB | Compilable skeleton with no or minimal logic. Cannot be submitted to assessor as-is. |
| PENDING | Not yet started. Will be built in v0.1. |
| BROKEN | Wrong silicon / wrong IP / non-AUTOSAR — rewrite required before any integration. |
| BACKLOG | Out of scope for v0.1, queued for v0.2+ |

---

## Module scope table

| Module | In Scope | Variant | Status | Code location | Notes |
|---|---|---|---|---|---|
| Det | YES | BOTH | YES | src/Det | 96 lines, SWS-shaped. Missing Det_Start, Det_ReportRuntimeError, Det_ReportTransientFault. |
| EcuM | YES | BOTH | YES | src/EcuM | 418 lines, real state machine. Missing SelectShutdownTarget/Cause, GetPendingWakeupEvents. |
| BswM | YES | BOTH | YES | src/BswM | 212 lines, rule engine with action lists. Missing deferred-action queue. |
| Com | YES | BOTH | YES | src/Com | 442 lines. Missing bit-level packing, endianness, invalidation signals, filters. |
| PduR | YES | BOTH | YES | src/PduR | ~750 lines, real routing. Missing multicast, gateway routing. |
| CanIf | YES | BOTH | YES | src/CanIf | 441 lines. Non-standard callback registration pattern (fix in MCAL rewrite). |
| CanSM | YES | BOTH | YES | src/CanSM | 379 lines, full SM + bus-off recovery. Duplicate Init removed 2026-04-21. |
| CanNm | YES | BOTH | YES | src/CanNm | 255 lines, NM state machine with timers. Duplicate Init removed 2026-04-21. |
| CanTp | YES | BOTH | YES | src/CanTp | 489 lines, segmentation + timers. Missing CancelTransmit/Receive/ChangeParameter. |
| Nm | YES | BOTH | YES | src/Nm | 103 lines, coordination layer. |
| ComM | YES | BOTH | YES | src/ComM | 126 lines. Missing user arbitration, Pnc. |
| WdgM | YES | BOTH | YES | src/WdgM | 245 lines, alive supervision. Missing deadline supervision and checkpoint graphs. |
| WdgIf | YES | BOTH | STUB | src/WdgIf | Partial — interface layer only, no hardware watchdog driver. |
| Dem | YES | BOTH | STUB | src/Dem | 37 lines, event array only. No DTC memory, no NvM, no operation cycles. |
| SchM | YES | BOTH | STUB | src/SchM | Exclusive area stubs only. No real scheduler hook integration. |
| Os | YES | BOTH | STUB | src/Os | 1076 lines but cooperative (no context switch, no MPU). Plan requires SC3 minimum. |
| Rte | YES | BOTH | STUB | src/Rte | 4-signal hand-coded glue. Not an AUTOSAR RTE. Full generator required (v0.1 scope). |
| Adc | YES | BOTH | STUB | src/Adc, mcal/TC3xx/Adc | BSW layer stub. MCAL register correctness vs TC377 not yet verified. |
| Dio | YES | BOTH | STUB | src/Dio, mcal/TC3xx/Dio | BSW stub deduped 2026-04-21. MCAL correctness not yet verified. |
| Dma | YES | BOTH | STUB | src/Dma, mcal/TC3xx/Dma | Stub. MCAL register correctness not yet verified. |
| Mcu | YES | BOTH | STUB | src/Mcu, mcal/TC3xx/Mcu | SCU access plausibly correct for TC3xx. Not target-verified. |
| Port | YES | BOTH | STUB | src/Port, mcal/TC3xx/Port | Pin-mux register model not deeply audited. |
| Pwm | YES | BOTH | STUB | src/Pwm, mcal/TC3xx/Pwm | Stub. Not target-verified. |
| CanTrcv | YES | BOTH | STUB | src/CanTrcv | Transceiver mode stubs only. |
| Can (MCAL) | YES | TARGET | BROKEN | mcal/TC3xx/Can | CRITICAL: targets TC27x MultiCAN registers (0xF0000000). TC377 uses Bosch M_CAN (0xF0200000). Cannot drive hardware. Rewrite or iLLD integration required (ADR-001). |
| Board | YES | TARGET | STUB | src/Board, target/ | LED/button pin abstraction. Not target-verified. |
| Std_Types | YES | BOTH | YES | src/Std_Types | Types + compiler abstraction header. |
| Csm | YES | HOST | STUB | src/Csm | Init-only skeleton. Duplicate Init removed 2026-04-21. |
| CryIf | YES | HOST | STUB | src/CryIf | 18 lines, returns OK without routing. |
| Crypto | YES | HOST | STUB | src/Crypto | Init-only skeleton. Duplicate Init removed 2026-04-21. |
| KeyM | YES | HOST | STUB | src/KeyM | Init-only skeleton. Duplicate Init removed 2026-04-21. |
| SecOC | YES | HOST | STUB | src/SecOC | 9 lines, stores TRUE. Not an implementation. |
| StbM | YES | HOST | STUB | src/StbM | Init-only skeleton. Duplicate Init removed 2026-04-21. |
| Xcp | YES | HOST | STUB | src/Xcp | Placeholder commands only. Duplicate Init removed 2026-04-21. |
| NvM | YES | BOTH | PENDING | — | Not started. Required for Dem DTC persistence and Dcm DID storage. |
| MemIf | YES | BOTH | PENDING | — | Not started. Required by NvM. |
| Fee | YES | BOTH | PENDING | — | Not started. Emulated EEPROM on TC377 DFlash. |
| Dcm | YES | BOTH | PENDING | — | Not started. UDS services 0x10/0x22/0x27/0x2E/0x31/0x19 required for v0.1. |
| EthIf | YES | BOTH | PENDING | — | Not started. Required for gateway wedge (S32G2). |
| TcpIp | YES | BOTH | PENDING | — | Not started. Required for gateway wedge. |
| SoAd | YES | BOTH | PENDING | — | Not started. Required for gateway wedge. |
| SomeIpXf | YES | BOTH | PENDING | — | Not started. Required for gateway wedge. |

---

## Completion rules for YES modules

A module moves from STUB/PENDING to TUV-submittable only when ALL of:

1. Item Definition exists and covers the module's scope (shared doc, one per item)
2. HARA complete with ASIL assignment for any safety-relevant function
3. Software Safety Requirements authored and traced to HARA safety goals
4. SW Architecture Design document (SWAD) with data flow, error handling, freedom-from-interference argument
5. SW Detailed Design (SWDD) traceable to SWAD
6. Unit tests with MC/DC coverage measurement for safety-critical functions; statement+branch 80%+ for all others
7. MISRA C:2012 compliance checked; deviations documented in docs/MISRA_DEVIATIONS.md
8. Static analysis (cppcheck MISRA) clean in CI
9. Review record for each work product

Do NOT mark a module as TUV-ready until all nine are present. Traceability cosplay
(templates with DRAFT rows) does not satisfy any of these.
