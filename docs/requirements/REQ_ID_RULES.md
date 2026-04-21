# Requirement ID Rules

Format
- `REQ-<MOD>-NNN`

Where:
- `<MOD>` is an uppercase module token (e.g., `ECUM`, `CANIF`, `PDUR`).
- `NNN` is a 3-digit sequence starting at `001` per module.

Rules
- IDs are immutable once published.
- If a requirement is removed, mark it as Deprecated and keep the ID.
- Every requirement must include acceptance criteria and at least one verification method (UT/IT/Review/Analysis).
