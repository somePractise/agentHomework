# ASPICE 4.0 Annex (Deltas)

## Purpose
State the ASPICE-specific requirements and interpretations that are not already covered by the integrated baseline.

## Canonical baseline references
- Lifecycle: `01_Integrated_Process_Framework/Lifecycle_Model.md`
- Tailoring: `01_Integrated_Process_Framework/Tailoring_Model.md`
- Gates: `01_Integrated_Process_Framework/Gate_Model.md`
- Evidence: `01_Integrated_Process_Framework/Evidence_Model.md`
- RACI: `01_Integrated_Process_Framework/RACI_Org_Model.md`
- Tooling: `01_Integrated_Process_Framework/Tooling_Model.md`

## ASPICE additions / clarifications
- Process naming uses ASPICE identifiers (SYS.1, SWE.1–SWE.6, SUP.1, SUP.8, SUP.9, MAN.*) to support assessments.
- Work products must show bidirectional traceability:
  - SYS requirements ↔ stakeholder needs
  - SW/HW requirements ↔ SYS allocation
  - Requirements ↔ architecture ↔ verification
- Support processes (QA, CM, problem resolution, measurement) must be evidenced per project/release.

### Repo traceability implementation (this workspace)
- Canonical detailed trace artifact: `evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv`.
- Generation: `tools/generate_traceability_matrix.py` (built from module doc pack under `docs/`).
- Gate/lint enforcement: `tools/traceability_lint.py` (checks that each SRS requirement is referenced in SWAD/SWDD/SWUT and that SWUT test cases explicitly cite the requirement ID).
- Human-readable summary (optional): `evidence/03_Requirements_Architecture/TIC-WP-411_SW_Trace_Report.md`.

Note: System-level “stakeholder needs” are handled via project tailoring and may be out of scope for the repo demo profile; however, bidirectional trace for SWE artifacts (requirements ↔ architecture/design ↔ verification) is enforced via the CSV + lint.

## Capability Level 4 (CL4) enablement (when targeted)
- Quantitative management uses:
  - Quantitative objectives
  - Process performance baselines (PPBs)
  - Control limits and out-of-control signal rules
  - Quantitative status reporting and actions
- Canonical reference: `01_Integrated_Process_Framework/Quantitative_Management_Model.md`
- Process and templates:
  - `02_ASPICE_4.0/Process_MAN_Quantitative_Management.md`
  - Templates in `09_Templates_Forms_Checklists/` (PPB, control limits, objectives, status report)

## Evidence expectations
- Review evidence must be retained for requirements, architecture, design, and release readiness.
- Configuration baselines and change impact assessments must be recorded.
