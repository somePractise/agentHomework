# Software Implementation (SWE.4)

## Implementation Notes
- Coding standard: C11, AUTOSAR naming, defensive parameter checks
- Configuration: generated headers in generated/ and module-specific *_Cfg.* files
- Build: CMakeLists.txt defines autosar_bsw static library and app executable

## Module Status
- EcuM/BswM/CanSM/CanIf/PduR/Com: MVP implemented
- OS/RTE: MVP multicore scheduler and signal wrappers
- MCAL: Can (CAN-FD capable), Port, Mcu, Dio, Adc, Pwm, Dma

## Key Source Locations
- src/EcuM/EcuM.c
- src/CanIf/CanIf.c
- src/Com/Com.c
- mcal/TC3xx/Can/Can.c
- src/Os/Os.c
- src/Rte/Rte.c

## Build Instructions
See BUILD_INSTRUCTIONS.md and README.md
