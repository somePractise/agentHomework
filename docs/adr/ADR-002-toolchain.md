# ADR-002: TriCore Toolchain — HighTec GCC vs Tasking VX-TriCore

Status: PROPOSED
Date: 2026-04-21
Revision: 2 (post-Grok review 2026-04-21 — addresses P2 findings)
Author: Daniel Turcu (Thinking in Code)
Grok review: 2026-04-21 — PASS (0 P1, 2 P2 addressed in rev2)
Codex review: PENDING — required before ACCEPTED
Supersedes: —

---

## Context

MiniAUTOSAR requires a TriCore C compiler and linker to produce target binaries for the
Infineon TC377 (AURIX TC3xx family). Two commercially supported toolchains exist for TriCore:

1. **HighTec GCC for TriCore** — GCC-based, maintained by HighTec EDV-Systeme GmbH.
2. **Tasking VX-TriCore** — proprietary compiler from Altium/TASKING.

A third option — **free TriCore GCC** from Infineon/community (tricore-gcc) — exists for
host experimentation but is not ISO 26262 tool-qualified and is not production-viable.

The choice affects: CI toolchain setup, community edition accessibility, qualification
evidence, assessor preference, and toolchain cost.

---

## Decision drivers

1. **ISO 26262 tool qualification (ASIL B)** — the compiler must have qualification
   documentation (TCL 2 at minimum per ISO 26262-8:11). The qualification dossier must
   be available and applicable to the TC377 target.

2. **Community edition accessibility** — MiniAUTOSAR's open-core thesis requires that the
   community edition can be built by anyone. A toolchain with a completely free (beer-free)
   option for non-safety builds lowers the barrier significantly.

3. **Assessor compatibility** — TUV SUD, TUV Rheinland, and Bureau Veritas all have
   preferences for toolchains they have seen in prior assessments. An unfamiliar toolchain
   does not block certification but increases assessor effort and risk.

4. **Cost** — toolchain license cost is a direct project cost for the qualified edition.

5. **CMake integration** — the build system is CMake-based. Both toolchains must work with
   CMake; any unsupported generator or non-standard flag handling is a friction cost.

6. **iLLD compatibility** — iLLD TC3xx is delivered with examples for both HighTec and
   Tasking. Both are known-working with iLLD.

---

## Options considered

### Option A: HighTec GCC for TriCore

HighTec distributes a GCC-based TriCore compiler. Two tiers:

**Free tier (tricore-elf-gcc, community):**
- Available at https://free-entry-toolchain.hightec-rt.com/
- No license cost for non-safety use
- Not ISO 26262 tool-qualified

**Commercial/qualified tier (HighTec Safety Compiler):**
- ISO 26262 qualified for ASIL D (covers ASIL B)
- Qualification dossier available under NDA or commercial agreement
- Approximate cost: ~€5,000–€8,000/year per seat (varies by agreement)
- Based on GCC; same flags, same debug format (DWARF), same linker script syntax
  as the free tier — upgrade path is smooth

**Pros:**
- Free community tier enables open-core community builds without a license
- GCC flag compatibility is well-understood; CMake toolchain file is straightforward
- Wide assessor familiarity (GCC + HighTec seen in many AURIX projects)
- iLLD example projects include HighTec-based build support
- AURIX Development Studio (Infineon's IDE) ships HighTec GCC; community tooling alignment

**Cons:**
- Free tier is not ISO 26262 qualified; community edition builds are not safety evidence
- Commercial tier pricing requires verification (contact HighTec sales)
- HighTec is a smaller vendor; long-term support risk vs Altium/TASKING

**Qualification status:** HighTec Safety Compiler has a published TÜV-certified qualification
report (TÜV SÜD or equivalent). Verify exact coverage and version before use.

### Option B: Tasking VX-TriCore

TASKING (now Altium-owned) C/C++ compiler for TriCore.

**Commercial only:**
- No free tier
- ISO 26262 qualified (tool qualification package available separately or included in
  commercial license depending on agreement)
- Approximate cost: ~€8,000–€15,000/year per seat (varies by tier)
- AUTOSAR Classic BSP vendors (ETAS RTA-CAR, Vector MICROSAR) commonly deliver Tasking-
  specific build support; Tasking is dominant in Tier-1 supplier toolchains

**Pros:**
- Dominant in Tier-1 and OEM AUTOSAR projects; assessors and customers recognize it
- Deep AUTOSAR integration (ETAS, Vector, EB all test against Tasking)
- Strict standard compliance: historically fewer compiler undefined-behavior surprises than GCC
- Tasking qualification package is mature and widely reviewed by assessors

**Cons:**
- No free tier — community edition requires every user to obtain a Tasking license
  (even a trial license adds friction and blocks open-core community builds)
- Higher cost than HighTec
- Non-GCC flag syntax: CMake toolchain file is more complex
- Switching from GCC flags (current repo) requires audit of all `-W` flags and pragmas

### Option C: Dual support (HighTec community + Tasking qualified) — deferred

Support both: community edition builds with free HighTec GCC; qualified commercial
edition builds with Tasking (or HighTec qualified). Dual toolchain support is standard
in commercial AUTOSAR stacks.

**Deferred:** maintaining two toolchain CMake configurations and ensuring identical
behavior is non-trivial work. The repo's current CMake is single-toolchain. Defer
dual support to v0.2 when qualified builds become a deliverable.

---

## Decision

**Chosen: Option A — HighTec GCC for TriCore**

Rationale:

1. **Community edition builds are possible without cost.** The free HighTec tier enables
   any community user to cross-compile MiniAUTOSAR for TC377 without purchasing a license.
   This is essential for the open-core thesis. Tasking (Option B) blocks every community
   user behind a license gate.

2. **Smooth upgrade to qualified tier.** Free HighTec GCC and HighTec Safety Compiler
   share the same flag syntax, linker script format, and debug format. The upgrade path
   from community build to qualified build is a toolchain version swap, not a migration.

3. **CMake integration is straightforward.** GCC flag compatibility, standard DWARF output,
   and well-documented TriCore ABI make the CMake toolchain file maintainable.

4. **iLLD and AURIX Development Studio alignment.** Infineon's own development ecosystem
   ships HighTec GCC in AURIX Development Studio. iLLD examples include HighTec build
   support. This reduces integration friction for a new developer.

5. **Assessor familiarity.** HighTec Safety Compiler with TÜV qualification is accepted
   by TUV SUD, TUV Rheinland, and Bureau Veritas in AURIX automotive projects. It is not
   as dominant as Tasking in Tier-1 supplier chains, but it is not unusual.

**Rejected: Option B (Tasking):**
- No free tier blocks community edition. MiniAUTOSAR's open-core competitive claim
  requires zero licensing friction for community builds. Tasking cannot satisfy this.
- Higher cost per seat.
- Migration from current GCC-flag-based CMake would add scope without benefit at v0.1.
- May revisit for v1.0 if a design partner or assessor requires Tasking specifically.

**Decision boundary:** If a Tier-1 partner requires Tasking as a delivery condition,
add Tasking support as Option C (dual toolchain) at that time. Do not pre-empt.

---

## Implementation plan

### Phase 1: CMake toolchain file (1-2 days)

1. Write `cmake/toolchain-tricore-hightec.cmake`:
   - `CMAKE_SYSTEM_PROCESSOR = tricore`
   - `CMAKE_C_COMPILER = tricore-elf-gcc` (free tier) or `tricore-elf-gcc` (HighTec Safety)
   - Appropriate `-mcpu=tc37xx` flag
   - Standard TriCore ABI flags: `-mregparm=0`, no float ABI confusion
   - `CMAKE_EXE_LINKER_FLAGS`: link script path, `--gc-sections`
   - Remove or gate `-Wpedantic` (TriCore GCC extensions are non-pedantic)

2. Verify the free HighTec tier builds the repo's BSW sources without errors.
   Expected: same semantics as x86-64 GCC for the host mock build.

3. Add a `cmake/toolchain-tricore-hightec-safety.cmake` stub for the qualified tier.
   Identical to the free-tier file except the compiler path and any safety-specific flags.

### Phase 1.5: Free-tier smoke test on HITEX TriBoard (blocking before Phase 2)

Before committing the toolchain file, verify the free HighTec tier produces a working
binary on physical hardware — not just a successful compile. Minimum bar:

1. Compile a minimal `main()` that calls `Mcu_Init` + `Port_Init` (or an iLLD
   `IfxScuCcu_init` + `IfxPort_setPinMode` blinky equivalent) using the free tier.
2. Flash to TC377 TriBoard (see TARGET_VERIFICATION_CHECKLIST.md Steps 1–2).
3. Verify the device reaches `main()` without trap/reset at the configured clock.

This confirms the toolchain file, linker script, startup code, and `-mcpu` flag are
correct for TC377 before any MCAL work builds on top of them.

### Phase 2: First target build (during ADR-001 Phase 2)

Cross-compile succeeds when TARGET_VERIFICATION_CHECKLIST.md Step 1 passes.

### Phase 3: Qualified tier (before v1.0 safety release)

1. Obtain HighTec Safety Compiler commercial license.
2. Obtain HighTec qualification dossier and verify coverage for TC377.
3. Add HighTec compiler to `docs/THIRD_PARTY_LICENSES.md`.
4. Document tool qualification strategy in `process/tool_qualification/TOOLCHAIN_TQ.md`.
5. If assessor requires Tasking: initiate dual-toolchain plan at that point.

---

## Safety implications of free vs. qualified tier

**Free HighTec tier:** for community and functional use only. Builds produced with the
free tier carry **no ISO 26262 credit**. They may not be used as safety evidence, as
input to a qualification dossier, or as release artifacts for any safety-relevant
delivery. Their purpose is community accessibility and developer onboarding.

**HighTec Safety Compiler (commercial):** the qualified tier is required for any build
artifact that is part of a safety argument, qualification dossier, or customer delivery
under ISO 26262. No safety claim — not even a test coverage claim — may reference a
binary produced by the free tier.

This distinction must be enforced in CI: free-tier jobs are labelled `community-build`,
not `safety-build`. The safety build job is a separate CI configuration gated on
availability of the commercial license.

---

## Toolchain qualification requirements (ASIL B)

Per ISO 26262-8:11, the HighTec Safety Compiler requires:

- **Tool Classification:** TCL 2 minimum for a compiler producing code in the safety path
  (no independent checker output available at v0.1 scope).
- **Qualification method:** qualification dossier from HighTec (TÜV-certified validation
  report + tool release notes with known-error list).
- **Version freeze:** exact compiler version must be frozen and documented before any
  safety-relevant build artifact is produced.
- **Known-error list:** HighTec publishes errata per compiler version. Errata must be
  reviewed against the code patterns used in MiniAUTOSAR. Any applicable erratum must
  be either avoided or mitigated (e.g. by code review or secondary analysis).

---

## Consequences

**Positive:**
- Community edition buildable for TriCore without any license cost
- CMake toolchain file is maintainable (GCC semantics)
- Qualified upgrade path is a minor change (same compiler family)
- iLLD and Infineon tooling alignment

**Negative:**
- Free tier is not safety-qualified; community builds are not safety evidence
- HighTec Safety Compiler has a per-seat cost for the qualified commercial edition
- HighTec is a smaller vendor than Altium/TASKING; long-term support risk is higher
- If a partner requires Tasking: Option C (dual) must be added, increasing maintenance

---

## Review gate

This ADR requires Codex + Grok review before toolchain setup begins (per dual-review rule:
MCAL/toolchain decisions are Codex-tier-gated).

Grok review: by Daniel externally.
Codex review: run /codex review on this file before marking ACCEPTED.

Status changes to ACCEPTED after both reviews complete and findings are addressed.
