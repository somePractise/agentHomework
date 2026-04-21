# Process: SW Safety Architecture & Safety Mechanisms

## Purpose
Define SW safety architecture and safety mechanisms to satisfy SW safety requirements.

## Roles
- Accountable: SW Lead
- Responsible: SW architect with FuSa

## Entry criteria
- SW safety requirements available.

## Inputs
- Baselined SW safety requirements
- TSC allocations and constraints
- SW architecture constraints (integrated SWE.2)

## Activities
1. Confirm SW safety requirements baseline
	 - Responsible / Accountable: SW Architect / SW Lead
	 - Steps (how to)
		 - Confirm S-SRS baseline and key constraints/assumptions.
	 - Inputs: S-SRS baseline
	 - Outputs: confirmed input set
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request update

2. Define SW safety architecture
	 - Responsible / Accountable: SW Architect with FuSa / SW Lead
	 - Steps (how to)
		 - Define partitions, interfaces, failure handling, and assumptions.
		 - Address freedom from interference assumptions where applicable.
	 - Inputs: S-SRS baseline, SW architecture context
	 - Outputs: SW safety architecture draft
	 - Verification: consistency check vs. S-SRS acceptance criteria
	 - Evidence: `Template_SW_Safety_Architecture.md`
	 - Decision points: accept architecture trade-offs

3. Specify safety mechanisms
	 - Responsible / Accountable: SW Architect / SW Lead
	 - Steps (how to)
		 - Specify diagnostics, monitoring, fault handling, redundancy, and safe state transitions.
	 - Inputs: S-SRS baseline
	 - Outputs: safety mechanism definitions
	 - Verification: mechanism adequacy review with FuSa
	 - Evidence: architecture/mechanism content
	 - Decision points: select mechanisms and required performance constraints

4. Allocate mechanisms to components and interfaces
	 - Responsible / Accountable: SW Architect / SW Lead
	 - Steps (how to)
		 - Allocate mechanisms to components and interfaces.
		 - Ensure each mechanism is verifiable and traced to S-SRS.
	 - Inputs: mechanism definitions, SW component architecture
	 - Outputs: allocation/trace links
	 - Verification: trace coverage check
	 - Evidence: trace links (tool refs or mapping)
	 - Decision points: none

5. Review and baseline
	 - Responsible / Accountable: SW Lead + FuSa + CM / SW Lead
	 - Steps (how to)
		 - Review for completeness/consistency; disposition findings.
		 - Baseline under CM.
	 - Inputs: SW safety architecture draft
	 - Outputs: baselined SW safety architecture
	 - Verification: QA confirms baselining
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- SW safety architecture description

## Evidence
- `Template_SW_Safety_Architecture.md`

## When to perform
- After SW safety requirements baseline and before implementation of safety mechanisms (Gate 3).

## Upstream / downstream dependencies (impact)
Upstream
- SW safety requirements and TSC allocations.

Downstream
- Implementation must follow the defined mechanisms.
- Verification must confirm mechanisms meet acceptance criteria.

## Exit criteria
- SW safety architecture document reviewed and baselined.
- Mechanisms and assumptions are explicit and traceable.
