# Agent Team — Operator Run (simulated)

Generated: 2026-02-06

Agent 1: Coordinator
- Mission: Plan short cycles, assign work, integrate outputs, and produce reports.
- Inputs: WORKLOG.md, NEXT.md, README.md, docs/, .github/*
- Concrete tasks (ranked):
  1) Produce cycle plans and assign Implementers.
  2) Track progress and update WORKLOG/NEXT after each cycle.
 3) Collate QA reports and unblock implementers.
- Definition of Done: All active tasks assigned, progress tracked in WORKLOG.md, and NEXT.md updated for next cycle.

Agent 2: Repo Analyst
- Mission: Map repo layout to AUTOSAR SWS areas and identify quick wins.
- Inputs: README.md, docs/, src/, generated/, config/
- Concrete tasks (ranked):
  1) Produce module → SWS mapping (`docs/autosar_requirements_mapping.md`).
  2) Identify high-impact modules for unit-test scaffolding.
  3) List build/tooling gaps for Coordinator.
- Definition of Done: Mapping doc created and a short list of 8 high-impact modules produced.

Agents 3..30: Implementers (module-focused)
- Each Implementer has the same template outputs: Mission, Inputs, Tasks, DoD. Assigned modules below.

Agent 3: CanIf
- Mission: Scaffold unit tests and CMake target; create per-module TODOs.
- Inputs: src/CanIf/, tests/, CMakeLists.txt, docs/
- Tasks: 1) Add tests/CMakeLists stub; 2) Add placeholder unit tests (return success); 3) Add TODO list in docs/ for implementation.
- DoD: CMake target builds and `ctest` runs the placeholder test.

Agent 4: PduR
- Mission: Same scaffolding flow for `PduR`.
- Inputs: src/PduR/, tests/
- Tasks: scaffold tests and TODOs.
- DoD: builds and test present.

Agent 5: Com
- Mission: Scaffold `Com` test harness and CMake target.
- Inputs: src/Com/, tools/, tests/
- Tasks: create stub tests, add CMake entry, document TODOs.
- DoD: CTest target present and runnable.

Agent 6: Can (MCAL)
- Mission: Verify MCAL driver compile facades and add test stubs.
- Inputs: src/Can/, mcal/TC3xx/, target/
- Tasks: add test wrapper, record build blockers.
- DoD: Basic configure/build step completes for driver facades.

Agent 7: CanSM
- Mission: State-machine unit tests and build target.

Agent 8: CanTp
Agent 9: CanNm/Nm
Agent 10: EcuM
Agent 11: Os/SchM
Agent 12: Rte
Agent 13: Port/Dio
Agent 14: Adc
Agent 15: Pwm
Agent 16: Dma
Agent 17: Mcu
Agent 18: WdgIf/WdgM
Agent 19: BswM
Agent 20: Dem/Det
Agent 21: ComM
Agent 22: CryIf/Crypto/Csm
Agent 23: SecOC
Agent 24: Board/PWM helpers
Agent 25: Xcp
Agent 26: KeyM
Agent 27: StbM/Std_Types
Agent 28: DMA integrations
Agent 29: Tooling (tools/)
Agent 30: Build files / CMake

- For Agents 7..30 (Implementers) template tasks:
  1) Add `tests/<module>/CMakeLists.txt` stub and a placeholder unit test.
  2) Add a short per-module TODO in `docs/` or `docs/module-TODO-<module>.md`.
  3) Attempt `cmake` configure for that module and record blockers.
- DoD (Implementer): Module-level CMake test target builds and `ctest` runs a placeholder test.

Agent 31: QA/Verifier
- Mission: Run builds, `ctest`, static checks where possible, and validate acceptance criteria.
- Inputs: build/ artifacts, CMakeLists, tests/
- Tasks: 1) Run `cmake -S . -B build && cmake --build build`; 2) Run `ctest --test-dir build`; 3) Lint scripts in `tools/` and report.
- DoD: Build+ctest executed and results recorded to WORKLOG.md; clear failure list produced.

Agent 32: Doc/UX
- Mission: Update README quick-start, add CI badge, produce per-module TODO templates and user-facing run instructions.
- Inputs: README.md, docs/, WORKLOG.md, NEXT.md
- Tasks: 1) Add quick-run commands to README; 2) Create `docs/module-todo-template.md`; 3) Create OPERATOR_DELIVERABLES.md summary file.
- DoD: README updated with quick-start, OPERATOR_DELIVERABLES.md created, and docs templates added.

--- End of agent definitions ---
