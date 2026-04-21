# Certification Readiness Plan (TÜV Submission)

Date: 2026-02-07

Purpose
This plan defines the work needed to reach “submission-ready” status for a TÜV assessment/certification activity.
It is structured as a certification program roadmap with work packages, deliverables, and objective acceptance checks.

Important notes / assumptions
- TÜV will evaluate against a declared standard and scope. This plan assumes you will declare a scope that covers the complete repository “product” (all modules present), **not** just an MVP.
- Typical TÜV engagements for embedded automotive software involve ISO 26262 (functional safety) and/or Automotive SPICE process evidence. This repo already contains Automotive SPICE work-product scaffolding under `docs/aspice/` and an evidence tree under `evidence/`.
- AUTOSAR SWS compliance is treated as a functional specification baseline; certification readiness requires *traceability* and *verification evidence*, not just code.

Submission-ready definition (Gate 5)
You are ready to submit to TÜV when:
1) Declared scope is explicit (which modules/features are “in product” and which are excluded), and the repo contents match that claim.
2) Requirements (SWRS/SRS) are complete, uniquely identified, and traceable to design (SWAD/SWDD) and tests (SWUT + automated test results).
3) Architecture and detailed design are consistent with implementation.
4) Verification is objective and repeatable (CI + reproducible toolchain), with test reports and coverage.
5) Process evidence exists: CM plan, QA plan, review records, change history, risk management.
6) Tool confidence/qualification position is defined for generators and analysis tools.

Workstreams

WS1 — Scope & Certification Basis
- Deliverables
  - `docs/aspice/MAN_PROJECT_PLAN.md`: project plan includes certification milestones and roles.
  - `docs/aspice/MAN_RISK_MANAGEMENT.md`: certification risks and mitigations.
  - `docs/aspice/PROCESS_MATRIX.md`: declared process and work products.
  - `docs/PRODUCT_SCOPE.md`: authoritative scope statement listing each module and feature-level inclusion/exclusion.
- Acceptance checks
  - “No stubs shipped”: any module marked “in-scope” must not be “Init-only stub”.
  - `docs/AUTOSAR_COVERAGE.md` aligns with `docs/PRODUCT_SCOPE.md`.

WS2 — Requirements (SWRS/SRS) & AUTOSAR SWS Trace
- Deliverables
  - Per-module SRS under `docs/SRS/` with stable IDs (e.g., `REQ-COM-###`).
  - A repo-level SWRS index (or per-module SWRS) that lists system-level constraints (timing, memory, multicore, safety goals).
  - Update `docs/SWS_COMPLIANCE_MATRIX.md` from “feature buckets” to requirement-ID traceable rows for all in-scope features.
- Acceptance checks
  - Each in-scope module has a complete requirement set with acceptance criteria.
  - A traceability table exists linking AUTOSAR SWS → SWRS ID → design element → test ID → code/test file.

WS3 — Architecture (SWAD)
- Deliverables
  - `docs/SWAD/*.md`: module-level architecture views (interfaces, dependencies, sequences).
  - `docs/SWAD/SYSTEM.md`: system-level views (startup, shutdown, comm stack flows, wakeup, error handling, scheduling).
- Acceptance checks
  - Every SWRS requirement references the owning SWAD section (or explicit “N/A” with justification).

WS4 — Detailed Design (SWDD)
- Deliverables
  - `docs/SWDD/*.md`: module designs with internal state machines, concurrency rules (ISR/task), error handling, DET/DEM interactions.
  - “Design-to-code mapping” section linking key structs/functions to source locations.
- Acceptance checks
  - Each SWDD includes: data model, state machine, API contracts, failure handling, and trace back to SWRS IDs.

WS5 — Verification & Validation (SWUT + Automated Results)
- Deliverables
  - `docs/SWUT/*.md`: test specs with explicit test IDs mapped to SWRS.
  - Automated unit tests under `tests/` with ctest integration.
  - Reports stored in `evidence/04_Implementation_Verification/`:
    - unit test logs
    - integration test logs
    - coverage reports
    - static analysis reports
- Acceptance checks
  - CI fails on any test failure (no “allow failures” for mandatory test jobs).
  - Coverage targets met for in-scope modules (thresholds defined in `docs/QUALITY_GATES.md`).

WS6 — Quality Gates, CI, Static Analysis, Coding Rules
- Deliverables
  - `docs/QUALITY_GATES.md`: defines pass/fail gates: compilation, tests, analysis, coverage, doc completeness.
  - CI pipeline implements gates: build, test, generated-config validation, doc-lint, cppcheck/clang-tidy.
  - If MISRA-C is a requirement: `docs/MISRA_COMPLIANCE.md` with deviation process and tool outputs.
- Acceptance checks
  - One-command “evidence build” produces the same artifacts each time.

WS7 — Configuration Management (CM), QA, Reviews
- Deliverables
  - `docs/aspice/SUP_CM_PLAN.md`, `docs/aspice/SUP_QA_PLAN.md`, `docs/aspice/REVIEW_RECORDS.md` populated.
  - Release packaging: `RELEASE.md`, versioning strategy, change log.
  - Evidence index updated: `docs/aspice/EVIDENCE_INDEX.md` links to evidence files.
- Acceptance checks
  - Every required work product is present and cross-linked.
  - Review records exist for requirements, architecture, and design.

WS8 — Tool Confidence / Qualification
- Deliverables
  - `docs/TOOL_CONFIDENCE.md`: classify tools (config generator, static analyzers, compiler, coverage tools) and define verification approach.
  - Generator verification suite under `tools/` (golden tests): ensures `tools/generate_config.py` produces expected outputs.
- Acceptance checks
  - Generator changes require passing golden tests and do not silently change generated artifacts.

Program Gates (suggested timeline)

Gate 0 — Scope declared (Week 1)
- Deliverable: `docs/PRODUCT_SCOPE.md`, updated coverage/compliance matrices.

Gate 1 — Requirements complete (Weeks 2–4)
- Deliverable: full `docs/SRS/` for all in-scope modules; SWRS index; trace tables created.

Gate 2 — Architecture & design complete (Weeks 4–6)
- Deliverable: SWAD + SWDD for all in-scope modules with traceability.

Gate 3 — Implementation completion (Weeks 6–10)
- Deliverable: no “init-only stubs” for in-scope modules; feature complete per SWRS.

Gate 4 — Verification evidence complete (Weeks 8–12)
- Deliverable: unit/integration tests, coverage + static analysis reports, reproducible CI evidence.

Gate 5 — TÜV submission package ready (Week 12+)
- Deliverable: evidence index, complete work products, signed reviews, release package.

Repeatable verification commands (developer/CI)

Host build + tests (example)
```bash
mkdir -p build
cmake -S . -B build -DDISABLE_TARGET_MCAL=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Generated-config determinism
```bash
python3 tools/generate_config.py --input-dir config/modules --output generated
git diff --exit-code generated
```

Static analysis (example)
```bash
cppcheck --enable=warning,style,performance --suppress=missingIncludeSystem -q src mcal
```
