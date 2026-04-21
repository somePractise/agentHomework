# Process: ISMS Secure SDLC & Change Management (Evidence)

## Purpose
Define secure SDLC evidence expectations for changes in engineering environments.

## Outputs
- Change request and impact assessment records
- Code review evidence
- CI baseline records

## Evidence
- `Template_Change_Request.md`
- `Checklist_Change_Impact_Assessment.md`
- `Checklist_Code_Review.md`
- `Template_Baseline_Record.md`

## Roles
- Accountable: ISMS Owner
- Responsible: Requesters, engineering approvers, CM (as applicable)

## Entry criteria
- A change is proposed to engineering environments, code, configurations, or documented artifacts.

## Inputs
- Change request context and impacted baseline identifiers
- Applicable ISMS risks/controls and access control expectations

## When to perform
- For any change to engineering environments, code, configurations, or documented artifacts.

## Activities
1. Record change and impact assessment
	 - Responsible / Accountable: Requester / Engineering approver (tailored)
	 - Steps (how to)
		 - Record change using `Template_Change_Request.md`.
		 - Complete `Checklist_Change_Impact_Assessment.md` including security impact and affected baselines.
	 - Inputs: change context
	 - Outputs: change request + impact assessment
	 - Verification: assessment completeness check
	 - Evidence: completed template + checklist
	 - Decision points: approve to proceed / reject

2. Perform peer review and approvals
	 - Responsible / Accountable: Engineering / Engineering lead
	 - Steps (how to)
		 - Perform peer review and approvals using `Checklist_Code_Review.md` (or equivalent evidence).
	 - Inputs: proposed change
	 - Outputs: review/approval evidence
	 - Verification: approvals present for required reviewers
	 - Evidence: completed checklist / PR approvals
	 - Decision points: approve / request changes

3. Maintain baselines for significant changes
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Baseline significant changes using `Template_Baseline_Record.md` and tag/reference.
	 - Inputs: approved change
	 - Outputs: baseline record/tag
	 - Verification: baseline traceable to change request
	 - Evidence: baseline record
	 - Decision points: baseline created / deferred

4. Retain evidence
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Ensure evidence is retrievable for audits.
	 - Inputs: evidence references
	 - Outputs: retained evidence set
	 - Verification: sampling retrieval check
	 - Evidence: evidence index/location references
	 - Decision points: none

## Upstream / downstream dependencies (impact)
Upstream
- ISMS risk treatment and access control requirements.

Downstream
- Audit readiness depends on traceable approvals and baselines.

## Exit criteria
- Changes have traceable approvals and evidence references.
