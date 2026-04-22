#include "CanIf.h"
#include "CanIf_Stub.h"
#include <string.h>

static uint8 g_called = 0u;
static PduIdType g_lastPduId = 0u;
static uint16 g_lastLen = 0u;
static uint8 g_lastData[64];

void CanIfStub_Reset(void)
{
    g_called = 0u;
    g_lastPduId = 0u;
    g_lastLen = 0u;
    (void)memset(g_lastData, 0, sizeof(g_lastData));
}

uint8 CanIfStub_WasCalled(void)
{
    return g_called;
}

PduIdType CanIfStub_LastPduId(void)
{
    return g_lastPduId;
}

uint16 CanIfStub_LastLength(void)
{
    return g_lastLen;
}

const uint8* CanIfStub_LastData(void)
{
    return g_lastData;
}

Std_ReturnType CanIf_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr)
{
    if (PduInfoPtr == NULL_PTR) {
        return E_NOT_OK;
    }

    g_called = 1u;
    g_lastPduId = TxPduId;
    g_lastLen = PduInfoPtr->SduLength;
    if (PduInfoPtr->SduLength <= sizeof(g_lastData)) {
        (void)memcpy(g_lastData, PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
    }
    return E_OK;
}

void CanIf_Init(const CanIf_ConfigType* ConfigPtr)
{
    (void)ConfigPtr;
}

Std_ReturnType CanIf_SetControllerMode(uint8 ControllerId, CanIf_ControllerModeType ControllerMode)
{
    (void)ControllerId;
    (void)ControllerMode;
    return E_OK;
}

Std_ReturnType CanIf_GetControllerMode(uint8 ControllerId, CanIf_ControllerModeType* ControllerModePtr)
{
    (void)ControllerId;
    (void)ControllerModePtr;
    return E_OK;
}

void CanIf_MainFunction(void)
{
}

/* R24-11 SWS_CANIF signatures (match Can_Cbk.h). */
void CanIf_RxIndication(const Can_HwType* Mailbox, const PduInfoType* PduInfoPtr)
{
    (void)Mailbox;
    (void)PduInfoPtr;
}

void CanIf_TxConfirmation(PduIdType CanTxPduId)
{
    (void)CanTxPduId;
}

void CanIf_ControllerBusOff(uint8 ControllerId)
{
    (void)ControllerId;
}

void CanIf_ControllerModeIndication(uint8 ControllerId, Can_ControllerStateType ControllerMode)
{
    (void)ControllerId;
    (void)ControllerMode;
}

Std_ReturnType CanIf_SetPduMode(uint8 ControllerId, CanIf_PduModeType PduMode)
{
    (void)ControllerId;
    (void)PduMode;
    return E_OK;
}

Std_ReturnType CanIf_GetPduMode(uint8 ControllerId, CanIf_PduModeType* PduModePtr)
{
    (void)ControllerId;
    (void)PduModePtr;
    return E_OK;
}

void CanIf_SetDynamicTxId(PduIdType CanIfTxSduId, uint32 CanId)
{
    (void)CanIfTxSduId;
    (void)CanId;
}

Std_ReturnType CanIf_SetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType TransceiverMode)
{
    (void)TransceiverId;
    (void)TransceiverMode;
    return E_OK;
}

Std_ReturnType CanIf_GetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType* TransceiverModePtr)
{
    (void)TransceiverId;
    if (TransceiverModePtr == NULL_PTR) {
        return E_NOT_OK;
    }
    *TransceiverModePtr = CANTRCV_TRCVMODE_NORMAL;
    return E_OK;
}

Std_ReturnType CanIf_CheckWakeup(uint8 TransceiverId)
{
    (void)TransceiverId;
    return E_NOT_OK;
}
