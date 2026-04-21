# Process: Secure Update / Patch Management

## Purpose
Define secure update planning and patch release evidence for cybersecurity-relevant items.

## Roles
- Accountable: PM / Release owner
- Responsible: Engineering + Cyber

## Entry criteria
- A security-relevant update/patch is planned or required (e.g., vulnerability remediation, supplier update, planned release cycle).

## Inputs
- Incident/vulnerability dispositions and verification evidence
- Baseline/version information and release constraints

## Outputs
- Update release record
- Security-relevant release notes pointers

## Evidence
- `Template_Update_Release_Record.md`

## When to perform
- For any security-relevant patch/update release and for planned update cycles.

## Activities
1. Define update scope and trigger
	 - Responsible / Accountable: PM + Cyber / PM
	 - Steps (how to)
		 - Confirm trigger (remediation, supplier update, planned release) and scope.
		 - Confirm affected versions and target release.
	 - Inputs: incident/vuln status, release plan
	 - Outputs: scope/trigger definition
	 - Verification: stakeholder alignment (engineering leads)
	 - Evidence: release scope notes
	 - Decision points: proceed / defer / escalate

2. Perform impact assessment
	 - Responsible / Accountable: Cyber + engineering leads / Cyber
	 - Steps (how to)
		 - Determine affected controls, compatibility, and safety/cyber interactions.
		 - Identify required verification scope.
	 - Inputs: architecture/controls, incident context
	 - Outputs: impact assessment
	 - Verification: review with QA/FuSa as applicable
	 - Evidence: impact assessment notes/record
	 - Decision points: accept risk / expand scope

3. Implement and verify update
	 - Responsible / Accountable: Engineering + V&V / Engineering lead
	 - Steps (how to)
		 - Implement change under CM control; execute regression and security verification as tailored.
	 - Inputs: impact assessment, baselines
	 - Outputs: updated release candidate and verification results
	 - Verification: results reviewed and linked
	 - Evidence: test logs/results references
	 - Decision points: accept candidate / rework

4. Record update release
	 - Responsible / Accountable: CM / Release owner
	 - Steps (how to)
		 - Complete `Template_Update_Release_Record.md` with baseline tags/versions and evidence references.
	 - Inputs: release candidate baselines
	 - Outputs: update release record
	 - Verification: QA checks record completeness
	 - Evidence: `Template_Update_Release_Record.md`
	 - Decision points: approve publication

5. Publish communication
	 - Responsible / Accountable: PM + Cyber / PM
	 - Steps (how to)
		 - Ensure disclosure/communication decisions are recorded.
		 - Publish release notes/advisories as tailored.
	 - Inputs: comms decisions, release record
	 - Outputs: communications artifacts
	 - Verification: comms reviewed where required
	 - Evidence: communication references + record entries
	 - Decision points: disclose / limit / defer

## Upstream / downstream dependencies (impact)
Upstream
- Incident/vulnerability dispositions and V&V evidence.

Downstream
- Cybersecurity case and evidence pack updated for released versions.

## Exit criteria
- Update release record complete with verification evidence references.
- Communications completed as required.
