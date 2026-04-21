# Tool Confidence / Qualification Position

Date: 2026-02-07

Purpose
This document records the tool confidence position for tools used to create, verify, and package this product.
It is intended to support TÜV discussions and internal audit readiness.

Scope
Tools covered here include:
- configuration generation (`tools/generate_config.py`)
- documentation gates and traceability generators under `tools/`
- build tools (CMake/ctest)
- analysis tools (cppcheck)
- coverage tooling (gcovr)

Classification (initial)
- Configuration generator: *tool with potential to introduce systematic faults* (changes product behavior via generated code). Requires increased confidence.
- Doc/trace generators: *supporting tools* (do not change executable behavior) but influence evidence; must be deterministic and reviewed.
- Build tools: standard toolchain components; version capture required for auditability.
- Analysis/coverage tools: verification tools; outputs stored as evidence artifacts.

Confidence approach
- Determinism checks in CI for generated artifacts (`generated/`) and traceability CSV.
- Version capture in CI for key tools (see `evidence/02_Quality_CM/TOOL_VERSIONS.txt`).
- Evidence artifacts stored and immutable per run.

Planned strengthening (to be completed)
- Add golden tests for `tools/generate_config.py` (known input → expected output).
- Add review records for tool changes and gate changes.
