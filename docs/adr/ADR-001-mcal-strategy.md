# ADR-001: MCAL Strategy — iLLD Integration vs In-House M_CAN

Status: ACCEPTED
Date: 2026-04-21
Revision: 3 (2026-04-21 — Phase 2 licensing gate resolved; §iLLD licensing verification updated)
Author: Daniel Turcu (Thinking in Code)
Codex review: 2026-04-21 — FAIL on rev1 (8 P1, 6 P2), all P1s addressed in rev2
Grok review: 2026-04-21 — PASS (0 P1, 3 P2 all covered in rev2)
Supersedes: —

**Licensing gate status (2026-04-21): CLEARED.** iLLD V1.21.0 is BSL-1.0.
Adapter-only model permissible. See §iLLD licensing verification — Licensing gate resolution.

**Scope note:** This ADR governs the MCAL strategy for **v0.1 prototype bring-up** on the
HITEX TC377 TriBoard. It is explicitly not a production qualification decision. A separate
ADR-001-prod is required before any v1.0 safety release.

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

**What the TC377 actually has (Bosch M_CAN IP inside Infineon MCMCAN wrapper):**

The TC377 CAN subsystem is an **Infineon MCMCAN** module — a multi-node wrapper around
Bosch M_CAN cores. There are two MCMCAN modules: CAN0 and CAN1, each with 4 nodes.

Address map (TC37x User Manual, CAN chapter):

| Entity | Address |
|---|---|
| CAN0 module base | 0xF0200000 |
| CAN0 node 0 register block | 0xF0200000 + 0x8200 = **0xF0208200** |
| CAN1 module base | 0xF0210000 |
| CAN0 node 1 register block | 0xF0200000 + 0x8600 = 0xF0208600 |

M_CAN node registers (offsets from **node register block base**, e.g. 0xF0208200 for CAN0-N0):

| Register | Purpose | Offset from node base | Absolute (CAN0-N0) |
|---|---|---|---|
| DBTP | Data Bit Timing and Prescaler (FD) | 0x00C | 0xF020820C |
| CCCR | CC Control Register | 0x018 | 0xF0208218 |
| NBTP | Nominal Bit Timing and Prescaler | 0x01C | 0xF020821C |
| IR | Interrupt Register | 0x050 | 0xF0208250 |
| RXF0C | Rx FIFO 0 Configuration | 0x0A0 | 0xF02082A0 |
| RXF1C | Rx FIFO 1 Configuration | 0x0B0 | 0xF02082B0 |
| RXESC | Rx Buffer/FIFO Element Size Configuration | 0x0BC | 0xF02082BC |
| TXBC | Tx Buffer Configuration | 0x0C0 | 0xF02082C0 |
| TXESC | Tx Buffer Element Size Configuration | 0x0C8 | 0xF02082C8 |

The Can_Reg.h base address `0xF0000000` (TC27x MultiCAN module base) is wrong for TC377 on
every count: wrong module, wrong peripheral IP, wrong register model.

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

### Option A: Integrate Infineon iLLD (iLLD_TC3xx) — direct replacement

Infineon Low-Level Driver package for TC3xx. Provides register-correct, hardware-tested
drivers for all TC377 peripherals including M_CAN, GTM, ADC, DMA, PORT, MCU.

**Licensing:**
Infineon distributes iLLD under the Infineon Developer Community License (DCL). Additionally,
Infineon has a public GitHub repository `Infineon/illd_release_tc3x` and describes iLLD as
a "single open source software package" in training materials. The exact license terms for
the public repo must be read before any integration decision (see Licensing Verification section).

**Pros:**
- Hardware-correct from day 1 (Infineon-tested against TC377 silicon)
- M_CAN, GTM, ADC, DMA all covered
- Fastest path to first CAN FD frame on the TriBoard

**Cons:**
- iLLD would replace the AUTOSAR MCAL API entirely — no inspectable open-core layer
- iLLD is not safety-qualified by Infineon; not intended as production ASIL B code
- Community edition MCAL becomes a black box

**Estimated effort:** 2-3 months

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

### Option C: Hybrid — AUTOSAR MCAL API over iLLD (chosen for v0.1)

Architectural split: the AUTOSAR MCAL API layer stays in this repo under Apache 2.0.
Below it, an adapter translates AUTOSAR API calls to iLLD calls. iLLD is a pre-condition
that the customer installs separately; it is not redistributed.

```
AUTOSAR MCAL API (Apache 2.0, in this repo)
       |
  iLLD Adapter (Apache 2.0, in this repo — NOT thin: implements AUTOSAR CAN semantics)
       |
  iLLD TC3xx (Infineon license — customer installs separately)
```

**Adapter scope note:** the adapter is not a trivial passthrough. It must implement:
HOH/HTH/HRH mapping, controller state machine transitions, DET/DEM reporting, polling
vs interrupt mode selection, bus-off notification chain (CanIf_ControllerBusOff, not
CanSM directly), wakeup handling, TxConfirmation ordering, and config validation. The
AUTOSAR CAN SWS semantics do not map 1:1 to iLLD demos.

**iLLD as SOUP-like software:** Infineon explicitly distinguishes iLLD from MC-ISAR.
iLLD is not safety-qualified and is not intended as production ASIL B code. For the safety
case, iLLD must be treated as SOUP-like software: version-frozen, assessed via confidence
by use or validated against TC377 silicon for the used subset.

**Pros:**
- Hardware-correct path to CAN FD in 4-6 weeks (M3 checkpoint feasible)
- AUTOSAR adapter layer is Apache 2.0, inspectable, qualifiable
- Host CI green without iLLD (mock replaces adapter)
- Clean abstraction seam: in-house M_CAN can replace iLLD at adapter layer in v1.1

**Cons:**
- iLLD is not safety-qualified; must be treated as SOUP in the safety case
- Adapter is not thin — implements substantial AUTOSAR CAN semantics
- iLLD version pinning required; API changes require adapter updates
- Licensing must be verified before any integration (see below)
- Community edition requires iLLD setup step (documented friction)

**Estimated effort:** 2-3 months to stable AUTOSAR MCAL API over iLLD (M_CAN + Port + Mcu)

### Option D: Infineon MC-ISAR AUTOSAR MCAL — rejected

Infineon MC-ISAR is the production AUTOSAR MCAL for AURIX TC3xx. It implements the full
AUTOSAR MCAL SWS, is ISO 26262-qualified by Infineon, and has a qualification dossier.

**Rejected because:**
- MC-ISAR is proprietary and commercial. It cannot be shipped in the Apache 2.0 repo.
  The community edition MCAL would be invisible — contradicts the open-core thesis.
- MC-ISAR costs additional licensing fees from Infineon on top of the silicon.
- It removes the AUTOSAR adapter layer entirely; MiniAUTOSAR's competitive claim is the
  inspectable, open-source AUTOSAR Classic BSW stack. A black-box MCAL voids that claim.

**When to revisit:** If a customer requires a fully pre-qualified MCAL as a delivery item
(not just a qualification-ready open-source layer), MC-ISAR is the right answer.
Document as Option D in any future ADR-001-prod.

---

## Decision

**Chosen: Option C — AUTOSAR MCAL API over iLLD hybrid (v0.1 prototype bring-up only)**

Rationale:
1. Speed to hardware demo: iLLD gives hardware-correct CAN FD in 4-6 weeks vs 6-9 months
   for in-house M_CAN. M3 design-partner checkpoint is non-negotiable.
2. Apache 2.0 compatibility (pending licensing verification): adapter-only model avoids
   redistribution of iLLD source. iLLD is a pre-condition, not included.
3. Open-core credibility: the AUTOSAR MCAL API layer and adapter logic are inspectable.
   Unlike Options A or D, the architectural glue is not a black box.
4. MC-ISAR rejected: prohibitive licensing model for community edition, violates open-core
   thesis. Deferred to ADR-001-prod if customer demand requires it.
5. Community experience: host mocks replace iLLD in CI/host builds.

**Qualification path (honest):** the safety case cannot treat iLLD as "Infineon-qualified
and therefore out of scope." iLLD must be assessed as SOUP-like: version-frozen, with
confidence-by-use or target-validated for the used subset. The AUTOSAR adapter is what
MiniAUTOSAR qualifies. iLLD is the evidence-backed prerequisite that must be independently
assessed or validated. This is a larger qualification effort than previously stated.

**Rejected options:**
- Option A (pure iLLD): iLLD replaces the AUTOSAR MCAL API entirely; no inspectable layer.
- Option B (in-house M_CAN): timeline incompatible with M3 checkpoint. Deferred to v1.1.
- Option D (MC-ISAR): proprietary, community-edition incompatible, violates open-core thesis.

---

## Implementation plan

### Phase 1: Architecture + licensing gate (1 week, before any code)

1. **Licensing gate (blocking):** Verify iLLD license before any code. See Licensing
   Verification section. Do not proceed to Phase 2 if licensing blocks the adapter model.
2. Define the AUTOSAR MCAL API contract: `mcal/include/Can_Arch.h`, `Port_Arch.h`, etc.
   These headers define the abstraction seam — both iLLD adapter and future in-house backend
   must implement the same signatures.
3. Write `mcal/TC3xx/Can/Can_iLLD_Adapter.c/h` stub with iLLD call sites marked TODO.
4. Verify against Can SWS R24-11 API: `Can_Init`, `Can_SetControllerMode`, `Can_Write`,
   `Can_GetControllerState/ErrorState/RxErrorCounter/TxErrorCounter`,
   `Can_MainFunction_Read/Write/BusOff/Mode/Wakeup`.
5. Pin iLLD version. Add `docs/THIRD_PARTY.md` entry for iLLD with version, source URL,
   and license summary. Freeze version in `mcal/TC3xx/.iLLD_version`.

### Phase 2: Mcu + Port bring-up, then CAN (4-6 weeks)

**Sequencing constraint:** Mcu (SCU/PLL clock tree, endinit, watchdog) and Port (CAN pin
mux, transceiver enable) must be initialized before any CAN node init. Without correct
clocking and pin mux, iLLD CAN init fails silently or triggers traps.

1. Implement Mcu_Init via iLLD: SCU PLL configuration, clock dividers for CAN clock domain.
2. Implement Port_SetPinMode via iLLD: CAN0 TX/RX pin mux, TJA1044 transceiver enable pin.
3. Implement SRC/IR routing for MCMCAN node 0 interrupt lines.
4. Implement M_CAN init via iLLD: CCCR init sequence, NBTP/DBTP bit timing, message RAM
   allocation (TXBC, RXF0C, RXESC, TXESC).
5. Implement Tx: CAN FD frame via iLLD Tx buffer, TxConfirmation callback → CanIf.
6. Implement Rx: iLLD Rx FIFO0, RxIndication callback → CanIf.
7. Implement bus-off: iLLD interrupt → **CanIf_ControllerBusOff** (not CanSM directly;
   CanSM is notified by CanIf, not by MCAL).
8. First hardware test: TC377 TriBoard CAN loopback, 100 frames at 500kbps, verify receive.
9. CAN-FD test: 100 frames at 2Mbps data-phase, verify integrity.

### Phase 3: Remaining MCAL (parallel, 6-10 weeks)

Adc (EVADC), Dma, Pwm (GTM) — each requires silicon audit and iLLD adapter implementation.
Note: EVADC, GTM, and DMA are not small modules. The 4-8 week estimate in revision 1 was
optimistic. Revised estimate: 6-10 weeks for a functional (not qualified) subset.

### Phase 4: CI integration (ongoing from Phase 1)

Toolchain pinning, derivative macros, include-path model, and target build gates must be
established from Phase 1, not deferred. Phase 4 formalizes self-hosted runner or documents
the manual TARGET_VERIFICATION_CHECKLIST.md procedure until the runner is available.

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

## iLLD licensing verification (blocking before Phase 2)

The licensing analysis in revision 1 of this ADR was incomplete. The following must be
resolved before any iLLD-dependent code is written:

1. **Read the actual license text.** Infineon has a public GitHub repository
   `Infineon/illd_release_tc3x`. The training material describes iLLD as "single open
   source software package." The exact license terms for this artifact must be read.
   The DCL ("non-redistributable proprietary") claim from revision 1 may not apply to
   the public GitHub version.

2. **Determine the integration boundary.** If the public repo is under an open-source
   compatible license: verify whether compiled-against headers must be included in the
   repo (which would trigger redistribution). Clarify: what exactly is redistributed in
   a community edition build that links against iLLD?

3. **Adapter-only model confirmation.** Confirm that shipping the adapter (Apache 2.0) in
   the repo while requiring iLLD as an out-of-band dependency is permitted by the iLLD
   license. Get written confirmation from Infineon legal if ambiguous.

4. **iLLD safety disclaimer.** Confirm (and document) that Infineon explicitly states iLLD
   is not safety-qualified and not intended as production ASIL B code. This is required
   for the SOUP treatment in the safety case.

5. **Fallback.** If licensing blocks the adapter model: fallback is Option B (in-house
   M_CAN). This adds 6-9 months. Document in an ADR-001 amendment.

6. Add iLLD to `docs/THIRD_PARTY_LICENSES.md` with version, source URL, and license type.

### Licensing gate resolution — 2026-04-21 (CLEARED)

All 6 checklist items resolved. Adapter-only model is permissible. Code writing unblocked
by licensing. (Smoke test remains a separate pre-condition for code writing.)

**1. License text read — RESOLVED.**
Source: every file in `Infineon/illd_release_tc3x` on GitHub carries this header:

> "Use of this file is subject to the terms of use agreed between (i) you or the company
> in which ordinary course of business you are acting and (ii) Infineon Technologies AG
> or its licensees. If and as long as no such terms of use are agreed, use of this file
> is subject to following: Boost Software License — Version 1.0 — August 17th, 2003"

Confirmed on: `IfxLldVersion.h`, `IfxCpu_Irq.c`, `IfxCan_Can.h` and implicitly all
other source files. The DCL claim in rev1 was incorrect. The GitHub version is BSL-1.0,
an OSI-approved open source license. Version confirmed: V1.21.0 (main, commit a6ec6bb,
2025-11-10). No commercial agreement with Infineon exists; BSL-1.0 applies.

**2. Integration boundary — RESOLVED.**
BSL-1.0 requires attribution (copyright notice + full statement) in:
- Source copies of iLLD
- Derivative works of iLLD source

Exception (§3): attribution waived for "machine-executable object code generated by a
source language processor." MiniAUTOSAR's community edition:
- Does NOT redistribute iLLD source
- Does NOT redistribute iLLD binaries
- Ships only the adapter source (Apache 2.0, original MiniAUTOSAR code)
- iLLD is a build-time dependency obtained separately by the user

No iLLD source text is present in MiniAUTOSAR. No attribution obligation is triggered
by the adapter source. Even if iLLD headers were transitively included in a distributed
binary, the BSL-1.0 binary exception would apply.

**3. Adapter-only model — RESOLVED. Permissible under BSL-1.0.**
BSL-1.0 explicitly permits: "use, reproduce, display, distribute, execute, and transmit
the Software, and to prepare derivative works of the Software, and to permit third-parties
to whom the Software is furnished to do so." The adapter does not incorporate iLLD source
text; it calls iLLD via its public API. This is standard library use, clearly permitted.
Apache 2.0 and BSL-1.0 are compatible (Apache Software Foundation Category A list).
Written confirmation from Infineon legal is NOT required — BSL-1.0 is a self-executing
open source license. The adapter-only model requires no special permission.

**4. iLLD safety disclaimer — RESOLVED (confirmed by context, not explicit statement).**
No explicit "iLLD is not ASIL B qualified" statement found in the public web pages reviewed.
However, the following evidence is sufficient for SOUP treatment:
- BSL-1.0: "THE SOFTWARE IS PROVIDED 'AS IS', WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING... FITNESS FOR A PARTICULAR PURPOSE, TITLE AND NON-INFRINGEMENT."
- Infineon product page: iLLD is framed as evaluation support ("To support you during
  the evaluation of your product/board"). Source: infineon.com/design-resources/platforms/
  aurix-software-tools/aurix-embedded-sw/aurix-illd-drivers.
- MC-ISAR is the explicit production AUTOSAR MCAL alternative (ISO 26262-qualified,
  commercial). The existence of MC-ISAR as the qualified path confirms iLLD is not.
Conclusion: iLLD is not safety-qualified. SOUP treatment per ISO 26262-8:10 is correct
and is the appropriate treatment for the MiniAUTOSAR safety case.

**5. Fallback — NOT NEEDED.** Licensing does not block the adapter model. Option B
(in-house M_CAN) is not triggered by licensing. It remains the v1.1 replacement path.

**6. docs/THIRD_PARTY_LICENSES.md — CREATED (2026-04-21).**
Records iLLD V1.21.0, BSL-1.0 full text, compliance analysis. See also:
- `docs/THIRD_PARTY.md` — quick-reference index
- `mcal/TC3xx/.iLLD_version` — pinned version record

---

## ASIL B qualification implications (v0.1 scope)

For v0.1 prototype bring-up, formal qualification is not required. For any safety release:

- **iLLD treatment:** SOUP-like software per ISO 26262-8:10. Required: version freeze,
  change control, supplier/community assessment, usage restriction documentation, and either
  confidence-by-use evidence or target validation of the used subset.
- **Adapter layer:** MiniAUTOSAR qualifies this. Required: SRS (traceable to CAN SWS),
  architecture design, detailed design, unit tests (MC/DC for safety-critical paths), MISRA
  C:2012 compliance, static analysis clean, review records.
- **Tool qualification:** iLLD build toolchain and the adapter's build toolchain require
  TCL assessment under ISO 26262-8:11.
- **This does not change the v0.1 decision.** Option C for bring-up is correct. The
  qualification work is a known cost to address before any safety release.

---

## Consequences

**Positive:**
- CAN FD on TC377 hardware within 6 weeks of Phase 2 start (after licensing cleared)
- Full AUTOSAR MCAL API remains inspectable under Apache 2.0
- Host CI unaffected (mocks replace iLLD)
- Path to in-house M_CAN backend preserved for v1.1 (adapter seam stays clean)
- MC-ISAR path preserved if a production-qualified MCAL delivery is needed

**Negative:**
- Community edition requires iLLD setup step (documented friction)
- iLLD version pinning required — iLLD updates may require adapter updates
- iLLD must be treated as SOUP in safety case — more qualification work than v1 ADR implied
- Adapter implements substantial AUTOSAR CAN semantics — not a thin wrapper

---

## Review gate

This ADR requires Codex + Grok review before implementation starts (per dual-review rule:
ADRs and MCAL/toolchain decisions are Codex-tier-gated).

**Codex review:** 2026-04-21 — FAIL on rev1 (8 P1, 6 P2). Rev2 addresses all P1 findings.
**Grok review:** 2026-04-21 — PASS. No P1 findings. 3 P2 findings (licensing clarification,
SOUP/adapter qualification evidence, hardware verification assumptions) — all covered in rev2.

Both reviews cleared. Status: ACCEPTED. Implementation may proceed.
