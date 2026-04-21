# Role Playbook: Systems Engineer (SE)

## Mission
Own system-level requirements, allocation, and architecture coherence with end-to-end traceability to verification.

## Authority / decisions
- Approves system requirements and system architecture baselines (content ownership).
- Accepts requirement allocations to SW/HW and integration constraints.

## Core artifacts you own / must ensure exist
- System requirements spec: `09_Templates_Forms_Checklists/Template_System_Requirements_Spec.md`
- System architecture: `09_Templates_Forms_Checklists/Template_System_Architecture.md`
- System integration plan (as applicable): `09_Templates_Forms_Checklists/Template_System_Integration_Plan.md`
- System verification report: `09_Templates_Forms_Checklists/Template_System_Verification_Report.md`
- Safety integration (if applicable): SSR and system safety constraints: `09_Templates_Forms_Checklists/Template_System_Safety_Requirements.md`

## Your lifecycle procedure (by gate)
### Gate 0 — Initiation
Do
- Support tailoring with PM; identify system scope, external interfaces, and constraints.
- Define initial requirements strategy and review participants.

### Gate 1 — Requirements
Do
- Capture stakeholder needs and derive system requirements with clear acceptance criteria.
- Allocate system requirements to SW/HW and define interfaces.
- Run requirements reviews using `09_Templates_Forms_Checklists/Checklist_Requirements_Review.md`.
- Ensure CM baselines requirements and references are updated in the evidence pack index.

### Gate 2 — Architecture & Design
Do
- Define system architecture, interfaces, and allocations.
- Ensure architecture supports safety/cyber requirements when applicable.
- Run architecture review using `09_Templates_Forms_Checklists/Checklist_Architecture_Review.md`.

### Gate 3 — Implementation & Unit Verification
Do
- Ensure change impacts to system requirements/interfaces are assessed.
- Ensure SW/HW teams implement according to allocation and interface definitions.

### Gate 4 — Integration & Verification
Do
- Ensure integration strategy covers end-to-end scenarios and interface verification.
- Support V&V in traceability from system requirements to tests.

### Gate 5 — Release
Do
- Confirm system-level verification status and unresolved issues disposition.
- Confirm evidence pack index points to baselines, reviews, and reports.

## Interfaces / handoffs
- SW/HW Leads: allocations, interface contracts, acceptance criteria.
- V&V: test coverage and evidence reporting.
- FuSa/Cyber: safety/cyber constraints and acceptance criteria.

## Common failure modes to avoid
- Requirements without measurable acceptance criteria.
- Allocation without interface definition.
- Architecture baselined without review evidence.
