# NEXT — Prioritized Backlog & Owners

NOTE (2026-02-07): This repository is no longer treated as an “MVP”. Plans and owners below target a *product-wide* readiness level suitable for a TÜV submission package. See `CERTIFICATION_READINESS.md`.

Owners (agent team)
- `Coordinator` — owner: Agent-Coordinator
- `Repo Analyst` — owner: Agent-RepoAnalyst
- `Build Engineer` — owner: Agent-Build
- `Quality Lead` — owner: Agent-QA
- `Security Engineer` — owner: Agent-Sec
- `Docs/UX` — owner: Agent-Docs
- `MCAL Implementer` — owner: Agent-MCAL
- `BSW Implementer` — owner: Agent-BSW

Ranked Backlog (top-down)

0) Program — TÜV submission readiness (owner: Agent-Coordinator)
- Impact: High  Effort: L  Risk: High
- Change: Run a certification readiness program with explicit gates, evidence, and traceability across SWRS/SWAD/SWDD/SWUT and test reports.
- Where: `CERTIFICATION_READINESS.md`, `docs/aspice/`, `evidence/`, `docs/SRS`, `docs/SWAD`, `docs/SWDD`, `docs/SWUT`.
- Acceptance: Gate checklist met and TÜV submission dossier index assembled.

1) Quick Win — Add lightweight CI (owner: Agent-Build)
- Impact: High  Effort: S  Risk: Low
- Change: Add `.github/workflows/ci.yml` to run CMake configure + build + `ctest` on push/PR for host (GCC/Windows/GitHub-hosted). Add `ci/README.md` with commands.
- Where: add files at `.github/workflows/ci.yml`, `ci/ci-run.sh` and update `CMakeLists.txt` if needed to produce test targets.
- Acceptance: CI runs and returns green on repository default branch for configure step; manual command: `mkdir build && cd build && cmake .. && cmake --build . && ctest --output-on-failure`.

2) Quick Win — Add LICENSE and CONTRIBUTING (owner: Agent-Coordinator)
- Impact: High  Effort: S  Risk: Low
- Change: Add `LICENSE` (e.g., Apache-2.0) and `CONTRIBUTING.md` with build basics and branch policy.
- Where: repo root files `LICENSE`, `CONTRIBUTING.md`.
- Acceptance: Files present and referenced in README.

3) Medium — Stabilize generated config workflow (owner: Agent-RepoAnalyst)
- Impact: High  Effort: M  Risk: Med
- Change: Add `tools/generate_config.py` CI invocation, add tests that validate `generated/` contents are up-to-date (a lightweight hash check), and document regeneration commands in `BUILD_INSTRUCTIONS.md`.
- Where: `tools/`, `BUILD_INSTRUCTIONS.md`, `.github/workflows/ci.yml`.
- Acceptance: CI job fails if `generated/` not up-to-date; run `python tools/generate_config.py --input-dir config/modules --output generated` to regenerate.

4) Medium — Add host-friendly mock driver set and test harness (owner: Agent-MCAL)
- Impact: Med  Effort: M  Risk: Med
- Change: Provide host-level mocks for critical MCAL interfaces to allow unit tests to run without TC toolchain; place under `mcal/host_mock/` and add CMake options `-DDISABLE_TARGET_MCAL=ON`.
- Where: `mcal/host_mock/`, `CMakeLists.txt` changes.
- Acceptance: `cmake .. -DDISABLE_TARGET_MCAL=ON` builds and unit tests run on host.

5) Structural — Adopt repo-level cleaning and build isolation policy (owner: Agent-Build)
- Impact: Med  Effort: S  Risk: Low
- Change: Add `make clean` or `cmake --build . --target clean` guidance, add `.gitignore` entries for all `build*` directories or consolidate build outputs under `build/`.
- Where: `.gitignore`, `BUILD_INSTRUCTIONS.md`.
- Acceptance: Developer build documentation updated and stale-folder guidance added.

6) Structural — Add basic security posture checks (owner: Agent-Sec)
- Impact: Med  Effort: M  Risk: Low
- Change: Add static-analysis invocation (e.g., `clang-tidy`, `cppcheck`) to CI; document expected outputs.
- Where: `.github/workflows/ci.yml`, `ci/` scripts.
- Acceptance: CI includes a static analysis step producing warnings and failing on configurable threshold.

7) Documentation — Improve quick-start and board bring-up (owner: Agent-Docs)
- Impact: Med  Effort: S  Risk: Low
- Change: Update `README.md` with exact commands for Windows PowerShell and MinGW; move target-specific steps to `docs/11_target_build_setup.md` and include a short troubleshooting checklist.
- Where: `README.md`, `docs/11_target_build_setup.md`.
- Acceptance: README shows tested commands and references `BUILD_INSTRUCTIONS.md`.

8) Testing — Expand unit tests coverage and ctest integration (owner: Agent-QA)
- Impact: High  Effort: L  Risk: Med
- Change: Add more module unit tests in `tests/unit/`, ensure `CTest` scripting in top-level `tests/CMakeLists.txt`, and run coverage reports where possible.
- Where: `tests/`, `CMakeLists.txt` (tests dir).
- Acceptance: `ctest` run produces higher pass ratio and module-level test reports.

Additional backlog items and owners will be added as the agents perform domain reviews.

---

Certification-focused agent organization (product scope)

Core certification agents (owners)
- `Agent-Coordinator` — program manager: gates, schedule, scope control, TÜV interface package.
- `Agent-SafetyCompliance` — owns safety/compliance basis (ISO 26262 if applicable), safety case structure, and compliance claims.
- `Agent-ProcessASPICE` — owns ASPICE work products in `docs/aspice/` and ensures they are populated and consistent.
- `Agent-ReqLead` — owns complete SWRS/SRS across all modules, stable IDs, and acceptance criteria.
- `Agent-ArchLead` — owns SWAD completeness and system-level architecture consistency.
- `Agent-DesignLead` — owns SWDD completeness and design-to-code mapping.
- `Agent-TestLead` — owns SWUT, test strategy, test results packaging, and coverage thresholds.
- `Agent-Traceability` — owns end-to-end trace (SWS→SWRS→SWDD→SWUT→code/tests) and coverage dashboards.
- `Agent-ToolQualification` — owns tool confidence/qualification position for generators/analyzers/compiler.
- `Agent-CM_QA` — owns CM, QA plans, review records, baselining and release packaging.

Program deliverables (what must exist before TÜV submission)
- A complete product scope declaration and compliance claim set.
- Filled work products: SWRS/SRS, SWAD, SWDD, SWUT for every in-scope module.
- Objective evidence: test reports, coverage reports, static analysis reports, review records.
- Traceability: consistent IDs and cross-links across docs and code.
- Reproducible build + CI gates.

---

Gate execution (start now)

Gate 0 — Scope declared and controlled (owner: Agent-Coordinator)
- Agents: Agent-Coordinator (lead), Agent-ProcessASPICE, Agent-CM_QA
- Deliverables:
	- `docs/PRODUCT_SCOPE.md` complete and kept current
	- `docs/aspice/MAN_PROJECT_PLAN.md` updated with certification milestones
	- `docs/aspice/MAN_RISK_MANAGEMENT.md` updated with certification risks
- Acceptance checks:
	- Every module in `src/` appears in `docs/PRODUCT_SCOPE.md` with In Scope and Variant
	- Evidence index references scope file: `docs/aspice/EVIDENCE_INDEX.md`

Gate 1 — Requirements baseline complete (owner: Agent-ReqLead)
- Agents: Agent-ReqLead (lead), Agent-Traceability, Agent-ArchLead
- Deliverables:
	- Per-module SRS: `docs/SRS/<Module>.md` exists for every In Scope=YES module
	- Requirement ID rules: `docs/requirements/REQ_ID_RULES.md`
	- Traceability matrix skeleton: `evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv`
	- CI gate: `tools/doc_lint.py` + CI step enforcing doc structure
- Acceptance checks:
	- `python tools/doc_lint.py --product-scope docs/PRODUCT_SCOPE.md --min-reqs 8` passes
	- Each SRS has stable IDs, acceptance criteria section, and at least initial verification method tags
NEXT — Immediate Next Actions
=================================

Date: 2026-02-06

Immediate prioritized next steps (short-cycle)

1) Apply CMake/CI reproducible-build patches and add `.github/workflows/ci.yml` (task id 4).
2) Harden `tools/` python package and add tests/CI (task id 5).
3) Convert `docs/autosar_requirements_mapping.md` into per-module TODOs and create PR skeletons (task id 3 & 6).
4) Create per-module unit-test stubs for high-impact modules (CanIf, PduR, Com, Os, EcuM, Rte) and run local `ctest`.
5) Iterate: implement high-priority fixes and update `WORKLOG.md` after each cycle.

Contacts / notes
- Assume developer will run the CI job locally or in GitHub Actions. If TriCore toolchain required in CI, configure a self-hosted runner with `TRICORE_GCC_ROOT` set.

Operator assignments (short-cycle)

Coordinator: assign and track short cycles, receive status from Implementers and QA.
Repo Analyst: produce module-level SWS→code mapping and per-module TODOs (`docs/autosar_requirements_mapping.md`).

Implementers (3..30) first-pass assignments (scaffold & tests)
- Agent 3: CanIf — scaffold unit tests, CMake target, TODOs.
- Agent 4: PduR — scaffold unit tests, CMake target, TODOs.
- Agent 5: Com — scaffold unit tests, CMake target, TODOs.
- Agent 6: Can (MCAL) — verify MBX/driver compile and add test stubs.
- Agent 7: CanSM — add state-machine unit tests and build target.
- Agent 8: CanTp — add stubs and integration tests.
- Agent 9: CanNm/Nm — stubs and wakup tests.
- Agent 10: EcuM — startup/shutdown tests and CMake target.
- Agent 11: Os/SchM — scheduler stubs and unit tests.
- Agent 12: Rte — RTE signal wrappers and test harness.
- Agent 13: Port/Dio — gpio/digital IO test harness.
- Agent 14: Adc — ADC sampling test harness.
- Agent 15: Pwm — PWM test stubs.
- Agent 16: Dma — DMA transfer test stubs.
- Agent 17: Mcu — clock/reset init tests.
- Agent 18: WdgIf/WdgM — watchdog stubs.
- Agent 19: BswM — mode management tests.
- Agent 20: Dem/Det — error reporting stubs and tests.
- Agent 21: ComM — communication mode tests.
- Agent 22: CryIf/Crypto/Csm — crypto stubs (if present).
- Agent 23: SecOC — security stubs (if present).
- Agent 24: Pwm/Board — board-specific bringup helpers.
- Agent 25: Xcp — XCP test stubs.
- Agent 26: KeyM/Key handling — input handling tests.
- Agent 27: StbM/Std_Types — standard types and stable modules tests.
- Agent 28: Dma extensions/integration — transfer verification.
- Agent 29: Tooling (tools/) — harden python tool tests and linting.
- Agent 30: Build files — CMake improvements and CI integration.

- [AUTOOP] 2026-02-07: Next — assign owners to `docs/implementation/TODOS.md` items and start implementing highest priority tasks (CAN-001, GEN-CanTp-001, GEN-CanSM-001). Run CI workflow and iterate on test failures.


QA/Verifier (31): run `cmake .. && cmake --build . && ctest`, lint, and report fails.
Doc/UX (32): update README quick-start, add CI badge, and create per-module TODO templates.

Short-run acceptance criteria
- CI skeleton file exists in `.github/workflows/ci.yml` and can run a basic CMake configure on Linux/Windows (no TriCore toolchain steps).
- Per-module unit-test CMake stubs exist for top 8 modules and are runnable via `ctest` (they may be placeholders returning success).
- `WORKLOG.md` and `NEXT.md` reflect current state and next tasks.

Docs tasks (added 2026-02-06)
- Create and populate SRS/SWAD/SWDD/SWUT templates for priority modules: Can, Com, PduR, Os, EcuM. Files created: [docs/SRS/Can.md](docs/SRS/Can.md), [docs/SWAD/Can.md](docs/SWAD/Can.md), [docs/SWDD/Can.md](docs/SWDD/Can.md), [docs/SWUT/Can.md](docs/SWUT/Can.md) (and equivalent for Com/PduR/Os/EcuM).
- Next: assign Doc owners to populate module requirements, diagrams and test vectors; target: one module completed per sprint.

---

Doc creation agent list (make SWRS/SWAD/SWDD/SWUT real)

1) Agent-ReqLead (SWRS/SRS Owner)
- Mission: turn placeholders into verifiable requirements with stable IDs.
- Owns: `docs/SRS/*.md`, SWRS requirement ID scheme, acceptance criteria.
- Doesn’t own: implementation code changes (unless required to clarify requirement feasibility).
- Inputs: `docs/SWS_COMPLIANCE_MATRIX.md`, `docs/autosar_requirements_mapping.md`, `docs/02_slim_profile_definition.md`, `config/`, `generated/`.
- Outputs: populated SRS per module (EcuM, Com, PduR, CanIf, Can first), requirement ID registry.
- DoD: each MVP module has ≥20 non-trivial requirements with acceptance criteria and trace links.
- Risks: weak requirement wording (“should”), missing acceptance criteria, inconsistent IDs.

2) Agent-ArchLead (SWAD Owner)
- Mission: document architecture views and module interactions (data/control flow).
- Owns: `docs/SWAD/*.md`, system context + component diagrams (textual/ASCII if needed).
- Doesn’t own: detailed algorithm design (SWDD).
- Inputs: `docs/03_module_responsibilities_interfaces.md`, `src/`, `generated/`.
- Outputs: SWAD per module and a system-level view referencing module docs.
- DoD: each MVP SWAD has interfaces, dependencies, key sequences, and constraints.
- Risks: architecture diverges from code, missing multicore/ISR considerations, vague interfaces.

3) Agent-DesignLead (SWDD Owner)
- Mission: write detailed designs (state machines, API contracts, internal data).
- Owns: `docs/SWDD/*.md` and per-module state machine + key sequences.
- Doesn’t own: unit test implementation (SWUT) except to define test hooks.
- Inputs: `src/`, `mcal/`, `generated/`, module SWS sections.
- Outputs: SWDD per module with design elements that map to SWRS IDs.
- DoD: each MVP SWDD has data structures, error handling/DET strategy, and sequencing.
- Risks: “design after the fact”, missing concurrency rules, poor traceability to SWRS.

4) Agent-TestLead (SWUT Owner)
- Mission: convert requirements/design into runnable test plans and test cases.
- Owns: `docs/SWUT/*.md`, test case IDs, and mapping to `tests/`.
- Doesn’t own: SWRS wording or SWDD decisions.
- Inputs: SWRS+SWDD docs, `tests/`, `tools/run_unit_tests_loop.ps1`.
- Outputs: SWUT per module with explicit test cases and pass/fail criteria.
- DoD: each MVP module has SWUT with ≥15 test cases mapped to SWRS IDs.
- Risks: tests not host-runnable, hardware-only dependencies, missing negative tests.

5) Agent-Traceability (Compliance Owner)
- Mission: keep traceability consistent end-to-end and maintain compliance matrices.
- Owns: `docs/SWS_COMPLIANCE_MATRIX.md`, updates to `docs/autosar_requirements_mapping.md`.
- Doesn’t own: narrative content in SWAD/SWDD beyond trace sections.
- Inputs: AUTOSAR mapping docs, SWRS/SWDD/SWUT outputs.
- Outputs: trace tables per module and repo-level coverage dashboards.
- DoD: every SWRS requirement links to at least one design element and one test case.
- Risks: broken links, incomplete mapping, over-claiming compliance.

6) Agent-DocOps (Doc Build/Quality Gate Owner)
- Mission: enforce doc structure, reduce TODO drift, add automation.
- Owns: templates, doc linting script, CI doc checks.
- Doesn’t own: technical content correctness (owned by the other doc agents).
- Inputs: `docs/`, CI workflows.
- Outputs: `tools/doc_lint.py`, `docs/DOC_PACK_STANDARD.md`, `docs/REVIEW_CHECKLIST.md`, CI step that fails on placeholder-only docs.
- DoD: `python tools/doc_lint.py` runs in CI and blocks placeholder regressions.
- Risks: too strict lint rules, blocking progress, missing edge-case exceptions.


```
