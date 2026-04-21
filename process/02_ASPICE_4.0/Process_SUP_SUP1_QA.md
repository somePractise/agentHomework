# Process: SUP.1 Quality Assurance

## Purpose
Provide independent assurance that processes and work products comply with requirements and are fit for intended use.

## Roles
- Accountable: QA
- Responsible: QA
- Consulted: PM, engineering leads

## Entry criteria
- Tailoring record and gate model defined.

## Inputs
- Process requirements and templates
- Project artifacts and evidence packs

## Activities
1. Define QA plan/approach (project-tailored)
	 - Responsible / Accountable: QA / QA
	 - Steps (how to)
		 - Confirm tailoring and applicable standards/annexes.
		 - Define which work products require QA participation and what checklists apply.
		 - Define audit cadence and reporting expectations.
	 - Inputs: tailoring record, gate model, evidence model
	 - Outputs: QA plan/approach (project record)
	 - Verification: PM alignment check (schedule/resources)
	 - Evidence: QA plan note or section in project plan + references
	 - Decision points: QA approves plan; PM agrees cadence

2. Perform compliance spot checks at gates
	 - Responsible / Accountable: QA / QA
	 - Steps (how to)
		 - Sample required artifacts for the gate (requirements, architecture, tests, release readiness).
		 - Run the relevant checklist(s) and record findings.
	 - Inputs: gate package artifacts
	 - Outputs: compliance findings
	 - Verification: checklist completion
	 - Evidence: completed checklists/review records
	 - Decision points: QA can block gate readiness if criteria unmet

3. Report nonconformities and track closure
	 - Responsible / Accountable: QA / QA
	 - Steps (how to)
		 - Record nonconformities with owner and due date.
		 - Verify closure evidence and effectiveness where required.
	 - Inputs: findings
	 - Outputs: nonconformity log entries and closure evidence
	 - Verification: closure verification by QA
	 - Evidence: CAPA/nonconformity records and closure references
	 - Decision points: escalate systemic issues to QMS CAPA

4. Perform library QA checks for the process library releases
	 - Responsible / Accountable: QA / QA
	 - Steps (how to)
		 - Run `11_Audit_Pack/Library_QA_Checklist.md` for library changes.
		 - Record gaps and actions; verify closure before “release” of the library.
	 - Inputs: changed library artifacts
	 - Outputs: completed library QA results
	 - Verification: pass/fail checklist
	 - Evidence: completed `11_Audit_Pack/Library_QA_Checklist.md`
	 - Decision points: QA approves library release readiness

## Outputs
- QA findings log
- Library QA checklist results

## Evidence
- `11_Audit_Pack/Library_QA_Checklist.md`

## When to perform
- For every gate review package (Gate 1–Gate 5) and for each major baseline.
- On a defined cadence (e.g., biweekly) for compliance spot checks.

## Upstream / downstream dependencies (impact)
Upstream
- Tailoring record, gate model, evidence model.

Downstream
- Gate approvals depend on QA acceptance evidence.
- CAPA/nonconformity records feed ISO 9001 / IATF processes (where applicable).

## Exit criteria
- Reviews performed per plan with findings dispositioned.
- Evidence pack index contains QA records/checklists for gates.
