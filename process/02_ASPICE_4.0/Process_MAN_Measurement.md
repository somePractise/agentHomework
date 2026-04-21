# Process: MAN Measurement (Integrated)

## Purpose
Define and collect measures to manage performance and demonstrate control.

## Roles
- Accountable: PM
- Responsible: PM/QA (collection and reporting)

## Inputs
- Project plan
- Defect records, test results, delivery metrics

## Activities
1. Define measures and targets (tailored)
	 - Responsible / Accountable: PM/QA / PM
	 - Steps (how to)
		 - Define what decisions the measures support (readiness, quality, stability, predictability).
		 - Create/maintain a measurement plan with operational definitions and thresholds.
	 - Inputs: project plan, gate model
	 - Outputs: measurement plan and KPI definitions
	 - Verification: QA checks measures are auditable (clear source and calculation)
	 - Evidence: `Template_Measurement_Plan.md`
	 - Decision points: PM approves targets/thresholds

2. Collect and analyze data
	 - Responsible / Accountable: Owners / PM
	 - Steps (how to)
		 - Collect from tools (issues/CI/tests) and retain traceable references.
		 - Analyze trends and identify anomalies/out-of-threshold items.
	 - Inputs: tool outputs, logs, reports
	 - Outputs: measurement dataset and analysis notes
	 - Verification: sampling check for data integrity
	 - Evidence: referenced exports/logs and analysis notes
	 - Decision points: PM decides escalation for out-of-threshold items

3. Report trends and corrective actions
	 - Responsible / Accountable: PM/QA / PM
	 - Steps (how to)
		 - Present trends at cadence and at gates.
		 - Create actions for deviations; track closure.
	 - Inputs: analysis notes
	 - Outputs: measurement report references and action list
	 - Verification: actions have owners/dates and are tracked
	 - Evidence: referenced report and action tracking
	 - Decision points: PM decides corrective actions and replanning

## Outputs
- Measurement Plan
- Measurement reports (as required)

## Evidence
- `Template_Measurement_Plan.md`

## When to perform
- Define measures early (Gate 1) and report at the agreed cadence and at each gate.

## Upstream / downstream dependencies (impact)
Upstream
- Project plan and gate model.

Downstream
- Gate readiness and management review use measurement outputs.

## Exit criteria
- Measures have defined operational definitions and owners.
- Reports produced with actions tracked.
