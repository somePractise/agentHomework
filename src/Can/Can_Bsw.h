/**
 * @file Can_Bsw.h
 * @brief BSW-level CAN module skeleton header (BSW layer)
 * @note This file provides a skeleton BSW wrapper for the CAN module.
 *       Implementations are intentionally minimal and guarded so the
 *       MCAL implementation remains the primary driver unless
 *       `BUILD_BSW_CAN` is enabled for BSW-level development.
 */

#ifndef SRC_CAN_CAN_BSW_H
#define SRC_CAN_CAN_BSW_H

#include "Can.h"
/* Can_Cfg.h deliberately NOT included: it pulls in Can_Arch.h (R24-11 types)
 * which conflicts with the legacy Can.h types used by this skeleton BSW. */

#ifdef __cplusplus
extern "C" {
#endif

/* BSW-level initialization wrapper (skeleton) */
void Can_BSW_Init(const Can_ConfigType* ConfigPtr);

/* BSW-level register callbacks */
void Can_BSW_RegisterCallbacks(
    Can_RxIndicationCallbackType RxIndicationCallback,
    Can_TxConfirmationCallbackType TxConfirmationCallback,
    Can_ControllerBusOffCallbackType ControllerBusOffCallback,
    Can_ControllerModeIndicationCallbackType ControllerModeIndicationCallback
);

/* Simple BSW helper to expose an ISR handler from BSW layer */
void Can_BSW_IsrHandler(uint8 ControllerId);

#ifdef __cplusplus
}
#endif

#endif /* SRC_CAN_CAN_BSW_H */
