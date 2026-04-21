# Process: MAN Quantitative Management (ASPICE CL4 enablement)

## Purpose
Quantitatively manage selected critical processes using baselines and control limits to achieve predictable performance and provide Capability Level 4 evidence.

## Roles
- Accountable: PM
- Responsible: PM/QA
- Consulted: Process Owners, SE/SW/HW Leads, CM

## Entry criteria
- Measurement plan exists with operational definitions.
- Tailoring indicates quantitative management is required (e.g., CL4 target for selected processes).
- Data sources are available and stable.

## Inputs
- Tailoring record
- Project plan and gate schedule
- Measurement plan
- Historical dataset references (where available)
- Current project measurement dataset

## Activities
1. Select Critical Process Set (CPS) and measures
	 - Responsible / Accountable: PM/QA / PM
	 - Steps (how to)
		 - Select the processes to control quantitatively (e.g., defect removal, integration stability, change turnaround).
		 - Select measures with clear operational definitions and stable sources.
		 - Record selection rationale and assumptions.
	 - Inputs: tailoring, measurement plan, business objectives
	 - Outputs: CPS selection record
	 - Verification: QA checks measures are auditable and not ambiguous
	 - Evidence: `Template_Critical_Process_Set_and_Measures.md`
	 - Decision points: accept CPS vs. adjust scope

2. Define quantitative objectives
	 - Responsible / Accountable: PM/QA / PM
	 - Steps (how to)
		 - Define quantitative objectives (targets) for the selected measures.
		 - Define thresholds for action and gate decision support.
		 - Align objectives to project and quality goals.
	 - Inputs: project plan, measurement plan
	 - Outputs: quantitative objectives register
	 - Verification: stakeholder review (PM + QA + Leads)
	 - Evidence: `Template_Quantitative_Objectives_Register.md`
	 - Decision points: approve objectives vs. revise

3. Establish/maintain process performance baselines (PPBs)
	 - Responsible / Accountable: QA / PM
	 - Steps (how to)
		 - Identify comparable historical data (context conditions) and normalize if needed.
		 - Compute baseline distribution parameters and document method.
		 - Record baseline applicability conditions (project type, team size, toolchain).
	 - Inputs: historical datasets
	 - Outputs: PPB record(s)
	 - Verification: reproducibility check (method + dataset reference)
	 - Evidence: `Template_Process_Performance_Baseline.md`
	 - Decision points: accept PPB vs. gather more data

4. Define control limits and monitoring approach
	 - Responsible / Accountable: QA / PM
	 - Steps (how to)
		 - Define control limits (statistical or justified engineering limits).
		 - Choose chart/report type and cadence.
		 - Define what constitutes an out-of-control signal.
	 - Inputs: PPB record(s)
	 - Outputs: control limit definition
	 - Verification: peer review of assumptions and calculations
	 - Evidence: `Template_Control_Limits_and_Signals.md`
	 - Decision points: accept limits vs. refine

5. Monitor, analyze signals, and act
	 - Responsible / Accountable: PM/QA / PM
	 - Steps (how to)
		 - Produce periodic quantitative status reports.
		 - Investigate out-of-control signals or objective misses.
		 - Raise actions (and change requests if needed) and track closure.
	 - Inputs: current project datasets, control limits
	 - Outputs: actions and updated plans as needed
	 - Verification: actions have owners/dates and evidence of closure
	 - Evidence: `Template_Quantitative_Status_Report.md` + action tracking references
	 - Decision points: gate escalation / replanning decisions

6. Update baselines when context changes
	 - Responsible / Accountable: QA / PM
	 - Steps (how to)
		 - Detect material changes (process change, tool change, product type change).
		 - Re-baseline or segment baselines; document rationale.
	 - Inputs: change records, datasets
	 - Outputs: updated PPB/control limits
	 - Verification: QA confirms traceability to change rationale
	 - Evidence: updated PPB/control limits records
	 - Decision points: accept updated baseline vs. continue monitoring

## Outputs
- CPS and measure selection record
- Quantitative objectives register
- PPBs and control limits
- Quantitative status reports and actions

## Evidence
- `Template_Critical_Process_Set_and_Measures.md`
- `Template_Quantitative_Objectives_Register.md`
- `Template_Process_Performance_Baseline.md`
- `Template_Control_Limits_and_Signals.md`
- `Template_Quantitative_Status_Report.md`

## When to perform
- Define CPS/objectives early (Gate 1), establish baselines as early as feasible, report at cadence and at each gate.

## Upstream / downstream dependencies (impact)
Upstream
- Measurement plan and stable data sources.

Downstream
- Gate readiness, management review, and continual improvement decisions.

## Exit criteria
- Selected measures have baselines and control limits.
- Reports demonstrate action based on quantitative signals.
- Evidence is referenced in the evidence pack index.
