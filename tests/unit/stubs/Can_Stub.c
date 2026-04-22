#include "Can_Stub.h"
#include <string.h>

static uint8 g_writeCalled = 0u;
static uint32 g_lastId = 0u;
static uint8 g_lastLength = 0u;
static uint8 g_lastData[64];

void CanStub_Reset(void)
{
    g_writeCalled = 0u;
    g_lastId = 0u;
    g_lastLength = 0u;
    (void)memset(g_lastData, 0, sizeof(g_lastData));
}

uint8 CanStub_WriteCalled(void)
{
    return g_writeCalled;
}

uint32 CanStub_LastId(void)
{
    return g_lastId;
}

uint8 CanStub_LastLength(void)
{
    return g_lastLength;
}

const uint8* CanStub_LastData(void)
{
    return g_lastData;
}

void Can_Init(const Can_ConfigType* ConfigPtr)
{
    (void)ConfigPtr;
}

Std_ReturnType Can_SetControllerMode(uint8 ControllerId, Can_ControllerStateType Transition)
{
    (void)ControllerId;
    (void)Transition;
    return E_OK;
}

Std_ReturnType Can_GetControllerMode(uint8 ControllerId, Can_ControllerStateType* ControllerModePtr)
{
    (void)ControllerId;
    if (ControllerModePtr != NULL_PTR) {
        *ControllerModePtr = CAN_CS_STARTED;
    }
    return E_OK;
}

Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduPtr)
{
    (void)Hth;
    if (PduPtr == NULL_PTR) {
        return E_NOT_OK;
    }

    g_writeCalled = 1u;
    g_lastId = PduPtr->id;
    g_lastLength = PduPtr->length;
    if (PduPtr->length <= sizeof(g_lastData)) {
        (void)memcpy(g_lastData, PduPtr->sdu, PduPtr->length);
    }
    return E_OK;
}

void Can_DisableControllerInterrupt(uint8 ControllerId)
{
    (void)ControllerId;
}

void Can_EnableControllerInterrupt(uint8 ControllerId)
{
    (void)ControllerId;
}

boolean Can_CheckWakeup(uint8 ControllerId)
{
    (void)ControllerId;
    return FALSE;
}

void Can_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID = 0u;
        versioninfo->moduleID = 0u;
        versioninfo->sw_major_version = 0u;
        versioninfo->sw_minor_version = 0u;
        versioninfo->sw_patch_version = 0u;
    }
}

/* R24-11: Can_RegisterCallbacks removed — CanIf_* callbacks are linked
 * directly. Stub no longer needs to store them. */

void Can_IsrHandler(uint8 ControllerId)
{
    (void)ControllerId;
}

Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType* ErrorStatePtr)
{
    (void)ControllerId;
    if (ErrorStatePtr == NULL_PTR) {
        return E_NOT_OK;
    }
    *ErrorStatePtr = CAN_ERRORSTATE_ACTIVE;
    return E_OK;
}

Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId, uint8* RxErrorCounterPtr)
{
    (void)ControllerId;
    if (RxErrorCounterPtr == NULL_PTR) {
        return E_NOT_OK;
    }
    *RxErrorCounterPtr = 0u;
    return E_OK;
}

Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId, uint8* TxErrorCounterPtr)
{
    (void)ControllerId;
    if (TxErrorCounterPtr == NULL_PTR) {
        return E_NOT_OK;
    }
    *TxErrorCounterPtr = 0u;
    return E_OK;
}
