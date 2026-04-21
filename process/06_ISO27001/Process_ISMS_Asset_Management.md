# Process: ISMS Asset Management & Classification

## Purpose
Maintain an asset register and classification suitable for security controls and audit evidence.

## Roles
- Accountable: ISMS Owner
- Responsible: Asset owners

## Entry criteria
- A new tool/system/dataset/credential is introduced or periodic review is due.

## Inputs
- Known tools/systems/environments and data sets
- Classification method and control expectations

## Outputs
- Asset register

## Evidence
- `Template_Asset_Register.md`

## When to perform
- At onboarding of new tools/systems/data sets and on periodic review.

## Activities
1. Identify assets
	 - Responsible / Accountable: Asset owners / ISMS Owner
	 - Steps (how to)
		 - Identify tools, repositories, environments, data sets, and credentials.
		 - Ensure each asset has a unique identifier.
	 - Inputs: environment/tool inventory
	 - Outputs: asset entries (draft)
	 - Verification: completeness check against onboarding triggers
	 - Evidence: `Template_Asset_Register.md`
	 - Decision points: include/exclude assets in register scope

2. Classify assets
	 - Responsible / Accountable: Asset owners / ISMS Owner
	 - Steps (how to)
		 - Apply confidentiality/integrity/availability classification.
		 - Record rationale and handling expectations.
	 - Inputs: classification method
	 - Outputs: classified asset entries
	 - Verification: spot-check for consistent classification
	 - Evidence: asset register entries
	 - Decision points: adjust classification

3. Assign ownership and control expectations
	 - Responsible / Accountable: ISMS Owner / ISMS Owner
	 - Steps (how to)
		 - Ensure each asset has an owner and required controls.
		 - Define required evidence expectations (access reviews, logging, backups as applicable).
	 - Inputs: asset register
	 - Outputs: ownership and control expectations
	 - Verification: owner acceptance
	 - Evidence: asset register entries
	 - Decision points: accept ownership/control assignments

4. Maintain and review
	 - Responsible / Accountable: Asset owners / ISMS Owner
	 - Steps (how to)
		 - Keep register current; perform periodic review.
		 - Retire or update assets with rationale.
	 - Inputs: asset register
	 - Outputs: updated asset register
	 - Verification: review cadence evidence exists
	 - Evidence: updated register and review notes
	 - Decision points: keep/update/retire

## Exit criteria
- Asset register is current with owners and classifications.
