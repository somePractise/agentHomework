# Process: CSMS Governance

## Purpose
Establish cybersecurity governance, planning, responsibilities, and evidence required for cybersecurity engineering and operations.

## Roles
- Accountable: Cybersecurity Manager (Cyber)
- Responsible: Cyber
- Consulted: PM, QA, SE/SW/HW leads, ISMS (ISO 27001)

## Entry criteria
- Tailoring indicates cybersecurity relevance.

## Inputs
- Tailoring record
- Project plan and gate model
- Applicable ISMS/QMS governance interfaces

## Activities
1. Confirm applicability and scope
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Confirm item/system boundary, interfaces, and applicability.
		 - Confirm interfaces to ISMS/QMS processes (e.g., supplier security, incident handling).
	 - Inputs: tailoring record, project scope
	 - Outputs: scope definition and interfaces in the cybersecurity plan
	 - Verification: review with PM/SE and ISMS owner
	 - Evidence: plan scope section + review notes
	 - Decision points: confirm boundaries and ownership

2. Define roles, responsibilities, and competence
	 - Responsible / Accountable: Cyber with PM/QA / Cyber
	 - Steps (how to)
		 - Define author/reviewer/approver responsibilities for TARA, CSRs, architecture/controls, V&V, supplier interface, incidents/updates.
		 - Define competence needs and links to training.
	 - Inputs: org roles, training enablement
	 - Outputs: roles/competence section
	 - Verification: QA checks roles are unambiguous and auditable
	 - Evidence: plan roles section
	 - Decision points: confirm independence/segregation where needed

3. Create the cybersecurity plan
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Use `Template_Cybersecurity_Plan.md` to define work products, milestones, reviews, and evidence expectations.
	 - Inputs: project plan, gate model
	 - Outputs: cybersecurity plan draft
	 - Verification: completeness check vs. lifecycle needs
	 - Evidence: plan draft
	 - Decision points: accept plan content vs. iterate

4. Define governance for vulnerabilities/incidents and updates
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Define intake, triage, decision rights, escalation, and communication expectations.
		 - Define update/patch governance interfaces.
	 - Inputs: operational constraints, ISMS processes
	 - Outputs: governance rules and escalation paths
	 - Verification: tabletop sanity-check of flow
	 - Evidence: plan governance section
	 - Decision points: confirm decision rights and notification triggers

5. Baseline the plan under CM
	 - Responsible / Accountable: CM with Cyber / Cyber
	 - Steps (how to)
		 - Review, disposition findings, baseline under CM.
		 - Reference in the evidence pack index.
	 - Inputs: plan draft
	 - Outputs: baselined cybersecurity plan
	 - Verification: QA confirms baseline and index reference
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- Cybersecurity Plan (baseline)
- Defined roles/competence expectations (interfaces to training)

## Evidence
- `Template_Cybersecurity_Plan.md`

## When to perform
- As soon as tailoring indicates cybersecurity relevance (before TARA).
- Revisit when scope, architecture, suppliers, or risk posture changes.

## Upstream / downstream dependencies (impact)
Upstream
- Tailoring record and project plan.

Downstream
- TARA and CSR derivation rely on defined scope and evidence expectations.
- Incident/vulnerability management and secure update processes rely on defined governance.

## Exit criteria
- Cybersecurity plan baselined with roles, milestones, and evidence requirements.
