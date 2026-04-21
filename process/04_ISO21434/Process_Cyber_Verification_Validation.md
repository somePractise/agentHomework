# Process: Cybersecurity Verification & Validation (Planning)

## Purpose
Plan cybersecurity verification and validation activities (non-offensive) and define evidence expectations.

## Roles
- Accountable: Cyber
- Responsible: V&V with Cyber

## Entry criteria
- Cyber architecture defined.

## Inputs
- Baselined CSRs and cybersecurity architecture/controls
- Project verification strategy and environments

## Activities
1. Define cybersecurity verification approach
	 - Responsible / Accountable: Cyber + V&V / Cyber
	 - Steps (how to)
		 - Confirm what is in/out of scope (tailored), including any constraints on offensive testing.
		 - Define required evidence types and acceptance criteria.
	 - Inputs: CSRs/controls, tailoring constraints
	 - Outputs: verification approach definition
	 - Verification: review with PM/QA
	 - Evidence: notes/sections in the security test plan
	 - Decision points: approve approach

2. Create the security test plan
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Use `Template_Security_Test_Plan.md` mapped to CSRs/controls.
		 - Define test cases, data, environments, and pass/fail criteria.
	 - Inputs: CSRs/controls
	 - Outputs: security test plan
	 - Verification: peer review for completeness and traceability
	 - Evidence: `Template_Security_Test_Plan.md`
	 - Decision points: approve plan baseline

3. Prepare environments and baselines
	 - Responsible / Accountable: V&V + CM / V&V Lead
	 - Steps (how to)
		 - Ensure test configurations are traceable to baselines/tags.
		 - Confirm tooling and data readiness.
	 - Inputs: environment/tooling, baseline references
	 - Outputs: ready-to-test environment
	 - Verification: readiness checklist (local) completed
	 - Evidence: environment readiness notes + baseline refs
	 - Decision points: go/no-go

4. Execute tests and record results
	 - Responsible / Accountable: V&V / V&V Lead
	 - Steps (how to)
		 - Execute tests; record results and evidence references.
		 - Feed issues into problem/vulnerability management as applicable.
	 - Inputs: test plan
	 - Outputs: results and findings records
	 - Verification: repeatability spot-check
	 - Evidence: logs/results references + linked records
	 - Decision points: stop/go based on severity

5. Summarize evidence for release
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Ensure evidence pack index points to test evidence and dispositions.
		 - Summarize residual risks and open findings.
	 - Inputs: results and findings
	 - Outputs: release evidence summary references
	 - Verification: QA check for completeness
	 - Evidence: evidence pack index references
	 - Decision points: release readiness input to gate

## Outputs
- Security test plan and evidence references

## Evidence
- `Template_Security_Test_Plan.md`

## When to perform
- Plan after cybersecurity architecture baseline; execute security verification during integration/system verification.

## Upstream / downstream dependencies (impact)
Upstream
- CSRs and cybersecurity architecture/controls.

Downstream
- Release readiness and cybersecurity case rely on V&V evidence.
- Vulnerability management consumes security findings.

## Exit criteria
- Security test plan exists with mapped requirements/controls.
- Findings have ownership and disposition with evidence references.
