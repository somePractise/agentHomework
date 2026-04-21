# Process: ISMS Logging & Monitoring (Evidence)

## Purpose
Define evidence expectations for logging/monitoring relevant to product development environments.

## Outputs
- Logging configuration references (tool-specific)
- Monitoring/alerting evidence references

## Notes
This is evidence guidance only; technical implementation is out of scope.

## Roles
- Accountable: ISMS Owner
- Responsible: Tool/system owners

## Entry criteria
- Risk assessment identifies logging/monitoring requirements, or an incident investigation needs logs.

## Inputs
- Asset register and risk assessment outcomes
- Tool/system logging capabilities and constraints

## When to perform
- For environments/tools deemed relevant by risk assessment and during incident investigations.

## Activities
1. Identify logging-relevant assets
	 - Responsible / Accountable: ISMS team / ISMS Owner
	 - Steps (how to)
		 - Select tools/environments where access/change events matter.
	 - Inputs: risk assessment, asset register
	 - Outputs: list of logging-relevant assets
	 - Verification: review with asset owners
	 - Evidence: referenced list/notes
	 - Decision points: confirm scope

2. Define evidence expectations
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Define what configuration references, alerts, and review records must exist.
	 - Inputs: scope list
	 - Outputs: evidence expectation definitions
	 - Verification: auditability check
	 - Evidence: documented expectations
	 - Decision points: none

3. Perform periodic checks
	 - Responsible / Accountable: Tool/system owners / ISMS Owner
	 - Steps (how to)
		 - Ensure logging/monitoring is enabled and review evidence is retained.
		 - Record deviations and actions.
	 - Inputs: tool configurations
	 - Outputs: periodic check results and actions
	 - Verification: sampling retrieval check
	 - Evidence: referenced check records/config refs
	 - Decision points: remediate / accept risk

4. Use logs in incident handling
	 - Responsible / Accountable: Incident owner / ISMS Owner
	 - Steps (how to)
		 - Reference relevant logs/alerts in incident records.
	 - Inputs: logs/alerts
	 - Outputs: incident evidence references
	 - Verification: evidence links are retrievable
	 - Evidence: incident record references
	 - Decision points: none

## Exit criteria
- Logging/monitoring evidence references are defined and retrievable.
