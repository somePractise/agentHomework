# Unified Mapping Matrix (Company Way)

Purpose: single canonical mapping from standards to company artifacts/evidence.

How to use:
- Standard-specific packs list only deltas.
- This matrix points auditors to the canonical integrated artifacts and evidence.

| Standard | Reference | Company Process/Artifact | Template/Work Product | Evidence | Owner |
|---|---|---|---|---|---|
| ASPICE 4.0 | SYS.1 | System Requirements Process | System Requirements Spec | Review record, baseline | SE |
| ASPICE 4.0 | SWE.1 | SW Requirements Process | SW Requirements Spec | Review record, baseline | SW Lead |
| ASPICE 4.0 | SWE.1–SWE.4 | Bidirectional traceability (REQ ↔ arch/design ↔ verification) | Traceability Matrix | evidence/03_Requirements_Architecture/TRACEABILITY_MATRIX.csv (generated + linted), TIC-WP-411 summary | SW Lead / V&V |
| ASPICE 4.0 | SUP.8 | Configuration Management | Baseline record, CI list | Tag, baseline record | CM |
| ASPICE 4.0 | MAN.* (CL4) | Quantitative Management | CPS + Objectives + PPB + Control Limits + Status Reports | Data exports/plots, action tracking, baselines | PM/QA |
| ISO 26262 | Safety Mgmt | Safety Planning | Safety Plan | Approval record, safety case inputs | FuSa |
| ISO 26262 | Concept | HARA | HARA | Review record | FuSa |
| ISO 26262 | Concept/System | Safety Analyses | FTA / FMEDA / DFA reports | Review record, baseline, change actions | FuSa/Leads |
| ISO 26262 | System | Safety Validation | Safety Validation Plan/Report | Logs/data refs, baseline, dispositions | V&V/FuSa |
| ISO 26262 | Release | Safety Case | Safety Case | Confirmation review record, baseline, evidence index refs | FuSa |
| ISO 26262 | Release | Functional Safety Assessment | FSA Report | Independent assessor sign-off, findings/actions | FuSa/Assessor |
| ISO/SAE 21434 | Governance | Cybersecurity Plan | Cybersecurity Plan | Approval record | Cyber |
| ISO/SAE 21434 | Engineering | TARA | TARA | Review record | Cyber |
| ISO 9001 | Doc Info | Document Control | Doc control policy | Review evidence | QA |
| ISO 27001 | Risk | Risk Assessment | Risk assessment record | Approval record | ISMS |
| IATF 16949 | Audit | Internal Audit | Audit checklist | Audit report | QA |

Note: expand this table as standard agents publish their annex deliverables.
