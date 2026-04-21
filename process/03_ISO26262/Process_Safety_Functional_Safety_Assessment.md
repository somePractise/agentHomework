# Process: Functional Safety Assessment (FSA) (ISO 26262)

## Purpose
Perform an independent Functional Safety Assessment to determine whether the functional safety activities and work products provide sufficient confidence for the release scope.

## Roles
- Accountable: FuSa
- Responsible: Independent assessor (as tailored)
- Consulted: QA, PM, SE/SW/HW Leads, V&V Lead

## Entry criteria
- Safety Case draft is available with evidence references.
- Safety validation evidence is available for the release scope.
- Confirmation reviews required by the safety plan are completed or planned with rationale.

## Inputs
- Safety plan and tailoring
- Evidence pack index
- Safety Case (draft or final)
- Safety validation plan/report
- Key safety work products (Item definition, HARA, FSC, SSR, TSC, safety reqs/arch)
- Safety analyses reports (as applicable)
- Verification evidence summary and key reports
- Confirmation review records

## Activities
1. Define assessment scope and criteria
	 - Responsible / Accountable: Assessor / FuSa
	 - Steps (how to)
		 - Confirm release/baseline scope and intended use assumptions.
		 - Define assessment criteria aligned to ISO 26262 expectations and tailoring.
		 - Agree the evidence set to review and sampling approach.
	 - Inputs: safety plan, tailoring, evidence pack index
	 - Outputs: assessment scope and criteria
	 - Verification: QA confirms independence and scope alignment
	 - Evidence: assessment plan notes inside the FSA report
	 - Decision points: accept scope vs. revise

2. Review evidence and assess adequacy
	 - Responsible / Accountable: Assessor / Assessor
	 - Steps (how to)
		 - Review required work products for completeness, consistency, and traceability.
		 - Verify that baselines are controlled and evidence references are stable.
		 - Review key verification/validation outcomes and deviation dispositions.
		 - Review residual risks and acceptances for clarity and authorization.
	 - Inputs: referenced artifacts and records
	 - Outputs: findings and preliminary conclusion
	 - Verification: findings include clear evidence references
	 - Evidence: populated findings table in FSA report
	 - Decision points: major issues require gate hold recommendation

3. Record findings and required actions
	 - Responsible / Accountable: Assessor / Assessor
	 - Steps (how to)
		 - Record findings categorized by severity with required actions.
		 - Define closure expectations (evidence required for closure).
	 - Inputs: review notes
	 - Outputs: findings list with actions
	 - Verification: FuSa/PM acknowledge actions and owners
	 - Evidence: FSA report findings section
	 - Decision points: accept findings list vs. clarify

4. Conclude and baseline the FSA report
	 - Responsible / Accountable: Assessor / FuSa
	 - Steps (how to)
		 - Provide an assessment conclusion (acceptable / conditional / not acceptable).
		 - Baseline the report and ensure the evidence pack index points to it.
		 - Communicate conditions for release, if any.
	 - Inputs: findings and dispositions
	 - Outputs: baselined FSA report
	 - Verification: QA confirms report is stored and referenced
	 - Evidence: `Template_Functional_Safety_Assessment_Report.md` + baseline record
	 - Decision points: release recommendation supported or blocked

## Outputs
- Functional Safety Assessment report

## Evidence
- `Template_Functional_Safety_Assessment_Report.md`

## When to perform
- For ASIL C/D typically pre-release; also after major safety-relevant changes as tailored.

## Upstream / downstream dependencies (impact)
Upstream
- Safety Case and evidence pack completeness.

Downstream
- Release decision and safety sign-off conditions.

## Exit criteria
- FSA report baselined with findings and conclusion.
- Evidence pack index references the report.
- Release conditions are documented (if applicable).
