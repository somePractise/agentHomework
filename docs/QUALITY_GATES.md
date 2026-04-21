# Quality Gates (Certification)

Date: 2026-02-07

Purpose
This document defines the objective, automated **pass/fail** criteria for certification readiness.
CI is expected to enforce these gates and store artifacts under `evidence/`.

Gate 4.5 — Coverage thresholds
Coverage is measured on host builds (GCC/Clang) using `gcovr`.

Thresholds (current)
- LINE_COVERAGE_MIN_PCT: 10
- BRANCH_COVERAGE_MIN_PCT: 0

Notes
- These thresholds are intentionally conservative to allow initial bring-up.
- Raise them as tests mature (typical targets for mature products are higher).

Gate 6 — Static analysis
- `cppcheck` must run and fail the pipeline on findings that trigger `--error-exitcode`.

Gate 8 — Security hygiene checks
- Python tooling under `tools/` is scanned with Bandit.
- Findings that cause a non-zero Bandit exit code fail the pipeline.

Gate 9 — Release dossier / submission package
- A deterministic submission package zip must be generated containing required docs + evidence.
- A SHA256 manifest must be produced for auditability.
