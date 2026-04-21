# Process: ISMS Access Control & IAM (Evidence)

## Purpose
Define the minimum evidence expectations for access control (requests, approvals, periodic reviews).

## Outputs
- Access requests and approvals (referenced)
- Periodic access review records (referenced)

## Notes
Implementation is tool-specific; this process defines evidence requirements only.

## Roles
- Accountable: ISMS Owner
- Responsible: Tool/system owners

## Entry criteria
- Joiner/mover/leaver event occurs, privileged access changes, or periodic access review is due.

## Inputs
- Role definitions and least-privilege expectations
- Access requests/approvals and current access lists (tool-specific)

## When to perform
- For joiner/mover/leaver events, privileged access changes, and periodic access reviews.

## Activities
1. Control access requests and approvals
	 - Responsible / Accountable: Tool/system owners / ISMS Owner
	 - Steps (how to)
		 - Ensure requests are recorded and approvals are traceable.
		 - Ensure access changes are linked to user identity and role need.
	 - Inputs: access request and approval evidence
	 - Outputs: granted/removed access
	 - Verification: approval exists for each change
	 - Evidence: referenced request/approval records
	 - Decision points: approve / deny

2. Enforce least privilege
	 - Responsible / Accountable: Tool/system owners / ISMS Owner
	 - Steps (how to)
		 - Ensure access aligns to role needs and is time-bounded where appropriate.
	 - Inputs: role needs
	 - Outputs: least-privilege access configuration
	 - Verification: spot-check access vs. role expectations
	 - Evidence: access configuration references (tool-specific)
	 - Decision points: require reduction/remediation

3. Perform periodic access reviews
	 - Responsible / Accountable: Tool/system owners / ISMS Owner
	 - Steps (how to)
		 - Review current access lists against current roles and employment status.
		 - Record review evidence and remediate gaps.
	 - Inputs: current access list
	 - Outputs: access review outcomes and remediation actions
	 - Verification: remediation actions tracked to closure
	 - Evidence: periodic access review records
	 - Decision points: accept / remediate

4. Retain evidence for audit
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Ensure evidence references are stored and retrievable.
	 - Inputs: evidence references
	 - Outputs: retained audit evidence
	 - Verification: sampling retrieval check
	 - Evidence: evidence index/location references
	 - Decision points: none

## Exit criteria
- Access changes and periodic reviews have retrievable evidence references.
