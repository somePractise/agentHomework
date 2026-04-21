/**
 * @file PduR_Routing.c
 * @brief PDU Router - Routing helper implementation (skeleton)
 */

/*
 * Routing helper implementation - consume configuration and route PDUs
 */

#include "PduR_Routing.h"
#include "PduR.h"
#include "Det.h"
#include "CanIf.h"
#include "Com.h"
#include "CanNm.h"
#include "CanTp.h"

/* Keep a pointer to configuration for future routing lookups */
static const PduR_ConfigType* PduR_ConfigPtr = NULL;

void PduR_Routing_Init(const PduR_ConfigType* ConfigPtr)
{
    PduR_ConfigPtr = ConfigPtr;
}

Std_ReturnType PduR_Routing_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr)
{
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TRANSMIT_API_ID, PDUR_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    if (PduR_ConfigPtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TRANSMIT_API_ID, PDUR_E_UNINIT);
        return E_NOT_OK;
    }
    if (TxPduId >= PduR_ConfigPtr->RoutingPathSize) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TRANSMIT_API_ID, PDUR_E_PARAM_PDU_ID);
        return E_NOT_OK;
    }

    const PduR_RoutingPathType* path = &PduR_ConfigPtr->RoutingPaths[TxPduId];
    /* For our simplified model the lower layer is CanIf */
    return CanIf_Transmit(path->LowerLayerPduId, PduInfoPtr);
}

void PduR_Routing_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANIF_RX_INDICATION_API_ID, PDUR_E_PARAM_POINTER);
        return;
    }
    if (PduR_ConfigPtr == NULL_PTR) {
        return;
    }
    if (RxPduId >= PduR_ConfigPtr->RoutingPathSize) {
        return;
    }

    const PduR_RoutingPathType* path = &PduR_ConfigPtr->RoutingPaths[RxPduId];
    switch (path->UpperLayer) {
        case PDUR_UPPER_COM:
            PduR_ComRxIndication(path->UpperLayerPduId, PduInfoPtr);
            break;
        case PDUR_UPPER_CANNM:
            CanNm_RxIndication(path->UpperLayerPduId, PduInfoPtr);
            break;
        case PDUR_UPPER_CANTP:
            CanTp_RxIndication(path->UpperLayerPduId, PduInfoPtr);
            break;
        default:
            /* Unknown upper layer - drop */
            break;
    }
}

void PduR_Routing_TxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    if (PduR_ConfigPtr == NULL_PTR) {
        return;
    }
    if (TxPduId >= PduR_ConfigPtr->RoutingPathSize) {
        return;
    }
    const PduR_RoutingPathType* path = &PduR_ConfigPtr->RoutingPaths[TxPduId];
    switch (path->UpperLayer) {
        case PDUR_UPPER_COM:
            PduR_ComTxConfirmation(path->UpperLayerPduId, result);
            break;
        case PDUR_UPPER_CANNM:
            CanNm_TxConfirmation(path->UpperLayerPduId, result);
            break;
        case PDUR_UPPER_CANTP:
            CanTp_TxConfirmation(path->UpperLayerPduId, result);
            break;
        default:
            break;
    }
}
