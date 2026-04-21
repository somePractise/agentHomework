# TIC-WP-323 Evidence Pack Index

## Identification
- Project/Product: AUTOSAR Classic demo (AUTOSAR VS Code workspace)
- Release/Baseline ID: TBD
- Tailoring class: TBD
- Date: 2026-02-07

## Contents (evidence pointers)
| Work product | Location/reference | Owner | Status |
|---|---|---|---|
| Evidence Pack Index | evidence/02_Quality_CM/TIC-WP-323_Evidence_Index.md | QA/PM | DRAFT |
| Tailoring Record | evidence/02_Quality_CM/Tailoring_Record.md | PM | DRAFT |
| Project Plan | docs/aspice/MAN_PROJECT_PLAN.md | PM | DRAFT |
| CI List | evidence/02_Quality_CM/Configuration_Item_List.md | CM | DRAFT |
| Baseline Record(s) | evidence/02_Quality_CM/Baseline_Records.md | CM | DRAFT |
| System Requirements Spec | docs/aspice/SYS_REQUIREMENTS.md | SWE | DRAFT |
| SW Requirements Spec | evidence/03_Requirements_Architecture/TIC-WP-410_SWRS.md; docs/aspice/SWE_REQUIREMENTS.md | SWE | DRAFT |
| Architectures/Designs | evidence/03_Requirements_Architecture/TIC-WP-420_SWAD.md; evidence/03_Requirements_Architecture/TIC-WP-430_SDD.md; docs/aspice/SWE_ARCHITECTURE.md; docs/aspice/SWE_DESIGN.md | SWE | DRAFT |
| Unit Test Spec/Report | evidence/04_Implementation_Verification/TIC-WP-440_UTS.md; evidence/04_Implementation_Verification/TIC-WP-445_UTR.md | SWE/QA | DRAFT |
| Integration Test Plan/Report | evidence/04_Implementation_Verification/TIC-WP-450_ITP.md; evidence/04_Implementation_Verification/TIC-WP-452_SITR.md | SWE/QA | DRAFT |
| System Verification Report | evidence/04_Implementation_Verification/TIC-WP-462_SQTR.md | SWE/QA | DRAFT |
| Change Requests | evidence/02_Quality_CM/Change_Requests.md | PM/CM | DRAFT |
| Change Impact Assessments | evidence/02_Quality_CM/Change_Impact_Assessments.md | SWE/QA | DRAFT |
| Defect/RCA/CAPA | evidence/02_Quality_CM/Defect_RCA_CAPA_Log.md | QA | DRAFT |
| Release Readiness + Notes | evidence/02_Quality_CM/Checklist_Release_Readiness.md; evidence/02_Quality_CM/Release_Notes.md; docs/RELEASE.md | QA/PM | DRAFT |

## Safety annex (if applicable)
- Safety plan: evidence/03_Requirements_Architecture/SAFETY_ANNEX_PLACEHOLDERS.md
- Functional Safety Assessment (FSA) report (as applicable): process/09_Templates_Forms_Checklists/Template_Functional_Safety_Assessment_Report.md

## Cyber annex (if applicable)
- Cybersecurity plan: evidence/03_Requirements_Architecture/CYBER_ANNEX_PLACEHOLDERS.md

## Revision history
| Date | Change | Author |
|---|---|---|
| 2026-02-07 | Reformatted to match the Evidence Pack Index Template (Identification + Contents table). | GitHub Copilot |

## Appendix: ASPICE-oriented evidence map

### SWE.1 Software Requirements
- evidence/03_Requirements_Architecture/TIC-WP-410_SWRS.md
- evidence/03_Requirements_Architecture/TIC-WP-411_SW_Trace_Report.md
- docs/aspice/SYS_REQUIREMENTS.md
- docs/aspice/SWE_REQUIREMENTS.md

### SWE.2 Software Architecture
- evidence/03_Requirements_Architecture/TIC-WP-420_SWAD.md
- docs/aspice/SYS_ARCHITECTURE.md
- docs/aspice/SWE_ARCHITECTURE.md

### SWE.3 Software Detailed Design
- evidence/03_Requirements_Architecture/TIC-WP-430_SDD.md
- docs/aspice/SWE_DESIGN.md
- docs/aspice/modules/*.md

### SWE.4 Implementation and Unit Verification (TIC)
- docs/aspice/SWE_IMPLEMENTATION.md
- evidence/04_Implementation_Verification/TIC-WP-440_UTS.md
- evidence/04_Implementation_Verification/TIC-WP-445_UTR.md
- tests/unit/*
- src/*
- mcal/*
- generated/*

### SWE.5 Software Integration and Integration Test
- evidence/04_Implementation_Verification/TIC-WP-450_ITP.md
- evidence/04_Implementation_Verification/TIC-WP-452_SITR.md
- docs/aspice/SWE_INTEGRATION_TEST.md
- tests/integration/*

### SWE.6 Software Qualification Test
- evidence/04_Implementation_Verification/TIC-WP-460_SQTP.md
- evidence/04_Implementation_Verification/TIC-WP-462_SQTR.md

## Notes
- Review evidence is captured as PR approvals and/or documented review records (see docs/aspice/REVIEW_RECORDS.md).
- AUTOSAR SWS are treated as system-level requirements; trace summary is captured in evidence/03_Requirements_Architecture/TIC-WP-411_SW_Trace_Report.md.
