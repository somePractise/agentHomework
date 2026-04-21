# How to Execute the Integrated Lifecycle (Step-by-step)

## Purpose
Provide an executable procedure: what to do, in what order, with explicit inputs/outputs, timing, and required evidence.

## Preconditions
- Repository process library is available.
- Tailoring is required for every project/change.

---

## Step 0 — Initiation (Gate 0)
When
- Start of project/change; before creating baselines.

Do
1) PM creates a project/change identifier and drafts project plan.
2) PM/SE completes `09_Templates_Forms_Checklists/Template_Tailoring_Record.md`.
3) CM creates an Evidence Pack Index using `11_Audit_Pack/Evidence_Pack_Index_Template.md`.
4) QA confirms the tailoring record is complete and gate schedule is defined.

Outputs
- Tailoring Record (approved)
- Evidence Pack Index (skeleton)
- Project Plan (draft)

---

## Step 1 — Requirements (Gate 1)
When
- After initiation; before architecture baselining.

Do
1) SE authors System Requirements Spec using `Template_System_Requirements_Spec.md`.
2) SW/HW leads derive SW/HW requirements if applicable.
3) Conduct Requirements Review using `Checklist_Requirements_Review.md` and SW review checklist.
4) CM records baseline using `Template_Baseline_Record.md`.

Outputs
- Baselined requirements specs + review records + baseline record.

Downstream impact
- Architecture baseline must align to these requirements and acceptance criteria.

---

## Step 2 — Architecture & Design (Gate 2)
Do
1) SE authors system architecture using `Template_System_Architecture.md`.
2) SW lead authors SW architecture/design using SW templates.
3) HW lead authors HW design (tailored) when relevant.
4) Review using `Checklist_Architecture_Review.md`.
5) Baseline architecture/design under CM.

Outputs
- Baselined architectures/designs and review records.

Downstream impact
- Implementation must reference these design baselines.

---

## Step 3 — Implementation & Unit Verification (Gate 3)
Do
1) Developers implement changes linked to work items/change requests.
2) Conduct code review with `Checklist_Code_Review.md`.
3) Define and execute unit tests using unit test templates.
4) Record unit test report and link to code/change.

Outputs
- Code review evidence
- Unit test spec/report

---

## Step 4 — Integration & Verification (Gate 4)
Do
1) Create SW integration test plan and execute; record report.
2) Create system integration plan (as needed) and execute; record system verification report.
3) Triage defects and document disposition.

Outputs
- Integration plans/reports and system verification report.

---

## Step 5 — Qualification & Release (Gate 5)
Do
1) Complete release readiness using `Checklist_Release_Readiness.md`.
2) CM baselines the release (tag + baseline record).
3) Publish release notes using `Template_Release_Notes.md`.
4) Update evidence pack index so every required artifact is referenced.

Outputs
- Release baseline record + release notes + completed evidence pack index.

---

## Step 6 — Operations & Maintenance (Gate 6, if applicable)
Do
1) Record incidents/defects using incident/defect templates.
2) Use change request + impact assessment for fixes.
3) For patches, complete update release record.
4) For systemic issues, raise CAPA and verify effectiveness.

Outputs
- Incident/defect records, patch records, CAPA closure evidence.
