# TARGET_VERIFICATION_CHECKLIST.md

Last updated: 2026-04-21
Status: ACTIVE — pre-conditions for "TC377 hardware bring-up complete"
Context: HITEX KIT_A2G_TC377_5V_TRB_S TriBoard, MCAL strategy per ADR-001 (iLLD hybrid)

This checklist is the manual gate that substitutes for a self-hosted CI runner until
one is available. Every step must pass before any hardware-dependent claim is made to
a design partner. Each step records: the exact command/tool used, the expected output,
the actual output, the date, and the initials of the person who ran it.

No step may be marked PASS by inference, simulation, or assumption. Pass = ran on
physical hardware, observed expected output.

---

## Pre-conditions (required before Step 1)

- [ ] iLLD_TC3xx obtained from Infineon (version pinned in `mcal/TC3xx/.iLLD_version`)
- [ ] iLLD license terms verified and recorded in `docs/THIRD_PARTY_LICENSES.md`
- [ ] ADR-001 status is ACCEPTED (Codex + Grok both cleared)
- [ ] ADR-002 (toolchain) status is ACCEPTED
- [ ] CMake ≥ 3.15 installed and on PATH (verify with `cmake --version`)
- [ ] HighTec GCC for TriCore (or Tasking ctc) installed and on PATH, version recorded
- [ ] HITEX TriBoard powered, USB-to-JTAG (Infineon DAP or Segger J-Link) connected
- [ ] Debugger/flash tool version recorded (e.g. Segger J-Link V7.x, UDE V5.x)
- [ ] Oscilloscope or CANalyzer/PCAN with CAN DB available for CAN frame verification
- [ ] DC bench supply (5V, 500mA minimum) or USB-powered TriBoard, voltage confirmed

---

## Phase 1.5 smoke tests (run BEFORE Step 1 — cheap early gate)

These two smoke tests catch build-system and compile-time regressions without
requiring target hardware. Run after every Phase-level change. Phase 3 wires
the Can_Cbk.h seam + Mcu_InitClock/DistributePllClock split + iLLD_ROOT
fail-fast — all three must leave these smoke tests green.

### 1.5a: Host-mock build (DISABLE_TARGET_MCAL=ON)

Verifies the BSW + host-mock MCAL still compile together without iLLD. Must
pass with 0 errors before any target-mode build is attempted.

**Command:**
```
cmake -B build -DDISABLE_TARGET_MCAL=ON
cmake --build build
```

**Status (2026-04-22, post-Phase-4b run):**

| Field | Value |
|---|---|
| Date | 2026-04-22 |
| Operator | daniel.turcu |
| CMake version | 4.3.1 (installed via `winget install Kitware.CMake`) |
| Host compiler | gcc 15.2.0 (MSYS2 mingw64) |
| Generator | `MinGW Makefiles` |
| Configure result | PASS (0 errors, 0 warnings) |
| Build result | PASS — 100% built, 23 unit test targets |
| ctest result | **PASS — 23/23, 0 failures, 61.04 s** |
| 1.5a result | **PASS** |

Getting to green required these pre-existing latent bugfixes (all landed alongside
Phase 4b, none are Phase 3 regressions — the host build had never actually been
run since before CMake was uninstalled from the dev PC):
- `mcal/TC3xx/Can/Can_Reg.h` — removed orphaned `Can_BitTimingType` / `Can_HwHandleType` / `Can_Get*FromHth` declarations that clashed with R24-11 `Can_Arch.h`.
- `mcal/TC3xx/Pwm/Pwm.c` software-fallback branch (`PWM_HW_ENABLE=0`) swapped `Dio_WriteChannel(DIO_CHANNEL(...), ...)` onto the available MCAL API via `DIO_LEVEL_*` constants. `unit_mcal_pwm` CMake now includes `mcal/TC3xx/Dio` BEFORE `src/Dio` so `Dio.h` resolves to the MCAL header.
- `tests/unit/{CanSM,Csm,ComM,StbM,KeyM}/test_*.c` — fixed unterminated `printf("... PASS` string literals (literal newlines in the middle of the string).
- `tests/unit/CanTrcv/test_cantrcv.c` — replaced non-existent `CANTRCV_TRCVMODE_UNKNOWN` with a real sentinel (`STANDBY`).
- `tests/unit/stubs/EcuM_Stub.c` + `Com_Stub.c` (new) — link dependencies for `unit_cantrcv` and `unit_pdur_routing`.
- Generator: dropped duplicate `CAN_VENDOR_ID` / `MCU_VENDOR_ID` emission from `Can_Cfg.h` / `Mcu_Cfg.h` (they already live in the `*_Arch.h` headers).

### 1.5b: TriCore cross-compile (DISABLE_TARGET_MCAL=OFF, iLLD_ROOT set)

Verifies the iLLD adapter compiles cleanly for TriCore. Goes hand-in-hand
with the FATAL_ERROR guard added in Phase 3 (`CMakeLists.txt`): missing
`iLLD_ROOT` must now fail at configure time rather than deep in compile.

**Command:**
```
cmake -B build_tc377 \
      -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake \
      -DDISABLE_TARGET_MCAL=OFF \
      -DiLLD_ROOT=<path-to-iLLD-V1.21.0>
cmake --build build_tc377 2>&1 | tee build_tc377.log
```

#### 1.5b-compile interim status (2026-04-22)

Partial run with `DISABLE_TARGET_MCAL=ON` (host-mock MCAL, no iLLD) to
isolate the toolchain wiring from the iLLD adapter. Confirms the BSW
sources and host mocks are TriCore-clean before the full iLLD build.

| Field | Value |
|---|---|
| Date | 2026-04-22 |
| Operator | daniel.turcu |
| HighTec GCC version | tricore-gcc 4.9.4 (HDP-v4.9.3.0-infineon-1.0-fb21a99) |
| iLLD version | NOT INSTALLED — full 1.5b blocked pending iLLD drop |
| CMake version | 4.3.1 |
| Build generator | MinGW Makefiles |
| Configure result | PASS — HighTec prefix auto-detected as `tricore-` |
| Compile result | **PASS** — 80/80 .c files compile, 0 compile errors, 1 warning (`PDU_ID_TYPE_DEFINED` redefined in `PduR_Types.h`) |
| Link result | N/A — `DISABLE_TARGET_MCAL=ON` produces no `app` target; the 23 test binaries fail link (missing `_start` — tests don't include `target/tc377/startup/`, by design) |
| Toolchain fixes folded into this run | prefix auto-detect (`tricore-` vs `tricore-elf-`); `-mhard-float` removed (not supported by HDP v4.9.x); `-Wl,-T,"..."` quoting for path-with-space; startup-file match regex broadened for the `tricore-gcc` prefix; `RLM_LICENSE=C:\HighTec\licenses` required for the license check to succeed |
| 1.5b-compile result | **PASS (compile-only)** |
| Full 1.5b result | PENDING — needs iLLD V1.21.0 (github.com/Infineon/illd_release_tc3x @ a6ec6bb per `mcal/TC3xx/.iLLD_version`) |

#### 1.5b full-target first attempt (2026-04-22, iLLD V1.21.0 installed)

Full target build: `DISABLE_TARGET_MCAL=OFF` + `iLLD_ROOT=third_party/illd_release_tc3x` @ commit a6ec6bb (BSL-1.0, pinned per `mcal/TC3xx/.iLLD_version`). **FAIL — does not produce `app.elf`.** Uncovered substantive drift between our repo and V1.21.0. This is the first time the target BSW has ever been cross-compiled against iLLD on any PC.

| Field | Value |
|---|---|
| Date | 2026-04-22 |
| Operator | daniel.turcu |
| HighTec GCC version | tricore-gcc 4.9.4 (HDP-v4.9.3.0-infineon-1.0-fb21a99) |
| iLLD version | V1.21.0 @ a6ec6bb (github.com/Infineon/illd_release_tc3x) |
| Configure | PASS |
| Objects compiled | **152** (majority of BSW + Dem + CanTp + CanSM + generated configs) |
| `app.elf` produced | **NO** — autosar_bsw library link never reached |
| Result (PASS/FAIL) | **FAIL — not green** |

**Remaining compile blockers (grouped):**

1. **iLLD API drift in `Can_iLLD_Adapter.c` (~35 unique errors).** The adapter was written against an older iLLD. V1.21.0 renamed struct fields and enums:
   - `IfxCan_Can_NodeConfig.fdConfig` (5 refs)
   - `IfxCan_MessageRAM.{txFifoQueueStartAddress, txBuffers, txFifoQueueSize, txBufferDataFieldSize, rxFifo0Size, rxFifo0DataFieldSize, rxFifo0OperatingMode}`
   - `IfxCan_Can_InterruptConfig.{rxFifo0NewMessage, transmissionCompleted, busOffStatus}`
   - `IfxCan_Can_Message` type, `IfxCan_Can_TxBufferIndex` type
   - `IfxCan_NodeOperatingMode_normal` / `_initialisation` enum values
   - `IfxCan0_TXD0_P20_8_OUT` / `IfxCan0_RXD0_P20_7_IN` pin enums
2. **iLLD API drift in `Mcu_iLLD_Adapter.c` (~6 unique errors).** `IfxScuCcu_Config` lost members `sysPll`, `cpuFrequency`, `spbFrequency`. `IfxScuCcu_PllInputClockSelection_XT` renamed.
3. **Adc type contract gap (~10 errors).** `generated/Adc/Adc_Cfg.{h,c}` references `Adc_ConfigType`, `Adc_GroupType`, `Adc_ValueGroupType`, `Adc_ChannelConfigType`, `Adc_GroupConfigType` — none declared in `src/Adc/Adc.h`. The Adc module has no `Adc_Arch.h` seam like Can/Mcu; the generator output and the driver contract are not aligned.
4. **Board-integrator gaps in `src/App/App.c` (4 errors).** `DIO_CHANNEL_LED4`, `DIO_CHANNEL_BUTTON0`, `DIO_LEVEL_LOW` undefined — these are board-aliases no config currently emits. `Adc_GroupType` follows from (3).
5. **`EcuM_Init` calls `Adc_Init` with the wrong arg count** — falls out of (3) once Adc contract is settled.

**What landed in this run (commit preparation, uncommitted in this session):**

- ComM: deleted `src/ComM/ComM_skeleton.c` + dropped from BSW_SOURCES. Stale skeleton with `void ComM_Init(void)` / `int ComM_RequestComMode(ComM_ModeType)` that conflicted with the R24-11 contract in `ComM.h`. Host tests never exercised it (autosar_bsw library is target-only).
- Crypto: rewrote `src/Crypto/Crypto.h` to remove a botched double `#ifndef CRYPTO_H` block that hid the full stub API behind a minimal one. `Crypto.c` signatures now resolve.
- Csm: same double-guard fix in `src/Csm/Csm.h`.
- iLLD integrator config: added `mcal/TC3xx/iLLD_config/Ifx_Cfg.h` (adapted from iLLD BaseFramework_TC37AED under BSL-1.0), set `DEVICE_TC37XED=1` + `IFX_PIN_PACKAGE_LFBGA292=1` + `IFX_CFG_SCU_XTAL_FREQUENCY=20 MHz`.
- CMakeLists: iLLD include layout updated to V1.21.0 (SFR at `src/BaseSw/Infra/Sfr/TC37xED`, Platform at `src/BaseSw/Infra/Platform`, device-specific PinMap subdir added); `mcal/TC3xx/iLLD_config` added to includes.

**Disposition:** 1.5b full green needs dedicated time to update both `*_iLLD_Adapter.c` files against V1.21.0, plus Adc_Arch.h + Adc generator alignment, plus board aliases. Not achievable inline with the toolchain bring-up task. Tracked in memory `project_miniautosar_pending.md`.

#### 1.5b second attempt (2026-04-22, post-iLLD-adapter rewrite)

iLLD adapters ported to V1.21.0 + BSW header-guard fixes landed. **`libautosar_bsw.a` now links clean for TC377 — first time ever.** 155 objects cross-compile, zero BSW/MCAL compile errors. `app.elf` still blocked on two separate issues (both pre-existing, unmasked now that iLLD compiles):

| Field | Value |
|---|---|
| Date | 2026-04-22 |
| HighTec GCC version | tricore-gcc 4.9.4 (HDP-v4.9.3.0-infineon-1.0-fb21a99) |
| iLLD version | V1.21.0 @ a6ec6bb |
| autosar_bsw library | **BUILT** — 155/155 compile clean, `libautosar_bsw.a` produced |
| `app.elf` | **NOT produced** — link blocked on startup-code + linker-script issues below |

**Remaining blockers (post-iLLD, pre-`app.elf`):**

1. **`target/tc377/startup/hightec/startup_tc377.S` assembly syntax incompatible with HighTec binutils.** Three identical errors: `Opcode/operand mismatch: mov.a sp,%a15` at lines 13, 23, 31. TriCore address-to-address move is `mov.aa sp, a15` (no `%`, three-letter opcode), not `mov.a sp, %a15`. The `.S` files look like they were written against a different TriCore assembler dialect (Tasking ctc? older GNU?). Fix: audit all three stack-init sites in `startup_tc377.S` against HighTec's TriCore assembly reference and rewrite with `mov.aa`, matching the SP (`a10`) / `a11` / `a15` conventions documented in ADR-002.
2. **`tc377.ld:64-74` redeclares memory regions already defined by HighTec's built-in linker spec.** Warnings: redeclaration of `PFLASH0`, `PFLASH1`, `DSPR0`, `PSPR0`, `LMU`. The hard failure is `error: app section \`.cpu2_stubs\` will not fit in region \`LMU\`` — `.cpu2_stubs` is getting allocated despite only CPU0 being initialised, and LMU sizing in `tc377.ld` is smaller than the cumulative stub allocation. Fix path: either pass `-nostdlib` to the linker to suppress the built-in regions (ADR-002 decision needed) or align `tc377.ld` memory regions with HighTec's expected layout.

These are startup/link-script issues entirely independent of BSW or iLLD correctness.

**Option-A deliverable landed in commit (to follow this edit):**
- `Can_iLLD_Adapter.c` rewritten for V1.21.0 (~35 errors cleared). Renames: `IfxCan_Can_Message` → `IfxCan_Message`; `.fdConfig.*` → `.frame.{type,mode}` + `.fastBaudRate.*`; `MessageRAM` sizing moved to `.txConfig` + `.rxConfig`; `interruptConfig.{rxFifo0NewMessage,transmissionCompleted,busOffStatus}` → `.{rxf0n,traco,boff}`; `IfxCan0_{TXD0,RXD0}_P20_{8,7}_{OUT,IN}` → `IfxCan_{TXD00_P20_8_OUT,RXD00B_P20_7_IN}`. Mode transitions via `IfxCan_Node_setInitialisation`. Rx FIFO0 drain via `IfxCan_Node_getRxFifo0FillLevel` + `getRxFifo0GetIndex` + `readFromRxFifo0=TRUE`. Tx completion via `IfxCan_Node_isTxBufferTransmissionOccured`. Register-direct PSR/ECR/IR access replaces the dropped `IfxCan_Can_getNode*Status` helpers. Interrupt enable/disable via M_CAN IE-register snapshot (ABI drop of `IfxCan_Can_{enable,disable}NodeInterrupts`).
- `Mcu_iLLD_Adapter.c`: `IfxScuCcu_Config` lost `.sysPll / .cpuFrequency / .spbFrequency` (V1.21.0 moved to raw CCUCON-register config). Stubbed with `IfxScuCcu_initConfig` defaults + a `TODO(1.5b-clock-plan)` for Phase 5f (safety-relevant — CAN bit-timing derives from fCAN, so the clock plan rewrite requires oscilloscope-based re-verification of CAN_TS_001).
- `src/Adc/Adc.h` + `src/Dio/Dio.h`: same double-`#ifndef GUARD` bug as Crypto.h/Csm.h — first guard hid the fuller MCAL API behind a minimal BSW stub. Rewrote both as pure MCAL-forwarding wrappers (`ADC_BSW_H` / `DIO_BSW_H` guards) so `DIO_CHANNEL_LED4`, `DIO_LEVEL_LOW`, `Adc_ConfigType`, `Adc_GroupType`, etc. resolve when callers include `"Adc.h"` / `"Dio.h"`.
- `src/Adc/Adc.c`: deleted. Pre-MCAL stub (`Adc_Init(void)` + `Adc_ReadChannel`) that conflicted with the real MCAL `Adc_Init(const Adc_ConfigType *)`. Host `unit_adc` test is a printf no-op that never exercised it.
- `CMakeLists.txt`: `project(... C CXX ASM)` so `.S` startup files compile; `src/Adc/Adc.c` dropped from BSW_SOURCES.

#### 1.5b full run — GREEN (2026-04-22)

`app.elf` cross-compiles and links clean for TC377 from `DISABLE_TARGET_MCAL=OFF + iLLD_ROOT=third_party/illd_release_tc3x @ a6ec6bb`. First-ever full-target build on this repo.

| Field | Value |
|---|---|
| Date | 2026-04-22 |
| Operator | daniel.turcu |
| HighTec GCC version | tricore-gcc 4.9.4 (HDP-v4.9.3.0-infineon-1.0-fb21a99) |
| iLLD version | V1.21.0 @ a6ec6bb |
| CMake version | 4.3.1, `MinGW Makefiles` |
| Exit code | 0 |
| Objects compiled | 167 (BSW + MCAL + iLLD drivers + startup + app) |
| `app.elf` produced | **YES** — `build_tc377/app` (135,686 bytes on disk) |
| ELF confirmed TriCore | `file format elf32-tricore`, `architecture: TriCore:V1_6_2`, `EXEC_P`, start 0x80000020 |
| Section sizes (`size app`) | text 75,628 / data 60 / bss 51,248 / dec 126,936 |
| Warning count | 3 × `'noreturn' function does return` in startup_tc377.c (core0/1/2_startup — cosmetic, functions end with `while(1)`) |
| Result | **PASS** |

**Fixes folded into this run (on top of the 502dad0 iLLD rewrite):**

- `target/tc377/startup/hightec/startup_tc377.S`: `mov.a sp, %a15` → `mov.aa %sp, %a15` (3 sites). `mov.a` is data→address in the HighTec TriCore binutils dialect; to copy address→address the correct opcode is `mov.aa`.
- `cmake/toolchain-tricore-hightec.cmake`: collapsed `CMAKE_EXE_LINKER_FLAGS_INIT` into a single `set(... CACHE ...)` so the linker-script `-Wl,-T,"..."` flag isn't appended twice on CMake's internal try_compile re-reads of the toolchain file. The double `-T` was the root cause of the "redeclaration of memory region PFLASH0/DSPR0/LMU" warnings and the spurious `.cpu2_stubs` LMU overflow.
- `CMakeLists.txt`: added `project(... C CXX ASM)` so the startup `.S` files actually enter the build (silently ignored before), and added the minimum set of iLLD driver sources needed by our adapters:
  `Can/Can/IfxCan_Can.c`, `Can/Std/IfxCan.c`, `Scu/Std/IfxScuCcu.c`, `Scu/Std/IfxScuWdt.c`, `Port/Std/IfxPort.c`, `Port/Io/IfxPort_Io.c`, `Src/Std/IfxSrc.c`, `Cpu/Std/IfxCpu.c`, `Cpu/Irq/IfxCpu_Irq.c`, and the TC37xED LFBGA292 PinMap .c files (Can, Port) + the `_Impl/*_cfg.c` integrator tables (Can, Cpu, Port_TC37xED).
- `src/Os/Os_Spinlock.c`: TriCore gcc 4.9.4 libgcc does not supply `__sync_lock_test_and_set_4`. Added a `__TRICORE__` branch with a non-atomic load-store (correct for single-core v0.1 per startup_tc377.c holding CPU1/CPU2 in BHALT). Marked with a `TODO(phase7-multicore)` for the proper SWAP.W inline-asm implementation when SC3+ multi-core lands.
- `target/tc377/tc377.ld`: `.csa_cpu0` allocation `. += _csa0_entries * 64` inflated to 0x5b000 bytes (364 KB, factor-91) due to an ld expression-evaluation quirk with NOLOAD-section bodies on this binutils version. Replaced with the literal `. += 4096;` (64 entries × 64 bytes). `__CSA0_END - __CSA0` now equals the intended 4 KB; DSPR0 fits in 240 KB.

**Remaining test-binary link failures** (unit_com_pdur … unit_xcp under `tests/unit/`): these test executables don't include `target/tc377/startup/` and therefore still fail with `cannot find entry symbol _start` when the full build is run — **by design**. Tests are host-run binaries, not target-run. The `ctest` step is not a Phase 1.5b gate. Host smoke (`build_host`) remains 23/23 PASS.

**Phase 5f (Mcu clock plan)** still a marker — `Mcu_InitClock` uses iLLD defaults; the 300/80/75 MHz plan must be rewritten against `IfxScuCcu_Config.clockDistribution.ccucon0..ccucon8` with oscilloscope verification (CAN_TS_001). Not a 1.5b gate either (1.5b is cross-compile only).

**Next validation step:** `TARGET_VERIFICATION_CHECKLIST.md` Steps 1-10 — on-hardware flash + run verification on the HITEX TriBoard. Phase 1.5b gate is now cleared.

---

## Step 1: Cross-compile (no MCAL mocks)

**What it verifies:** The MCAL sources + iLLD adapter compile for TriCore without errors or
relevant warnings. The resulting ELF is plausible (not a host binary, correct sections present).

**Expected output:**
- `cmake` configures without error with `DISABLE_TARGET_MCAL=OFF` and the TriCore toolchain file
- `cmake --build` completes with zero errors, ≤5 warnings (log all warnings)
- `file app.elf` (or `tricore-elf-objdump -f app.elf`) confirms TriCore ELF, not x86

**Command:**
```
cmake -B build_tc377 -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-tricore-hightec.cmake \
      -DDISABLE_TARGET_MCAL=OFF \
      -DiLLD_ROOT=<path-to-iLLD> \
      -DCMAKE_BUILD_TYPE=Debug
cmake --build build_tc377 2>&1 | tee build_tc377.log
```

| Field | Value |
|---|---|
| Date | |
| Operator | |
| Toolchain version | |
| Result (PASS/FAIL) | |
| Warning count | |
| ELF confirmed TriCore | |
| Log file | build_tc377.log |

---

## Step 2: Flash and cold-start trap check

**What it verifies:** The ELF flashes onto TC377 flash without errors. The core reaches
`main()` (or the AUTOSAR `EcuM_Init` entry point) without triggering a trap or reset.

**Expected output:**
- Flash tool reports 0 errors, checksum verified
- Halt at `main()` breakpoint (or run to `EcuM_StartupTwo`) in debugger
- No `BRKOUT` trap, no `PSW.IS` exception, no watchdog reset within 500ms

**Command (Segger J-Link example):**
```
JLinkExe -device TC377TP -if DAP -speed 1000 \
  -CommanderScript flash_tc377.jlink
# flash_tc377.jlink contains: loadfile app.elf, r, go, q
```

| Field | Value |
|---|---|
| Date | |
| Operator | |
| Flash tool + version | |
| Flash result | |
| Cold-start: reached main | |
| Any traps observed | |
| Watchdog reset within 500ms | |
| Result (PASS/FAIL) | |

---

## Step 3: Mcu_Init — clock verification

**What it verifies:** `Mcu_Init` and `Mcu_InitClock` complete without Det error.
The SCU PLL is locked at the expected frequency. CAN clock domain is active.

**Expected output:**
- Det: no DET errors logged during Mcu init sequence
- SCU_SYSPLLSTAT.LOCK = 1 (PLL locked)
- SCU_CCUCON0: verify CAN clock divider matches the configured value
- CPU0 running at target frequency (verify via oscilloscope on dedicated clock output pin,
  or via SRC_CPU0 cycle counter measurement)

**Procedure:**
1. Set breakpoint after `Mcu_InitClock()` returns
2. Read SCU_SYSPLLSTAT via debugger memory window: confirm LOCK=1
3. Read SCU_CCUCON0: confirm CANCLDIV matches the iLLD clock config
4. Check Det error buffer: must be empty

| Field | Value |
|---|---|
| Date | |
| Operator | |
| SCU_SYSPLLSTAT.LOCK | |
| SCU_CCUCON0.CANCLDIV | |
| Det errors | |
| Result (PASS/FAIL) | |

---

## Step 4: Port_Init — CAN pin mux verification

**What it verifies:** `Port_Init` configures CAN0 TX and RX pins and the TLE9251
transceiver enable (STB) pin correctly. The transceiver is not in standby.

**Expected output:**
- P20.8 (CAN0 TX, output mode 1 per TC377 pin mux) = output, not input
- P20.7 (CAN0 RX, input mode) = input
- Transceiver STB pin = LOW (transceiver active, not standby)
- No DET errors during Port_Init

**Procedure:**
1. Set breakpoint after `Port_Init()` returns
2. Read P20_IOCR8 (P20.8 port control): confirm OUT_PPALT1 mode
3. Confirm TLE9251 STB pin state (check board schematic for exact pin)
4. Verify no DET errors

| Field | Value |
|---|---|
| Date | |
| Operator | |
| P20.8 mode (CAN0 TX) | |
| P20.7 mode (CAN0 RX) | |
| TLE9251 STB state | |
| Det errors | |
| Result (PASS/FAIL) | |

---

## Step 5: Can_Init — CAN node init verification

**What it verifies:** `Can_Init` initializes MCMCAN CAN0 node 0 via the iLLD adapter.
CCCR.INIT is cleared (node operational), bit timing registers match the configured values
for 500kbps nominal + 2Mbps data-phase.

**Expected output:**
- CCCR (0xF0208218): INIT=0 (node operational), CCE=0 (config locked), FDOE=1, BRSE=1
- NBTP (0xF020821C): matches computed values for 500kbps at the configured CAN clock
- DBTP (0xF020820C): matches computed values for 2Mbps data-phase
- No DET errors during Can_Init
- `Can_GetControllerState(0)` returns CAN_CS_STARTED (after `Can_SetControllerMode(0, CAN_CS_STARTED)`)

**Procedure:**
1. Set breakpoint after `Can_SetControllerMode(0, CAN_CS_STARTED)` returns
2. Read CCCR, NBTP, DBTP via debugger at addresses above
3. Confirm no DET errors

| Field | Value |
|---|---|
| Date | |
| Operator | |
| CCCR value | |
| NBTP value | |
| DBTP value | |
| GetControllerState | |
| Det errors | |
| Result (PASS/FAIL) | |

---

## Step 6: CAN loopback — 100 frames at 500kbps (Classic CAN)

**What it verifies:** End-to-end Classic CAN frame transmission and reception over the
physical bus at 500kbps. An external node (CANalyzer, PCAN, or second TriBoard) receives
the frames and echoes them back. 100 frames sent, 100 received without error.

**Test setup:**
- TriBoard CAN0 connector to CANalyzer/PCAN via 120Ω terminated CAN cable
- External node configured: 500kbps, Classic CAN
- Test application: `App_CanLoopbackTest()` sends 100 frames (CAN ID 0x123, 8 bytes, incrementing payload)

**Expected output:**
- External tool: 100 frames received, CAN ID 0x123, correct payload, no error frames
- TriBoard: 100 TxConfirmation callbacks received (verify via counter in App)
- TriBoard: 100 RxIndication callbacks received (echo from external node)
- Bus error frame count: 0
- Bus-off event count: 0

| Field | Value |
|---|---|
| Date | |
| Operator | |
| External node tool | |
| Frames sent | 100 |
| Frames received (external) | |
| TxConfirmations (TriBoard) | |
| RxIndications (TriBoard) | |
| Error frames | |
| Bus-off events | |
| Result (PASS/FAIL) | |

---

## Step 7: CAN FD loopback — 100 frames at 2Mbps data-phase

**What it verifies:** CAN FD frames with 64-byte payload at 500kbps nominal / 2Mbps
data-phase. Same pass criteria as Step 6 plus FD-specific checks.

**Test setup:**
- Same as Step 6 but external node configured for CAN FD
- Test application: sends 100 CAN FD frames (CAN ID 0x456, 64 bytes, incrementing payload)
- External tool: verify BRS (Bit Rate Switch) and EDL (Extended Data Length) flags set

**Expected output:**
- 100 frames sent and received without error
- All frames have BRS=1, EDL=1 confirmed by external tool
- Payload integrity: byte 0 of each frame equals the expected sequence counter
- No error frames, no bus-off

| Field | Value |
|---|---|
| Date | |
| Operator | |
| Frames sent | 100 |
| Frames received (external) | |
| BRS+EDL confirmed | |
| Payload integrity check | |
| Error frames | |
| Result (PASS/FAIL) | |

---

## Step 8: ADC sample — Adc_StartGroupConversion and result read

**What it verifies:** Adc_Init and a single-shot group conversion complete without Det error.
The ADC result for at least one channel is within the expected range for the board's reference
input (e.g. AN0 connected to a known voltage via TriBoard test point).

**Expected output:**
- `Adc_ReadGroup()` returns E_OK
- ADC result for AN0 is within ±2% of the expected value for the applied voltage
- No DET errors during Adc_Init, Adc_StartGroupConversion, Adc_ReadGroup

| Field | Value |
|---|---|
| Date | |
| Operator | |
| Applied voltage on AN0 | |
| ADC result (raw) | |
| Converted value (mV) | |
| Expected value (mV) | |
| Error % | |
| Det errors | |
| Result (PASS/FAIL) | |

---

## Step 9: DMA copy + checksum verification

**What it verifies:** DMA channel initialization and a software-triggered memory-to-memory
transfer complete correctly. Source and destination buffer contents match after the transfer.

**Expected output:**
- 256-byte source buffer copied to destination buffer via DMA, single transaction
- `memcmp(src, dst, 256)` = 0 after DMA transfer complete callback fires
- No DET errors during Dma_Init, Dma_SetupChannel, Dma_Trigger
- CRC32 of destination buffer matches CRC32 of source buffer (verify via software CRC)

| Field | Value |
|---|---|
| Date | |
| Operator | |
| Transfer size (bytes) | 256 |
| memcmp result | |
| CRC32 match | |
| DMA callback fired | |
| Det errors | |
| Result (PASS/FAIL) | |

---

## Step 10: Bus-off recovery and wake/sleep cycle

**What it verifies:** The CAN controller correctly handles a bus-off condition and recovers.
Then EcuM GoSleep → wakeup via CAN physical layer wakeup completes without fault.

**Sub-test 10a — Bus-off recovery:**
- Inject bus errors using CANalyzer (dominant bit injection) to force bus-off
- Verify: CanIf_ControllerBusOff callback fires, CanSM state machine transitions to
  CAN_SM_BUS_OFF, recovery timer expires, CAN controller restarts
- Expected: within the configured BusOff recovery time (default 200ms), the controller
  returns to CAN_SM_ONLINE and resumes normal transmission

**Sub-test 10b — Sleep + wakeup:**
- Trigger EcuM GoSleep sequence: CAN transceiver enters standby (TLE9251 STB = HIGH)
- Apply physical layer wakeup (dominant pulse on CAN bus from external node)
- Verify: CAN wakeup interrupt fires, EcuM transitions to WAKEUP, CanSM restarts

| Field | Value |
|---|---|
| Date | |
| Operator | |
| 10a: Bus-off detected | |
| 10a: CanIf_ControllerBusOff called | |
| 10a: Recovery time (ms) | |
| 10a: Resumed CAN_SM_ONLINE | |
| 10b: Transceiver standby entered | |
| 10b: Wakeup pulse applied | |
| 10b: EcuM wakeup reached | |
| Det errors (both sub-tests) | |
| Result (PASS/FAIL) | |

---

## Future step (deferred — when SecOC lands)

**Step 11: SecOC replay-adversary test**

When SecOC is implemented (currently a 9-line stub), add:
- Transmit 10 authenticated CAN FD frames (SecOC PDU with Freshness Value + MAC)
- Record the frames with CANalyzer
- Replay the recorded frames on a separate session
- Verify: replayed frames are rejected by SecOC_RxIndication (verification failure = PASS)
- Verify: legitimate new frames with correct FV+MAC are accepted

This step gates any SecOC-dependent design partner demo.

---

## Completion criteria

All 10 steps must show PASS with physical evidence (date, operator, values recorded)
before any of the following claims can be made to a design partner or customer:

1. "MiniAUTOSAR runs on TC377 hardware"
2. "CAN FD is demonstrated on the target"
3. "The MCAL is hardware-verified"

A partially passing checklist (e.g. steps 1–5 only) may be presented with explicit
scope: "cross-compile and basic init verified, CAN FD and ADC/DMA pending."

Last updated: 2026-04-21
