**Can SWS Trace**

- **Module**: Can (MCAL TC3xx)
- **Revision / SWS**: R24-11 (ASIL D target)
- **Purpose**: Trace of implementation decisions and required behaviors for safety analysis and verification.

- **Initialization**: `Can_Init()` validates `ConfigPtr`, reports `CAN_E_PARAM_POINTER` via DET when NULL, configures each controller with `Can_ConfigureController()` and sets per-controller state to `CAN_CS_STOPPED` on success. Failure sets `CAN_CS_UNINIT` and reports `CAN_E_UNINIT`.

- **Controller Mode Transitions**: `Can_SetControllerMode()` enforces allowed transitions: STOPPED<->STARTED and STOPPED->SLEEP. Mode indications are reported via registered `Can_ControllerModeIndicationCallback()`.

- **Error Handling & Diagnostics**:
	- `Can_GetControllerErrorState()` reads node status (`NSR.B.BOFF`) and `ECR` counters to return `CAN_ERRORSTATE_BUSOFF`, `CAN_ERRORSTATE_PASSIVE`, or `CAN_ERRORSTATE_ACTIVE`.
	- All API parameter checks call `Det_ReportError()` for invalid pointers, controller IDs, or uninitialized driver state.

- **Bus-Off Detection and Recovery**:
	- Bus-off is detected by the controller hardware (`NSR.B.BOFF`) and dispatched from `Can_IsrHandler()` when `NSR.ALERT`/`NSR.BOFF` are set. The driver invokes the registered `Can_ControllerBusOffCallback()` immediately.
	- Recovery in this implementation is host-driven: clearing the bus-off condition is simulated by clearing `NSR.B.BOFF` and `ECR` (error counters). Upper layers must perform EcuM / CAN state recovery and re-initialize or restart the controller as required by system safety policy. The driver exposes `Can_GetControllerErrorState()` to verify recovery.

- **Transmission Behavior**:
	- `Can_Write()` validates `PduPtr`, controller state, HTH mapping and message-object readiness; busy MOs cause `E_NOT_OK` to be returned. Data is copied to internal per-controller `Can_TxData[]` and to the message object registers; transmit requests are flagged by setting `MOCTR = CAN_MOCTR_SET_TXRQ`.
	- When the hardware indicates transmit completion (`NSR.TXOK`), `Can_IsrHandler()` calls registered `Can_TxConfirmationCallback()` for pending PDU handles and clears internal pending flags.

- **Reception Behavior**:
	- When a message object signals new data (`MOSTAT.NEWDAT`) and the node `NSR.RXOK` is set, `Can_IsrHandler()` copies data to `Can_RxData[]`, builds a `Can_HwType` mailbox descriptor and invokes `Can_RxIndicationCallback()`.

- **Wake-up Handling**:
	- Wake-up is signalled by the node `NSR.B.WUPD` bit. `Can_CheckWakeup()` clears `WUPD` and returns TRUE when set. Upper layers (EcuM) are expected to call `Can_CheckWakeup()` during wake-up detection handling.

- **ASIL D Considerations / Safety Notes**:
	- All DET calls are in place for API misuse; system integrators must provide a compatible `Det_ReportError()` implementation that conforms to project safety processes.
	- Bus-off is a safety-critical event: the implementation raises the bus-off callback synchronously from ISR context; the upper layer must perform timely isolation and recovery actions (e.g., stop application transmissions, notify BSW modules, request ECU reset if required by ASIL policy).
	- The driver provides `Can_GetControllerErrorState()` and error counters via `Can_GetControllerRxErrorCounter()` / `Can_GetControllerTxErrorCounter()` for diagnostics and safety monitors.

- **Test / Simulation Hooks**:
	- For host-unit testing (`MCAL_HOST_TEST`) the implementation exposes `Can_HalNodes[]` and `Can_HalMos[][]` and provides `Can_Sim_*` helpers that allow injection of RX frames, generation of TX completion, bus-off and wake-up events. These hooks are for test only and must not be enabled in production builds.

- **Traceability**: Implementation functions referenced above (e.g., `Can_Init`, `Can_Write`, `Can_IsrHandler`, `Can_CheckWakeup`, `Can_GetControllerErrorState`) map to SWS requirements for initialization, controller control, TX/RX, error reporting and wake-up behavior per R24-11.

# AUTOSAR Can SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: CAN driver, initialization, transmit/receive, error handling, bus-off recovery.

Current refs
- MCAL: `mcal/TC3xx/` and `src/Can` (workspace drivers)

Initial gaps
- Hardware-specific integration tests, detailed error-recovery and bus-off handling for ASIL D.

Next tasks
- Produce trace matrix, add unit and SIL tests simulating bus errors, and implement recovery logic.
