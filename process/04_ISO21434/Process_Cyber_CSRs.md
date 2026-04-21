# Process: Cybersecurity Requirements (CSRs)

## Purpose
Derive and manage cybersecurity requirements from TARA and customer/regulatory constraints.

## Roles
- Accountable: Cyber
- Responsible: Cyber with SE/SW/HW leads

## Entry criteria
- TARA available.

## Inputs
- Baselined TARA (threats, risk ratings, cybersecurity goals)
- Customer/regulatory constraints
- Architecture constraints (if available)

## Activities
1. Confirm TARA baseline
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Confirm TARA baseline and scope.
		 - Confirm prioritized risks and goals to be addressed.
	 - Inputs: TARA baseline
	 - Outputs: confirmed input set
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request update

2. Derive cybersecurity requirements
	 - Responsible / Accountable: Cyber with SE/SW/HW leads / Cyber
	 - Steps (how to)
		 - Define CSRs with acceptance criteria and verification method.
		 - Ensure each requirement addresses a threat/risk and is implementable.
	 - Inputs: TARA goals/risks, constraints
	 - Outputs: CSR draft
	 - Verification: requirement quality check
	 - Evidence: `Template_Cybersecurity_Requirements.md`
	 - Decision points: accept derived set vs. iterate

3. Manage conflicts and feasibility
	 - Responsible / Accountable: Cyber with architecture owners / Cyber
	 - Steps (how to)
		 - Resolve trade-offs with performance, safety, and product constraints.
		 - Record decisions and residual risks.
	 - Inputs: CSR draft, architecture constraints
	 - Outputs: updated CSRs and decision notes
	 - Verification: stakeholder review (PM/SE/SW/HW)
	 - Evidence: review records/notes
	 - Decision points: accept trade-offs and residual risk disposition

4. Establish traceability
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Link threats/risks/goals ↔ CSRs.
	 - Inputs: TARA and CSR draft
	 - Outputs: trace links
	 - Verification: coverage spot-check
	 - Evidence: trace links (tool refs or mapping)
	 - Decision points: none

5. Review and baseline
	 - Responsible / Accountable: Cyber + CM / Cyber
	 - Steps (how to)
		 - Review CSRs; disposition findings.
		 - Baseline under CM.
	 - Inputs: CSR draft
	 - Outputs: baselined CSRs
	 - Verification: QA confirms baselining
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- Cybersecurity requirements specification

## Evidence
- `Template_Cybersecurity_Requirements.md`

## When to perform
- After TARA baseline and before cybersecurity architecture/control baseline.

## Upstream / downstream dependencies (impact)
Upstream
- TARA threats, risk ratings, and cybersecurity goals.

Downstream
- Architecture & controls are designed to satisfy CSRs.
- Cyber V&V plan maps tests to CSRs.

## Exit criteria
- CSRs reviewed and baselined.
- Traceability to TARA is complete.
