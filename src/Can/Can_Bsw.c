/**
 * @file Can_Bsw.c
 * @brief BSW-level CAN module skeleton implementation
 *
 * This is a lightweight skeleton that demonstrates the BSW wrapper
 * responsibilities. It intentionally contains TODO markers and minimal
 * behavior to act as a scaffolding for a full AUTOSAR SWS-compliant
 * implementation.
 */

#include "Can_Bsw.h"
#include "Det.h"
#include <string.h>

/* Local state */
static boolean CanBsw_Initialized = FALSE;
static const Can_ConfigType* CanBsw_ConfigPtr = NULL_PTR;

/* Callback storage */
static Can_RxIndicationCallbackType CanBsw_RxCb = NULL_PTR;
static Can_TxConfirmationCallbackType CanBsw_TxCb = NULL_PTR;
static Can_ControllerBusOffCallbackType CanBsw_BusOffCb = NULL_PTR;
static Can_ControllerModeIndicationCallbackType CanBsw_ModeCb = NULL_PTR;

void Can_BSW_Init(const Can_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_INIT_API_ID, CAN_E_PARAM_POINTER);
        return;
    }

    /* Save pointer for BSW use. Real implementation shall configure
     * controllers, Hw objects, and notify MCAL as required. */
    CanBsw_ConfigPtr = ConfigPtr;
    CanBsw_Initialized = TRUE;

    /* TODO: initialize MCAL layer or map to MCAL functions here */
}

void Can_BSW_RegisterCallbacks(
    Can_RxIndicationCallbackType RxIndicationCallback,
    Can_TxConfirmationCallbackType TxConfirmationCallback,
    Can_ControllerBusOffCallbackType ControllerBusOffCallback,
    Can_ControllerModeIndicationCallbackType ControllerModeIndicationCallback
)
{
    /* Store BSW callbacks; upper-layers register these with BSW
     * which then should register with MCAL (not yet implemented). */
    CanBsw_RxCb = RxIndicationCallback;
    CanBsw_TxCb = TxConfirmationCallback;
    CanBsw_BusOffCb = ControllerBusOffCallback;
    CanBsw_ModeCb = ControllerModeIndicationCallback;

    /* TODO: register with MCAL layer if available */
}

void Can_BSW_IsrHandler(uint8 ControllerId)
{
    /* This skeleton demonstrates a BSW ISR entry point. A full
     * implementation would read MCAL status registers or dispatch
     * notifications into the BSW and to the upper layers. */
    (void)ControllerId;
    /* TODO: wire to MCAL interrupt/ISR handling */
}

/* NOTE: Additional SWS-specified APIs (Can_SetControllerMode, Can_Write,
 * etc.) are implemented in the MCAL driver in this repository. This
 * file provides BSW-level extension hooks and a place to implement
 * BSW-specific checks, DET reporting, and state management.
 */
