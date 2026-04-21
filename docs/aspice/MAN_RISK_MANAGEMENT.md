# Risk Management (MAN.5)

## Method
- Identify, assess, and track risks per milestone
- Severity and probability are rated Low/Medium/High
- Mitigations are tracked in the risk log

## Risk Log
| ID | Risk | Impact | Probability | Mitigation | Owner | Status |
| --- | --- | --- | --- | --- | --- | --- |
| R1 | Toolchain not available on target environment | High | Medium | Provide setup scripts, document expected compiler and generator | Integrator | Open |
| R2 | CAN-FD register mapping differs from silicon | High | Medium | Align with Infineon iLLD references and validate on board | MCAL | Open |
| R3 | Multicore OS behavior deviates from SWS | Medium | Medium | Run task activation tests and review OS APIs | Architect | Open |
| R4 | RTE MVP too limited for integration | Medium | Medium | Add required ports and signal mapping incrementally | BSW | Open |
| R5 | Hardware pin routing mismatch | Medium | Low | Validate against TriBoard manual and update Board.h | MCAL | Open |

## Review Cadence
- Weekly risk review during integration
- Update CHANGE_LOG.md on status changes
