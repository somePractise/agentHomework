# System Architecture (SYS.3)

## Overview
The system is a single ECU composed of the AUTOSAR Classic stack, MCAL drivers, and a demo application. Communication uses CAN-FD on CAN0, with optional CAN1 for expansion.

## High-Level Components
- MCU: TC377
- MCAL: Can, Port, Mcu, Dio, Adc, Pwm, Dma
- BSW: EcuM, BswM, Det, CanIf, CanSM, PduR, Com, ComM, Nm/CanNm (stubs), CanTp (stub)
- OS/RTE: Minimal multicore scheduler and RTE MVP signal wrappers
- Application: Demo app using ADC, PWM, DMA, DIO

## Interfaces
- CAN: CanIf <-> Can (MCAL), PduR <-> CanIf, Com <-> PduR
- IO: Adc/Pwm/Dio/Port <-> App
- Mode: EcuM <-> BswM <-> CanSM/ComM

## Deployment
- Core 0: EcuM init, BswM, WdgM
- Core 1: CanSM, ComTx, ComRx
- Core 2: Adc, Pwm, App

## Constraints
- CAN-FD data phase timing is configured via MCAL configuration
- Only CAN is supported for network communication in MVP
