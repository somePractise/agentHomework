# Process: SYS.2 System Architecture

## Purpose
Define how the system architecture is developed, reviewed, and baselined to realize system requirements.

## Scope & boundaries
- Covers system decomposition, interfaces, allocations to SW/HW.

## Roles
- Accountable: Systems Engineer (SE)
- Responsible: SE
- Consulted: SW/HW leads, V&V, Safety, Cyber
- Informed: QA, CM

## Entry criteria
- System requirements baseline exists.

## Inputs
- System requirements specification
- Constraints and assumptions

## Activities
1. Define architectural concepts and decomposition
	 - Responsible / Accountable: SE / SE
	 - Steps (how to)
		 - Confirm the SYS.1 baseline and the active constraints/assumptions.
		 - Decompose the system into elements; define responsibilities and boundaries.
		 - Capture key architectural drivers (performance, safety, security, regulatory).
	 - Inputs: baselined SyRS, constraints/assumptions
	 - Outputs: decomposition and responsibilities
	 - Verification: consistency check against SyRS scope and constraints
	 - Evidence: `Template_System_Architecture.md` draft sections
	 - Decision points: SE approves decomposition approach

2. Define interfaces and external interactions
	 - Responsible / Accountable: SE / SE
	 - Steps (how to)
		 - Define external interfaces (stakeholders, other systems, service tools) and internal interfaces between elements.
		 - Record interface assumptions and constraints (including supplier interfaces if applicable).
	 - Inputs: decomposition
	 - Outputs: interface definitions and assumptions
	 - Verification: interface completeness check for downstream SW/HW and integration planning
	 - Evidence: interface sections/diagrams in the architecture document
	 - Decision points: SE resolves interface ownership conflicts with SW/HW leads

3. Allocate requirements to elements (SW/HW)
	 - Responsible / Accountable: SE with SW/HW leads / SE
	 - Steps (how to)
		 - Allocate each system requirement to one or more elements.
		 - Confirm that every implementable requirement has an owner and a planned verification level.
	 - Inputs: SyRS requirements, decomposition
	 - Outputs: allocation entries and updated traceability
	 - Verification: allocation coverage check (no unallocated requirement)
	 - Evidence: allocation table/links in `Template_System_Architecture.md`
	 - Decision points: SE decides allocation with SW/HW lead consultation

4. Define verification strategy at system level
	 - Responsible / Accountable: V&V with SE / V&V Lead
	 - Steps (how to)
		 - Define how system requirements will be verified (test/analysis/inspection/demonstration).
		 - Identify environment needs, test data, and constraints.
	 - Inputs: allocated requirements, interfaces
	 - Outputs: system verification strategy notes (or references)
	 - Verification: check that each requirement has a verification method
	 - Evidence: verification strategy captured in architecture doc and/or verification planning artifacts
	 - Decision points: V&V Lead approves approach; SE confirms alignment to requirements

5. Conduct architecture review
	 - Responsible / Accountable: SE + QA / SE
	 - Steps (how to)
		 - Perform architecture review using `Checklist_Architecture_Review.md`.
		 - Record findings, owners, and due dates; disposition findings.
	 - Inputs: architecture draft, allocation/trace links
	 - Outputs: reviewed architecture; findings disposition
	 - Verification: checklist completed and findings dispositioned
	 - Evidence: completed checklist + review record/PR approvals
	 - Decision points: SE accepts/defers findings; QA may escalate if gate criteria unmet

6. Baseline architecture under CM
	 - Responsible / Accountable: CM / CM
	 - Steps (how to)
		 - Create baseline record (using `Template_Baseline_Record.md` if applicable) and tag/reference the baseline.
		 - Ensure baseline is reproducible and linked in the evidence pack index.
	 - Inputs: reviewed architecture
	 - Outputs: baselined architecture reference
	 - Verification: baseline reproducibility spot-check
	 - Evidence: baseline record + tag/reference
	 - Decision points: CM publishes baseline once entry criteria are met

## Outputs
- System Architecture document (baseline)
- Architecture review record
- Updated traceability (requirements → architecture)

## Verification
- Architecture review checklist completed.

## Evidence
- `Template_System_Architecture.md`
- `Checklist_Architecture_Review.md`
- Baseline record

## When to perform
- After Gate 1 requirements baseline and before integration planning is finalized (Gate 2).

## Upstream / downstream dependencies (impact)
Upstream
- Baselined system requirements (SYS.1 output)

Downstream
- SWE.2/HWE.2 architecture/design must conform to allocation and interfaces.
- SYS.3 integration and verification plan depends on interface definitions and verification strategy.

## Exit criteria
- Architecture document reviewed and baselined.
- Interfaces defined with assumptions recorded.
- Allocation and traceability updated (requirements → architecture).
