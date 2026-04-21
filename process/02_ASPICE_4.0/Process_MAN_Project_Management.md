# Process: MAN Project Management (Integrated)

## Purpose
Plan and manage projects to meet scope, schedule, quality, safety, and cybersecurity obligations per tailoring.

## Roles
- Accountable: PM
- Responsible: PM
- Consulted: Leads (SE/SW/HW), QA, CM, FuSa/Cyber (as applicable)

## Entry criteria
- Project request exists.

## Inputs
- Tailoring record
- Customer requirements

## Activities
1. Create project plan (scope, milestones, deliverables)
	 - Responsible / Accountable: PM / PM
	 - Steps (how to)
		 - Confirm scope, objectives, deliverables, and tailoring (incl. safety/cyber applicability).
		 - Define milestone plan aligned to lifecycle phases and gates.
		 - Define required work products and evidence pack expectations.
	 - Inputs: customer requirements, tailoring record
	 - Outputs: project plan draft
	 - Verification: stakeholder review (PM + leads)
	 - Evidence: `Template_Project_Plan.md`
	 - Decision points: PM approves baseline version of plan

2. Establish gate schedule and review cadence
	 - Responsible / Accountable: PM / PM
	 - Steps (how to)
		 - Define gate dates/criteria and review participants (QA/CM/V&V/FuSa/Cyber as applicable).
		 - Define required approvals and evidence for each gate.
	 - Inputs: gate model, project plan
	 - Outputs: gate schedule and review calendar
	 - Verification: QA confirms gate evidence expectations are covered
	 - Evidence: gate schedule references + gate review records
	 - Decision points: PM finalizes cadence with QA and leads

3. Track progress and risks/issues
	 - Responsible / Accountable: PM / PM
	 - Steps (how to)
		 - Track work item status, risks, issues, and dependencies.
		 - Escalate blockers per governance; adjust plan as needed.
	 - Inputs: team status, metrics, risks/issues
	 - Outputs: status reports and updated risk/issue log references
	 - Verification: periodic review with leads
	 - Evidence: referenced reports/logs
	 - Decision points: PM decides corrective actions and replanning

4. Coordinate releases and baselines
	 - Responsible / Accountable: PM with CM / PM
	 - Steps (how to)
		 - Ensure baselines are created per gate/release needs and evidence is indexed.
		 - Ensure release readiness is met and residual issues are dispositioned.
	 - Inputs: verification evidence, defect disposition, CM baseline records
	 - Outputs: coordinated release plan and baseline references
	 - Verification: gate readiness checks and QA sign-off where required
	 - Evidence: baseline records + gate review records
	 - Decision points: PM authorizes release progression; QA may block for quality criteria

## Outputs
- Project Plan
- Status reports
- Risk/issue log references

## Evidence
- `Template_Project_Plan.md`

## When to perform
- At project initiation, then continuously through execution and at each gate.

## Upstream / downstream dependencies (impact)
Upstream
- Customer requirements and governance rules.

Downstream
- All process execution depends on clear plans, role assignments, and gate criteria.

## Exit criteria
- Project plan is baselined and maintained.
- Gate review decisions and actions are recorded and tracked to closure.
