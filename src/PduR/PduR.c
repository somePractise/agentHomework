/**
 * @file PduR.c
 * @brief PDU Router - Implementation
 * @details AUTOSAR SWS R24-11 compliant
 * @module PduR
 */

#include "PduR.h"
#include "PduR_Cfg.h"
#include "Det.h"
#include "Com.h"
#include "CanIf.h"
#include "CanNm.h"
#include "CanTp.h"
#include "PduR_Routing.h"

static boolean PduR_Initialized = FALSE;
static const PduR_ConfigType* PduR_ConfigPtr = NULL_PTR;
static uint8 PduR_TpRxBuffer[PDUR_MAX_PDU_COUNT][PDUR_TP_BUFFER_LENGTH];
static PduLengthType PduR_TpRxLength[PDUR_MAX_PDU_COUNT];
static PduLengthType PduR_TpRxIndex[PDUR_MAX_PDU_COUNT];
static uint8 PduR_TpRxReady[PDUR_MAX_PDU_COUNT];
static uint8 PduR_TpTxBuffer[PDUR_MAX_PDU_COUNT][PDUR_TP_BUFFER_LENGTH];
static PduLengthType PduR_TpTxLength[PDUR_MAX_PDU_COUNT];
static PduLengthType PduR_TpTxIndex[PDUR_MAX_PDU_COUNT];

void PduR_Init(const PduR_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_INIT_API_ID, PDUR_E_PARAM_POINTER);
        return;
    }

    PduR_ConfigPtr = ConfigPtr;
    for (uint8 i = 0u; i < PDUR_MAX_PDU_COUNT; i++) {
        PduR_TpRxLength[i] = 0u;
        PduR_TpRxIndex[i] = 0u;
        PduR_TpRxReady[i] = 0u;
        PduR_TpTxLength[i] = 0u;
        PduR_TpTxIndex[i] = 0u;
    }
    PduR_Initialized = TRUE;
    /* initialize routing helper */
    PduR_Routing_Init(ConfigPtr);
}

Std_ReturnType PduR_Transmit(
    PduIdType TxPduId,
    const PduInfoType* PduInfoPtr
)
{
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TRANSMIT_API_ID, PDUR_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (PduR_Initialized == FALSE) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TRANSMIT_API_ID, PDUR_E_UNINIT);
        return E_NOT_OK;
    }

    return PduR_Routing_Transmit(TxPduId, PduInfoPtr);
}

void PduR_CanIfRxIndication(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr
)
{
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANIF_RX_INDICATION_API_ID, PDUR_E_PARAM_POINTER);
        return;
    }

    if (PduR_Initialized == FALSE) {
        return;
    }

    PduR_Routing_RxIndication(RxPduId, PduInfoPtr);
}

void PduR_CanIfTxConfirmation(
    PduIdType TxPduId,
    Std_ReturnType result
)
{
    if (PduR_Initialized == FALSE) {
        return;
    }

    PduR_Routing_TxConfirmation(TxPduId, result);
}

void PduR_ComRxIndication(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr
)
{
    if (PduR_Initialized == FALSE) {
        return;
    }

    Com_RxIndication(RxPduId, PduInfoPtr);
}

void PduR_ComTxConfirmation(
    PduIdType TxPduId,
    Std_ReturnType result
)
{
    if (PduR_Initialized == FALSE) {
        return;
    }

    Com_TxConfirmation(TxPduId, result);
}

BufReq_ReturnType PduR_CanTpStartOfReception(
    PduIdType RxPduId,
    const PduInfoType* info,
    PduLengthType TpSduLength,
    PduLengthType* bufferSizePtr
)
{
    (void)info;

    if (bufferSizePtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_START_OF_RECEPTION_API_ID, PDUR_E_PARAM_POINTER);
        return BUFREQ_NOT_OK;
    }

    if (PduR_Initialized == FALSE) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_START_OF_RECEPTION_API_ID, PDUR_E_UNINIT);
        return BUFREQ_NOT_OK;
    }

    if (RxPduId >= PDUR_MAX_PDU_COUNT) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_START_OF_RECEPTION_API_ID, PDUR_E_PARAM_PDU_ID);
        return BUFREQ_NOT_OK;
    }
    if (PduR_ConfigPtr != NULL_PTR &&
        PduR_ConfigPtr->RoutingPaths[RxPduId].UpperLayer != PDUR_UPPER_CANTP) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_START_OF_RECEPTION_API_ID, PDUR_E_PARAM_PDU_ID);
        return BUFREQ_NOT_OK;
    }

    if (TpSduLength > PDUR_TP_BUFFER_LENGTH) {
        *bufferSizePtr = 0u;
        return BUFREQ_OVFL;
    }

    PduR_TpRxLength[RxPduId] = TpSduLength;
    PduR_TpRxIndex[RxPduId] = 0u;
    PduR_TpRxReady[RxPduId] = 0u;
    *bufferSizePtr = (PduLengthType)(PDUR_TP_BUFFER_LENGTH - PduR_TpRxIndex[RxPduId]);
    return BUFREQ_OK;
}

BufReq_ReturnType PduR_CanTpCopyRxData(
    PduIdType RxPduId,
    const PduInfoType* info,
    PduLengthType* bufferSizePtr
)
{
    if (info == NULL_PTR || info->SduDataPtr == NULL_PTR || bufferSizePtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_RX_DATA_API_ID, PDUR_E_PARAM_POINTER);
        return BUFREQ_NOT_OK;
    }

    if (PduR_Initialized == FALSE) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_RX_DATA_API_ID, PDUR_E_UNINIT);
        return BUFREQ_NOT_OK;
    }

    if (RxPduId >= PDUR_MAX_PDU_COUNT) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_RX_DATA_API_ID, PDUR_E_PARAM_PDU_ID);
        return BUFREQ_NOT_OK;
    }
    if (PduR_ConfigPtr != NULL_PTR &&
        PduR_ConfigPtr->RoutingPaths[RxPduId].UpperLayer != PDUR_UPPER_CANTP) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_RX_DATA_API_ID, PDUR_E_PARAM_PDU_ID);
        return BUFREQ_NOT_OK;
    }

    PduLengthType remaining = (PduLengthType)(PDUR_TP_BUFFER_LENGTH - PduR_TpRxIndex[RxPduId]);
    if (info->SduLength > remaining) {
        *bufferSizePtr = 0u;
        return BUFREQ_OVFL;
    }

    for (PduLengthType i = 0u; i < info->SduLength; i++) {
        PduR_TpRxBuffer[RxPduId][PduR_TpRxIndex[RxPduId] + i] = info->SduDataPtr[i];
    }

    PduR_TpRxIndex[RxPduId] = (PduLengthType)(PduR_TpRxIndex[RxPduId] + info->SduLength);
    *bufferSizePtr = (PduLengthType)(PDUR_TP_BUFFER_LENGTH - PduR_TpRxIndex[RxPduId]);
    return BUFREQ_OK;
}

BufReq_ReturnType PduR_CanTpCopyTxData(
    PduIdType TxPduId,
    PduInfoType* info,
    PduLengthType* availableDataPtr
)
{
    if (info == NULL_PTR || availableDataPtr == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_TX_DATA_API_ID, PDUR_E_PARAM_POINTER);
        return BUFREQ_NOT_OK;
    }

    if (PduR_Initialized == FALSE) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_TX_DATA_API_ID, PDUR_E_UNINIT);
        return BUFREQ_NOT_OK;
    }

    if (TxPduId >= PDUR_MAX_PDU_COUNT) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_TX_DATA_API_ID, PDUR_E_PARAM_PDU_ID);
        return BUFREQ_NOT_OK;
    }
    if (PduR_ConfigPtr != NULL_PTR &&
        PduR_ConfigPtr->RoutingPaths[TxPduId].UpperLayer != PDUR_UPPER_CANTP) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_CANTP_COPY_TX_DATA_API_ID, PDUR_E_PARAM_PDU_ID);
        return BUFREQ_NOT_OK;
    }

    if (PduR_TpTxLength[TxPduId] == 0u) {
        *availableDataPtr = 0u;
        return BUFREQ_NOT_OK;
    }

    PduLengthType remaining = (PduLengthType)(PduR_TpTxLength[TxPduId] - PduR_TpTxIndex[TxPduId]);
    PduLengthType to_copy = (info->SduLength < remaining) ? info->SduLength : remaining;
    if (info->SduDataPtr != NULL_PTR) {
        for (PduLengthType i = 0u; i < to_copy; i++) {
            info->SduDataPtr[i] = PduR_TpTxBuffer[TxPduId][PduR_TpTxIndex[TxPduId] + i];
        }
    }
    PduR_TpTxIndex[TxPduId] = (PduLengthType)(PduR_TpTxIndex[TxPduId] + to_copy);
    *availableDataPtr = (PduLengthType)(PduR_TpTxLength[TxPduId] - PduR_TpTxIndex[TxPduId]);
    info->SduLength = (uint16)to_copy;
    return BUFREQ_OK;
}

void PduR_CanTpRxIndication(PduIdType RxPduId, Std_ReturnType result)
{
    if (PduR_Initialized == FALSE) {
        return;
    }
    if (RxPduId >= PDUR_MAX_PDU_COUNT) {
        return;
    }
    if (PduR_ConfigPtr != NULL_PTR &&
        PduR_ConfigPtr->RoutingPaths[RxPduId].UpperLayer != PDUR_UPPER_CANTP) {
        return;
    }
    PduR_TpRxIndex[RxPduId] = 0u;
    if (result == E_OK) {
        PduR_TpRxReady[RxPduId] = 1u;
    } else {
        PduR_TpRxReady[RxPduId] = 0u;
        PduR_TpRxLength[RxPduId] = 0u;
    }
}

void PduR_CanTpTxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    (void)result;
    if (PduR_Initialized == FALSE) {
        return;
    }
    if (TxPduId >= PDUR_MAX_PDU_COUNT) {
        return;
    }
    if (PduR_ConfigPtr != NULL_PTR &&
        PduR_ConfigPtr->RoutingPaths[TxPduId].UpperLayer != PDUR_UPPER_CANTP) {
        return;
    }
    PduR_TpTxIndex[TxPduId] = 0u;
    PduR_TpTxLength[TxPduId] = 0u;
}

Std_ReturnType PduR_TpTransmit(
    PduIdType TxPduId,
    const uint8* data,
    PduLengthType length
)
{
    if (data == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_TRANSMIT_API_ID, PDUR_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (PduR_Initialized == FALSE) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_TRANSMIT_API_ID, PDUR_E_UNINIT);
        return E_NOT_OK;
    }

    if (TxPduId >= PDUR_MAX_PDU_COUNT) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_TRANSMIT_API_ID, PDUR_E_PARAM_PDU_ID);
        return E_NOT_OK;
    }

    if (PduR_ConfigPtr != NULL_PTR &&
        PduR_ConfigPtr->RoutingPaths[TxPduId].UpperLayer != PDUR_UPPER_CANTP) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_TRANSMIT_API_ID, PDUR_E_PARAM_PDU_ID);
        return E_NOT_OK;
    }

    if (length == 0u || length > PDUR_TP_BUFFER_LENGTH) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_TRANSMIT_API_ID, PDUR_E_PARAM_PDU_ID);
        return E_NOT_OK;
    }

    for (PduLengthType i = 0u; i < length; i++) {
        PduR_TpTxBuffer[TxPduId][i] = data[i];
    }
    PduR_TpTxLength[TxPduId] = length;
    PduR_TpTxIndex[TxPduId] = 0u;

    PduInfoType pduInfo;
    pduInfo.SduDataPtr = NULL_PTR;
    pduInfo.SduLength = (uint16)length;
    pduInfo.MetaDataPtr = NULL_PTR;

    if (CanTp_Transmit(TxPduId, &pduInfo) != E_OK) {
        PduR_TpTxLength[TxPduId] = 0u;
        return E_NOT_OK;
    }

    return E_OK;
}

Std_ReturnType PduR_TpReceive(
    PduIdType RxPduId,
    uint8* data,
    PduLengthType* length
)
{
    if (data == NULL_PTR || length == NULL_PTR) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_RECEIVE_API_ID, PDUR_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (PduR_Initialized == FALSE) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_RECEIVE_API_ID, PDUR_E_UNINIT);
        return E_NOT_OK;
    }

    if (RxPduId >= PDUR_MAX_PDU_COUNT) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_RECEIVE_API_ID, PDUR_E_PARAM_PDU_ID);
        return E_NOT_OK;
    }

    if (PduR_ConfigPtr != NULL_PTR &&
        PduR_ConfigPtr->RoutingPaths[RxPduId].UpperLayer != PDUR_UPPER_CANTP) {
        Det_ReportError(PDUR_MODULE_ID, 0u, PDUR_TP_RECEIVE_API_ID, PDUR_E_PARAM_PDU_ID);
        return E_NOT_OK;
    }

    if (PduR_TpRxReady[RxPduId] == 0u) {
        return E_NOT_OK;
    }

    if (*length < PduR_TpRxLength[RxPduId]) {
        *length = PduR_TpRxLength[RxPduId];
        return E_NOT_OK;
    }

    for (PduLengthType i = 0u; i < PduR_TpRxLength[RxPduId]; i++) {
        data[i] = PduR_TpRxBuffer[RxPduId][i];
    }
    *length = PduR_TpRxLength[RxPduId];
    PduR_TpRxReady[RxPduId] = 0u;
    PduR_TpRxLength[RxPduId] = 0u;
    return E_OK;
}
