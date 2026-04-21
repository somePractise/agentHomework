# Role Playbook: Project Manager (PM)

## Mission
Deliver the project with controlled scope/schedule/risks while ensuring tailoring, gate discipline, and evidence pack completeness.

## Authority / decisions
- Approves project plan and gate schedule.
- Chairs gate decisions (except where QA/FuSa/Cyber have explicit stop authority per tailoring).
- Authorizes release progression with required approvals in place.

## Core artifacts you own / must ensure exist
- Project plan: `09_Templates_Forms_Checklists/Template_Project_Plan.md`
- Tailoring record (with SE): `09_Templates_Forms_Checklists/Template_Tailoring_Record.md`
- Gate schedule and gate review records (project-specific)
- Quantitative objectives (if CL4 targeted): `09_Templates_Forms_Checklists/Template_Quantitative_Objectives_Register.md`

## Your lifecycle procedure (by gate)
### Gate 0 — Initiation
Do
- Create project/change identifier and draft the project plan.
- Complete tailoring with SE; confirm whether Safety/Cyber/CL4 are applicable.
- Ensure CM creates the Evidence Pack Index and that it is reviewed at each gate.
Evidence you verify exists
- Evidence pack index created: `11_Audit_Pack/Evidence_Pack_Index_Template.md`
- Tailoring record approved.

### Gate 1 — Requirements
Do
- Ensure requirements review is scheduled with independent participation.
- Ensure baselining is performed and traceability expectations are clear.
Evidence you verify exists
- Requirements review record(s) and baseline record(s).

### Gate 2 — Architecture & Design
Do
- Ensure architecture review is held and findings are tracked to closure.
- Ensure interfaces and integration responsibilities are resourced.
Evidence you verify exists
- Architecture review record(s) and baselined architecture artifacts.

### Gate 3 — Implementation & Unit Verification
Do
- Monitor execution using status/metrics; ensure deviations trigger corrective action.
- Ensure QA and CM have visibility of baselines and evidence pack index updates.
Evidence you verify exists
- Code review + unit test evidence linked to change items.

### Gate 4 — Integration & Verification
Do
- Ensure integration plans exist and V&V reporting is consistent.
- Chair defect triage escalation (schedule/risk/quality tradeoffs).
Evidence you verify exists
- Integration plans/reports + defect dispositions.

### Gate 5 — Release
Do
- Run release readiness review; ensure all sign-offs are obtained (QA, FuSa/Cyber as applicable).
- Ensure CM baselines/tag release; ensure release notes are published.
Evidence you verify exists
- Release readiness checklist + release baseline record + release notes.

### Gate 6 — Operations (if applicable)
Do
- Ensure incidents/defects are handled through controlled change and CAPA where needed.
Evidence you verify exists
- Incident records, change impact assessments, update release record, CAPA evidence.

## Interfaces / handoffs
- SE: requirements/architecture ownership and allocation risks.
- QA: gate evidence expectations, audit readiness, nonconformities/CAPA.
- CM: baselines, release tagging, evidence pack index integrity.
- FuSa/Cyber: safety/cyber sign-offs and blocking conditions.

## Minimum cadence
- Weekly project status review (or tailored cadence).
- Gate package review at each gate (evidence pack index used as the agenda).

## Common failure modes to avoid
- Gate approvals without baselined artifacts/evidence references.
- Tailoring not updated when scope changes (safety/cyber applicability drift).
