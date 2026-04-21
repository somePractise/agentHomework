# ASSUMPTIONS

This file documents assumptions the agent-orchestrator made during the automated repository review.

1) Environment
- Primary developer OS: Windows (per workspace metadata). CMake is assumed installed (BUILD_STATUS.md indicates v4.2.1). A host C compiler (MinGW or MSVC) may be required for local builds.

2) Generated configuration
- The `generated/` directory is treated as authoritative runtime configuration produced by `tools/generate_config.py`. If `generated/` is not present or out-of-sync, builds will fail; CI should validate regeneration.

3) CI/Repository state
- No explicit CI workflows were found in the repository root during scan; assume CI has not been fully configured and must be added.

4) Licensing and legal
- `README.md` references a license placeholder; assume no LICENSE file exists and legal owner guidance is required.

9) TÜV submission scope
- “Ready to deliver to TÜV for certification” requires an explicitly declared standard(s) and product scope. This repo contains Automotive SPICE work product scaffolding (`docs/aspice/`) and AUTOSAR SWS compliance matrices; this plan assumes TÜV submission readiness requires completed SWRS/SWAD/SWDD/SWUT and objective verification evidence for all in-scope modules.

10) Certification readiness vs certification outcome
- This repository can be made “submission-ready” by producing complete work products and evidence; final certification outcomes depend on TÜV assessment decisions and the declared standard/scope.

5) Tooling and languages
- The repo is primarily C/C++ with Python helper scripts under `tools/`. Assume Python 3.8+ is available for script invocations.

6) Target hardware
- Primary target: Infineon TriCore TC377 (TriCore). Host builds for testing are expected to use GCC/MinGW or MSVC mocks.

7) Tests
- Unit tests exist under `tests/` and are ctest-compatible, but running tests on host may require mocks for MCAL and generated config.

8) Access and secrets
- No secrets or environment-specific credentials discovered in repo; assume all sensitive values are injected at build/deploy time and not stored in repo.

If any of these assumptions are incorrect, the backlog and agent responsibilities may need to be re-prioritized.
