# Process: ISMS Incident Management

## Purpose
Manage information security incidents with documented evidence and lessons learned.

## Evidence
- `Template_Incident_Record.md`

## Roles
- Accountable: ISMS Owner
- Responsible: Operations / incident owner

## Entry criteria
- An information security incident is suspected or confirmed.

## Inputs
- Incident report details and affected assets/versions
- Available logs/monitoring evidence and access records

## When to perform
- When an information security incident is suspected or confirmed.

## Activities
1. Record incident
	 - Responsible / Accountable: Reporter/Operations / ISMS Owner
	 - Steps (how to)
		 - Create an incident record using `Template_Incident_Record.md` including impact and timeline.
		 - Capture affected assets/versions and initial scope.
	 - Inputs: report details
	 - Outputs: incident record
	 - Verification: record completeness check
	 - Evidence: `Template_Incident_Record.md`
	 - Decision points: classify severity and escalation

2. Triage and contain
	 - Responsible / Accountable: Incident owner / ISMS Owner
	 - Steps (how to)
		 - Define immediate containment and evidence preservation.
		 - Decide whether to engage additional responders.
	 - Inputs: incident record, available logs
	 - Outputs: containment actions
	 - Verification: containment actions recorded
	 - Evidence: incident record updates
	 - Decision points: contain / continue operations / isolate

3. Investigate and remediate
	 - Responsible / Accountable: Incident owner / ISMS Owner
	 - Steps (how to)
		 - Identify root cause and corrective actions.
		 - Ensure fixes follow secure change control where applicable.
	 - Inputs: logs, configurations, interviews
	 - Outputs: remediation plan and actions
	 - Verification: actions have owners/dates and evidence
	 - Evidence: incident record + linked change records
	 - Decision points: accept remediation vs. escalate

4. Communicate and close
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Decide notifications and closure criteria.
		 - Close with rationale and residual risk status.
	 - Inputs: remediation evidence
	 - Outputs: closure decision
	 - Verification: closure criteria satisfied
	 - Evidence: incident record closure
	 - Decision points: close / keep open

5. Lessons learned
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Update risks/controls and track improvements.
	 - Inputs: incident outcomes
	 - Outputs: updated risk/treatment actions
	 - Verification: improvements tracked to closure
	 - Evidence: updated risk assessment references
	 - Decision points: CAPA required / not required

## Exit criteria
- Incident record complete with disposition and actions.
- Lessons learned captured where needed.
