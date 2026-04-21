# Process: Threat Analysis and Risk Assessment (TARA)

## Purpose
Identify cybersecurity threats, assess risk, and derive cybersecurity goals/requirements.

## Roles
- Accountable: Cyber
- Responsible: Cyber with system/engineering team

## Entry criteria
- Item/system context defined.

## Inputs
- Item/system context, assets, interfaces
- Architecture constraints (if available)
- Threat/risk method definitions (tailored)

## Activities
1. Prepare scope and assets
	 - Responsible / Accountable: Cyber with SE / Cyber
	 - Steps (how to)
		 - Confirm context, assets, interfaces, and assumptions.
		 - Confirm what is in/out of scope and the risk rating method.
	 - Inputs: context and architecture constraints
	 - Outputs: defined TARA scope and asset list
	 - Verification: scope review with architecture owners
	 - Evidence: `Template_TARA.md`
	 - Decision points: confirm scope and assumptions

2. Identify threats and attack paths
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Enumerate threats per asset/interface and plausible attacker models.
		 - Capture attack paths and prerequisites.
	 - Inputs: assets/interfaces, threat intel (if available)
	 - Outputs: threat list and attack paths
	 - Verification: coverage check vs. interfaces/data flows
	 - Evidence: TARA record entries
	 - Decision points: accept threats set vs. iterate

3. Assess risk
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Rate likelihood/feasibility and impact using the agreed method.
		 - Record rationale for ratings.
	 - Inputs: threat list
	 - Outputs: risk ratings with rationale
	 - Verification: rationale completeness check
	 - Evidence: TARA record entries
	 - Decision points: prioritize risk treatments

4. Derive cybersecurity goals and assumptions
	 - Responsible / Accountable: Cyber / Cyber
	 - Steps (how to)
		 - Define cybersecurity goals/constraints that will become CSR inputs.
		 - Record key assumptions and residual risk considerations.
	 - Inputs: risk assessment results
	 - Outputs: cybersecurity goals and assumptions
	 - Verification: goal quality check (clarity/testability)
	 - Evidence: TARA record entries
	 - Decision points: accept goals vs. refine

5. Review and baseline
	 - Responsible / Accountable: Cyber + CM / Cyber
	 - Steps (how to)
		 - Review TARA record; disposition findings.
		 - Baseline under CM and communicate results downstream.
	 - Inputs: TARA draft
	 - Outputs: baselined TARA
	 - Verification: QA/peer confirms baselining and communication
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- TARA record (baseline)
- Cybersecurity goals/assumptions

## Evidence
- `Template_TARA.md`

## When to perform
- After item/system context is defined and before CSRs are baselined.
- Re-run when threat landscape changes, architecture changes, or new interfaces/suppliers are introduced.

## Upstream / downstream dependencies (impact)
Upstream
- Item/system context and architecture constraints.

Downstream
- CSRs derive from threats, risks, and goals.
- Architecture and controls must address prioritized risks.

## Exit criteria
- TARA baselined with threats, risk rationale, and cybersecurity goals.
