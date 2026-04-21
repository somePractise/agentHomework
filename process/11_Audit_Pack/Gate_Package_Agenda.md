# Gate Package Agenda (Repeatable Gate Meeting Script)

## Purpose
Provide a repeatable gate meeting agenda using the Evidence Pack Index as the checklist so gate decisions are auditable and consistent.

Use with
- Evidence Pack Index: `11_Audit_Pack/Evidence_Pack_Index_Template.md`
- Gate Model (entry/exit evidence): `01_Integrated_Process_Framework/Gate_Model.md`
- Gate Expectations (what “pass” means): `01_Integrated_Process_Framework/Gate_Expectations.md`

## Standard meeting artifacts (per gate)
- Gate package folder (project-specific)
- Updated Evidence Pack Index for the gate scope
- Gate decision record (minutes) including:
  - Decision (pass/conditional/fail)
  - Conditions/actions (owner + due date)
  - References to key evidence locations

## Roles typically present
- Chair: PM
- Required: SE, QA, CM, V&V
- As applicable: SW Lead, HW Lead, FuSa, Cyber, Customer/PO

---

## Gate 0 — Initiation (Agenda)
Goal
- Start work under control: tailoring, governance, evidence structure.

Pre-reads
- Tailoring record draft
- Project plan draft

Evidence Pack Index must include (minimum)
- Tailoring Record
- Project Plan
- CI List (or plan to establish)

Meeting agenda
1) Confirm scope and roles assigned (PM)
2) Review tailoring and applicability (SE + QA + FuSa/Cyber as applicable)
3) Confirm gate schedule and review cadence (PM)
4) Confirm Evidence Pack Index exists and owner is CM (CM + QA)

Decision
- Pass when tailoring approved and Evidence Pack Index created.

---

## Gate 1 — Requirements Baseline (Agenda)
Goal
- Baseline requirements with review evidence and traceability.

Pre-reads
- System requirements draft + allocated SW/HW requirements (if applicable)
- Requirements review checklist results

Evidence Pack Index must include (minimum)
- System Requirements Spec
- SW/HW Requirements Spec(s) (as applicable)
- Requirements review record(s)
- Baseline Record(s)

Meeting agenda
1) Confirm requirements completeness and acceptance criteria (SE, SW/HW)
2) Review findings and dispositions (QA)
3) Confirm baselines and traceability status (CM + SE)
4) Confirm next-step readiness for architecture (SE + V&V)

Decision
- Pass when requirements are baselined and review evidence exists.

---

## Gate 2 — Architecture Baseline (Agenda)
Goal
- Baseline architecture/design with review evidence and updated traceability.

Pre-reads
- System architecture + SW/HW architecture/design (as applicable)
- Architecture review checklist results

Evidence Pack Index must include (minimum)
- Architectures/Designs
- Architecture review record(s)
- Baseline Record(s)

Meeting agenda
1) Review architecture, interfaces, allocations (SE + SW/HW)
2) Confirm safety/cyber integration (FuSa/Cyber as applicable)
3) Review findings and dispositions (QA)
4) Confirm baselines and traceability updates (CM + SE)
5) Confirm implementation plan readiness (PM + SW/HW)

Decision
- Pass when architecture/design is baselined with review evidence.

---

## Gate 3 — Implementation & Unit Verification (Agenda)
Goal
- Demonstrate disciplined implementation with unit evidence.

Pre-reads
- Change list for gate scope
- Code review evidence summary
- Unit test evidence summary

Evidence Pack Index must include (minimum)
- Change Requests / work items references
- Code review evidence
- Unit Test Spec/Report

Meeting agenda
1) Confirm changes are traceable to requirements/design (SW Lead + SE)
2) Review code review completion and key findings (SW Lead + QA)
3) Review unit test coverage summary and results (SW Lead + V&V)
4) Confirm readiness for integration (V&V)

Decision
- Pass when unit-level evidence is complete and traceable.

---

## Gate 4 — Integration & Verification (Agenda)
Goal
- Demonstrate integration/system verification evidence and controlled residual risk.

Pre-reads
- Integration test plan/report(s)
- System verification report
- Defect list with dispositions

Evidence Pack Index must include (minimum)
- Integration Test Plan/Report
- System Verification Report
- Defect/RCA/CAPA references (as required)

Meeting agenda
1) Review verification coverage and key results (V&V)
2) Review defect status, severity, and dispositions (PM + QA + Leads)
3) Review residual risk statement and acceptances (PM; FuSa/Cyber as applicable)
4) Confirm readiness for release packaging (CM)

Decision
- Pass when verification evidence is complete and residual risks are controlled/accepted.

---

## Gate 5 — Release Readiness (Agenda)
Goal
- Make controlled release decision with complete evidence and reproducible baseline.

Pre-reads
- Release readiness checklist
- Release notes draft
- Evidence pack index (complete)

Evidence Pack Index must include (minimum)
- Release Readiness + Notes
- Baseline Record(s) / tag reference
- All required work products for the release scope

Meeting agenda
1) Run the release readiness checklist (QA)
2) Confirm baselines/tags and reproducibility (CM)
3) Confirm release notes content and delivery scope (RM/SW Lead + PM)
4) Confirm required approvals (PM + QA + FuSa/Cyber as applicable)
5) Confirm evidence pack index completeness (CM + QA)

Decision
- Pass when checklist approved, baseline created, and evidence index is complete.

Safety add-on (if applicable)
- Safety Case baselined; validation and FSA evidence available per tailoring.

Cyber add-on (if applicable)
- Cybersecurity case evidence complete per plan.

CL4 add-on (if applicable)
- Quantitative status report presented and actions are tracked.

---

## Gate 6 — Operations (Agenda)
Goal
- Ensure controlled post-release changes and continual improvement.

Pre-reads
- Incident/vulnerability records
- Update/patch release records
- CAPA status (if any)

Evidence Pack Index should include (as applicable)
- Incident records
- Patch/update release record
- CAPA evidence

Meeting agenda
1) Review incidents/vulnerabilities and response actions (Cyber/PM)
2) Review patch/update baselines and release records (CM + RM)
3) Review CAPA and effectiveness checks for systemic issues (QA)

Decision
- Confirm operations controls are functioning and evidence is retained.
