/**
 * @file CanTrcv.c
 * @brief CAN Transceiver - Implementation (stub)
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanTrcv
 */

#include "CanTrcv.h"
#include "CanTrcv_Cfg.h"
/* CanTrcv only uses Can_CheckWakeup — which is declared identically in the
 * legacy Can.h and the R24-11 Can_Arch.h. Switched to Can_Arch.h so this TU
 * stays free of the legacy Can_HwType / Can_ConfigType definitions, which
 * would collide with Can_Arch.h pulled in by CanSM -> CanIf_Types -> ...  */
#include "Can_Arch.h"
#include "CanSM.h"
#include "Det.h"
#include "EcuM.h"

static boolean CanTrcv_Initialized = FALSE;
static CanTrcv_TrcvModeType CanTrcv_OpMode[CANTRCV_CHANNEL_COUNT];
static boolean CanTrcv_WakeupPending[CANTRCV_CHANNEL_COUNT];
static const CanTrcv_ConfigType* CanTrcv_ConfigPtr = NULL_PTR;

static const CanTrcv_ChannelConfigType* CanTrcv_GetChannel(uint8 TransceiverId)
{
    if (CanTrcv_ConfigPtr == NULL_PTR || CanTrcv_ConfigPtr->Channels == NULL_PTR) {
        return NULL_PTR;
    }
    if (TransceiverId >= CanTrcv_ConfigPtr->ChannelCount) {
        return NULL_PTR;
    }
    return &CanTrcv_ConfigPtr->Channels[TransceiverId];
}

void CanTrcv_Init(const CanTrcv_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        ConfigPtr = &CanTrcv_Config;
    }

    CanTrcv_ConfigPtr = ConfigPtr;

    for (uint8 i = 0u; i < CANTRCV_CHANNEL_COUNT; i++) {
        CanTrcv_OpMode[i] = CANTRCV_TRCVMODE_NORMAL;
        CanTrcv_WakeupPending[i] = FALSE;
    }

    CanTrcv_Initialized = TRUE;
}

Std_ReturnType CanTrcv_SetOpMode(uint8 TransceiverId, CanTrcv_TrcvModeType OpMode)
{
    const CanTrcv_ChannelConfigType* channel;

    if (CanTrcv_Initialized == FALSE) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_SET_OPMODE_API_ID, CANTRCV_E_UNINIT);
        return E_NOT_OK;
    }

    if (OpMode > CANTRCV_TRCVMODE_SLEEP) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_SET_OPMODE_API_ID, CANTRCV_E_PARAM_MODE);
        return E_NOT_OK;
    }

    channel = CanTrcv_GetChannel(TransceiverId);
    if (channel == NULL_PTR) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_SET_OPMODE_API_ID, CANTRCV_E_PARAM_TRCV);
        return E_NOT_OK;
    }

    CanTrcv_OpMode[TransceiverId] = OpMode;
    if (OpMode != CANTRCV_TRCVMODE_NORMAL) {
        CanTrcv_WakeupPending[TransceiverId] = FALSE;
    }

    CanSM_TransceiverModeIndication(channel->NetworkId, OpMode);
    return E_OK;
}

Std_ReturnType CanTrcv_GetOpMode(uint8 TransceiverId, CanTrcv_TrcvModeType* OpMode)
{
    if (OpMode == NULL_PTR) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_GET_OPMODE_API_ID, CANTRCV_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (CanTrcv_Initialized == FALSE) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_GET_OPMODE_API_ID, CANTRCV_E_UNINIT);
        return E_NOT_OK;
    }

    if (CanTrcv_GetChannel(TransceiverId) == NULL_PTR) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_GET_OPMODE_API_ID, CANTRCV_E_PARAM_TRCV);
        return E_NOT_OK;
    }

    *OpMode = CanTrcv_OpMode[TransceiverId];
    return E_OK;
}

Std_ReturnType CanTrcv_CheckWakeup(uint8 TransceiverId)
{
    const CanTrcv_ChannelConfigType* channel;
    boolean wakeupDetected = FALSE;

    if (CanTrcv_Initialized == FALSE) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_CHECK_WAKEUP_API_ID, CANTRCV_E_UNINIT);
        return E_NOT_OK;
    }

    channel = CanTrcv_GetChannel(TransceiverId);
    if (channel == NULL_PTR) {
        Det_ReportError(CANTRCV_MODULE_ID, 0u, CANTRCV_CHECK_WAKEUP_API_ID, CANTRCV_E_PARAM_TRCV);
        return E_NOT_OK;
    }

    if (Can_CheckWakeup(channel->ControllerId) != FALSE) {
        CanTrcv_WakeupPending[TransceiverId] = TRUE;
    }

    wakeupDetected = CanTrcv_WakeupPending[TransceiverId];
    if (wakeupDetected != FALSE) {
        EcuM_SetWakeupEvent((EcuM_WakeupSourceType)channel->WakeupSource);
        return E_OK;
    }

    return E_NOT_OK;
}
