# Release Readiness Checklist

## Identification
- Project/Product: AUTOSAR Classic demo (AUTOSAR VS Code workspace)
- Release/Baseline ID: TBD
- Owner: Release Manager / QA / PM
- Status: DRAFT
- Version: TBD (Git tag/commit)
- Review evidence: PR approvals and/or docs/aspice/REVIEW_RECORDS.md entry

## Checklist
| Item | Requirement | Result (Pass/Fail/N/A) | Evidence link | Notes |
|---|---|---|---|---|
| Evidence Pack Index complete | Evidence pack contents meet minimum required set | TBD | evidence/02_Quality_CM/TIC-WP-323_Evidence_Index.md | |
| Tailoring recorded | Tailoring class + annex applicability recorded | TBD | evidence/02_Quality_CM/Tailoring_Record.md | |
| CI list + baselines recorded | CI list exists and baseline recorded | TBD | evidence/02_Quality_CM/Configuration_Item_List.md; evidence/02_Quality_CM/Baseline_Records.md | |
| Doc pack gates pass | Doc lint + traceability lint pass | TBD | CI logs | |
| Tests pass | Unit/integration/qualification tests pass as tailored | TBD | evidence/04_Implementation_Verification/ctest/ | |
| Coverage gate pass | Coverage thresholds met | TBD | evidence/04_Implementation_Verification/coverage/summary.json | |
| Static analysis pass | Cppcheck gate pass | TBD | evidence/04_Implementation_Verification/static_analysis/cppcheck.txt | |
| Security hygiene pass | Bandit scan produced and reviewed | TBD | evidence/04_Implementation_Verification/security/bandit_tools.json | |
| Submission package built | Deterministic zip + manifest produced | TBD | evidence/05_Submission_Package/ | |

## Revision history
| Date | Change | Author |
|---|---|---|
| 2026-02-07 | Initial project checklist aligned to process release readiness expectations. | GitHub Copilot |
