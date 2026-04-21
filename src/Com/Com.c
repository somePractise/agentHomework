#include "Com.h"
#include "Com_Cfg.h"
#include "Det.h"
#include "PduR.h"

/* Internal state */
static boolean Com_Initialized = FALSE;
static uint8 Com_SignalBuffers[COM_MAX_SIGNAL_COUNT][COM_MAX_SIGNAL_LENGTH];
static uint8 Com_PduBuffers[COM_MAX_PDU_COUNT][COM_MAX_PDU_LENGTH];
static uint8 Com_PduPending[COM_MAX_PDU_COUNT];
static uint8 Com_PduBusy[COM_MAX_PDU_COUNT];
static uint8 Com_RxPending[COM_MAX_PDU_COUNT];
static uint16 Com_TxTimerMs[COM_MAX_PDU_COUNT];
static uint16 Com_RxTimerMs[COM_MAX_PDU_COUNT];
static uint8 Com_RxTimeout[COM_MAX_PDU_COUNT];
static const Com_ConfigType* Com_ConfigPtr = NULL_PTR;

#ifndef COM_MAINFUNCTION_PERIOD_MS
#define COM_MAINFUNCTION_PERIOD_MS 10u
#endif

static const Com_SignalConfigType* Com_GetSignalConfig(Com_SignalIdType SignalId)
{
    if (Com_ConfigPtr == NULL_PTR) {
        return NULL_PTR;
    }

    for (uint8 i = 0u; i < Com_ConfigPtr->SignalConfigSize; i++) {
        if (Com_ConfigPtr->SignalConfig[i].SignalId == SignalId) {
            return &Com_ConfigPtr->SignalConfig[i];
        }
    }

    return NULL_PTR;
}

/**
 * @brief Initialize Communication module
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: Com_Init
 */
void Com_Init(const Com_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_INIT_API_ID, COM_E_PARAM_POINTER);
        return;
    }

    Com_ConfigPtr = ConfigPtr;
    for (uint8 i = 0u; i < COM_MAX_SIGNAL_COUNT; i++) {
        for (uint8 j = 0u; j < COM_MAX_SIGNAL_LENGTH; j++) {
            Com_SignalBuffers[i][j] = 0u;
        }
    }
    for (uint8 i = 0u; i < COM_MAX_PDU_COUNT; i++) {
        for (uint8 j = 0u; j < COM_MAX_PDU_LENGTH; j++) {
            Com_PduBuffers[i][j] = 0u;
        }
        Com_PduPending[i] = 0u;
        Com_PduBusy[i] = 0u;
        Com_RxPending[i] = 0u;
        Com_TxTimerMs[i] = 0u;
        Com_RxTimerMs[i] = 0u;
        Com_RxTimeout[i] = 0u;
    }

    Com_Initialized = TRUE;
}

/**
 * @brief Send signal
 */
Std_ReturnType Com_SendSignal(
    Com_SignalIdType SignalId,
    const void* SignalDataPtr
)
{
    const Com_SignalConfigType* cfg;
    if (SignalDataPtr == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (Com_Initialized == FALSE) {
        return E_NOT_OK;
    }

    if (Com_ConfigPtr == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_UNINIT);
        return E_NOT_OK;
    }

    if (SignalId >= COM_MAX_SIGNAL_COUNT) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return E_NOT_OK;
    }

    cfg = Com_GetSignalConfig(SignalId);
    if (cfg == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return E_NOT_OK;
    }

    if (cfg->PduId >= Com_ConfigPtr->PduConfigSize) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return E_NOT_OK;
    }

    if ((uint16)(cfg->Offset + cfg->Length) > Com_ConfigPtr->PduConfig[cfg->PduId].Length) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    /*
     * TODO: Signal packing behavior
     * - Current implementation assumes signals are byte-aligned and simply
     *   copies bytes into the PDU buffer. For bit-level signals, differing
     *   endianness, or signals that require masking/shift operations, proper
     *   packing must be implemented here (bit-wise packing, byte-order
     *   handling, and masking according to the signal configuration).
     * - Once packed into the PDU buffer, the PDU is marked pending. The
     *   actual forwarding to PduR is performed by Com_MainFunctionTx which
     *   calls `PduR_Transmit` when the PDU is processed. Optionally one could
     *   invoke `PduR_Transmit` directly here for immediate transmission if the
     *   configuration requires it.
     */

    for (uint8 i = 0u; i < cfg->Length; i++) {
        uint8 value = ((const uint8*)SignalDataPtr)[i];
        Com_SignalBuffers[SignalId][i] = value;
        Com_PduBuffers[cfg->PduId][cfg->Offset + i] = value;
    }

    /* mark PDU for transmission; Com_MainFunctionTx will call PduR_Transmit */
    Com_PduPending[cfg->PduId] = 1u;
    return E_OK;
}

/**
 * @brief Receive signal
 */
void Com_ReceiveSignal(
    Com_SignalIdType SignalId,
    void* SignalDataPtr
)
{
    const Com_SignalConfigType* cfg;

    if (SignalDataPtr == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_POINTER);
        return;
    }

    if (Com_Initialized == FALSE) {
        return;
    }

    if (Com_ConfigPtr == NULL_PTR) {
        return;
    }

    if (SignalId >= COM_MAX_SIGNAL_COUNT) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return;
    }

    cfg = Com_GetSignalConfig(SignalId);
    if (cfg == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return;
    }

    if (cfg->PduId >= Com_ConfigPtr->PduConfigSize) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return;
    }

    for (uint8 i = 0u; i < cfg->Length; i++) {
        ((uint8*)SignalDataPtr)[i] = Com_PduBuffers[cfg->PduId][cfg->Offset + i];
    }
}

Std_ReturnType Com_SendSignalGroup(Com_SignalGroupIdType SignalGroupId)
{
    if (Com_Initialized == FALSE) {
        return E_NOT_OK;
    }

    if (Com_ConfigPtr == NULL_PTR || SignalGroupId >= Com_ConfigPtr->PduConfigSize) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return E_NOT_OK;
    }

    Com_PduPending[SignalGroupId] = 1u;
    return E_OK;
}

void Com_ReceiveSignalGroup(
    Com_SignalGroupIdType SignalGroupId,
    void* SignalDataPtr
)
{
    if (SignalDataPtr == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_POINTER);
        return;
    }

    if (Com_Initialized == FALSE) {
        return;
    }

    if (Com_ConfigPtr == NULL_PTR || SignalGroupId >= Com_ConfigPtr->PduConfigSize) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return;
    }

    uint8 length = Com_ConfigPtr->PduConfig[SignalGroupId].Length;
    for (uint8 i = 0u; i < length && i < COM_MAX_PDU_LENGTH; i++) {
        ((uint8*)SignalDataPtr)[i] = Com_PduBuffers[SignalGroupId][i];
    }
}

void Com_MainFunctionTx(void)
{
    if (Com_Initialized == FALSE) {
        return;
    }

    if (Com_ConfigPtr == NULL_PTR) {
        return;
    }

    for (uint8 pdu = 0u; pdu < Com_ConfigPtr->PduConfigSize; pdu++) {
        uint16 period = Com_ConfigPtr->PduConfig[pdu].TxPeriodMs;
        if (period == 0u) {
            continue;
        }
        if (Com_TxTimerMs[pdu] < (0xFFFFu - COM_MAINFUNCTION_PERIOD_MS)) {
            Com_TxTimerMs[pdu] = (uint16)(Com_TxTimerMs[pdu] + COM_MAINFUNCTION_PERIOD_MS);
        } else {
            Com_TxTimerMs[pdu] = period;
        }

        if (Com_TxTimerMs[pdu] >= period) {
            Com_TxTimerMs[pdu] = 0u;
            Com_PduPending[pdu] = 1u;
        }
    }

    for (uint8 pdu = 0u; pdu < Com_ConfigPtr->PduConfigSize; pdu++) {
        if (Com_PduPending[pdu] == 0u) {
            continue;
        }
        if (Com_PduBusy[pdu] != 0u) {
            continue;
        }

        PduInfoType pduInfo;
        pduInfo.SduDataPtr = Com_PduBuffers[pdu];
        pduInfo.SduLength = Com_ConfigPtr->PduConfig[pdu].Length;
        pduInfo.MetaDataPtr = NULL_PTR;
        if (PduR_Transmit(pdu, &pduInfo) == E_OK) {
            Com_PduBusy[pdu] = 1u;
        }
    }
}

void Com_MainFunctionRx(void)
{
    if (Com_Initialized == FALSE || Com_ConfigPtr == NULL_PTR) {
        return;
    }

    for (uint8 pdu = 0u; pdu < Com_ConfigPtr->PduConfigSize; pdu++) {
        uint16 deadline = Com_ConfigPtr->PduConfig[pdu].RxDeadlineMs;
        if (deadline == 0u) {
            continue;
        }
        if (Com_RxTimerMs[pdu] < (0xFFFFu - COM_MAINFUNCTION_PERIOD_MS)) {
            Com_RxTimerMs[pdu] = (uint16)(Com_RxTimerMs[pdu] + COM_MAINFUNCTION_PERIOD_MS);
        } else {
            Com_RxTimerMs[pdu] = deadline;
        }
        if (Com_RxTimerMs[pdu] >= deadline && Com_RxTimeout[pdu] == 0u) {
            Com_RxTimeout[pdu] = 1u;
            Det_ReportError(COM_MODULE_ID, 0u, COM_MAINFUNCTION_RX_API_ID, COM_E_RX_TIMEOUT);
        }
    }

    for (uint8 pdu = 0u; pdu < Com_ConfigPtr->PduConfigSize; pdu++) {
        if (Com_RxPending[pdu] != 0u) {
            Com_RxPending[pdu] = 0u;
        }
    }
}

void Com_RxIndication(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr
)
{
    uint8 length;

    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_POINTER);
        return;
    }

    if (RxPduId >= COM_MAX_PDU_COUNT) {
        return;
    }

    if (Com_ConfigPtr == NULL_PTR) {
        return;
    }

    if (RxPduId >= Com_ConfigPtr->PduConfigSize) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return;
    }

    length = Com_ConfigPtr->PduConfig[RxPduId].Length;
    if (PduInfoPtr->SduLength > length) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_LENGTH);
    } else {
        length = (uint8)PduInfoPtr->SduLength;
    }

    Com_RxPending[RxPduId] = 1u;
    Com_RxTimerMs[RxPduId] = 0u;
    Com_RxTimeout[RxPduId] = 0u;

    for (uint8 i = 0u; i < length && i < COM_MAX_PDU_LENGTH; i++) {
        Com_PduBuffers[RxPduId][i] = PduInfoPtr->SduDataPtr[i];
    }

    for (uint8 i = 0u; i < Com_ConfigPtr->SignalConfigSize; i++) {
        const Com_SignalConfigType* cfg = &Com_ConfigPtr->SignalConfig[i];
        if (cfg->PduId != RxPduId) {
            continue;
        }
        for (uint8 j = 0u; j < cfg->Length; j++) {
            Com_SignalBuffers[cfg->SignalId][j] = Com_PduBuffers[cfg->PduId][cfg->Offset + j];
        }
    }
}

void Com_TxConfirmation(
    PduIdType TxPduId,
    Std_ReturnType result
)
{
    if (Com_ConfigPtr == NULL_PTR) {
        return;
    }

    if (TxPduId >= Com_ConfigPtr->PduConfigSize) {
        return;
    }

    Com_PduBusy[TxPduId] = 0u;
    if (result == E_OK) {
        Com_PduPending[TxPduId] = 0u;
        Com_TxTimerMs[TxPduId] = 0u;
    }
}

/**
 * @brief Trigger transmit - provide PDU data to lower layer upon request
 * @note Skeleton implementation: copies internal PDU buffer into PduInfoPtr
 * @todo Ensure thread-safety and correct metadata handling
 */
Std_ReturnType Com_TriggerTransmit(
    PduIdType TxPduId,
    PduInfoType* PduInfoPtr
)
{
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_MAINFUNCTION_TX_API_ID, COM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (Com_ConfigPtr == NULL_PTR || TxPduId >= Com_ConfigPtr->PduConfigSize) {
        return E_NOT_OK;
    }

    uint16 length = Com_ConfigPtr->PduConfig[TxPduId].Length;
    PduInfoPtr->SduDataPtr = Com_PduBuffers[TxPduId];
    PduInfoPtr->SduLength = length;
    PduInfoPtr->MetaDataPtr = NULL_PTR;

    return E_OK;
}

/* Transport protocol copy callbacks - minimal skeletons. */
BufReq_ReturnType Com_CopyTxData(
    PduIdType TxPduId,
    PduInfoType* PduInfoPtr,
    PduLengthType* AvailableDataPtr
)
{
    (void)AvailableDataPtr;
    if (PduInfoPtr == NULL_PTR) {
        return BUFREQ_NOT_OK;
    }

    if (Com_ConfigPtr == NULL_PTR || TxPduId >= Com_ConfigPtr->PduConfigSize) {
        return BUFREQ_NOT_OK;
    }

    /* TP support not implemented: return not ok and let PduR handle fallback */
    return BUFREQ_NOT_OK;
}

BufReq_ReturnType Com_CopyRxData(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr,
    PduLengthType* BufferSizePtr
)
{
    (void)BufferSizePtr;
    if (PduInfoPtr == NULL_PTR) {
        return BUFREQ_NOT_OK;
    }

    if (Com_ConfigPtr == NULL_PTR || RxPduId >= Com_ConfigPtr->PduConfigSize) {
        return BUFREQ_NOT_OK;
    }

    /* TP support not implemented: copy direct if small enough */
    uint16 length = (uint16)PduInfoPtr->SduLength;
    if (length > Com_ConfigPtr->PduConfig[RxPduId].Length) {
        return BUFREQ_OVFL;
    }

    for (uint8 i = 0u; i < length && i < COM_MAX_PDU_LENGTH; i++) {
        Com_PduBuffers[RxPduId][i] = PduInfoPtr->SduDataPtr[i];
    }

    return BUFREQ_OK;
}
