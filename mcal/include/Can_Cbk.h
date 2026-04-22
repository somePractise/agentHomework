/**
 * @file Can_Cbk.h
 * @brief CAN driver → upper-layer callback seam (AUTOSAR Classic R24-11).
 *
 * Single source of truth for the callbacks the CAN driver invokes on CanIf.
 * The CAN driver (e.g. mcal/TC3xx/Can/Can_iLLD_Adapter.c) includes this header
 * to declare the callbacks; CanIf includes it to ensure its definitions match.
 * No forward externs, no drift between caller and callee.
 *
 * R24-11 behavioural change (vs. pre-R24-11 Classic AUTOSAR):
 *   Older revisions registered callbacks at runtime via
 *   `Can_RegisterCallbacks()`. R24-11 deletes that API: the callbacks
 *   declared here are called directly by the CAN driver, and the linker
 *   resolves them against CanIf (or a host-test stub). No registration step,
 *   no function-pointer indirection, no runtime mismatch between the
 *   expected and installed callback signatures.
 *
 * Normative references (R24-11 SWS_CANIF):
 *   CanIf_RxIndication             — SWS_CANIF_00006  (Mailbox + PduInfo)
 *   CanIf_TxConfirmation           — SWS_CANIF_00007
 *   CanIf_ControllerBusOff         — SWS_CANIF_00020
 *   CanIf_ControllerModeIndication — SWS_CANIF_00699  (Can_ControllerStateType)
 *
 * Design rules (ADR-001):
 *   - Only Std_Types / Can_Arch / PduR types cross this boundary.
 *   - No iLLD types, no CanIf-internal types.
 */

#ifndef CAN_CBK_H
#define CAN_CBK_H

#include "Can_Arch.h"     /* Can_HwType, Can_ControllerStateType, PduIdType */
#include "PduR_Types.h"   /* PduInfoType                                    */

/**
 * @brief CAN frame received — upper layer processes the PDU.
 * @param Mailbox     Rx hardware descriptor (CanId, Hoh, ControllerId).
 * @param PduInfoPtr  Received payload (SduDataPtr + SduLength).
 * @details SWS_CANIF_00006 / R24-11.
 */
void CanIf_RxIndication(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr);

/**
 * @brief Transmit complete — ack the previously queued Tx PDU.
 * @param CanTxPduId  Software PDU handle echoed from Can_Write().
 * @details SWS_CANIF_00007.
 */
void CanIf_TxConfirmation(PduIdType CanTxPduId);

/**
 * @brief Bus-off notification from the CAN controller.
 * @param ControllerId  Controller index that entered bus-off.
 * @details SWS_CANIF_00020.
 */
void CanIf_ControllerBusOff(uint8 ControllerId);

/**
 * @brief Controller state transition acknowledgement.
 * @param ControllerId   Controller index whose mode changed.
 * @param ControllerMode New state (CAN_CS_UNINIT / STOPPED / STARTED / SLEEP).
 * @details SWS_CANIF_00699. The parameter type is Can_ControllerStateType
 *          per R24-11 (it is NOT CanIf_ControllerModeType — CanIf performs
 *          the mapping internally).
 */
void CanIf_ControllerModeIndication(uint8 ControllerId,
                                    Can_ControllerStateType ControllerMode);

#endif /* CAN_CBK_H */
