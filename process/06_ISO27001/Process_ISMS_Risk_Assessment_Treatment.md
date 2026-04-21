# Process: ISMS Risk Assessment & Treatment

## Purpose
Assess and treat information security risks and retain audit evidence.

## Roles
- Accountable: ISMS Owner
- Responsible: ISMS team / asset owners

## Entry criteria
- Risk assessment cadence is due or a trigger occurs (major change, new supplier/tooling, incident, new product scope).

## Inputs
- Asset register and classification
- Incidents/findings and supplier assessments
- Risk rating method and acceptance criteria (ISMS defined)

## Outputs
- Risk assessment and treatment record

## Evidence
- `Template_Risk_Assessment.md`

## When to perform
- At least annually and on major changes (new products, suppliers, tooling, incidents).

## Activities
1. Define scope and context
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Confirm assets, processes, and environments in scope.
		 - Confirm triggers and time horizon for the assessment.
	 - Inputs: asset register, org context
	 - Outputs: risk assessment scope and context
	 - Verification: scope sanity-check with key asset owners
	 - Evidence: scope section in `Template_Risk_Assessment.md`
	 - Decision points: confirm scope boundaries

2. Identify risks
	 - Responsible / Accountable: Asset owners / ISMS Owner
	 - Steps (how to)
		 - Identify threats, vulnerabilities, and impacts for in-scope assets.
		 - Capture assumptions and dependencies.
	 - Inputs: asset register, incidents/supplier info
	 - Outputs: risk statements
	 - Verification: completeness check against asset list
	 - Evidence: risk entries in `Template_Risk_Assessment.md`
	 - Decision points: accept identified set vs. iterate

3. Analyze and evaluate risk
	 - Responsible / Accountable: ISMS team / ISMS Owner
	 - Steps (how to)
		 - Apply the agreed rating method and acceptance criteria.
		 - Record rationale for ratings.
	 - Inputs: risk statements, rating method
	 - Outputs: evaluated risk ratings
	 - Verification: rationale completeness spot-check
	 - Evidence: rated risk entries
	 - Decision points: prioritize treatment vs. accept

4. Define treatment plan
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Select controls, owners, and due dates.
		 - Record residual risk acceptance where applicable.
	 - Inputs: evaluated risks
	 - Outputs: treatment actions and residual risk decisions
	 - Verification: actions are feasible and owned
	 - Evidence: treatment plan section
	 - Decision points: treat / accept / avoid / transfer

5. Record and retain evidence
	 - Responsible / Accountable: ISMS team / ISMS Owner
	 - Steps (how to)
		 - Complete `Template_Risk_Assessment.md` and reference supporting evidence.
		 - Ensure record retention and retrievability for audits.
	 - Inputs: assessment outputs
	 - Outputs: retained risk assessment/treatment record
	 - Verification: record completeness check
	 - Evidence: `Template_Risk_Assessment.md`
	 - Decision points: baseline/retain record

6. Review effectiveness
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Verify treatment completion and effectiveness.
		 - Update risks and actions based on changes/incidents.
	 - Inputs: action status, monitoring/incidents
	 - Outputs: effectiveness review conclusions
	 - Verification: review results are documented
	 - Evidence: effectiveness review notes/references
	 - Decision points: close actions / extend / escalate

## Upstream / downstream dependencies (impact)
Upstream
- Asset register, incidents, supplier assessments.

Downstream
- Control implementation evidence informs audits and management review.

## Exit criteria
- Risk assessment/treatment record is complete and retained.
- Residual risk acceptances are documented.
