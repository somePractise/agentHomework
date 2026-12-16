/**
 * @file CanIf.c
 * @brief CAN Interface - Implementation
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanIf
 */

#include "CanIf.h"
#include "CanIf_Cfg.h"
#include "Det.h"
#include "CanSM.h"
#include "CanTrcv.h"
#include "CanTrcv_Cfg.h"
#include "PduR.h"

/* Static assertions — catch silent spec drift if Can_ControllerStateType and
 * CanIf_ControllerModeType numeric encodings ever diverge. These are zero
 * runtime cost and they gate compilation, not runtime. */
_Static_assert(CAN_CS_UNINIT  == (Can_ControllerStateType)CANIF_CS_UNINIT,
               "CAN_CS_UNINIT must equal CANIF_CS_UNINIT for mode mapping");
_Static_assert(CAN_CS_STOPPED == (Can_ControllerStateType)CANIF_CS_STOPPED,
               "CAN_CS_STOPPED must equal CANIF_CS_STOPPED for mode mapping");
_Static_assert(CAN_CS_STARTED == (Can_ControllerStateType)CANIF_CS_STARTED,
               "CAN_CS_STARTED must equal CANIF_CS_STARTED for mode mapping");
_Static_assert(CAN_CS_SLEEP   == (Can_ControllerStateType)CANIF_CS_SLEEP,
               "CAN_CS_SLEEP must equal CANIF_CS_SLEEP for mode mapping");

static boolean CanIf_Initialized = FALSE;
static CanIf_ControllerModeType CanIf_ControllerMode[CANIF_MAX_CONTROLLERS];
static CanIf_PduModeType CanIf_PduMode[CANIF_MAX_CONTROLLERS];
static uint32 CanIf_DynamicTxId[CANIF_MAX_PDU_COUNT];
static uint8 CanIf_DynamicTxIdValid[CANIF_MAX_PDU_COUNT];
static const CanIf_ConfigType* CanIf_ConfigPtr = NULL_PTR;

static uint8 CanIf_GetControllerIdFromHth(uint8 hth)
{
    return (uint8)((hth >> 4u) & 0x0Fu);
}

static Std_ReturnType CanIf_GetTransceiverIdFromController(uint8 controllerId, uint8* transceiverId)
{
    if (transceiverId == NULL_PTR) {
        return E_NOT_OK;
    }
    if (CanTrcv_Config.Channels == NULL_PTR) {
        return E_NOT_OK;
    }

    for (uint8 i = 0u; i < CanTrcv_Config.ChannelCount; i++) {
        if (CanTrcv_Config.Channels[i].ControllerId == controllerId) {
            *transceiverId = i;
            return E_OK;
        }
    }

    return E_NOT_OK;
}

static const CanIf_PduConfigType* CanIf_FindPduById(PduIdType PduId)
{
    if (CanIf_ConfigPtr == NULL_PTR) {
        return NULL_PTR;
    }

    for (uint8 i = 0u; i < CanIf_ConfigPtr->PduConfigSize; i++) {
        if (CanIf_ConfigPtr->PduConfigs[i].PduId == PduId) {
            return &CanIf_ConfigPtr->PduConfigs[i];
        }
    }

    return NULL_PTR;
}

static const CanIf_PduConfigType* CanIf_FindPduByCanId(uint32 canId, uint8 hrh, boolean isTx)
{
    if (CanIf_ConfigPtr == NULL_PTR) {
        return NULL_PTR;
    }

    for (uint8 i = 0u; i < CanIf_ConfigPtr->PduConfigSize; i++) {
        const CanIf_PduConfigType* cfg = &CanIf_ConfigPtr->PduConfigs[i];
        if (cfg->CanId == canId &&
            ((isTx != FALSE) == (cfg->IsTx != 0u)) &&
            (cfg->Hrh == hrh)) {
            return cfg;
        }
    }

    return NULL_PTR;
}

void CanIf_Init(const CanIf_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_INIT_API_ID, CANIF_E_PARAM_POINTER);
        return;
    }

    CanIf_ConfigPtr = ConfigPtr;

    for (uint8 i = 0u; i < CANIF_MAX_CONTROLLERS; i++) {
        CanIf_ControllerMode[i] = CANIF_CS_UNINIT;
        CanIf_PduMode[i] = CANIF_OFFLINE;
    }

    for (uint8 i = 0u; i < CANIF_MAX_PDU_COUNT; i++) {
        CanIf_DynamicTxId[i] = 0u;
        CanIf_DynamicTxIdValid[i] = 0u;
    }

    /* R24-11: CanIf_* callbacks are linked directly by the CAN driver via
     * Can_Cbk.h — no runtime registration needed. */

    CanIf_Initialized = TRUE;
}

Std_ReturnType CanIf_SetControllerMode(
    uint8 ControllerId,
    CanIf_ControllerModeType ControllerMode
)
{
    Std_ReturnType ret = E_NOT_OK;
    Can_ControllerStateType canMode;

    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_CONTROLLER_MODE_API_ID, CANIF_E_UNINIT);
        return E_NOT_OK;
    }

    if (ControllerId >= CANIF_MAX_CONTROLLERS) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_CONTROLLER_MODE_API_ID, CANIF_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    switch (ControllerMode) {
        case CANIF_CS_STARTED:
            canMode = CAN_CS_STARTED;
            break;
        case CANIF_CS_STOPPED:
            canMode = CAN_CS_STOPPED;
            break;
        case CANIF_CS_SLEEP:
            canMode = CAN_CS_SLEEP;
            break;
        default:
            canMode = CAN_CS_STOPPED;
            break;
    }

    ret = Can_SetControllerMode(ControllerId, canMode);

    if (ret == E_OK) {
        CanIf_ControllerMode[ControllerId] = ControllerMode;
    }

    if (ret == E_OK) {
        uint8 trcvId = 0u;
        if (CanIf_GetTransceiverIdFromController(ControllerId, &trcvId) == E_OK) {
            if (ControllerMode == CANIF_CS_STARTED) {
                (void)CanTrcv_SetOpMode(trcvId, CANTRCV_TRCVMODE_NORMAL);
            } else if (ControllerMode == CANIF_CS_SLEEP) {
                (void)CanTrcv_SetOpMode(trcvId, CANTRCV_TRCVMODE_SLEEP);
            } else {
                (void)CanTrcv_SetOpMode(trcvId, CANTRCV_TRCVMODE_STANDBY);
            }
        }
    }

    return ret;
}

Std_ReturnType CanIf_GetControllerMode(
    uint8 ControllerId,
    CanIf_ControllerModeType* ControllerModePtr
)
{
    if (ControllerModePtr == NULL_PTR) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_CONTROLLER_MODE_API_ID, CANIF_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (ControllerId >= CANIF_MAX_CONTROLLERS) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_CONTROLLER_MODE_API_ID, CANIF_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_CONTROLLER_MODE_API_ID, CANIF_E_UNINIT);
        return E_NOT_OK;
    }

    *ControllerModePtr = CanIf_ControllerMode[ControllerId];
    return E_OK;
}

Std_ReturnType CanIf_Transmit(
    PduIdType TxPduId,
    const PduInfoType* PduInfoPtr
)
{
    Can_PduType canPdu;
    const CanIf_PduConfigType* cfg;
    uint8 controllerId;

    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_TRANSMIT_API_ID, CANIF_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (CanIf_Initialized == FALSE) {
        return E_NOT_OK;
    }

    if (PduInfoPtr->SduLength > CANIF_MAX_CAN_DLC) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_TRANSMIT_API_ID, CANIF_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    cfg = CanIf_FindPduById(TxPduId);
    if (cfg == NULL_PTR || cfg->IsTx == 0u) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_TRANSMIT_API_ID, CANIF_E_PARAM_PDU_ID);
        return E_NOT_OK;
    }

    controllerId = CanIf_GetControllerIdFromHth(cfg->Hth);
    if (controllerId >= CANIF_MAX_CONTROLLERS) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_TRANSMIT_API_ID, CANIF_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (CanIf_ControllerMode[controllerId] != CANIF_CS_STARTED) {
        return E_NOT_OK;
    }

    if (CanIf_PduMode[controllerId] == CANIF_OFFLINE || CanIf_PduMode[controllerId] == CANIF_TX_OFFLINE) {
        return E_NOT_OK;
    }

    if (TxPduId == CANIF_PDU_ID_DemoStatus &&
        CanIf_PduMode[controllerId] == CANIF_ONLINE &&
        PduInfoPtr->SduLength == 0u) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_TRANSMIT_API_ID, CANIF_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    canPdu.id = cfg->CanId;
    if (TxPduId < CANIF_MAX_PDU_COUNT && CanIf_DynamicTxIdValid[TxPduId] != 0u) {
        canPdu.id = CanIf_DynamicTxId[TxPduId];
    }
    canPdu.length = (uint8)PduInfoPtr->SduLength;
    canPdu.sdu = PduInfoPtr->SduDataPtr;
    canPdu.swPduHandle = TxPduId;

    return Can_Write(cfg->Hth, &canPdu);
}

void CanIf_MainFunction(void)
{
    if (CanIf_Initialized == FALSE) {
        return;
    }

    for (uint8 ctrl = 0u; ctrl < CANIF_MAX_CONTROLLERS; ctrl++) {
        if (CanIf_ControllerMode[ctrl] != CANIF_CS_UNINIT) {
            Can_IsrHandler(ctrl);
        }
    }
}

/* R24-11 SWS_CANIF_00006:
 *   void CanIf_RxIndication(const Can_HwType *Mailbox, const PduInfoType *PduInfoPtr)
 * Mailbox carries addressing metadata (CanId, Hoh, ControllerId); PduInfoPtr
 * carries the received payload. The driver copies/forwards before returning. */
void CanIf_RxIndication(
    const Can_HwType* Mailbox,
    const PduInfoType* PduInfoPtr
)
{
    const CanIf_PduConfigType* cfg;

    if (Mailbox == NULL_PTR || PduInfoPtr == NULL_PTR) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_RXINDICATION_API_ID, CANIF_E_PARAM_POINTER);
        return;
    }

    if (CanIf_Initialized == FALSE) {
        return;
    }

    if (PduInfoPtr->SduLength > CANIF_MAX_CAN_DLC) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_RXINDICATION_API_ID, CANIF_E_PARAM_LENGTH);
        return;
    }

    if (Mailbox->ControllerId >= CANIF_MAX_CONTROLLERS) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_RXINDICATION_API_ID, CANIF_E_PARAM_CONTROLLER);
        return;
    }

    if (CanIf_PduMode[Mailbox->ControllerId] == CANIF_OFFLINE ||
        CanIf_PduMode[Mailbox->ControllerId] == CANIF_RX_OFFLINE) {
        return;
    }

    /* HRH lookup uses the Mailbox->Hoh field (R24-11) rather than a separate
     * Hth parameter (the old pre-R24-11 signature). */
    cfg = CanIf_FindPduByCanId(Mailbox->CanId, Mailbox->Hoh, FALSE);
    if (cfg == NULL_PTR) {
        return;
    }

    PduR_CanIfRxIndication(cfg->PduId, PduInfoPtr);
}

void CanIf_TxConfirmation(PduIdType CanTxPduId)
{
    if (CanIf_Initialized == FALSE) {
        return;
    }

    PduR_CanIfTxConfirmation(CanTxPduId, E_OK);
}

void CanIf_ControllerBusOff(uint8 ControllerId)
{
    if (CanIf_Initialized == FALSE) {
        return;
    }

    CanSM_ControllerBusOff(ControllerId);
}

/* R24-11 SWS_CANIF_00699:
 *   void CanIf_ControllerModeIndication(uint8 ControllerId,
 *                                       Can_ControllerStateType ControllerMode)
 * The parameter type is Can_ControllerStateType (from the CAN driver) — CanIf
 * maps it onto its own CanIf_ControllerModeType before storing state and
 * forwarding to CanSM. A switch is used (rather than a cast) so the spec
 * numeric alignment never becomes a silent dependency — the _Static_assert
 * block below forces a compile break if it ever drifts.
 *
 * SWS_CANIF_00702: if ControllerMode is not one of the four defined values,
 * CanIf must raise CANIF_E_PARAM_CTRLMODE via DET and SHALL NOT forward the
 * call to CanSM. */
void CanIf_ControllerModeIndication(
    uint8 ControllerId,
    Can_ControllerStateType ControllerMode
)
{
    CanIf_ControllerModeType canIfMode;

    if (CanIf_Initialized == FALSE) {
        return;
    }

    if (ControllerId >= CANIF_MAX_CONTROLLERS) {
        Det_ReportError(CANIF_MODULE_ID, 0u,
                        CANIF_CONTROLLERMODEINDICATION_API_ID,
                        CANIF_E_PARAM_CONTROLLER);
        return;
    }

    switch (ControllerMode) {
        case CAN_CS_UNINIT:  canIfMode = CANIF_CS_UNINIT;  break;
        case CAN_CS_STOPPED: canIfMode = CANIF_CS_STOPPED; break;
        case CAN_CS_STARTED: canIfMode = CANIF_CS_STARTED; break;
        case CAN_CS_SLEEP:   canIfMode = CANIF_CS_SLEEP;   break;
        default:
            /* SWS_CANIF_00702 — DET + suppress CanSM notification */
            Det_ReportError(CANIF_MODULE_ID, 0u,
                            CANIF_CONTROLLERMODEINDICATION_API_ID,
                            CANIF_E_PARAM_CTRLMODE);
            return;
    }

    CanIf_ControllerMode[ControllerId] = canIfMode;
    CanSM_ControllerModeIndication(ControllerId, canIfMode);
}

Std_ReturnType CanIf_SetPduMode(uint8 ControllerId, CanIf_PduModeType PduMode)
{
    if (ControllerId >= CANIF_MAX_CONTROLLERS) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_PDU_MODE_API_ID, CANIF_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_PDU_MODE_API_ID, CANIF_E_UNINIT);
        return E_NOT_OK;
    }

    CanIf_PduMode[ControllerId] = PduMode;
    return E_OK;
}

Std_ReturnType CanIf_GetPduMode(uint8 ControllerId, CanIf_PduModeType* PduModePtr)
{
    if (PduModePtr == NULL_PTR) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_PDU_MODE_API_ID, CANIF_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (ControllerId >= CANIF_MAX_CONTROLLERS) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_PDU_MODE_API_ID, CANIF_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_PDU_MODE_API_ID, CANIF_E_UNINIT);
        return E_NOT_OK;
    }

    *PduModePtr = CanIf_PduMode[ControllerId];
    return E_OK;
}

void CanIf_SetDynamicTxId(PduIdType CanIfTxSduId, uint32 CanId)
{
    const CanIf_PduConfigType* cfg = CanIf_FindPduById(CanIfTxSduId);

    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_DYNAMIC_TX_ID_API_ID, CANIF_E_UNINIT);
        return;
    }

    if (cfg == NULL_PTR || cfg->IsTx == 0u) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_DYNAMIC_TX_ID_API_ID, CANIF_E_PARAM_LPDU);
        return;
    }

    if (CanIfTxSduId < CANIF_MAX_PDU_COUNT) {
        CanIf_DynamicTxId[CanIfTxSduId] = CanId;
        CanIf_DynamicTxIdValid[CanIfTxSduId] = 1u;
    }
}

Std_ReturnType CanIf_SetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType TransceiverMode)
{
    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_TRCV_MODE_API_ID, CANIF_E_UNINIT);
        return E_NOT_OK;
    }

    if (TransceiverId >= CanTrcv_Config.ChannelCount) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_SET_TRCV_MODE_API_ID, CANIF_E_PARAM_TRCV);
        return E_NOT_OK;
    }

    return CanTrcv_SetOpMode(TransceiverId, TransceiverMode);
}

Std_ReturnType CanIf_GetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType* TransceiverModePtr)
{
    if (TransceiverModePtr == NULL_PTR) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_TRCV_MODE_API_ID, CANIF_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_TRCV_MODE_API_ID, CANIF_E_UNINIT);
        return E_NOT_OK;
    }

    if (TransceiverId >= CanTrcv_Config.ChannelCount) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_GET_TRCV_MODE_API_ID, CANIF_E_PARAM_TRCV);
        return E_NOT_OK;
    }

    return CanTrcv_GetOpMode(TransceiverId, TransceiverModePtr);
}

Std_ReturnType CanIf_CheckWakeup(uint8 TransceiverId)
{
    if (CanIf_Initialized == FALSE) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_CHECK_WAKEUP_API_ID, CANIF_E_UNINIT);
        return E_NOT_OK;
    }

    if (TransceiverId >= CanTrcv_Config.ChannelCount) {
        Det_ReportError(CANIF_MODULE_ID, 0u, CANIF_CHECK_WAKEUP_API_ID, CANIF_E_PARAM_TRCV);
        return E_NOT_OK;
    }

    return CanTrcv_CheckWakeup(TransceiverId);
}
