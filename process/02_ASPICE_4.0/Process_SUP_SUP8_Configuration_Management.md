# Process: SUP.8 Configuration Management

## Purpose
Establish and maintain integrity of configuration items (CIs), baselines, and releases.

## Roles
- Accountable: Configuration Manager (CM)
- Responsible: CM
- Consulted: PM, QA, engineering leads

## Entry criteria
- Project tooling baseline defined.

## Inputs
- Configuration items (documents, code, test artifacts)
- Change requests

## Activities
1. Identify and register configuration items
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Define what constitutes a CI (docs, code, test artifacts, configs).
		 - Register CIs in `Template_Configuration_Item_List.md` with owner and location.
	 - Inputs: project scope, artifact model
	 - Outputs: CI list entries
	 - Verification: CI list covers required gate deliverables
	 - Evidence: `Template_Configuration_Item_List.md`
	 - Decision points: CM decides CI scope based on tailoring/gate needs

2. Define baselines and tagging strategy
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Define baseline cadence aligned to gates and releases.
		 - Define tagging/naming conventions and baseline contents rules.
	 - Inputs: gate model, tooling model
	 - Outputs: baseline strategy (documented in CM notes or plan)
	 - Verification: strategy supports reproducibility and auditability
	 - Evidence: CM strategy notes + baseline naming convention reference
	 - Decision points: PM consulted for cadence; CM approves final approach

3. Control changes via approved change requests
	 - Responsible / Accountable: CM with PM / PM
	 - Steps (how to)
		 - Ensure each change has an identifier and approval path.
		 - Ensure impact assessment is performed for safety/cyber/regulatory impacts where applicable.
		 - Ensure merged changes reference the approved change record.
	 - Inputs: change requests/work items
	 - Outputs: approved change records and trace links to commits/artifacts
	 - Verification: spot-check that changes are traceable and approved
	 - Evidence: change record references + review approvals
	 - Decision points: PM approves delivery impact; CM enforces CM rules

4. Create baseline records for each major baseline/release
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Create a baseline record using `Template_Baseline_Record.md`.
		 - Tag/reference the baseline and list included CIs/versions.
	 - Inputs: reviewed artifacts and CI list
	 - Outputs: baseline record + tag/reference
	 - Verification: baseline reproducibility spot-check
	 - Evidence: `Template_Baseline_Record.md` + tags
	 - Decision points: CM publishes baseline once entry criteria are met

5. Provide configuration status accounting
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Provide baseline lists and change status for gate reviews.
		 - Provide release contents summary as needed.
	 - Inputs: CI list, baselines, change records
	 - Outputs: status report (or referenced dashboard/export)
	 - Verification: consistency check between CI list, baselines, and change records
	 - Evidence: status report reference (or tool export)
	 - Decision points: PM may request additional reporting for customer needs

## Outputs
- Configuration Item List
- Baseline Records
- Status reports (as needed)

## Verification
- Baselines are reproducible and traceable to tags.

## Evidence
- `Template_Configuration_Item_List.md`
- `Template_Baseline_Record.md`

## When to perform
- Project start: establish CIs and rules (before first baseline).
- Every baseline/release: create baseline record + tag/reference.
- Any change: record and control via change request/work item.

## Upstream / downstream dependencies (impact)
Upstream
- Project tooling model and gate model.

Downstream
- Verification reports must reference baselines/tags.
- Release readiness depends on reproducible, auditable baselines.

## Exit criteria
- CI list is current and reviewed.
- Each declared baseline has a baseline record and tag/reference.
- Change records trace to delivered artifacts.
