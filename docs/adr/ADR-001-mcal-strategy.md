# ADR-001: MCAL Strategy — iLLD Integration vs In-House M_CAN

Status: PROPOSED
Date: 2026-04-21
Author: Daniel Turcu (Thinking in Code)
Review required: Codex + Grok (tier-gated: MCAL/toolchain ADR)
Supersedes: —

---

## Context

MiniAUTOSAR targets the Infineon TC377 (HITEX KIT_A2G_TC377_5V_TRB_S TriBoard) as the
primary SRR radar reference ECU. The repo contains an in-house MCAL implementation under
`mcal/TC3xx/` covering: Can, Port, Mcu, Adc, Pwm, Dma.

A codebase audit on 2026-04-19 discovered a critical silicon mismatch in the CAN driver:

### Evidence: Can_Reg.h vs TC377 hardware

**What Can_Reg.h declares (mcal/TC3xx/Can/Can_Reg.h):**

```c
/* CAN Base Addresses (TC397 example) */
#define CAN0_BASE_ADDRESS       0xF0000000UL
#define CAN1_BASE_ADDRESS       0xF0001000UL

/* NCR (Node Control Register) */
typedef union { uint32 U; struct { uint32 INIT:1; uint32 CCE:1; uint32 CALM:1; ... } B; } Can_NCRType;
/* NSR (Node Status Register) */
typedef union { uint32 U; struct { uint32 LEC:3; uint32 TXOK:1; uint32 RXOK:1; ... } B; } Can_NSRType;
/* NBTR (Node Bit Timing Register) */
/* Message Objects: MOAR, MOAMR, MOCTR, MOSTAT, MOFCR */
```

These are **TC27x MultiCAN** register names and base address. The TC27x MultiCAN peripheral
lives at `0xF0000000` and uses node registers NCR/NSR/NBTR plus message object registers
MOAR/MOAMR/MOCTR/MOSTAT/MOFCR.

**What the TC377 actually has (Bosch M_CAN IP, per TC3xx User Manual V1.1+):**

| Register | Purpose | Offset from base |
|---|---|---|
| CCCR | CC Control Register | 0x018 |
| NBTP | Nominal Bit Timing and Prescaler | 0x01C |
| DBTP | Data Bit Timing and Prescaler (FD) | 0x00C |
| RXF0C | Rx FIFO 0 Configuration | 0x0A0 |
| RXF1C | Rx FIFO 1 Configuration | 0x0B0 |
| TXBC | Tx Buffer Configuration | 0x0C0 |
| TXESC | Tx Buffer Element Size Configuration | 0x0C8 |
| RXESC | Rx Buffer/FIFO Element Size Configuration | 0x0BC |
| IR | Interrupt Register | 0x050 |

Base address: **`0xF0200000`** (MCAN0), not `0xF0000000`.

The M_CAN IP uses a **message RAM** model for Tx/Rx buffers, not message objects.
There are no MOAR/MOAMR/MOCTR equivalents. The configuration model is completely different.

**Additional evidence:**
The `Can_PackFastBitTiming` function in Can.c uses a bit-layout
`[Prescaler-1:10][SJW-1:2][TSEG1-1:4][TSEG2-1:3]` — this is MultiCAN NBTR/NFCR layout,
not M_CAN NBTP (which uses BRP:9, NTSEG1:8, NTSEG2:7, NSJW:7 fields).

**Conclusion:** the CAN MCAL was written against TC27x MultiCAN and relabelled TC3xx.
It cannot drive TC377 hardware. It will produce bus errors or silent failure on first init attempt.

---

## Decision drivers

1. Speed to first hardware demo — the M3 design-partner checkpoint depends on showing a
   TC377 board doing CAN FD with SecOC by ~June 2026.

2. Open-core licensing compatibility — MiniAUTOSAR is Apache 2.0. Any iLLD integration
   must not contaminate the Apache 2.0 license of the community edition.

3. Qualification evidence — the MCAL is ASIL B safety-relevant. The implementation strategy
   determines how much safety analysis and tool qualification work is needed.

4. Community credibility — the "open-core" thesis requires the MCAL to be openly documented,
   not a thin wrapper around a vendor library that customers cannot inspect.

---

## Options considered

### Option A: Integrate Infineon iLLD (iLLD_TC3xx)

Infineon Low-Level Driver package for TC3xx. Provides register-correct, hardware-tested
drivers for all TC377 peripherals including M_CAN, GTM, ADC, DMA, PORT, MCU.

**Licensing:**
Infineon distributes iLLD under the Infineon Developer Community License (DCL), which is
a non-copyleft proprietary license. Key constraints:
- Redistribution of iLLD source is **not permitted** without a separate Infineon license agreement.
- The Apache 2.0 community edition cannot ship iLLD source code in the repo.
- Integration model: customer downloads iLLD separately from Infineon; MiniAUTOSAR ships only
  the AUTOSAR-API adapter layer that sits above iLLD. Customer integrates both.

**Pros:**
- Hardware-correct from day 1 (Infineon-tested against TC377 silicon)
- M_CAN, GTM, ADC, DMA all covered
- Fastest path to first CAN FD frame on the TriBoard (estimate: 4-6 weeks integration)
- Reduces safety analysis burden for MCAL (iLLD is already used in qualified programs)

**Cons:**
- iLLD source not shippable in the Apache 2.0 repo (adapter-only model)
- Adds a mandatory external dependency customers must manage
- Community edition user needs iLLD setup instructions; increases onboarding friction
- iLLD qualification evidence is Infineon-controlled; not freely transferable

**Estimated effort:** 2-3 months to stable AUTOSAR MCAL API over iLLD (M_CAN + Port + Mcu + Adc + Pwm + Dma)

### Option B: Rewrite in-house MCAL against M_CAN IP

Discard existing CAN MCAL. Write new TC377-correct M_CAN driver from scratch using
TC3xx User Manual as spec. Same approach for any other MCAL drivers needing correction.

**Pros:**
- All source in repo under Apache 2.0 — full open-core model, no external dependency
- Full control over qualification evidence
- Community users can inspect and contribute to MCAL code
- M_CAN IP is well-documented (Bosch M_CAN User Manual publicly available)

**Cons:**
- 6-9 months for a correct, tested M_CAN implementation (including message RAM init,
  Tx FIFO, Rx FIFO, CAN-FD, bus-off recovery, error counters, interrupt routing)
- Higher risk of silicon-specific bugs without hardware-tested reference
- Port/Mcu/Adc/Dma/Pwm also need silicon audit and likely partial rewrite

**Estimated effort:** 6-9 months for full MCAL (CAN alone: 3-4 months)

### Option C: Hybrid — AUTOSAR MCAL API over iLLD (chosen)

Same hardware-correctness benefit as Option A, but with a clean architectural split:

```
AUTOSAR MCAL API (Apache 2.0, in this repo)
       |
  iLLD Adapter (Apache 2.0, in this repo — thin)
       |
  iLLD TC3xx (Infineon DCL — customer downloads separately)
```

The AUTOSAR MCAL API layer (`mcal/TC3xx/Can/Can.c`, `Can.h`, `Can_Types.h`) is fully
open-source and implements the SWS-defined interface. It calls into an adapter that translates
AUTOSAR API calls to iLLD function calls. iLLD itself is a pre-condition, not included.

This preserves open-core credibility (the AUTOSAR adaptation layer is public and inspectable),
removes the silicon-mismatch risk (iLLD is hardware-correct), and keeps the community edition
buildable on host with mock stubs in place of iLLD.

---

## Decision

**Chosen: Option C — AUTOSAR MCAL API over iLLD (hybrid)**

Rationale:
1. Speed to hardware demo: iLLD gives hardware-correct CAN FD in 4-6 weeks vs 6-9 months
   for in-house M_CAN. M3 design-partner checkpoint is non-negotiable.
2. Apache 2.0 compatibility: adapter-only model avoids license contamination. iLLD is a
   pre-condition documented in README; we do not ship iLLD source.
3. Qualification path: the AUTOSAR adapter layer is what we qualify (ASIL B). iLLD itself
   is Infineon-qualified for its own scope; our layer's qualification dossier covers our adapter.
4. Community experience: host mocks replace iLLD in CI/host builds, keeping CI green without
   requiring iLLD. Target builds require iLLD as an explicit setup step.

**Rejected options:**
- Option A (pure iLLD integration): iLLD would replace the AUTOSAR MCAL API entirely, removing
  the inspectable open-core layer that is MiniAUTOSAR's competitive claim.
- Option B (in-house M_CAN): timeline incompatible with M3 checkpoint. May revisit for v1.1
  as an optional "pure open-source" MCAL backend if community demand exists.

---

## Implementation plan

### Phase 1: Architecture (1 week, before any code)

1. Define the AUTOSAR MCAL API contract: `mcal/include/Can_Arch.h`, `Port_Arch.h`, etc.
   These headers define the abstraction seam — both iLLD adapter and future in-house backend
   must implement the same signatures.
2. Write `mcal/TC3xx/Can/Can_iLLD_Adapter.c/h` stub with iLLD call sites marked TODO.
3. Verify against Can SWS R24-11 API: `Can_Init`, `Can_SetControllerMode`, `Can_Write`,
   `Can_GetControllerState/ErrorState/RxErrorCounter/TxErrorCounter`,
   `Can_MainFunction_Read/Write/BusOff/Mode/Wakeup`.

### Phase 2: iLLD integration — CAN first (4-6 weeks)

1. Obtain iLLD_TC3xx from Infineon Developer Community (free download, requires registration).
2. Verify iLLD DCL terms — confirm adapter-only model is DCL-compliant (no iLLD redistribution).
3. Implement M_CAN init via iLLD: clock tree, bit timing (NBTP/DBTP), message RAM layout.
4. Implement Tx: CAN FD frame via iLLD Tx buffer, TxConfirmation callback.
5. Implement Rx: iLLD Rx FIFO0, RxIndication callback to CanIf.
6. Implement bus-off: iLLD interrupt → CanSM_ControllerBusOff.
7. First hardware test: TC377 TriBoard CAN loopback, 100 frames at 500kbps, verify receive.
8. CAN-FD test: 100 frames at 2Mbps data-phase, verify integrity.

### Phase 3: Remaining MCAL (parallel, 4-8 weeks)

Port, Mcu, Adc, Dma, Pwm — each requires silicon audit of existing register model against
TC3xx User Manual. If base addresses and register layouts are correct (plausible for MCU/Port
per audit), adapt to iLLD adapter pattern. If wrong, rewrite via iLLD.

### Phase 4: CI integration (1 week)

Add TriCore cross-compile step to CI on self-hosted runner (or document manual step in
TARGET_VERIFICATION_CHECKLIST.md until self-hosted runner is available).

---

## Shared AUTOSAR MCAL API contract

The API seam is defined in `mcal/include/` headers, not in `mcal/TC3xx/`. Both the iLLD
backend and any future in-house backend implement these. BSW modules (CanIf, BswM, etc.)
include only from `mcal/include/`.

Key design rules:
- No iLLD types leak above the adapter (IfxCan_* types stay inside `Can_iLLD_Adapter.c`)
- The AUTOSAR MCAL API uses only Std_Types.h types at its boundary
- The adapter may hold iLLD handles in `static` module state, never exposed upward
- CI host builds replace the adapter with `mcal/host_mock/Can_mock.c` — same API, no iLLD

---

## iLLD licensing verification (TODO before implementation)

Before writing any iLLD-dependent code, verify:

1. Confirm Infineon DCL terms at:
   https://www.infineon.com/cms/en/product/microcontroller/32-bit-tricore-microcontroller/
   (download iLLD_TC3xx, read License.txt)

2. Confirm that shipping only an adapter (not iLLD source) is DCL-compliant.

3. If DCL prohibits even adapters: fallback is Option B (in-house M_CAN), which adds
   6-9 months. Document in ADR-001 amendment.

4. Add iLLD to `docs/THIRD_PARTY_LICENSES.md` with version, download URL, and license type.

---

## Consequences

**Positive:**
- CAN FD on TC377 hardware within 6 weeks of iLLD integration start
- Full AUTOSAR MCAL API remains inspectable under Apache 2.0
- Host CI unaffected (mocks replace iLLD)
- Path to in-house M_CAN backend preserved for v1.1 (adapter seam stays clean)

**Negative:**
- Community edition requires iLLD setup step (documented friction)
- iLLD version pinning required — iLLD updates may require adapter updates
- iLLD qualification evidence is Infineon-controlled; our safety case must reference it
  and justify reliance on it (standard SEooC assumption)

---

## Review gate

This ADR requires Codex + Grok review before implementation starts (per dual-review rule:
ADRs and MCAL/toolchain decisions are Codex-tier-gated).

Grok review: by Daniel externally.
Codex review: run /codex review on this file before marking ACCEPTED.

Status changes to ACCEPTED after both reviews complete and findings are addressed.
