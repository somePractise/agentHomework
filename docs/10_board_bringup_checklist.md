# Board Bring-Up Checklist (TC377 TriBoard)

This checklist enumerates everything required to run the AUTOSAR demo on the HITEX KIT_A2G_TC377_5V_TRB_S.
Status values: Done, Partial, Pending.

## 1) Toolchain and Build
- TriCore toolchain installed (HighTec or Tasking): Pending
- CMake toolchain files for HighTec/Tasking: Done (templates added)
- Host build (MSYS2 UCRT64) for unit tests: Done
- Linker script for TC377 memory map: Partial (template added)
- Startup code (reset + init) for TriCore: Partial (template added)
- Interrupt/exception vector setup: Partial (template added)

## 2) Flashing and Debug
- JTAG/DAP connection validated (UDE or Lauterbach): Pending
- Flash programming script or IDE project: Pending
- Debug symbols and map file generation: Pending

## 3) Clock and Power
- PLL and clock tree config in Mcu driver: Partial
- Power mode entry/exit sequences (sleep/stop): Partial
- External 20 MHz crystal config verified: Pending

## 4) Pinmux and Board Wiring
- CAN0 pins P20.7/P20.8 configured for CAN: Partial
- CAN1 pins P23.0/P23.1 configured for CAN: Partial
- Optional CAN0 routing via R303/R304: Pending (if used)
- LED pins configured as GPIO/PWM: Partial
- Button pin P33.11 configured as input: Partial
- ADC pins configured as analog: Partial

## 5) CAN-FD Stack
- MCAL Can configured for CAN-FD timings: Partial
- CanIf/CanSM/Com routing configuration: Done
- CAN transceiver power/standby control (if needed): Pending
- Bus termination present (external 120 ohm): Pending

## 6) ADC, PWM, DMA, DIO Demos
- VADC group/channel configuration for temp/vbatt: Pending
- GTM TOM/ATOM setup for PWM: Pending
- DMA channel routing (if real DMA used): Pending
- DIO toggling demo: Done

## 7) OS and Scheduling
- OS tick source (STM/CCU6) configured: Pending
- Interrupt priorities and vector mapping: Pending
- Multicore task mapping configured: Done

## 8) AUTOSAR BSW Integration
- EcuM startup order: Done
- BswM rules and mode handling: Partial
- ComM/CanSM mode transitions: Partial
- Det/Dem/WdgM stubs to production: Pending

## 9) RTE / ASW
- RTE MVP signal mapping: Done
- ASW integration with RTE: Done
- Additional SWCs (if needed): Pending

## 10) Validation
- Unit tests pass on host: Done
- Integration tests on target: Pending
- CAN-FD bus verification: Pending
- ADC/PWM signal verification: Pending

## 11) Documentation / Compliance
- ASPICE evidence set generated: Done
- Review records signed: Pending

See docs/11_target_build_setup.md and target/tc377/README.md for next steps.
