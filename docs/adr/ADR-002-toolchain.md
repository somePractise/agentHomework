# ADR-002: TriCore Toolchain — HighTec GCC vs Tasking VX-TriCore

Status: ACCEPTED
Date: 2026-04-21
Revision: 7 (final — Codex PASS on rev6; P2 clean-ups only)
Author: Daniel Turcu (Thinking in Code)
Grok review: 2026-04-21 — PASS (0 P1, 2 P2 addressed in rev2)
Codex review: 2026-04-21 — FAIL (4 P1, 4 P2); all findings addressed in rev3
Codex re-review (rev3): 2026-04-21 — FAIL (2 P1, 3 P2); all findings addressed in rev4
Codex re-review (rev4): 2026-04-21 — FAIL (2 P1, 2 P2); all findings addressed in rev5
Codex re-review (rev5): 2026-04-21 — FAIL (2 P1, 2 P2); all findings addressed in rev6
Codex re-review (rev6): 2026-04-21 — PASS (0 P1, 3 P2 addressed in rev7)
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
   documentation. Tool Confidence Level (TCL) is a project-specific outcome of TI/TD
   analysis per ISO 26262-8:11.4.5; it is not a fixed minimum. The qualification dossier
   (Compiler Qkit and Library Qkit) must be available and applicable to the TC377 target.

2. **Community edition accessibility** — MiniAUTOSAR's open-core thesis requires that the
   community edition can be built by anyone. A toolchain with a completely free (beer-free)
   option for non-safety builds lowers the barrier significantly.

3. **Assessor compatibility** — Automotive functional safety assessors have preferences
   for toolchains they have seen in prior assessments. TÜV NORD is the publicly documented
   certifying body for the HighTec Safety Compiler. An unfamiliar toolchain does not block
   certification but increases assessor effort and risk.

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

**Commercial/qualified tier (HighTec Safety Compiler, GCC-based):**
- Vendor-supplied qualification kit (Qkit) supports ISO 26262 up to ASIL D for the
  specific tool version, option set, target derivative, and host OS covered by the
  qualification campaign — covers ASIL B within those constraints
- Qualification dossier available under NDA or commercial agreement
- Approximate cost: ~€5,000–€8,000/year per seat (varies by agreement)
- Based on GCC (same compiler family as the free tier); same flags, same debug format
  (DWARF), same linker script syntax — reduced porting friction vs. a different compiler
  family, but the qualified baseline still requires a controlled setup (see qualification
  requirements section)
- Note: HighTec also distributes an LLVM-based qualified compiler (v9.1.2, certified
  July 2025). **This ADR commits to the GCC-based Safety Compiler.** Any future
  migration to the LLVM family requires a new ADR and re-qualification of affected
  build artifacts.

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

**Qualification status:** HighTec Safety Compiler has a vendor-supplied Compiler Qkit
(TÜV NORD-certified) and a separate Library Qkit covering libgcc, libc, and startup
routines. Both kits must be procured and reviewed against the specific compiler version,
target derivative (TC377), and MiniAUTOSAR use cases before any safety claim is made.
Existence of vendor Qkit documentation is confirmed publicly; exact report IDs, revisions,
and coverage details are confirmed at procurement time.

### Option B: Tasking VX-TriCore

TASKING (now Altium-owned) C/C++ compiler for TriCore.

**Commercial only:**
- No free tier
- Vendor-supplied tool qualification package (available separately or included depending
  on agreement) supports ISO 26262 for specific tool version, option set, target
  derivative, and host OS/environment — same constraints as any qualified tool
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

2. **Reduced porting effort to qualified tier (GCC family only).** Free HighTec GCC and
   HighTec Safety Compiler (GCC-based) share the same flag syntax, linker script format,
   and debug format. Moving to the qualified tier does not require a compiler migration.
   However, it is not a drop-in swap: the qualified tier requires establishing a new
   controlled baseline — exact tool release, exact qualified option set, exact runtime
   libraries and startup, errata review, and regression evidence against the qualified
   baseline. The advantage is reduced porting friction, not zero qualification effort.
   Any future switch to HighTec's LLVM-based compiler is a separate decision requiring
   its own ADR and qualification review.

3. **CMake integration is straightforward.** GCC flag compatibility, standard DWARF output,
   and well-documented TriCore ABI make the CMake toolchain file maintainable.

4. **iLLD and AURIX Development Studio alignment.** Infineon's own development ecosystem
   ships HighTec GCC in AURIX Development Studio. iLLD examples include HighTec build
   support. This reduces integration friction for a new developer.

5. **Assessor familiarity.** HighTec Safety Compiler is TÜV NORD-certified; TÜV NORD is
   the publicly documented certifying body. It is recognized in AURIX automotive projects.
   It is not as dominant as Tasking in Tier-1 supplier chains, but it is not unusual.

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

1. `cmake/toolchain-tricore-hightec.cmake` (completed in PR #1):
   - `CMAKE_SYSTEM_PROCESSOR = tricore`
   - `CMAKE_C_COMPILER = tricore-elf-gcc` (binary name for both free and Safety tiers)
   - `-mcpu=${TRICORE_CPU}` (default: tc37xx)
   - `-mhard-float` (TC377 has a hardware FPU — required for correct float ABI)
   - `CMAKE_EXE_LINKER_FLAGS`: linker script path, `--gc-sections`
   - `-Wpedantic` removed (TriCore GCC uses non-standard extensions)
   - SDA register initialization (A0/A1/A8/A9) is handled by `startup_tc377.c`, not
     compiler flags. `-mregparm` is an x86-only flag; it does not exist for TriCore.
   - Stale `tools/toolchain-tc3xx-*.cmake` files removed from repo in this revision.

2. Verify the free HighTec tier builds the repo's BSW sources without errors.
   BSW sources that compile clean on x86-64 GCC should also compile on TriCore GCC.
   C ABI assumptions differ (struct alignment, pointer width, size_t); any port-specific
   casts or size assumptions require explicit review for TriCore targets.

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
not `safety-build`. The safety build job is a separate CI configuration. It is **not**
sufficient to gate it solely on commercial license availability. The safety build CI
job must be blocked until **all** of the following are complete and recorded in the
tool qualification record:

1. Compiler Qkit procured and reviewed against the specific tool version and TC377 target
2. Library Qkit procured and reviewed; scope confirmed to cover the linked vendor libraries
3. Project-owned startup code (`startup_tc377.c`) has its own V&V evidence (independent
   of the Library Qkit)
4. Exact qualified option set frozen and confirmed within vendor Qkit use case
5. Exact product/package/version/checksum frozen and documented
6. Host OS and CI runner environment validity confirmed per ISO 26262-8:11.4.2/11.4.3
7. Compiler and library errata reviewed for applicability to MiniAUTOSAR code patterns

Additionally, there must be no reuse of caches, object files, archives, generated
intermediates, or linked outputs between the `community-build` and `safety-build` tiers.
Every safety build artifact must be produced from a clean, isolated, and fully documented
qualified build environment.

---

## Toolchain qualification requirements (ASIL B)

ISO 26262-8 distinguishes software tool qualification (clause 11) from software component
qualification (clause 12). The HighTec safety toolchain spans both:

### Compiler qualification — ISO 26262-8:11

- **Tool Confidence Level (TCL):** TCL is a project-specific outcome of TI (Tool Impact)
  and TD (Tool Detection) analysis per ISO 26262-8:11.4.5. "TCL 2 minimum" is not a rule.
  Using ISO 26262-8 Table 3 notation: for a compiler in the safety path with no independent
  checker output, TI = TI2 (compiler can introduce errors not detected by subsequent
  verification) and TD = TD3 (no diverse calculation or independent tool available). The
  result is **TCL 3**. HighTec Qkit documentation for TC3xx reports TCL 3 results for the
  Safety Compiler. The project shall conduct its own TI/TD analysis before producing any
  safety-relevant artifact, document the result in the tool qualification record, and not
  assume a lower classification without documented evidence.

- **Compiler Qualification Kit (Qkit):** HighTec distributes a Compiler Qkit — a TÜV
  NORD-certified validation report, tool release notes, and known-error list covering the
  GCC-based Safety Compiler for TC3xx. This is the primary qualification artifact for the
  compiler under ISO 26262-8:11.

- **Qualified option set:** The HighTec Qkit is valid only for the exact compiler/linker
  option set reviewed in the vendor's qualification campaign. Before any safety build,
  the project must freeze and document the exact compiler flags, linker flags, startup
  and runtime library selection, and linker script provenance, and verify that every
  flag and selection is within the vendor's qualified use case. Any option outside the
  qualified set requires an additional qualification measure.

- **Version freeze:** the exact compiler version must be frozen and documented in the
  tool qualification record before any safety-relevant build artifact is produced.

- **Known-error list:** HighTec publishes errata per compiler version. All errata must
  be reviewed against the code patterns used in MiniAUTOSAR. Any applicable erratum must
  be either avoided by code change or mitigated by code review or secondary static
  analysis.

- **User-environment validity (ISO 26262-8:11.4.2 / 11.4.3):** Owning the Qkit and
  freezing flags is necessary but not sufficient. Before any safety-relevant build, the
  project must verify that the vendor's predetermined qualification remains valid in the
  actual MiniAUTOSAR environment. This requires documenting and confirming: host OS and
  compiler host toolchain, CI runner image, invoked tool components (preprocessor,
  assembler, linker), target derivative (TC377 specifically), linker script and startup
  code provenance, runtime library selection, and representative build/use cases covered
  by the qualification campaign. This verification is a blocking gate before the first
  safety build; it may not be deferred to Phase 3.

- **Configuration freeze (mandatory items for the qualified baseline):** To prevent
  conceptual commitment to the GCC family from becoming a practical ambiguity, the
  following must be frozen and documented in the tool qualification record before any
  safety build: exact product line name and version/release ID, package identifier and
  checksum, Qkit revision and Library Qkit revision, supported target derivative list
  (confirming TC377), and supported host OS list. Until these items are frozen, no
  safety build claim may reference this ADR as complete qualification coverage.

### Library qualification — ISO 26262-8:12

- **Library Qualification Kit (Qkit-Lib):** Vendor-supplied runtime libraries linked into
  every binary (`libgcc`, `libc`, vendor-supplied startup routines, math helpers) are
  software components, not tools. Their qualification falls under ISO 26262-8:12, not
  clause 11. HighTec distributes a separate Library Qkit covering these vendor-supplied
  components for TC3xx. Any safety-relevant build must be qualified against **both** the
  Compiler Qkit (clause 11) and the Library Qkit (clause 12). The library dossier review
  is a v0.1 gate item; no safety artifact may be produced without it.

- **Project-owned startup code (`startup_tc377.c`) and linker script (`tc377.ld`):**
  The project's `startup_tc377.c` initializes SDA registers (A0/A1/A8/A9), sets up
  the vector table, and calls into the C runtime. The project's `target/tc377/tc377.ld`
  defines the TC377 memory layout, section placement, and symbol contract. Both are
  project-owned, not vendor-supplied. Neither is covered by the HighTec Library Qkit.
  Both must be treated as normal safety-related software under ISO 26262-6 with their
  own design, verification, and validation obligations. Any project-owned reset-path
  code, vector-table initialization, CRT customization, or memory layout definition is
  similarly outside the vendor qualification scope and requires its own V&V evidence.

- **IEC 61508 SIL 2 coverage:** HighTec's Qkit and Library Qkit documentation indicates
  the qualification kits can support IEC 61508 claims. The project shall determine whether
  the chosen compiler and library evidence set is sufficient for the SIL 2 argument, or
  whether additional qualification measures are required for the IEC 61508 path. This
  determination must be documented before any SIL 2 claim is made on a binary produced
  by this toolchain.

---

## Consequences

**Positive:**
- Community edition buildable for TriCore without any license cost
- CMake toolchain file is maintainable (GCC semantics)
- Reduced porting effort to qualified tier (same GCC family; not zero qualification work)
- iLLD and Infineon tooling alignment

**Negative:**
- Free tier is not safety-qualified; community builds are not safety evidence
- HighTec Safety Compiler has a per-seat cost for the qualified commercial edition
- HighTec is a smaller vendor than Altium/TASKING; long-term support risk is higher
- If a partner requires Tasking: Option C (dual) must be added, increasing maintenance

---

## Review gate

This ADR requires Codex + Grok review before merge into the governed baseline (per
dual-review rule: MCAL/toolchain decisions are Codex-tier-gated). Phase 1 work
(cmake/toolchain-tricore-hightec.cmake) was developed in parallel and merged ahead
of ADR acceptance; the ADR review covered and confirmed that work retroactively.

Grok review: 2026-04-21 — PASS (0 P1, 2 P2 addressed in rev2).
Codex review: 2026-04-21 — FAIL (4 P1, 4 P2 in rev2); rev3 addresses all findings.
Codex re-review (rev3): 2026-04-21 — FAIL (2 P1, 3 P2); rev4 addresses all findings.
Codex re-review (rev4): 2026-04-21 — FAIL (2 P1, 2 P2); rev5 addresses all findings.
Codex re-review (rev5): 2026-04-21 — FAIL (2 P1, 2 P2); rev6 addresses all findings.
Codex re-review (rev6): 2026-04-21 — PASS (0 P1, 3 P2 addressed in rev7).
ADR-002 marked ACCEPTED in rev7.
