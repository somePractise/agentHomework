# Process: ISMS Supplier Security

## Purpose
Define supplier security expectations and retain evidence for supplier-related risks.

## Outputs
- Supplier security assessment record

## Evidence
- `Template_Supplier_Security_Assessment.md`

## Roles
- Accountable: ISMS Owner
- Responsible: Supplier owner / Procurement (tailored)
- Consulted: Cyber, QA, PM

## Entry criteria
- A supplier impacting confidentiality/integrity/availability is being onboarded, changed, or is involved in an incident.

## Inputs
- Supplier scope and assets
- Risk assessment context and required control expectations

## When to perform
- Before onboarding a supplier that impacts confidentiality/integrity/availability.
- When supplier scope changes or incidents occur.

## Activities
1. Identify supplier scope and assets
	 - Responsible / Accountable: Supplier owner / ISMS Owner
	 - Steps (how to)
		 - Identify supplier-delivered components/services and impacted assets.
		 - Confirm interfaces and data flows.
	 - Inputs: supplier scope, architecture context
	 - Outputs: supplier scope definition
	 - Verification: review with PM/Cyber as applicable
	 - Evidence: scope notes/records
	 - Decision points: confirm supplier security relevance

2. Assess supplier risks and controls
	 - Responsible / Accountable: ISMS team / ISMS Owner
	 - Steps (how to)
		 - Perform assessment using `Template_Supplier_Security_Assessment.md`.
		 - Record gaps, actions, and residual risk decisions.
	 - Inputs: supplier information, prior incidents
	 - Outputs: supplier assessment record
	 - Verification: completeness check
	 - Evidence: `Template_Supplier_Security_Assessment.md`
	 - Decision points: approve / require actions / reject

3. Define requirements and evidence expectations
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Define required controls, evidence, and notification expectations (incl. incident/vulnerability).
	 - Inputs: assessment results
	 - Outputs: supplier requirements/evidence expectations
	 - Verification: QA check for auditability
	 - Evidence: requirement record/contractual notes
	 - Decision points: accept expectations / negotiate

4. Track actions and re-assess
	 - Responsible / Accountable: Supplier owner / ISMS Owner
	 - Steps (how to)
		 - Track remediation actions to closure or acceptance with rationale.
		 - Re-assess on scope changes/incidents.
	 - Inputs: action status
	 - Outputs: closed actions and updated assessment
	 - Verification: closure evidence exists
	 - Evidence: updated assessment record
	 - Decision points: accept closure / escalate

## Exit criteria
- Supplier assessment completed with actions/acceptances recorded.
