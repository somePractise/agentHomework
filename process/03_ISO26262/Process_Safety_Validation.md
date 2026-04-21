# Process: Safety Validation (ISO 26262)

## Purpose
Plan and perform safety validation at the appropriate integration level to demonstrate that safety goals are achieved in the intended operational context.

## Roles
- Accountable: FuSa
- Responsible: V&V Lead / SE Lead (tailored)
- Consulted: SW/HW Leads, QA, CM, PM

## Entry criteria
- Safety goals and assumptions are baselined (HARA and item definition).
- System-level safety requirements and constraints are available (SSR/TSC).
- Validation environment readiness is confirmed.

## Inputs
- Baselined safety plan and tailoring
- Item definition, HARA (safety goals), FSC
- SSR, TSC
- System integration plan and verification evidence (as applicable)
- Evidence pack index

## Activities
1. Plan safety validation
	 - Responsible / Accountable: V&V Lead / FuSa
	 - Steps (how to)
		 - Define validation scope (item/system baseline) and objectives aligned to safety goals.
		 - Define scenarios, acceptance criteria, and operational conditions.
		 - Define independence requirements (as tailored) and required reviews/approvals.
		 - Ensure traceability from safety goals to validation scenarios.
	 - Inputs: HARA, item definition, SSR/TSC, safety plan
	 - Outputs: Safety Validation Plan
	 - Verification: FuSa and QA review for completeness and auditability
	 - Evidence: `Template_Safety_Validation_Plan.md`
	 - Decision points: approve plan vs. revise

2. Prepare validation environment and data capture
	 - Responsible / Accountable: SE/V&V / V&V Lead
	 - Steps (how to)
		 - Confirm test environment configuration control and reproducibility.
		 - Prepare instrumentation, logging, and data retention approach.
		 - Ensure safety-relevant configurations are baselined and referenced.
	 - Inputs: integration baseline, tooling/environment details
	 - Outputs: validated environment readiness evidence
	 - Verification: QA spot-checks environment baselines and references
	 - Evidence: baseline records + evidence pack index references
	 - Decision points: environment accepted vs. rework

3. Execute safety validation
	 - Responsible / Accountable: V&V team / V&V Lead
	 - Steps (how to)
		 - Execute scenarios per plan and record objective results.
		 - Capture raw data/logs and maintain traceable links to scenarios.
		 - Record deviations, anomalies, and safety-relevant incidents.
	 - Inputs: Safety Validation Plan, baselined environment
	 - Outputs: validation results and issue records
	 - Verification: completeness check vs. planned scenarios
	 - Evidence: run logs/data + defect/issue records
	 - Decision points: stop/go based on safety observations

4. Analyze results and disposition deviations
	 - Responsible / Accountable: V&V Lead with FuSa / FuSa
	 - Steps (how to)
		 - Compare results to acceptance criteria and document pass/fail.
		 - Analyze deviations; create actions with owners/dates.
		 - Decide retest needs and update plan if required.
	 - Inputs: validation results, defect/issue list
	 - Outputs: dispositions and updated plan (if needed)
	 - Verification: FuSa confirms safety impact and adequacy of dispositions
	 - Evidence: action tracking references + updated evidence pack index
	 - Decision points: accept results vs. require additional validation

5. Report and baseline safety validation evidence
	 - Responsible / Accountable: V&V Lead / FuSa
	 - Steps (how to)
		 - Produce the Safety Validation Report with evidence references.
		 - Baseline the report and ensure the evidence pack index points to all data and results.
	 - Inputs: dispositions, results, evidence references
	 - Outputs: baselined Safety Validation Report
	 - Verification: QA checks report completeness and traceability
	 - Evidence: `Template_Safety_Validation_Report.md` + baseline record
	 - Decision points: accept validation evidence for release vs. gate hold

## Outputs
- Safety Validation Plan
- Safety Validation Report

## Evidence
- `Template_Safety_Validation_Plan.md`
- `Template_Safety_Validation_Report.md`

## When to perform
- Per safety plan; typically pre-release and after major safety-relevant changes.

## Upstream / downstream dependencies (impact)
Upstream
- HARA, FSC, SSR/TSC and baselined integration configuration.

Downstream
- Safety Case and Functional Safety Assessment depend on validation results.

## Exit criteria
- Validation plan executed with coverage recorded.
- Report baselined and referenced in evidence pack index.
- Deviations are dispositioned with agreed actions.
