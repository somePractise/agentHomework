# Tailoring Model

## Purpose
Provide deterministic tailoring to select the smallest compliant set of processes, work products, reviews, and evidence based on project risk and criticality.

## Scope
Applies to all projects and all changes. Tailoring outcome must be recorded using `09_Templates_Forms_Checklists/Template_Tailoring_Record.md`.

## Inputs
- Project type (new development / major change / minor change / maintenance)
- Safety relevance (ISO 26262 applicable? target ASIL if known)
- Cybersecurity relevance (ISO/SAE 21434 applicable? exposure level)
- Customer-specific requirements and contractual constraints
- Supplier involvement level

## Tailoring Classes
### Class A — Minor Change
- Examples: bugfix, small enhancement, low-risk refactor
- Minimum set: Change Request + impact assessment, CM updates, verification evidence, release note.

### Class B — Standard Project
- Full requirements → architecture → implementation → verification chain.
- Standard gates 0–5 required.

### Class C — Safety-Relevant
- Class B + ISO 26262 annex deliverables (safety plan, safety requirements linkage, confirmation measures).

### Class D — Cybersecurity-Relevant
- Class B + ISO/SAE 21434 annex deliverables (cyber plan, TARA, CSRs, cybersecurity case/evidence).

### Class E — Safety + Cyber
- Class C + Class D combined; resolve overlaps via integrated evidence model.

## Outputs
- Tailoring record (selected class)
- Required work products list
- Required reviews/gates and evidence

## Verification
- Gate 0 confirms tailoring record completeness.
- QA checks that selected work products exist and are consistent with tailoring.
