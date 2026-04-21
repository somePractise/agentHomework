# Role Playbook: Software Developer (SW Dev)

## Mission
Implement changes with traceability, code review discipline, and unit-level verification evidence.

## What you must always do
- Link work to a change request/work item.
- Follow baselined requirements/design.
- Ensure code review evidence exists.
- Ensure unit tests exist and results are recorded.

## Your procedure (daily workflow)
1) Pull the correct baseline/branch context from CM.
2) Implement the change.
3) Run unit tests; record results in `09_Templates_Forms_Checklists/Template_Unit_Test_Report.md`.
4) Request code review using `09_Templates_Forms_Checklists/Checklist_Code_Review.md`.
5) Fix findings and update evidence references.

## Evidence you produce
- Code review checklist evidence.
- Unit test spec/report.
- Defect reports when issues are discovered: `09_Templates_Forms_Checklists/Template_Defect_Report.md`.

## Interfaces / handoffs
- SW Lead: priorities, design guidance, acceptance of completion.
- V&V/Test: reproducible build artifacts and testability notes.

## Common failure modes to avoid
- “Works on my machine” without reproducible evidence.
- Unreviewed changes.
- Unit tests missing or not linked to changes.
