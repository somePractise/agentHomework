# RACI & Organization Model

## Purpose
Define roles and responsibility assignments (RACI) for the integrated lifecycle.

## Standard Roles (baseline)
- Project Manager (PM)
- Systems Engineer (SE)
- Software Lead / Developer (SW)
- Hardware Lead / Engineer (HW)
- Verification & Validation (V&V)
- Quality Assurance (QA)
- Configuration Management (CM)
- Safety Manager (FuSa) (as applicable)
- Cybersecurity Manager (Cyber) (as applicable)
- Product Owner / Customer Representative (Cust)

## RACI Principles
- One accountable owner per work product.
- Independent review where required (QA, safety confirmation).

## RACI Matrix (high level)
| Activity / Work Product | PM | SE | SW | HW | V&V | QA | CM | FuSa | Cyber |
|---|---|---|---|---|---|---|---|---|---|
| Tailoring Record | A | R | C | C | C | C | C | C | C |
| System Requirements Spec | C | A/R | C | C | C | C | C | C | C |
| SW Requirements Spec | C | C | A/R | C | C | C | C | C | C |
| Architectures (SYS/SW/HW) | C | A/R | R | R | C | C | C | C | C |
| Unit Verification | C | C | A/R | C | R | C | C | C | C |
| Integration Verification | C | C | R | C | A/R | C | C | C | C |
| QA Compliance Checks | C | C | C | C | C | A/R | C | C | C |
| Configuration Baseline | C | C | C | C | C | C | A/R | C | C |
| Safety Plan (if applicable) | C | C | C | C | C | C | C | A/R | C |
| Cybersecurity Plan (if applicable) | C | C | C | C | C | C | C | C | A/R |

## Interfaces
- Safety and cybersecurity roles integrate into requirements, architecture, verification gates.
