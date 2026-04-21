# ASPICE Process Matrix

This matrix maps ASPICE processes to project artifacts in this repository.

| Process | Purpose | Primary Artifacts |
| --- | --- | --- |
| SYS.2 | System requirements analysis | docs/aspice/SYS_REQUIREMENTS.md, docs/01_feasibility_assessment.md |
| SYS.3 | System architectural design | docs/aspice/SYS_ARCHITECTURE.md, docs/02_slim_profile_definition.md |
| SWE.1 | Software requirements analysis | evidence/03_Requirements_Architecture/TIC-WP-410_SWRS.md, evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv, evidence/03_Requirements_Architecture/TIC-WP-411_SW_Trace_Report.md (summary), docs/aspice/SWE_REQUIREMENTS.md |
| SWE.2 | Software architectural design | evidence/03_Requirements_Architecture/TIC-WP-420_SWAD.md, docs/aspice/SWE_ARCHITECTURE.md |
| SWE.3 | Software detailed design | evidence/03_Requirements_Architecture/TIC-WP-430_SDD.md, docs/aspice/SWE_DESIGN.md, docs/aspice/modules/*.md |
| SWE.4 | Software unit implementation and verification (TIC) | docs/aspice/SWE_IMPLEMENTATION.md, evidence/04_Implementation_Verification/TIC-WP-440_UTS.md, evidence/04_Implementation_Verification/TIC-WP-445_UTR.md, tests/unit/*, src/*, mcal/* |
| SWE.5 | Software integration and integration test | evidence/04_Implementation_Verification/TIC-WP-450_ITP.md, evidence/04_Implementation_Verification/TIC-WP-452_SITR.md, docs/aspice/SWE_INTEGRATION_TEST.md, tests/integration/* |
| SWE.6 | Software qualification test | evidence/04_Implementation_Verification/TIC-WP-460_SQTP.md, evidence/04_Implementation_Verification/TIC-WP-462_SQTR.md |
| SUP.1 | Quality assurance | docs/aspice/SUP_QA_PLAN.md, docs/aspice/REVIEW_RECORDS.md |
| SUP.8 | Configuration management | docs/aspice/SUP_CM_PLAN.md, docs/aspice/CHANGE_LOG.md |
| SUP.9 | Problem resolution management | docs/aspice/SUP_PR_PLAN.md |
| MAN.3 | Project management | docs/aspice/MAN_PROJECT_PLAN.md |
| MAN.5 | Risk management | docs/aspice/MAN_RISK_MANAGEMENT.md |
| MAN.6 | Measurement | docs/aspice/MAN_PROJECT_PLAN.md |
| SUP.10 | Change request management | docs/aspice/CHANGE_LOG.md |
| SUP.2 | Verification | evidence/04_Implementation_Verification/TIC-WP-440_UTS.md, evidence/04_Implementation_Verification/TIC-WP-450_ITP.md |
| SUP.3 | Validation | evidence/04_Implementation_Verification/TIC-WP-460_SQTP.md |

Notes:
- Evidence index is maintained in evidence/02_Quality_CM/TIC-WP-323_Evidence_Index.md.
