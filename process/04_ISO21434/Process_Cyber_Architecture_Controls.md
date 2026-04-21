# Process: Cybersecurity Architecture & Controls

## Purpose
Define cybersecurity architecture and control measures to satisfy CSRs.

## Roles
- Accountable: Cyber
- Responsible: Architecture owners (SE/SW/HW) with Cyber

## Entry criteria
- CSRs available.

## Inputs
- Baselined CSRs
- System/SW/HW architecture context and constraints
- Supplier allocations/assumptions

## Activities
1. Confirm CSRs baseline
	 - Responsible / Accountable: Architecture owners with Cyber / Cyber
	 - Steps (how to)
		 - Confirm CSRs baseline and key constraints/assumptions.
	 - Inputs: CSR baseline
	 - Outputs: confirmed input set
	 - Verification: none (readiness check)
	 - Evidence: referenced baseline
	 - Decision points: proceed / request update

2. Define security architecture
	 - Responsible / Accountable: SE/SW/HW architects / Cyber
	 - Steps (how to)
		 - Define trust boundaries, interfaces, data flows, and assumptions.
		 - Identify attack surface implications.
	 - Inputs: architecture context, CSRs
	 - Outputs: security architecture draft
	 - Verification: architecture review with Cyber
	 - Evidence: `Template_Cybersecurity_Architecture.md`
	 - Decision points: accept architectural trade-offs

3. Select and specify controls
	 - Responsible / Accountable: Cyber with architects / Cyber
	 - Steps (how to)
		 - Specify control objectives, mechanisms, and configuration requirements.
		 - Ensure controls are measurable/verifiable.
	 - Inputs: CSRs, security architecture
	 - Outputs: control definitions
	 - Verification: adequacy review vs. CSRs
	 - Evidence: architecture/control content
	 - Decision points: select control set and priorities

4. Allocate controls
	 - Responsible / Accountable: Architects / Cyber
	 - Steps (how to)
		 - Allocate controls to components, suppliers, and operational processes.
		 - Document interface requirements and dependencies.
	 - Inputs: control definitions
	 - Outputs: allocations and interface constraints
	 - Verification: allocation review with owners/suppliers
	 - Evidence: allocation entries/links
	 - Decision points: confirm ownership and feasibility

5. Define verification approach
	 - Responsible / Accountable: V&V with Cyber / V&V Lead
	 - Steps (how to)
		 - Ensure each CSR/control has a verification method.
		 - Identify required evidence for gates/release.
	 - Inputs: CSRs, controls
	 - Outputs: verification mapping notes/links
	 - Verification: review with Cyber
	 - Evidence: references in V&V planning artifacts
	 - Decision points: accept verification approach

6. Review and baseline
	 - Responsible / Accountable: Cyber + CM / Cyber
	 - Steps (how to)
		 - Review for completeness/consistency; disposition findings.
		 - Baseline under CM.
	 - Inputs: architecture/control draft
	 - Outputs: baselined cybersecurity architecture/controls
	 - Verification: QA confirms baselining
	 - Evidence: baseline record/tag/reference
	 - Decision points: baseline approved / blocked

## Outputs
- Cybersecurity architecture and control set

## Evidence
- `Template_Cybersecurity_Architecture.md`

## When to perform
- After CSRs baseline and before implementation and test execution (typically Gate 2/3).
- Update on architecture/interface changes impacting controls.

## Upstream / downstream dependencies (impact)
Upstream
- CSRs and system architecture constraints.

Downstream
- Verification/validation depends on defined control requirements.
- Secure update and incident processes depend on architecture assumptions.

## Exit criteria
- Cybersecurity architecture baselined with controls and allocations.
- Traceability CSRs ↔ controls is complete.
