# Process: SWE.3 Software Implementation

## Purpose
Implement software units according to design with controlled changes, reviews, and build evidence.

## Roles
- Accountable: SW Lead
- Responsible: Developers
- Consulted: QA, CM, Cyber/FuSa (as applicable)

## Entry criteria
- Design baseline exists.
- Coding rules/definition of done agreed.

## Inputs
- SW design
- Change requests / work items

## Activities
1. Implement code changes linked to work items
	 - Responsible / Accountable: Developers / SW Lead
	 - Steps (how to)
		 - Start from an approved work item/change record.
		 - Implement changes aligned to baselined design; keep commits traceable.
		 - Update or add unit tests as required by tailoring.
	 - Inputs: baselined design, work item/change record
	 - Outputs: code changes linked to work item
	 - Verification: local build/test before review
	 - Evidence: commit references + work item link
	 - Decision points: SW Lead may require additional justification for design deviations

2. Perform peer code review
	 - Responsible / Accountable: Reviewers + Developer / SW Lead
	 - Steps (how to)
		 - Conduct review using `Checklist_Code_Review.md`.
		 - Record findings and resolve before merge.
	 - Inputs: code change
	 - Outputs: review approvals and resolved findings
	 - Verification: checklist satisfied; review approvals recorded
	 - Evidence: completed checklist and/or PR approvals
	 - Decision points: SW Lead approves merge readiness

3. Ensure builds are reproducible via CI
	 - Responsible / Accountable: Developers / SW Lead
	 - Steps (how to)
		 - Run CI build; ensure the build is repeatable and artifacts are traceable.
		 - Record CI run references for the merged change.
	 - Inputs: code changes
	 - Outputs: CI build results and references
	 - Verification: CI passes required checks
	 - Evidence: CI run links/log references
	 - Decision points: SW Lead decides on exceptions/temporary waivers

4. Update traceability (design → code)
	 - Responsible / Accountable: Developers / SW Lead
	 - Steps (how to)
		 - Ensure design elements and requirements references are maintained (links, IDs, references).
		 - Update documentation where required by change impact.
	 - Inputs: baselined design, code changes
	 - Outputs: trace links design/requirements ↔ code
	 - Verification: spot-check traceability for changed items
	 - Evidence: updated references in work item, commits, or trace tool
	 - Decision points: none

## Outputs
- Source code changes
- Code review records

## Evidence
- `Checklist_Code_Review.md`
- CI build logs (referenced)

## When to perform
- During Phase 3 (Gate 3), after design baseline and while changes are being implemented.

## Upstream / downstream dependencies (impact)
Upstream
- SWE.2 baselined design.

Downstream
- SWE.4 unit verification must cover modified units.
- SWE.5 integration uses buildable increments and stable interfaces.

## Exit criteria
- Code reviewed and merged with review evidence.
- CI build evidence referenced.
- Traceability and change references present.
