# Role Playbook: Configuration Manager (CM)

## Mission
Ensure configuration identification, baseline integrity, reproducibility, and release tagging; keep the Evidence Pack Index authoritative.

## Core artifacts
- CI list: `09_Templates_Forms_Checklists/Template_Configuration_Item_List.md`
- Baseline record: `09_Templates_Forms_Checklists/Template_Baseline_Record.md`
- Evidence pack index: `11_Audit_Pack/Evidence_Pack_Index_Template.md`

## By lifecycle
- Gate 0: create the initial Evidence Pack Index (skeleton) and CI list.
- Gates 1–4: baseline requirements/architecture/test artifacts as they are approved.
- Gate 5: baseline/tag the release and ensure all referenced artifacts are immutable.

## Non-negotiables
- No baseline without stable identifiers and a reproducible reference.
- Evidence pack index must always reflect the current baselines used for verification and release.

## Interfaces
- PM/RM: release planning and readiness.
- QA: auditability and completeness checks.
- V&V: test environment/config baselines.
