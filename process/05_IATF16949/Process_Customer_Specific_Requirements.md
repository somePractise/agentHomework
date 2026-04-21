# Process: Customer-Specific Requirements (CSR)

## Purpose
Capture and manage customer-specific requirements and ensure they are reflected in project tailoring and work products.

## Outputs
- CSR register

## Evidence
- `Template_CSR_Register.md`

## Roles
- Accountable: Customer interface owner
- Responsible: PM
- Consulted: QA, engineering leads

## Entry criteria
- Project is initiated or customer requirements change.

## Inputs
- Customer contracts/specs/CSR documents
- Project plan and tailoring record

## When to perform
- At project initiation and whenever customer requirements change.

## Activities
1. Capture CSRs
	 - Responsible / Accountable: PM / Customer interface owner
	 - Steps (how to)
		 - Record CSRs using `Template_CSR_Register.md` and reference source documents.
		 - Ensure each CSR has an identifier, owner, and effective date/version.
	 - Inputs: customer CSR sources
	 - Outputs: CSR register entries
	 - Verification: customer interface owner reviews interpretation
	 - Evidence: `Template_CSR_Register.md`
	 - Decision points: accept CSR set vs. request clarification

2. Assess impact and tailor
	 - Responsible / Accountable: PM + QA / PM
	 - Steps (how to)
		 - Assess impacted work products, gates, and roles.
		 - Update tailoring record and project plan references.
	 - Inputs: CSR register
	 - Outputs: updated tailoring and impact notes
	 - Verification: QA checks completeness of impacted areas
	 - Evidence: tailoring record updates
	 - Decision points: approve tailoring updates

3. Flow down to teams
	 - Responsible / Accountable: PM / PM
	 - Steps (how to)
		 - Communicate CSR constraints to SE/SW/HW and suppliers as applicable.
		 - Ensure implementation constraints are captured in requirements/architecture where needed.
	 - Inputs: CSR impact notes
	 - Outputs: communication and downstream updates
	 - Verification: teams acknowledge and incorporate constraints
	 - Evidence: communication references + linked updates
	 - Decision points: none

4. Verify compliance evidence
	 - Responsible / Accountable: QA / QMS Owner
	 - Steps (how to)
		 - Confirm evidence pack includes CSR-related artifacts and approvals.
		 - Flag gaps and trigger actions/CAPA as needed.
	 - Inputs: evidence pack index and artifacts
	 - Outputs: compliance evidence verification notes
	 - Verification: sampling retrieval check
	 - Evidence: QA review record/notes
	 - Decision points: accept / rework / CAPA trigger

## Exit criteria
- CSR register current with impact assessment.
- Tailoring and evidence reflect CSRs.
