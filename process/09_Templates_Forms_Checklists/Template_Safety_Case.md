# Template: Safety Case (ISO 26262)

## Purpose
Provide a structured functional safety argument (claims + evidence references) supporting release decisions for the item/system.

## Header
- Project / Item:
- Version / Baseline ID:
- Target ASIL (if applicable):
- Safety Manager (Accountable):
- Prepared by:
- Date:

## 1. Scope and assumptions
- Item boundary reference:
- Operational situations reference:
- Assumptions/constraints (incl. dependencies on external systems / driver / service):

## 2. Safety goals and top-level claims
- Safety goals reference (from HARA):
- Top-level claim: The item/system is acceptably safe for the intended use within the stated assumptions.

## 3. Argument structure (claims → sub-claims)
### 3.1 Safety lifecycle completeness
- Claim: Required ISO 26262 lifecycle work products exist and are baselined.
- Evidence references:
  - Safety plan + tailoring:
  - Item definition:
  - HARA:
  - FSC:
  - System safety requirements (SSR):
  - Technical safety concept (TSC):
  - HW safety requirements/architecture:
  - SW safety requirements:
  - SW safety architecture/mechanisms:

### 3.2 Requirements and traceability
- Claim: Safety requirements are correct, complete, and traced end-to-end.
- Evidence references:
  - Trace links (safety goals → FSC → SSR → TSC → HW/SW safety requirements → verification):
  - Requirements/architecture review records:

### 3.3 Verification and validation
- Claim: Verification demonstrates safety requirements are satisfied and deviations are dispositioned.
- Evidence references:
  - Verification strategy/plan references:
  - Test reports and results:
  - Defect/problem dispositions:

### 3.4 Safety analyses (as tailored)
- Claim: Required safety analyses are performed and support the architecture.
- Evidence references:
  - FTA (if applicable):
  - FMEDA (if applicable):
  - DFA / dependent failure analysis (if applicable):

### 3.5 Confirmation measures / independence
- Claim: Confirmation reviews and required independence measures were performed.
- Evidence references:
  - Confirmation review records:
  - Functional Safety Assessment report (if applicable):

### 3.6 Tool and software confidence (as tailored)
- Claim: Tools that can impact safety outcomes are qualified or justified.
- Evidence references:
  - Tool qualification records / justification:

## 4. Residual risk and acceptances
- Residual risks:
- Risk acceptance decisions (who/when/rationale):

## 5. Release recommendation
- Recommendation (release / conditional / do not release):
- Conditions (if any):

## Sign-off
- Safety Manager (FuSa) approval:
- QA / Independent reviewer (if applicable):
- Project Manager approval:
