## Crypto Software Unit Test (SWUT) Plan

### Scope
Unit tests for the `Crypto` module initialization and basic API contracts.

### Test Targets
- `unit_crypto` (already present in tests/unit/Crypto/CMakeLists.txt)

### Test Cases (initial)
- Init: call `Crypto_Init()` twice and verify idempotence (no crash, consistent state)
- Smoke: basic API call stubs should return deterministic results

### Test Infrastructure
- Replace hardware-backed primitives with deterministic software mocks
- Ensure key material is not required for basic init tests

### Acceptance Criteria
- All unit tests return PASS
- No sensitive key material is written to logs

### TODO
- Add tests for encryption/decryption once APIs exist
- Add negative tests for invalid config and error paths
# Crypto — Software Unit Test Template

Module: Crypto

Test plan (draft):
- Init/shutdown
- Basic encrypt/decrypt flow (stubs)

Traceability
- SRS requirement references:
  - REQ-CRYPTO-001
  - REQ-CRYPTO-002
  - REQ-CRYPTO-003
  - REQ-CRYPTO-004
  - REQ-CRYPTO-005
  - REQ-CRYPTO-006
  - REQ-CRYPTO-007
  - REQ-CRYPTO-008

REQ-linked Test Cases
- Each requirement has at least one explicit TC entry.

- TC-CRYPTO-001: Verify REQ-CRYPTO-001 behavior.
- TC-CRYPTO-002: Verify REQ-CRYPTO-002 behavior.
- TC-CRYPTO-003: Verify REQ-CRYPTO-003 behavior.
- TC-CRYPTO-004: Verify REQ-CRYPTO-004 behavior.
- TC-CRYPTO-005: Verify REQ-CRYPTO-005 behavior.
- TC-CRYPTO-006: Verify REQ-CRYPTO-006 behavior.
- TC-CRYPTO-007: Verify REQ-CRYPTO-007 behavior.
- TC-CRYPTO-008: Verify REQ-CRYPTO-008 behavior.
