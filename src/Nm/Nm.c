#include "Nm.h"
#include "Nm_Cfg.h"
#include "CanNm.h"
#include "Det.h"

static Nm_ModeType Nm_Mode[NM_MAX_NETWORKS];
static Nm_StateType Nm_State[NM_MAX_NETWORKS];
static boolean Nm_Initialized = FALSE;
static const Nm_ConfigType* Nm_ConfigPtr = NULL_PTR;

static uint8 Nm_GetNetworkCount(void)
{
    if (Nm_ConfigPtr == NULL_PTR) {
        return 0u;
    }
    if (Nm_ConfigPtr->NetworkCount > NM_MAX_NETWORKS) {
        return NM_MAX_NETWORKS;
    }
    return Nm_ConfigPtr->NetworkCount;
}

void Nm_Init(const Nm_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        ConfigPtr = &Nm_Config;
    }

    Nm_ConfigPtr = ConfigPtr;
    for (uint8 i = 0u; i < Nm_GetNetworkCount(); i++) {
        Nm_Mode[i] = NM_MODE_BUS_SLEEP;
        Nm_State[i] = NM_STATE_BUS_SLEEP;
    }
    Nm_Initialized = TRUE;
}

void Nm_NetworkRequest(uint8 NetworkHandle)
{
    if (Nm_Initialized == FALSE) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_NETWORK_REQUEST_API_ID, NM_E_UNINIT);
        return;
    }

    if (NetworkHandle >= Nm_GetNetworkCount()) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_NETWORK_REQUEST_API_ID, NM_E_PARAM_NETWORK);
        return;
    }

    CanNm_NetworkRequest(NetworkHandle);
    Nm_Mode[NetworkHandle] = NM_MODE_NETWORK;
    Nm_State[NetworkHandle] = NM_STATE_REPEAT_MESSAGE;
}

void Nm_NetworkRelease(uint8 NetworkHandle)
{
    if (Nm_Initialized == FALSE) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_NETWORK_RELEASE_API_ID, NM_E_UNINIT);
        return;
    }

    if (NetworkHandle >= Nm_GetNetworkCount()) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_NETWORK_RELEASE_API_ID, NM_E_PARAM_NETWORK);
        return;
    }

    CanNm_NetworkRelease(NetworkHandle);
    Nm_State[NetworkHandle] = NM_STATE_PREPARE_BUS_SLEEP;
}

Std_ReturnType Nm_GetState(uint8 NetworkHandle, Nm_StateType* StatePtr, Nm_ModeType* ModePtr)
{
    if (StatePtr == NULL_PTR || ModePtr == NULL_PTR) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_GET_STATE_API_ID, NM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (Nm_Initialized == FALSE) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_GET_STATE_API_ID, NM_E_UNINIT);
        return E_NOT_OK;
    }

    if (NetworkHandle >= Nm_GetNetworkCount()) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_GET_STATE_API_ID, NM_E_PARAM_NETWORK);
        return E_NOT_OK;
    }

    (void)CanNm_GetState(NetworkHandle, StatePtr, ModePtr);
    Nm_State[NetworkHandle] = *StatePtr;
    Nm_Mode[NetworkHandle] = *ModePtr;
    return E_OK;
}

void Nm_MainFunction(void)
{
    if (Nm_Initialized == FALSE) {
        Det_ReportError(NM_MODULE_ID, 0u, NM_MAINFUNCTION_API_ID, NM_E_UNINIT);
        return;
    }

    CanNm_MainFunction();
    for (uint8 i = 0u; i < Nm_GetNetworkCount(); i++) {
        (void)CanNm_GetState(i, &Nm_State[i], &Nm_Mode[i]);
    }
}
