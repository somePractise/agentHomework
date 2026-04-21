# Role Playbook: Software Lead (SW Lead)

## Mission
Own SWE.1–SWE.6 execution and all software work products, ensuring traceability and verification evidence are complete for release.

## Authority / decisions
- Approves SW requirements, SW architecture/design, and SW release readiness inputs.
- Assigns work and enforces review/testing discipline.

## Core artifacts you own / must ensure exist
- SW requirements spec: `09_Templates_Forms_Checklists/Template_Software_Requirements_Spec.md`
- SW architecture/design: `09_Templates_Forms_Checklists/Template_Software_Architecture.md`, `09_Templates_Forms_Checklists/Template_Software_Detailed_Design.md`
- Unit test spec/report: `09_Templates_Forms_Checklists/Template_Unit_Test_Spec.md`, `09_Templates_Forms_Checklists/Template_Unit_Test_Report.md`
- SW integration plan/report: `09_Templates_Forms_Checklists/Template_SW_Integration_Test_Plan.md`, `09_Templates_Forms_Checklists/Template_SW_Integration_Test_Report.md`
- Safety SW artifacts (if applicable): `09_Templates_Forms_Checklists/Template_SW_Safety_Requirements.md`, `09_Templates_Forms_Checklists/Template_SW_Safety_Architecture.md`

## Your lifecycle procedure (by gate)
### Gate 1 — Requirements
Do
- Derive SW requirements from system allocations; ensure testable acceptance criteria.
- Perform SW requirements review using `09_Templates_Forms_Checklists/Checklist_Software_Requirements_Review.md`.

### Gate 2 — Architecture & Design
Do
- Define SW architecture and detailed design; ensure interfaces and constraints are captured.
- Ensure safety/cyber requirements are reflected in design (if applicable).

### Gate 3 — Implementation & Unit Verification
Do
- Ensure all changes are linked to a change request/work item.
- Enforce code review using `09_Templates_Forms_Checklists/Checklist_Code_Review.md`.
- Ensure unit tests are specified/executed and evidence is recorded.

### Gate 4 — Integration & Verification
Do
- Coordinate with V&V on integration strategy and defect triage.
- Ensure integration evidence is complete and linked to requirements.

### Gate 5 — Release
Do
- Provide SW readiness inputs to PM/QA; ensure known issues are dispositioned.
- Ensure CM has the correct build inputs and baselines.

## Interfaces / handoffs
- SE: allocations, interfaces, and change impacts.
- V&V: integration planning, coverage reporting, defect triage.
- CM: baselining of SW artifacts and release tagging.
- FuSa/Cyber: SW safety/cyber requirements and evidence expectations.
