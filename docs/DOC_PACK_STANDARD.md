# Documentation Pack Standard (Certification)

This repository uses a per-module doc-pack for certification readiness:

Required per-module artifacts (if module is In Scope=YES in `docs/PRODUCT_SCOPE.md`):
- SRS: `docs/SRS/<Module>.md`
- SWAD: `docs/SWAD/<Module>.md`
- SWDD: `docs/SWDD/<Module>.md`
- SWUT: `docs/SWUT/<Module>.md`

SRS minimum sections
1) Purpose
2) Scope and assumptions
3) Interfaces / dependencies
4) Requirements (table with IDs)
5) Acceptance criteria
6) Traceability

Requirement ID format
- `REQ-<MOD>-NNN` (e.g., `REQ-CANIF-012`)

Traceability minimum
- Each requirement must map to:
  - AUTOSAR SWS reference (if applicable)
  - SWDD design element reference (section anchor)
  - SWUT test case ID(s)
  - Code and test pointers
