# MiniAUTOSAR Codebase Audit — D:\Autosar VSCODe\

Reviewer: Senior Code Reviewer (independent audit)
Date: 2026-04-19
Scope: repo at `D:\Autosar VSCODe\` vs CEO plan at `~/.gstack/projects/miniautosar/ceo-plans/2026-04-18-miniautosar-v0.1-expansion.md` and design doc `~/.gstack/projects/miniautosar/danie-main-design-20260418-172446.md`.
Audit depth: ~70% of modules inspected at source level; full build and run history verified via `build/` artifacts and `build/Testing/Temporary/LastTest.log`.

---

## Executive Summary

**Verdict: RED for v0.1 readiness. YELLOW for salvage potential.**

The repo is materially more advanced than the CEO plan's current-state reality check claims — Csm/CryIf/Crypto/SecOC/KeyM/StbM/Xcp files do exist, BSW stack modules like EcuM/Com/CanIf/CanSM/PduR/BswM/WdgM are real code with ~40–55% SWS coverage, and the OS implements tasks/alarms/events/schedule tables/timing-budget tracking. MCAL has real register-poking code for Can/Port/Mcu/Adc/Pwm/Dma.

That is where the good news ends. Structurally, the code is a **multi-agent-written mid-MVP that has never been honestly verified end-to-end**:

1. **The MCAL targets the wrong silicon.** The Can driver hits MultiCAN-style registers (NCR/NSR/NBTR, MOAR/MOFCR, base `0xF0000000`). TC377 uses Bosch M_CAN IP (CCCR/NBTP/DBTP/RXF0C/TXBC). This code cannot drive TC377 CAN hardware. Headers say "TC3xx (TC397, TC387, etc.)" in comments — **the MCAL was written against a TC27x-style IP and labelled TC3xx**, which is the biggest single technical regression to the plan.
2. **Eight BSW source files have duplicate function definitions** (Csm.c, Crypto.c, CanSM.c, CanNm.c, KeyM.c, StbM.c, Xcp.c, Dio.c) — two skeletons from different LLM agents got concatenated. These files will not link. The only reason CI is green is that the host build disables target MCAL AND the crypto stubs are never linked into a test executable.
3. **Most "crypto/security" files are 9–85 line init-only stubs.** SecOC.c is literally 9 lines (init only). Crypto.c is duplicated init. CryIf.c returns OK without routing anything. The plan was right that these modules are missing — the files exist, the modules do not.
4. **"ARXML-driven config" is not AUTOSAR ARXML.** `config/modules/*.arxml` uses a custom flat `<MODULE><CONTROLLERS><CONTROLLER ID="0" BAUDRATE="500000" ...>` schema. Real AUTOSAR uses `<ECUC-MODULE-CONFIGURATION-VALUES>`, `<ECUC-CONTAINER-VALUE>`, `<DEFINITION-REF>`, namespaces, referenced identifiers. No DaVinci/tresos/EB/CANoe tool will consume this. The config tooling story in the plan needs a real ARXML schema, not a simplified lookalike.
5. **The "RTE" is not an AUTOSAR RTE.** It is a single hand-written signal buffer tied to the demo app's four signals. There is no SWC, port, connector, runnable trigger, client-server, or sender-receiver type system. Labelling it RTE overstates by an order of magnitude.
6. **ISO 26262 evidence is absent.** `process/03_ISO26262/` contains ~1500 lines of *meta-text describing how to do a HARA, Item Definition, Safety Case*. There is zero actual Item Definition for this stack, no HARA, no safety goals, no ASIL assignment, no Assumptions of Use, no TSC/FSC. Same for the ASPICE folder: process descriptions, not work products. SRS files are 18-line templates with eight "REQ-XXX-001..008" generic bullets per module. `TRACEABILITY_MATRIX.csv` has 340+ rows of `DRAFT` with blank SWRS_ID columns and generic TC-IDs. This is traceability cosplay — it would be rejected at a first-round TÜV review. Scoring below reflects that.
7. **The OS is cooperative, not preemptive, and has no memory protection.** Budget-exceeded events call `Det_ReportError` without terminating the task. No SC2/SC3/SC4 — the code is closer to AUTOSAR OS SC1 with timing-budget instrumentation. The plan's SC3-minimum/SC4-path commitment is at zero right now.
8. **Tests are real but narrow.** 24 unit test cases across 8 executables pass on host with stubs. ComM, EcuM, BswM, Os, Dem, Det, WdgM, Crypto, SecOC, KeyM, StbM, Xcp, CanTp, CanNm, Dma, Mcu, Adc have no unit tests despite being "in scope" per `PRODUCT_SCOPE.md`. Tests exercise ~15% of the in-scope modules.

The *architectural shape* (module directory layout, Std_Types, Det/EcuM wiring, ARXML→generated C flow, cmake structure, host-mode coverage, ctest integration) is salvageable. The *content* is in three grades: **production-ready ~10%, working-skeleton ~40%, stub-or-broken ~50%**.

Recommended posture: **treat as a v0.0 prototype on a foundation that needs targeted rewrites**, not as a v0.1 candidate. Budget 3–5 months of cleanup before any v0.1 module work proceeds beyond where this code stands today.

---

## Per-dimension findings

### 1. AUTOSAR Classic R24-11 SWS conformance

Conformance is **surface-level**. Function names match SWS signatures in the BSW-level modules (EcuM, BswM, Det, PduR, Com, CanIf, CanSM, ComM, WdgM); semantics and parameter types are AUTOSAR-flavoured but not spec-precise.

Representative findings, by module:

- **Det** (`src/Det/Det.c`, 96 lines) — `Det_Init()`, `Det_ReportError(ModuleId, InstanceId, ApiId, ErrorId)`, `Det_GetVersionInfo()`. Ring buffer with overflow handling. Good module-header comments. Largely SWS-shaped. Missing: `Det_Start()`, `Det_ReportRuntimeError()`, `Det_ReportTransientFault()` (all SWS R24-11 mandatory for non-trivial Det profiles). Grade: **B-**.

- **EcuM** (`src/EcuM/EcuM.c`, 418 lines) — real state machine with ECUM_STATE_OFF/STARTUP_ONE/TWO/THREE/RUN/POST_RUN/SHUTDOWN/SLEEP. `EcuM_Init`, `EcuM_StartupOne/Two/Three`, `EcuM_RequestRUN/ReleaseRUN/RequestPOST_RUN/RequestSHUTDOWN`, `EcuM_Shutdown`, `EcuM_GoDown`, `EcuM_GoSleep`, `EcuM_GoPoll`, `EcuM_EnableWakeupSources/Disable/Check/Set/Get`. Det reporting on NULL pointer / uninit / invalid wakeup source. Missing: `EcuM_SelectShutdownTarget` with proper target type+mode, `EcuM_SelectShutdownCause`, the mandatory `EcuM_GetPendingWakeupEvents`/`EcuM_ClearWakeupEvent` API surface, fixed/flexible variant distinction. Grade: **C+**.

- **BswM** (`src/BswM/BswM.c`, 212 lines) — rule engine with action lists: CanSM/ComM mode requests, DIO output set. `BswM_Init`, `BswM_RequestMode`, `BswM_Action_CanSM_RequestMode`, `BswM_Action_ComM_RequestMode`. No BswM arbitration rules expressed in ARXML-configurable form (rules are action-list structs). Missing: BswM_NotifyMode from ComM/CanSM, deferred-action queue, partial-network rules. Grade: **C**.

- **Com** (`src/Com/Com.c`, 442 lines) — `Com_Init`, `Com_SendSignal/ReceiveSignal`, `Com_SendSignalGroup/ReceiveSignalGroup`, `Com_MainFunctionTx/Rx`, `Com_RxIndication`, `Com_TxConfirmation`, `Com_TriggerTransmit`, `Com_CopyTxData/CopyRxData`. Honest TODO acknowledging byte-aligned-only signal packing (line 115). Missing: bit-level packing, endianness (Intel/Motorola), invalidation signals, update bits, signal data conversion, filters, gateway signals, IPdu groups, Com_IpduGroupControl, shadow buffers. Grade: **C**.

- **PduR** (`src/PduR/PduR.c` + `PduR_Routing.c`, ~750 lines total) — real routing dispatch with TP buffers. `PduR_Transmit`, `PduR_CanIfRxIndication/TxConfirmation`, TP copy stubs. Two separate .c files (init/routing) — good separation. Missing: multicast, gateway routing, TriggerTransmit Tx-init, explicit routing-path groups. Grade: **C+**.

- **CanIf** (`src/CanIf/CanIf.c`, 441 lines) — good coverage. Controller mode, PDU mode per-controller, dynamic TX ID, Hrh/Hth lookup, transceiver mode delegation, Det error reporting everywhere. `Can_RegisterCallbacks` pattern — NOT an AUTOSAR convention; CanIf should be called by MCAL via SWS-defined callbacks (`CanIf_RxIndication`, `CanIf_TxConfirmation`, `CanIf_ControllerBusOff`, `CanIf_ControllerModeIndication`), not register runtime callbacks with MCAL. Symptom of a non-conformant MCAL contract. Missing: Com-centric Tx-init, CAN-FD PDU padding, L-PDU callout, Tx confirmation polling/deferred. Grade: **C+**.

- **CanSM** (`src/CanSM/CanSM.c`, 399 lines) — **broken file**: two conflicting `CanSM_Init()` definitions (line 6 stub, line 21+ real). File concat bug. If the real Init is the one used, it looks reasonable: network state tracking, bus-off counters, timers, transceiver mode linkage. Grade pending fix: **D (won't link) → C- after dedup**.

- **ComM** (`src/ComM/ComM.c`, 126 lines) — tracks requested/current mode per network, delegates to CanSM. Missing: user-based arbitration, Pnc (partial networks), mode-consolidation rules. Grade: **C-**.

- **Can MCAL** (`mcal/TC3xx/Can/Can.c`, 871 lines) — register-access code exists, Det reporting exists, bit-timing calc exists. *But the hardware model is wrong*; see §5. Semantic API surface is AUTOSAR-shaped (`Can_Init`, `Can_SetControllerMode`, `Can_Write`, `Can_GetControllerState/ErrorState/RxErrorCounter/TxErrorCounter`). Missing: `Can_MainFunction_Read/Write/BusOff/Mode/Wakeup` five main functions (SWS mandatory in polling mode), HOH/HRH indexing, `Can_ChangeBaudrate` vs `Can_SetBaudrate`, DMA-driven Tx/Rx integration. Grade: **D (wrong IP) → C after rewrite against M_CAN**.

- **OS** (`src/Os/Os.c`, 1076 lines) — tasks, ISRs (cat1/cat2), events (WaitEvent/SetEvent/ClearEvent/GetEvent), resources (GetResource/ReleaseResource with priority ceiling stacking), alarms (SetRelAlarm/SetAbsAlarm/Cancel), counters, schedule tables (StartScheduleTableRel/Abs/Sync/Stop with expiry-point processing). Spinlocks for multicore. Timing-budget tracking via Det reports. **No preemption** — `Os_ScheduleCore` calls the task entry inline rather than context-switching. **No memory protection** (MPU). **No OS applications / Trusted functions.** Hooks are not wired (StartupHook/ShutdownHook/ErrorHook/PreTaskHook/PostTaskHook). At best SC1 with timing instrumentation; **plan's SC3/SC4 commitment is at 0%**. Grade: **D+** (big API surface but core semantics — preemption, protection — missing).

- **RTE** (`src/Rte/Rte.c`, 183 lines) — **NOT an AUTOSAR RTE**. It is a four-signal hand-coded buffer with `Rte_Write_TempC/Vbatt/Tick/Flags` and `Rte_Read_LedCommand/SleepReq`. No SWC concept, no port, no connector, no runnable, no sender-receiver type abstraction, no client-server, no mode ports, no OsApplication mapping, no E2E wrapping hook. Calling this "Rte_MVP" is honest if "MVP" means "stub"; calling it RTE is overclaiming. The plan's "static-only RTE (no dynamic port creation)" implies a generator — there is no generator. Grade: **F as RTE**, **C as ad-hoc glue**.

- **Dem** (`src/Dem/Dem.c`, 37 lines) — 32-event status array, no DTC memory, no aging, no operation-cycle tracking, no freeze frames, no extended data, no NvM integration. Stub. Grade: **F**.

- **WdgIf** and **WdgM** — WdgM.c is 245 lines of real alive-supervision code with entity tracking, trigger timeouts, global/local status. Better than README claims. Grade: **C**.

- **Nm/CanNm/CanTp** — exist with 100–500 line implementations, state machines, timers, but missing many SWS-mandatory APIs (CanTp missing `CanTp_CancelTransmit/Receive/ChangeParameter`; CanNm state machine incomplete on Remote-Sleep and car-wakeup-request handling). Grade: **D+**.

- **Crypto/Csm/CryIf/SecOC/KeyM/StbM/Xcp** — all `Init`-only skeletons, most with duplicate-Init bugs. §4 details.

Bottom line: the BSW skeleton is a **good starting point for the Com/CanIf/PduR/Det/EcuM/BswM slice** and a **bad starting point for OS, Rte, Dem, and all crypto/security**.

---

### 2. Code quality

Positives:
- Consistent module layout (`src/<Module>/<Module>.c`, `.h`, `_Cfg.c`, `_Cfg.h` pattern).
- Consistent use of `Std_ReturnType`, `E_OK`/`E_NOT_OK`, `NULL_PTR`, `TRUE`/`FALSE`, `uint8/16/32`, `boolean`. Single `Std_Types.h` style.
- Consistent Det reporting pattern in the better modules (EcuM, Com, PduR, CanIf, CanSM, BswM, WdgM).
- Header comments indicate module/file/purpose on every BSW source.
- ISR entry points separated (`Os_Isr.c`), spinlock abstraction separated (`Os_Spinlock.c`) — clean decomposition.
- Test harness is a real micro-framework (`test_framework.c/h`) with `TEST_ASSERT_EQ_UINT` / `TEST_ASSERT_TRUE` macros — simple but correct.

Negatives (severity ordered):

- **CRITICAL — duplicate function definitions in 8 files**. `src/Csm/Csm.c`, `src/Crypto/Crypto.c`, `src/CanSM/CanSM.c`, `src/CanNm/CanNm.c`, `src/KeyM/KeyM.c` (3 definitions of `KeyM_Init`), `src/StbM/StbM.c`, `src/Xcp/Xcp.c`, `src/Dio/Dio.c`. Two or more LLM implementer agents wrote conflicting skeletons; someone pasted both into the same file. These TUs will not link. Symptom of single-agent/single-operator reviews accepting generated code without compiling.

- **CRITICAL — orphan file** `src/Crypto.c` (16 lines) sits next to `src/Crypto/Crypto.c` (35 lines) — both included in `file(GLOB_RECURSE BSW_SOURCES "src/*.c")`. Multiple `Crypto_Init` symbols across TUs. Plus `src/Can/Can.h`, `src/CanTrcv_Types.h` are orphan files in the src/ root.

- **MAJOR — ad-hoc `Det.h` stubs in MCAL sources** (`#ifndef DET_H ... static inline void Det_ReportError(...) { (void)ModuleId; ... }`). MCAL compiles standalone OK, but when compiled with the real Det.h the inline stub definitions create multiple TUs with inconsistent Det contracts. Fragile. Ghost of agent-written code that couldn't find Det.h during its own build attempt.

- **MAJOR — no MISRA C:2012 compliance or indication of intent.** No `.lintrc`, no cppcheck config with MISRA rules, no doc deviations. Variables declared in the middle of functions (C99 style), `uint8 i` loop vars mixed with `uint8 i = 0u;` explicit-literal suffix — inconsistent. Bit-fields used in register types (undefined memory layout per MISRA Rule 6.1). `_Bool`-via-`boolean`-typedef OK but `bool` from `<stdbool.h>` also used (KeyM.c, Crypto.c). MISRA retrofit on this base would produce ~1500–2500 deviations.

- **MAJOR — no header include guards strategy for the duplicate files.** Compounds the duplicate-init problem.

- **MODERATE — mixed casing/naming for defines.** `CAN_MAX_CONTROLLERS` vs `COM_MAX_PDU_COUNT` vs `WDGM_SUPERVISED_ENTITY_COUNT` — correct AUTOSAR style mixed with `ECUM_MODULE_ID` (SWS-style) and `ECUM_WKSOURCE_NONE` (also SWS-style). Tolerable but could be tightened.

- **MODERATE — `file(GLOB_RECURSE)` in CMakeLists.** Known CMake anti-pattern: add/remove files won't retrigger reconfig. Not production.

- **MODERATE — comments drift from code.** Can.c comment says "TC3xx (TC397, TC387, etc.)" on a file that targets a different IP entirely. EcuM.c has `/* Application_Init(); */` commented out in StartupThree — dead code.

- **MINOR — some Det reporting uses the wrong API ID.** `CanIf_RxIndication` reports `CANIF_TRANSMIT_API_ID` on NULL pointer (CanIf.c:268). Copy-paste error — would be flagged by any code review.

Overall: code quality for the real-content modules (EcuM/Com/CanIf/PduR/BswM/WdgM/Os core) is **C+ consulting-deliverable grade** — readable, consistent-ish, reasonable. For the crypto/security/Rte cluster, quality is **F — not compilable, not real AUTOSAR, not testable**.

---

### 3. Safety qualifiability for ISO 26262 ASIL B

This code is **not on a credible path to ASIL B SEooC qualification**. Not "far" — not on the path at all. A TÜV SÜD / TÜV Rheinland / DNV reviewer would reject a submission of this codebase inside 4 hours of dossier review. Evidence:

- **No Item Definition.** `process/03_ISO26262/Process_Safety_Item_Definition.md` is a 90-line meta-template describing what an Item Definition should contain. The actual Item Definition for this stack does not exist anywhere in the repo.
- **No HARA.** Same pattern — process template, no product-specific hazard analysis. No safety goals enumerated. No ASIL assigned. No S/E/C ratings.
- **No Assumptions of Use (AoU).** Critical for SEooC qualification per ISO 26262-10. Not present.
- **No Technical Safety Concept / Functional Safety Concept.** Template files, not content.
- **No Safety Case.** A 103-line process description of what a Safety Case should do.
- **No Tool Qualification.** `docs/TOOL_CONFIDENCE.md` + `process/03_ISO26262/Process_Safety_Tool_Qualification_SEooC.md` exist, but no actual tool-classification per TCL/TD categories, no tool-qualification plans for GCC (which — plan already notes — is not ISO 26262 qualified), generate_config.py, cppcheck, ctest, gcovr.
- **No Safety Analyses (FMEA/FTA/DFA).** Template. No product-specific analyses. No Freedom-from-Interference arguments.
- **No review records** despite `docs/aspice/REVIEW_RECORDS.md` being listed — the file presumably has template-level content (not verified, but pattern is consistent).
- **No MISRA C compliance.** Mandatory for ISO 26262-6 Table 1 item 1b (use of language subsets). Zero.
- **No defensive-coding metrics.** Some modules (EcuM, Com, CanIf) have NULL-check / range-check / Det-report-on-bad-input pattern. Others (Crypto, SecOC, Dem) have none. Freedom-from-interference not argued.
- **No traceability to real AUTOSAR SWS clauses.** SRS docs have 8 generic requirements per module; none map to SWS:REQ:nnn identifiers. TRACEABILITY_MATRIX.csv has blank SWRS_ID columns — "traceability" that traces nothing.
- **Test coverage unknown** but demonstrably very low — ~15% of in-scope modules have tests, most have <10 test cases, exercised only in host mode. ISO 26262-6 Table 12 recommends MC/DC coverage at ASIL B for safety-critical code. No MC/DC measured.
- **No static analysis reports in evidence.** CI invokes cppcheck (good) but `--error-exitcode=2` plus `cppcheck -q` results in output that is not preserved under `evidence/04_Implementation_Verification/static_analysis/` in the repo.
- **Startup/linker** — `target/tc377/startup/hightec/startup_tc377.c` has real CSA / PCXI / PSW init — this IS the kind of code a safety assessor will scrutinize. It contains inline assembly without any MISRA deviations justified, no tool-qualified compiler statement, no stack-canary/bounds, no watchdog kick during multi-core boot. Mid-quality.

Net: qualification distance = **18+ months of safety engineering + full MCAL rewrite + MISRA retrofit + toolchain swap + ISO 26262 work products from scratch**, well beyond the CEO plan's timeline accounting.

---

### 4. Confirm the gaps the CEO plan claims

| Plan claim | Reality in repo | Delta |
|---|---|---|
| "Crypto/Csm/CryIf entirely missing" | Files exist. Csm.c 39 lines with duplicate Init. CryIf.c 18 lines Init+ProcessJob returning OK. Crypto.c 35 lines with duplicate Init. | Plan understates — files exist as broken stubs. Functionally equivalent to missing, but repo pretends otherwise (SWS_COMPLIANCE_MATRIX marks them 5% coverage). **Worse than plan thought**: duplicate-init bug makes them non-compilable as-is. |
| "SecOC entirely missing" | File exists. SecOC.c = 9 lines: `SecOC_Init` storing `TRUE` to a bool. No other API. | Plan correct in practice. File is pretext, not implementation. |
| "Full Dcm with UDS services 0x10/0x22/0x27/0x2E/0x31/0x19 — only Dem stubs exist. Dcm not started." | Confirmed — no `src/Dcm/` directory, no Dcm.c/.h, no UDS service handlers. Dem is 37-line stub. | Plan correct. |
| "NvM/MemIf/Fee entirely missing" | Confirmed. No NvM, MemIf, or Fee directories under `src/`. | Plan correct. |
| "OS SC3 memory protection + timing protection — README explicitly says NOT supported. Major work item." | Confirmed. `Os_TimingProtection*` functions are budget-tracking with Det reports — no task kill. Zero MPU references. OS is cooperative (not preemptive), no context switch. README does say "No memory protection, timing protection" under Not Supported. | Plan correct. Bigger gap than "no SC3" — also no preemption. |
| "WdgM: real implementation (currently stub)." | WdgM.c is 245 lines of real alive-supervision code. | **Plan wrong — WdgM is the most complete of the "stub" modules.** Still no deadline supervision, no checkpoint graphs, no external supervision — but not a stub. |
| "Dem: real implementation (currently stub)." | Dem.c is 37 lines, array of event status, no DTC memory. | Plan correct. True stub. |
| "Ethernet stack — entirely missing" | Confirmed. No EthIf, TcpIp, SoAd, SomeIpXf in `src/`. No references in CMakeLists. | Plan correct. |
| "In-house TC3xx MCAL under `mcal/TC3xx/` (Can, Port, Mcu, Adc, Pwm, Dma)." | Confirmed. Code is real (1845 lines across 6 modules). *But targets wrong IP for TC377* — see §5. | Plan undersells the problem — not just "in-house vs iLLD decision"; the in-house MCAL is TC277/TC27x-MultiCAN-flavoured labelled TC3xx. |
| "Nm, CanNm stubs" | Nm.c 103 lines, CanNm.c 282 lines — partial implementations with state machines, timers, request/release. | **Plan wrong — these are not stubs, they are incomplete implementations.** |
| "CanTp stub" | CanTp.c 489 lines, state machine, segmentation, timers. | **Plan wrong — not a stub.** Missing SWS-mandatory APIs but substantive. |
| "Com/PduR/CanSM/CanIf/ComM real" | Confirmed. All have 100–500 line implementations. CanSM has duplicate-init bug. | Plan correct, with CanSM caveat. |
| "Det/EcuM/BswM real" | Confirmed. Det 96 lines, EcuM 418 lines, BswM 212 lines. | Plan correct. |
| "OS MVP multicore, RTE MVP static signal wrappers" | OS 1076 lines but cooperative + no protection. RTE is 4-signal hand-coded glue, not an AUTOSAR RTE. | Plan approximately correct; the word "MVP" is generous for Rte. |

Net: plan understates what exists for Nm/CanNm/CanTp/WdgM, and understates the *quality problem* with Crypto stack (not just missing — broken). The MCAL-silicon mismatch is the biggest unknown in the plan.

---

### 5. MCAL implementation depth

**This is the single most important finding.**

The MCAL labels itself TC3xx (see Can.c header line 5, Mcu.c header line 5, Port.c header line 5) and the CEO plan assumes it targets TC377. **It does not target TC377.**

Evidence:

- `mcal/TC3xx/Can/Can_Reg.h` lines 15–17:
  ```
  #define CAN0_BASE_ADDRESS       0xF0000000UL
  #define CAN1_BASE_ADDRESS       0xF0001000UL
  ```
  TC377's CAN peripheral is at `0xF0200000` (MCAN module) per the TC3xx User Manual. `0xF0000000` is TC27x MultiCAN.

- Register model in `Can_Reg.h` is MultiCAN: `Can_NCRType` (Node Control Register) with INIT/CCE/CALM bits; `Can_NBTRType` with BRP/SJW/TSEG1/TSEG2; Message Objects with `MOAR`, `MOAMR`, `MOCTR`, `MOSTAT`, `MOFCR` registers. **TC377 uses the Bosch M_CAN IP**, which has completely different registers: `CCCR` (CC Control), `NBTP` (Nominal Bit Timing), `DBTP` (Data Bit Timing), `RXF0C/RXF1C` (Rx FIFO Configuration), `TXBC` (Tx Buffer Configuration), `TXESC/RXESC` (element size), message RAM with dedicated Tx buffer / FIFO / event layout. No `MOAR`, no `MOCTR`.

- `Can_PackFastBitTiming` in Can.c line 116 uses a bit-layout `[Prescaler-1 : 10] [SJW-1 : 2] [TSEG1-1 : 4] [TSEG2-1 : 3]` — this is MultiCAN NBTR/NFCR layout, not M_CAN NBTP.

- Port/Dio registers — `Port_Reg.h` and `Port.c` use `PORT0_BASE_ADDRESS + (portIndex * PORT_PORT_SIZE)` abstraction. Plausible for TC3xx (TC377 has P00..P40 at `0xF003A000 + n*0x100`) but pin-mux register naming (IOCR/OMR/IOSR bits) was not checked in this audit. Conceptually closer to correct than the CAN driver.

- Mcu.c SCU access (`SCU_PMCSR`, `SCU_RSTSTAT`) — TC377 has SCU at `0xF0036000`; register name `PMCSR` is correct for TC3xx SCU. This module is plausibly correct.

**Implication:** the MCAL would run (incorrectly) on TC27x hardware and would not run at all on a TC377 TriBoard. The demo application claim ("CAN send/receive, wake/sleep, ADC/PWM/DMA/DIO demos on TC377 board") is unverifiable — there is no evidence the code has ever executed on the HITEX TriBoard. The only runtime evidence is 24 passing host unit tests in a simulator (`Can_Sim.c`).

**Decision this creates:** the MCAL strategy decision is not "keep in-house MCAL or migrate to iLLD" — it is "throw the existing MCAL away and start from iLLD, or throw the existing MCAL away and hand-write MCAN-accurate drivers." Neither is a small refactor. Integrating Infineon iLLD is ~2–3 months and carries licensing constraints for open-core. Hand-writing TC3xx MCAL MCAN/GTM/ADC/DMA from scratch is ~6–9 months and is what one of the incumbent Tier-1s you'd compete with has already paid for.

I would recommend **iLLD integration** unless licensing kills the open-core model. If licensing is a hard problem, the fallback is **AUTOSAR MCAL API over iLLD**: the top-half of MCAL written by this project, the register-level bottom-half provided by iLLD. That's the realistic v0.1 engineering path.

---

### 6. Build system

- `CMakeLists.txt` at repo root (168 lines) — uses `file(GLOB_RECURSE)` for sources (anti-pattern). Two build modes: target build (`NOT DISABLE_TARGET_MCAL`) and host build (`DISABLE_TARGET_MCAL=ON`). Host build skips `src/App/` and swaps MCAL sources for `mcal/host_mock/`. Coverage option `ENABLE_COVERAGE`. Conditional Tasking vs HighTec startup files. Not bad for a prototype; not acceptable for a qualification build.
- `build_test.sh` / `build_test.bat` — validate → generate → cmake → build → ctest. Standard. Works if tools are installed.
- `tools/toolchain-tc3xx.cmake`, `toolchain-tc3xx-hightec.cmake`, `toolchain-tc3xx-tasking.cmake` exist — cross-compile toolchain files. Not inspected deeply.
- Existing `build/` artifacts: host build succeeded on 2026-02-09 14:21. 8 unit test executables built and passed. No target/cross build artifacts in repo.
- I could not install cmake/gcc on this review machine, but the existing build output shows **the host configuration compiles and tests pass** because:
  - the main `autosar_bsw` library is never built in host mode (`if(NOT DISABLE_TARGET_MCAL) add_library(autosar_bsw ...)`),
  - the unit test executables individually link only the 8 modules they test,
  - the broken crypto/duplicate-init files are never in a link line,
  - the target-MCAL code with wrong registers is never exercised.
- **The repo has never demonstrably built in target-MCAL mode.** No build-status doc claims this. `COMPILATION_STATUS.md` says "READY TO COMPILE" (line 1, 3) but no log of an actual target build.

Assessment: the build system is **structured enough to grow into** but **nowhere near qualified-build-pipeline** (no reproducible toolchain lockfile, no compiler-qualified image, no tool version capture beyond the optional `tools/capture_tool_versions.py`, no signed build artifacts, no SBOM).

---

### 7. Test coverage

Real tests found and verified to pass (Feb 9, 2026 run per `build/Testing/Temporary/LastTest.log`):

| Executable | Tests | Coverage claim |
|---|---|---|
| unit_com_pdur | 6 | Com send/receive, PduR routing, Com periodic Tx, Rx deadline |
| unit_canif | 6 | Tx/Rx gating, dynamic Tx ID, offline blocking, transceiver mode |
| unit_comm | 3 | Mode request, invalid network, null pointer |
| unit_rte | 2 | Init defaults, pre-init write blocked |
| unit_mcal_port | 1 | Pin direction OMR bit toggle |
| unit_mcal_pwm | 1 | Duty-cycle read-back |
| unit_mcal_can | 4 | Simulated Tx/Rx/bus-off/wakeup (via Can_Sim.c mock) |
| unit_com (subdir) | 1 | "Com smoke" |
| **Total** | **24** | |

Modules with listed `test_*.c` files under `tests/unit/` that did not build (no CMake target):
- `test_CryIf.c`, `test_Csm.c` (note `tests/test_Csm.c` is at tests/ root!)
- Per-module dirs `tests/unit/{Adc,CanNm,CanSM,CanTp,CanTrcv,Com,ComM,CryIf,Crypto,Csm,Dio,Dma,KeyM,Mcu,PduR,StbM,Std_Types,WdgM,Xcp}/`
- These were created by the agent scaffolding cycle but never wired up to `tests/unit/CMakeLists.txt`. They are cargo-cult tests.

Missing tests for in-scope modules: EcuM, BswM, Det, Dem, Os, Adc (empty dir), Dma, Dio, Mcu, CanNm, CanSM (top level), CanTp, CanTrcv, Crypto, Csm, CryIf, KeyM, StbM, SecOC, Xcp, WdgM, WdgIf, SchM, Nm. That's ~22 in-scope modules without tests, 8 with tests.

No integration tests, no HIL tests, no MISRA-C analysis, no MC/DC coverage measurement, no static analysis fail-on-warning, no SIL replay against PCAN adversary (SecOC goal from plan), no fault injection, no back-to-back testing, no robustness tests, no resource-starvation tests.

Coverage claim grade: **D+**. The tests that exist are real; the breadth is ~15% of what's needed for even a demo profile, let alone ASIL B.

---

### 8. Tooling

- `tools/validate_config.py`, `tools/generate_config.py` — exist, work. Python 3 + stdlib ElementTree. No external dependencies.
- **`tools/arxml_parser.py` does NOT parse AUTOSAR ARXML.** It parses the custom schema shown in `config/modules/*.arxml` (flat `<MODULE SHORT-NAME="X"><CONTROLLERS><CONTROLLER ID="0" BAUDRATE="500000" .../></CONTROLLERS></MODULE>`). Real AUTOSAR ARXML is `<AR-PACKAGES>` / `<AR-PACKAGE>` / `<SHORT-NAME>` with namespaced `<DEFINITION-REF>` references; attribute-based in AUTOSAR is rare (most values are child elements). No namespace handling. No schema validation against ECUC XSD.
- **No tool produced here will consume or produce files compatible with DaVinci Configurator, EB tresos, Elektrobit Safe, Vector PREEvision, or CANoe.** That blocks a major plank of the "MiniAUTOSAR feels like modern software" pitch, which relies on interop with incumbent tooling.
- Good utilities exist alongside: `tools/doc_lint.py`, `tools/traceability_lint.py`, `tools/generate_traceability_matrix.py`, `tools/evidence_pack_lint.py`, `tools/gate5_check.py`, `tools/package_submission.py`, `tools/run_ctest_evidence.py`, `tools/quality_gates.py`, `tools/capture_tool_versions.py`. These are real scaffolding (not inspected in depth). They implement the process-gate plumbing the operator agent was told to build, and they do plumb — but they audit against documents that are themselves templates, so they pass by vacuous truth.
- `generate_config.py` produces C files directly via f-string templating. Not schema-driven — one Python function per module. Any ARXML-driven real-AUTOSAR generator will replace this wholesale. Treat it as scaffolding, not a tool to harden.

Tool grade: **D+** for ARXML handling (custom schema masquerading as AUTOSAR), **C** for surrounding pipeline plumbing.

---

### 9. CI

Two workflows:
- `.github/workflows/ci.yml` — substantive: ubuntu-latest, install cmake/python/gcovr/bandit, host build with coverage, ctest, gcovr summary, quality_gates.py, generated-config determinism check, doc_lint, traceability matrix generation+diff, traceability_lint, evidence_pack_lint, cppcheck static analysis, bandit security scan, tool-version capture, submission package build, gate5_check, artifact upload. Looks serious.
- `.github/workflows/sil-ci.yml` — simpler, duplicative, host build + ctest only, allows failures (`ctest ... || true` — **silently green on test failure**).

Concerns:
- The full ci.yml depends on ~8 Python scripts under `tools/`. If any script has changed behaviour since last green, CI will fail. No history of green runs verifiable in the repo (no status badge committed to README).
- cppcheck runs with `--error-exitcode=2` — will fail CI on *any* style/warning finding. Likely too tight for a scaffold-quality repo; probably why CI has not been committed-green-run visibly.
- Generated-config determinism gate is good — but ARXML-generator is non-AUTOSAR, so the gate protects the custom schema, not a real one.
- No cross-compile step. No TriCore build. No target HIL gate. No fuzzing. No MISRA gate. No license scanner (FOSSA/Scancode) — essential for open-core.
- No release workflow, no tag signing, no SBOM auto-commit.

CI grade: **C-** for basic hygiene, **D** for safety-qualification gates.

---

### 10. Documentation

Volume is there; signal-to-noise ratio is low.

- `docs/01_feasibility_assessment.md` through `docs/06_test_plan.md` — slim-profile project docs. Mostly useful. These pre-date the new dual-wedge / dual-qualification scope and will need rewriting.
- `docs/AUTOSAR_COVERAGE.md` — honest self-assessment. Good.
- `docs/SWS_COMPLIANCE_MATRIX.md` — feature-bucket-level, not SWS-requirement-ID-level. Honest about "Partial/Missing". Useful internal tracker; not acceptable for qualification dossier.
- `docs/SRS/<Module>.md` (30 files) — 8 generic requirements per module, 18 lines each. Placeholder content. TÜV-useless.
- `docs/SWAD/<Module>.md`, `docs/SWDD/<Module>.md`, `docs/SWUT/<Module>.md` — same quality level.
- `docs/PRODUCT_SCOPE.md` — says "every module In Scope=YES." That's a qualification nightmare — you cannot put Crypto/Csm/SecOC/Xcp/KeyM/StbM "in scope" when they are 9–85 line stubs.
- `docs/QUALITY_GATES.md`, `docs/TOOL_CONFIDENCE.md`, `docs/DOC_PACK_STANDARD.md`, `docs/RELEASE.md` — process templates.
- `docs/aspice/` — ASPICE work product scaffolding per process/practice. Process descriptions rather than product content.
- `docs/implementation/TODOS.md` — legit backlog, paused at 2026-02-07.
- `README.md`, `ASSUMPTIONS.md`, `CERTIFICATION_READINESS.md`, `NEXT.md`, `WORKLOG.md`, `OPERATOR_DELIVERABLES.md`, `BUILD_STATUS.md`, `COMPILATION_STATUS.md`, `BUILD_INSTRUCTIONS.md` — active operator/agent artifacts. Some useful, many overlap.

Reusability for the expanded dual-wedge dual-qualification scope:
- **Reusable as-is (~10%):** AUTOSAR_COVERAGE.md (honest tracker), SWS_COMPLIANCE_MATRIX.md (with rewrite to SWS-REQ-level), docs/01–04 for slim-profile context, WORKLOG.md/NEXT.md pattern, OPERATOR_DELIVERABLES.md format.
- **Rewrite for new scope (~30%):** CERTIFICATION_READINESS.md, PRODUCT_SCOPE.md, README.md, 05/06 plan docs.
- **Throw away and restart (~60%):** all SRS/SWAD/SWDD/SWUT template files, TRACEABILITY_MATRIX.csv, ASPICE/ISO26262 process placeholders. Real qualification content is faster to author than retrofitting templates.

Docs grade: **C** for volume/organization, **F** for content depth against qualification claim.

---

### 11. Process artifacts

- `TIC_Process_and_WP_Handbook_v1_9.html` (not inspected here — HTML) — Thinking in Code's internal process handbook. Assumed real reference material.
- `process/` — ~150+ markdown files across ISO 26262 / ASPICE 4.0 / ISO 21434 / IATF 16949 / ISO 27001 / ISO 9001 / templates / audit pack folders. Content sampled: 80–110-line process descriptions ("Purpose / Roles / Entry criteria / Inputs / Activities / Outputs / Evidence"). These are **generic meta-process how-to docs**, not product-specific work products.
- `evidence/05_Submission_Package/submission_package.zip` exists as a placeholder, probably empty/placeholder content.

A real TÜV dossier needs:
- Item Definition, HARA, Safety Goals, FSC, TSC, SW-SR, SW-AD, SW-DD, SW test reports, integration test reports, safety analyses (FMEA/FTA/DFA/FI), tool qualification reports, assumptions of use, safety case report, review records, CM plan, change records, supplier-evidence, manufacturing traceability (N/A for pure-SW but still addressed).

The repo has **generic template text for every one of those**, and **product-specific content for none of them**.

Process grade: **D+** — scaffolding without substance. A 3-week focused sprint by one safety engineer could turn the process scaffolding into actual product-specific work products for Item Definition + HARA + Safety Goals + top-level AoU. Everything downstream depends on those.

---

### 12. Multi-agent operator workflow

- `.github/agents/master_prompt.md` — 75-line operator prompt for a 28-agent team (Coordinator, Repo Analyst, Agents 3–30 Implementers, QA, Doc/UX). Ran on 2026-02-06 per WORKLOG.md. Produced the module-scaffold + test-stubs + docs-templates + CI-skeleton pass.
- `.github/agents/agents_team.md`, `implementer_CanTrcv.agent.md`, `implementer_Mcu.agent.md` — per-agent playbooks.
- `NEXT.md` lists "Agent 22: CryIf/Crypto/Csm — crypto stubs", "Agent 23: SecOC — security stubs" — confirms the stubs were produced by autonomous implementers.

This workflow produced:
- Real scaffolding (module directory layout, Std_Types/Det patterns, 8 working unit tests, CI skeleton, ARXML→C generator, ctest, coverage).
- Unreviewed broken code (duplicate-init files, concatenated skeletons, wrong-IP MCAL, stub files called "implemented" in coverage tables).
- Template-text safety/ASPICE docs that would not survive a qualification review.
- A `docs/aspice/` + `process/` + `evidence/` tree that looks professional from outside but is vacuous from inside.

**Recommendation on the workflow for the expanded v0.1 scope:** do not rerun this pattern. Specifically:

- The duplicate-init bug is the signature failure mode: parallel agents cannot deduplicate their own output without human review of every file they touch. With 28 implementers and no per-commit compile+diff review, this failure mode is guaranteed at scale.
- The process-doc pattern (generate the meta-template, not the product content) is another signature failure: agents writing qualification documents without a specific HARA/ASIL/AoU ground truth produce plausible-sounding placeholder text forever.
- Agents are *good at scaffolding* and *bad at product-specific content*. Use agents for: module directory creation, test-framework wiring, CI workflow setup, API-signature stubbing, coverage table tracking, doc linting.
- Use humans (Daniel) for: module semantics, SWS-clause mapping, MCAL silicon truth, crypto primitive choice, ASIL assignment, tool qualification, review gating.
- If the agent workflow continues: add a hard CI gate that blocks PRs with duplicate symbols in a TU (`nm` / `readelf` symbol dedup check), block PRs adding `*.md` under docs/SRS/SWAD/SWDD/SWUT/ASPICE without a human-written Item Definition or HARA line referenced, require that any `_Init` function that stores a bool and returns must fail CI if the surrounding module has <50% SWS API coverage per a hand-maintained manifest.

Workflow grade as executed: **D**. Workflow potential if gated: **B+**.

---

### 13. Demo application

- `src/App/main.c` (7 lines) calls `StartOS()`.
- `src/App/App.c` (72 lines) — cyclic main function: increments tick, flips LED4 every 500 ticks, reads Adc group 0, starts DMA copy, writes temp/vbatt/tick/flags to Rte, reads led-command/sleep-request from Rte, drives PWM on LED channel, reads BUTTON0 on Dio, requests shutdown on button press or sleepReq. Calls `TpUpper_Init()` (upper-layer TP glue). Sane demo.
- `src/App/TpUpper.c/.h` — upper-layer TP test scaffolding.
- `src/Board/*` — TriBoard LED/button pin abstraction, plausible.
- `tools/demo.dbc` — communication matrix for the CAN demo.

This is a competent generic embedded demo: CAN FD transmit of a 4-signal PDU, CAN FD receive controlling an LED and requesting sleep, wake-via-button, Dio heartbeat, Adc sampling with DMA. Real but generic.

**Mapping to v0.1 design-partner demos:**
- **SRR radar wedge:** demo is insufficient. A radar-credible demo needs 400kHz-capable SPI/LVDS MMIC interface (not provided), radar-frame buffer management, Dem DTCs for radar-specific faults (MMIC comm loss, thermal shutdown, antenna calibration drift), SecOC-authenticated radar-data-over-CAN-FD at a realistic cadence, typical radar task structure (10–50ms cycles, jitter <100μs, MC/DC-covered). Plan's estimate of "4–6 weeks to refactor demo into SRR-radar reference" is optimistic by 2×. Realistic: 8–12 weeks including adding CDD for MMIC.
- **Gateway wedge:** demo is insufficient. Gateway needs Ethernet stack (plan acknowledges), SomeIp/SomeIpXf, service-oriented signal routing, diagnostic routing (Dcm-over-DoIP), SecOC for CAN-to-Ethernet gateway, multiple CAN channels simultaneously. Current demo has 1× CAN, 0× Ethernet, 0× routing complexity. Realistic gateway demo: 16–24 weeks.

Demo grade: **B for generic "CAN echo board"**, **D for SRR-radar reference**, **F for gateway reference**. Good bones; wedge-specific content unbuilt.

---

## Critical gaps for v0.1 (priority-ordered)

| # | Gap | Effort estimate | Blocks |
|---|---|---|---|
| 1 | **MCAL wrong silicon.** Rewrite Can MCAL against Bosch M_CAN IP, or integrate iLLD. Verify Mcu/Port/Dio/Adc/Pwm/Dma register addresses against TC377 manual. | 2–6 months (iLLD path: 2–3mo; hand-written M_CAN: 6mo) | Target board never executed code; all integration testing; all HIL; any design-partner demo. |
| 2 | **Fix the 8 duplicate-init files.** Deduplicate Csm/Crypto/CanSM/CanNm/KeyM/StbM/Xcp/Dio by hand, keep the better implementation, add compile+link CI gate to prevent regression. | 1 week | Target build; full-stack integration; any CI that compiles main library. |
| 3 | **Real crypto stack.** Csm API surface (Hash, MAC, AsymmetricSignature, RandomGenerate, KeyElementSet/Get, KeyDerive), CryIf routing, Crypto driver integrating with Infineon HSM firmware or mbedTLS (host) / wolfSSL. | 4–6 months | SecOC; any security-related design-partner demo; ISO 26262 ASIL B. |
| 4 | **SecOC real implementation.** Freshness value handling, authentication sequence (AH = MAC over PDU+auth counter), SecOC_VerificationStatusCallout, data-ID policy, replay protection, degraded-state response. | 2–3 months after Csm | Design-partner demo; safety claim; radar product story. |
| 5 | **Dcm UDS services 0x10/0x22/0x27/0x2E/0x31/0x19.** Session mgmt, security access (seed/key), data ID R/W, routine control, read DTC information. Requires NvM for DTC persistence. | 3–5 months | Every OEM requirement; ASPICE claim; radar/gateway demo. |
| 6 | **NvM + MemIf + Fee.** Block management, priority-based Nv request queue, CRC, redundant blocks, Fee for emulated EEPROM on TC377 PFlash/DFlash. | 2–3 months | Dem DTC persistence; Dcm DID storage. |
| 7 | **Full Dem.** Event memory, operation cycles, DTC aging, freeze frames, extended data records, Dem_GetDTCByOccurrenceTime, NvM hooks. | 2 months | Dcm 0x19; warranty reporting; ISO 26262. |
| 8 | **OS SC3.** Preemptive scheduling (actual context switch, not inline call), Trusted/Non-Trusted OS applications, MPU-based memory partitions, OsApplication Terminate, Protection Hook, ProtectionReturnActions, memory-map-aware linker script. | 4–6 months (depends on M_CAN MCAL being ready first for board-level verification) | Freedom from interference; ASIL B SW-AS; SEooC AoU. |
| 9 | **Real AUTOSAR RTE.** Generator (not hand-written wrappers) driven by SWC description ARXML, port/connector/runnable model, static scheduling into OS tasks, sender-receiver + client-server + mode-switch ports. | 4–6 months | Any real customer-SWC integration; ASPICE SWE.1→SWE.2. |
| 10 | **Real AUTOSAR ARXML schema + tooling.** Replace custom flat XML with AUTOSAR 4.x ECUC/EcuC-XSD-compliant generator. Enable interop with DaVinci/tresos/CANoe. | 3–4 months | Customer tool interop story; web config tool plank; EXP-4 SaaS. |
| 11 | **Ethernet stack** (EthIf, TcpIp, SoAd, SomeIpXf). | 4–6 months (entirely new work) | Gateway wedge. |
| 12 | **Real WdgM + Wdg driver.** Deadline supervision, checkpoint graphs, external Wdg-device driver. WdgM has alive-supervision; rest missing. | 1–2 months | ASIL B freedom from interference; fault reaction time claim. |
| 13 | **ISO 26262 work products: Item Def + HARA + Safety Goals + AoU + TSC + SafetyCase + DFA + FMEA + Tool Qualification.** | 3–4 months (one safety engineer) | TÜV submission; ASIL B claim; commercial credibility. |
| 14 | **MISRA C:2012 retrofit.** Static analysis rule set, automated checker integration, deviation records, compliance matrix. | 2 months concurrent | ISO 26262-6 Table 1 item 1b. |
| 15 | **Toolchain switch** from GCC to HighTec GCC (qualified) or Tasking VX-TriCore. Dual-toolchain CI. | 2–4 weeks | ISO 26262 tool qualification; qualified release artifact. |
| 16 | **Real MCAL tests + HIL.** Currently host-only with Can_Sim. Need TC377 board HIL with at least CAN loopback, ADC, DIO, PWM, DMA verification. | 2 months + HIL fixture build | SEooC V&V evidence. |

Total to v0.1 if all pursued sequentially: ~30 person-months. In parallel with 2-engineer team: **14–20 months**, consistent with plan estimate. **The plan's estimate holds up only if the MCAL silicon mismatch is decided in the first 2 weeks and the crypto stubs are thrown away and restarted.**

---

## Confirmed claims vs CEO plan

| CEO plan claim | Reality | Verdict |
|---|---|---|
| "Det, EcuM, BswM — Real" | Real, 96/418/212 lines. | ✅ Confirmed |
| "SchM, Dem, WdgIf, WdgM — Stub" | SchM stub, Dem stub, WdgIf partial, **WdgM is 245-line real implementation**. | ❌ WdgM wrongly listed |
| "OS MVP multicore scheduler — NO SC3 yet" | OS is cooperative (no preemption), no MPU, no SC3. 1076 lines with tasks/alarms/events/counters/schedule tables/spinlocks/timing-budget tracking. | ✅ Confirmed (plus no preemption) |
| "RTE MVP static signal wrappers" | 4-signal hand-coded Rte_Write_*/Rte_Read_* API. Not an AUTOSAR RTE — no SWC/port/runnable/connector. | ✅ Confirmed in spirit, misleading label |
| "Com, PduR — Real" | Both real, with acknowledged limitations (byte-aligned signals only, no gateway routing). | ✅ Confirmed |
| "CanSM, CanIf, ComM — Real" | CanIf real (441 lines), ComM real (126 lines), **CanSM has duplicate-Init bug** (stub+real concatenated, won't compile). | ⚠️ CanSM broken |
| "Can (MCAL) — Real, CAN-FD capable" | MCAL exists at 871 lines. **Wrong register set for TC377** — targets MultiCAN, not M_CAN. | ❌ MCAL wrong for TC377 |
| "Nm, CanNm, CanTp — Stubs" | Nm 103 lines, CanNm 282 lines, CanTp 489 lines — partial implementations, not stubs. | ❌ Mislabelled as stub |
| "Port, Dio, Adc, Pwm, Dma, Mcu (MCAL) — Real" | All have real code. Correctness vs TC377 not audited deeply but bases (`PORT0`, SCU_BASE) plausible. | ⚠️ Needs silicon audit |
| "Crypto/Csm/CryIf — entirely missing" | Files exist, broken stubs with duplicate inits. Functionally missing. | ⚠️ Plan right in outcome, wrong in detail |
| "SecOC — entirely missing" | 9-line Init-only stub. Effectively missing. | ✅ Confirmed |
| "Ethernet stack — entirely missing" | Confirmed — no EthIf/TcpIp/SoAd. | ✅ Confirmed |
| "NvM/MemIf/Fee — entirely missing" | Confirmed. | ✅ Confirmed |
| "Full Dcm not started, only Dem stubs exist" | Confirmed — no src/Dcm/, Dem is 37-line stub. | ✅ Confirmed |
| "OS SC3 memory protection + timing protection — major work item" | Confirmed — no MPU, no preemption, timing is report-only. | ✅ Confirmed |
| "Decision required before more BSW work proceeds: in-house MCAL vs iLLD" | The in-house MCAL **targets wrong IP for TC377**. Decision is more acute than plan framed — it's "rewrite or integrate iLLD", not "keep or migrate". | ❌ Plan underestimates decision weight |
| "Existing code saves 4–6 months on BSW skeleton" | True for Com/CanIf/PduR/Det/EcuM/BswM/WdgM skeletons. False for Rte (calling it RTE is overstated), Crypto (broken), SecOC (9 lines), Dcm (nonexistent), NvM (nonexistent), OS SC3 (not started). | ⚠️ Partially true — the savings are on the easier-half, not the hard-half |
| "14–20 months revised estimate to v0.1" | Directionally right, assuming MCAL decision is bold and crypto stack is rebuilt not patched. If teams try to fix the existing crypto stubs in-place, add 3–6 months. | ⚠️ Holds only with MCAL + crypto reset |

**Summary:** the plan's reality check captured the high-order truth but missed three severities: (1) MCAL wrong silicon, (2) crypto stubs are broken-compile rather than just empty, (3) WdgM is further along than claimed. Two of those make the situation worse, one makes it better.

---

## Recommended next actions

### This week (2026-04-19 → 2026-04-26)

1. **MCAL silicon decision.** Open the TC377 User Manual V1.1 (or later) chapter on MCAN. Compare `mcal/TC3xx/Can/Can_Reg.h` register layout and `CAN0_BASE_ADDRESS` value. Confirm the mismatch independently in 2 hours. Then choose: (a) integrate Infineon iLLD (probable 2–3 month cost), (b) rewrite in-house MCAL against Bosch M_CAN IP (6+ month cost), (c) AUTOSAR-API-over-iLLD hybrid. Document decision as an ADR-001 in `docs/adr/`. Do not start any BSW coupling work to the broken MCAL.

2. **Dedupe the 8 broken files.** Half-day job. Pick the better implementation in each file, delete the other, commit with clear message. Add a CI step that runs `grep -cE "^void [A-Z][A-Za-z]+_Init\b"` per .c file and fails if >1.

3. **Flag PRODUCT_SCOPE.md as stale.** Nothing under `src/Crypto`, `src/CryIf`, `src/Csm`, `src/SecOC`, `src/KeyM`, `src/StbM`, `src/Xcp`, `src/Dcm` (absent), `src/NvM` (absent), `src/MemIf` (absent), `src/Fee` (absent), `src/EthIf/TcpIp/SoAd/SomeIpXf` (absent) should be listed `In Scope: YES`. Fix the scope document to match reality. TÜV-adjacent documents must reflect what's really there.

4. **Kill the process-template + SRS-stub pipeline.** Delete or move to `docs/_archive/` all 30 SRS files, 30+ SWAD/SWDD/SWUT files with 8-generic-REQ content. Keep the `docs/` structure; restart content authoring only when a real Item Definition exists.

5. **Decide whether to open-source now.** EXP-1 plan says yes, v0.1. If yes: (a) audit existing content for IP-cleanliness, (b) replace LICENSE placeholder with Apache-2.0, (c) write CONTRIBUTING.md, (d) add CODE_OF_CONDUCT.md, (e) write HERE_BE_DRAGONS.md that honestly describes code state (saves a lot of GitHub-issue churn). If no: park EXP-1 until ~M6.

6. **Email to design partner #1 per office-hours assignment.** Target: 2026-04-30. This has no technical dependency. Do it.

### This month (April–May 2026)

7. Execute the MCAL decision. Start the work. Budget 2 engineers.
8. Restart the crypto stack from zero. Do not try to fix the broken stubs. Start with Csm/CryIf/Crypto API skeleton that compiles and has 1 working job (SHA-256 via Infineon HSM firmware or mbedTLS as first cut). Then SecOC MAC-generation and MAC-verification against test vectors.
9. Author a real Item Definition for the TC377 SRR radar reference ECU. 1-week sprint with one safety engineer. Output: one 8–15 page PDF defining the item (boundary, function, operating situations, interfaces, failure modes). Nothing else in ISO 26262 lands without this.
10. Author a HARA against the Item Definition. Another week. Output: top-level safety goals with ASIL (B target), S/E/C rationale, operational situations enumerated.
11. Decide MCAL strategy ADR lock-in. Communicate to team.
12. Decide toolchain ADR (GCC community + HighTec qualified, or Tasking VX-TriCore qualified). Budget-impacting.
13. Contact assessor bodies per plan (TÜV SÜD / TÜV Rheinland / DNV). Lock M3–M6 assessment slot. Do not wait for full code readiness — you are booking calendar, not submitting code yet.
14. Write the `HERE_BE_DRAGONS.md` style honest internal-status doc so any new hire doesn't waste a month thinking the repo is further along than it is.

### This quarter (April–July 2026)

15. Land the MCAL rewrite/integration. Verify on HITEX TriBoard. First HIL smoke test: power on, clock up, CAN controller init, send 1 frame at 500kbps, receive it back via loopback. This is the real "does the code drive the silicon" gate.
16. Land basic crypto stack with 1 primitive (SHA-256 + AES-128-CMAC via HSM) routing through Csm→CryIf→Crypto→HSM.
17. Land SecOC authenticated CAN-FD message flow on the board with tested freshness value handling. This is the Codex-recommended Month-3 vertical slice — absolutely do it. It is the single most important demo artifact for design-partner conversations.
18. Land NvM + Fee on TC377 DFlash. Block write/read with CRC. Test power-cycle data retention.
19. Land OS context-switch + basic MPU-based memory-protection prototype, even if only 2-partition. Document freedom-from-interference argument against that.
20. Start Dem event memory + Dcm UDS-0x19 + UDS-0x10 + UDS-0x22. Minimum viable diagnostic stack.
21. Complete Item Definition → HARA → Safety Goals → TSC (Technical Safety Concept) → SW-SR (Software Safety Requirements) → SW-AD (Software Architecture Design, with DFA argument) full chain for the 8-module SRR vertical slice. Not the full stack, just the slice. This is the evidence package you show TÜV at M6 to validate the approach.
22. Repair CI to include a target-MCAL build (cross-compile TriCore via self-hosted runner). CI that only builds host is low-value for a safety-critical embedded stack.
23. Adopt MISRA C:2012 in CI with exemption register. Target 0 mandatory violations, <20 justified advisory deviations by end of quarter.

### Explicitly out of scope (push to v0.2+)

- Ethernet stack (2–3 months alone; start only after SRR vertical slice validates demand).
- SaaS web config tool.
- Full Dcm (all UDS services beyond the 6 named).
- Gateway wedge demo — revisit after M3 signals whether gateway design-partner interest exists.
- Rust migration.
- China GTM.
- VS Code extension.
- Safety Manual auto-gen.

---

## Scores

### Code quality: **5/10**

Justification:
- Consistent style, Std_Types usage, Det reporting pattern in good modules: **+2**
- Reasonable module decomposition, clean header/source split, working test micro-framework: **+1**
- Substantive OS and CAN-stack implementations (despite gaps): **+1**
- Honest internal self-assessment in AUTOSAR_COVERAGE.md: **+1**
- 8 files with duplicate function definitions (won't link in full build): **-2**
- MCAL targets wrong silicon IP vs declared MCU: **-1**
- Fake-AUTOSAR ARXML schema: **-1**
- RTE is not an RTE: **-1**
- No MISRA compliance, mixed bool/boolean: **-1**
- Agent-merge artifacts throughout: **-1**
- `file(GLOB_RECURSE)`, other CMake anti-patterns: **-0.5**
- Working tests pass, build system has bones: **+1.5**

Net: 5/10. Real engineering happened here, but quality-control collapsed at the agent-merge step.

### AUTOSAR conformance: **4/10**

Justification:
- Function names and signatures roughly match SWS R24-11 for EcuM, Com, PduR, CanIf, BswM, Det: **+2**
- Module structure matches AUTOSAR BSW layering (MCAL → IfLayer → SM → Services → RTE): **+1**
- Honest internal SWS_COMPLIANCE_MATRIX tracker: **+1**
- Crypto/Csm/CryIf/SecOC/KeyM/StbM are Init-only, not SWS-conformant: **-1**
- Rte is not AUTOSAR RTE (no SWC/port/runnable concept): **-1**
- OS is cooperative + no MPU (SWS OS SC3/SC4 demands MPU + preemption): **-2**
- No Dcm, no NvM, no MemIf, no Fee, no WdgM checkpoint graphs, no Ethernet stack: **-1**
- ARXML is not AUTOSAR ARXML: **-1**
- Non-standard `Can_RegisterCallbacks` pattern between MCAL and CanIf (violates SWS-defined direction): **-0.5**
- CanIf API ID misuse (TRANSMIT_API_ID reported from RxIndication) — minor but symptomatic: **-0.5**
- Target-hardware MCAL register model is wrong for declared TC377: **-1**

Net: 4/10. AUTOSAR-shaped rather than AUTOSAR-compliant. The gap from "shaped" to "compliant" on this base is 18+ months of work.

### Safety qualifiability: **1/10**

Justification:
- Some modules have defensive-coding pattern (NULL checks, Det reporting, bounds): **+1**
- Module-level file headers, some traceability intent: **+0.5**
- ISO 26262 process framework exists at template level (some review-response value): **+0.5**
- No Item Definition: **-1**
- No HARA / Safety Goals / ASIL assignment: **-1**
- No Assumptions of Use (mandatory for SEooC): **-1**
- No TSC / FSC / SW-SR: **-1**
- No Safety Case: **-1**
- No DFA / FMEA / FTA: **-1**
- No Tool Qualification (and GCC is unqualified): **-0.5**
- No MISRA compliance: **-0.5**
- Broken code (duplicate-init × 8 files, wrong-IP MCAL) contradicts any functional-safety claim: **-1**
- SRS/SWAD/SWDD/SWUT documents are 8-generic-REQ placeholders: **-1**
- No independent review records, no configuration-management baselines: **-0.5**

Net: **1/10**. This is the hardest score to be kind about. The codebase has not started the safety journey, despite the `process/` and `docs/aspice/` scaffolding that suggests it has. An assessor would not engage against this artifact — they would ask to come back when product-specific work products exist.

---

## Closing

What is here is worth something: ~6 months of real work, a working host-test suite, a defensible BSW skeleton for 6-8 of the easier modules, a demo app that exercises a TriBoard. That is the foundation.

What is not here — and what the CEO plan's next 14–20 months of v0.1 scope must produce — is everything that makes the product *safe* and *usable by a Tier-1 SRR radar program*:

- Correct MCAL for the declared silicon.
- Real AUTOSAR Rte with generator.
- Real crypto stack (ANY primitive working end-to-end) + SecOC that passes replay/tamper adversary tests.
- Real Dcm with the named 6 UDS services.
- Real NvM with CRC'd block management on DFlash.
- Real OS SC3 with preemption + MPU.
- Real ISO 26262 work products: Item Definition first, then HARA, then every document downstream of those.
- Real AUTOSAR ARXML schema + tooling that interops with incumbent tools.
- Real HIL evidence on a TC377 TriBoard.

The 14–20 month estimate is achievable *if* the MCAL decision is resolved in April 2026, the crypto stubs are discarded and restarted from zero, the process-document scaffolding is replaced with product-specific safety content, and the Codex-style 8-module SecOC CAN-FD vertical slice becomes the M3 demo target. Slip any of those and v0.1 slides past 2027.

The M3 red-flag checkpoint that Daniel committed to (per CEO plan T2) — "if no design partner architecture review by M3, pivot to Approach C Phase 2" — is the right instrument. Given the state of the code today, M3 will expose whether the dual-wedge thesis is validated OR whether the existing foundation has been repurposed for the SRR vertical slice only, at which point Approach C becomes the disciplined move. Don't lose that checkpoint to sunk-cost reasoning.

*— end of review —*
