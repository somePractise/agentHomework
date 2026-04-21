# SWDD: CryIf (Crypto Interface)

## Purpose
Provide a minimal Software Design Description for the CryIf module (Crypto Interface).

## Responsibilities
- Initialize crypto backend resources.
- Provide encryption and decryption services to upper layers.
- Abstract hardware or library-specific crypto implementations.

## Interfaces
- `CryIf_Init()` - initialize module
- `CryIf_Encrypt(src,dst,len)` - encrypt data
- `CryIf_Decrypt(src,dst,len)` - decrypt data

## Data Types
- `CryIf_Result` - indicates `CRYIF_OK` or `CRYIF_NOT_OK`.

## Design Notes
- Current implementation is a skeleton: encrypt/decrypt are pass-through copies.
- Real implementation must:
  - Integrate with selected crypto driver (MCAL/third-party lib)
  - Manage keys and secure key storage
  - Handle concurrency and reentrancy
  - Provide error mapping and detailed diagnostics

## Error Handling
- APIs return `CRYIF_NOT_OK` on invalid parameters or if not initialized.

## TODO
- Implement crypto backend mapping
- Add configuration and CMake integration
- Add unit tests and integration tests

