/* Minimal CanIf implementation for unit tests
 * - routing: maps CanIf PDU id to upper layer PduId via config
 * - Transmit: validates length and forwards to Can driver
 * - TxConfirmation: called by Can driver and forwards confirmation to PduR
 */

#include "CanIf.h"
#include "../Can/Can.h"
#include "../PduR/PduR.h"

static const CanIf_ConfigType* CanIf_ConfigPtr = (const CanIf_ConfigType*)NULL_PTR;

Std_ReturnType CanIf_Init(const CanIf_ConfigType* config)
{
    if (config == (const CanIf_ConfigType*)NULL_PTR) {
        return E_NOT_OK;
    }
    CanIf_ConfigPtr = config;
    return E_OK;
}

Std_ReturnType CanIf_Transmit(CanIf_PduIdType CanIfPduId, const PduInfoType* PduInfoPtr)
{
    if (CanIf_ConfigPtr == (const CanIf_ConfigType*)NULL_PTR || PduInfoPtr == (PduInfoType*)NULL_PTR) {
        return E_NOT_OK;
    }

    if (CanIfPduId >= CanIf_ConfigPtr->CanIfPduCount) {
        return E_NOT_OK;
    }

    uint32 cfgLen = CanIf_ConfigPtr->PduLength ? CanIf_ConfigPtr->PduLength[CanIfPduId] : 0u;
    if (PduInfoPtr->SduLength > cfgLen) {
        /* length mismatch */
        return E_NOT_OK;
    }

    /* forward to lower layer Can driver */
    return Can_Transmit(CanIfPduId, PduInfoPtr);
}

void CanIf_TxConfirmation(CanIf_PduIdType CanIfPduId)
{
    if (CanIf_ConfigPtr == (const CanIf_ConfigType*)NULL_PTR) {
        return;
    }
    if (CanIfPduId >= CanIf_ConfigPtr->CanIfPduCount) {
        return;
    }

    if (CanIf_ConfigPtr->RouteToPdu != (const PduIdType*)NULL_PTR) {
        PduIdType upper = CanIf_ConfigPtr->RouteToPdu[CanIfPduId];
        PduR_TxConfirmation(upper);
    }
}
