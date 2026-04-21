# RACI by Activity (Detailed)

## Purpose
Provide a detailed RACI for *activities* (not just work products) so "who does what and when" is explicit.

Legend: R = Responsible, A = Accountable, C = Consulted, I = Informed

## Phase 0 — Initiation
| Activity | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| Create tailoring record | A | R | C | C | C | C | C | C | C |
| Create evidence pack index | A | C | C | C | C | C | R | C | C |
| Define gate schedule | A/R | C | C | C | C | C | C | C | C |

## Phase 1 — Requirements
| Activity | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| Capture stakeholder needs | A/R | R | C | C | C | I | I | C | C |
| Author system requirements | C | A/R | C | C | C | C | I | C | C |
| Allocate SW/HW requirements | I | A/R | R | R | C | C | I | C | C |
| Requirements review | I | A | R | R | C | R | I | C | C |
| Baseline requirements | I | C | C | C | I | C | A/R | C | C |

## Phase 2 — Architecture & Design
| Activity | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| System architecture | I | A/R | C | C | C | C | I | C | C |
| SW architecture/design | I | C | A/R | C | C | C | I | C | C |
| HW architecture/design | I | C | C | A/R | C | C | I | C | C |
| Architecture review | I | A | R | R | R | R | I | C | C |
| Baseline architecture | I | C | C | C | I | C | A/R | C | C |

## Phase 3 — Implementation & Unit Verification
| Activity | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| Implement SW changes | I | I | A/R | I | I | C | I | C | C |
| Code review | I | I | A | R | I | C | I | C | C |
| Unit test spec | I | I | A/R | I | C | C | I | C | C |
| Unit test execution/report | I | I | A/R | I | C | C | I | C | C |

## Phase 4 — Integration & Verification
| Activity | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| SW integration plan & tests | I | C | R | I | A/R | C | I | C | C |
| System integration plan & tests | I | R | C | C | A/R | C | I | C | C |
| Defect triage and disposition | A | C | R | R | R | R | I | C | C |

## Phase 5 — Release
| Activity | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| Release readiness review | A/R | C | C | C | C | R | C | C | C |
| Baseline/tag release | I | I | I | I | I | I | A/R | I | I |
| Publish release notes | A | I | R | I | C | C | C | C | C |

## Phase 6 — Operations (if applicable)
| Activity | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| Incident/vulnerability response | A | C | R | R | C | C | I | C | A/R |
| Patch/update release record | A | C | R | R | C | C | C | C | A/R |
| CAPA for systemic issues | A | C | C | C | C | R | I | C | C |
