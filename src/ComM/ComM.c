#include "ComM.h"
#include "ComM_Cfg.h"
#include "CanSM.h"
#include "Nm.h"
#include "Det.h"

static ComM_ModeType ComM_Mode[COMM_MAX_NETWORKS];
static ComM_ModeType ComM_RequestedMode[COMM_MAX_NETWORKS];
static boolean ComM_Initialized = FALSE;
static const ComM_ConfigType* ComM_ConfigPtr = NULL_PTR;

static uint8 ComM_GetNetworkCount(void)
{
    if (ComM_ConfigPtr == NULL_PTR) {
        return 0u;
    }

    if (ComM_ConfigPtr->NetworkCount > COMM_MAX_NETWORKS) {
        return COMM_MAX_NETWORKS;
    }

    return ComM_ConfigPtr->NetworkCount;
}

void ComM_Init(const ComM_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        ConfigPtr = &ComM_Config;
    }

    ComM_ConfigPtr = ConfigPtr;
    for (uint8 i = 0u; i < ComM_GetNetworkCount(); i++) {
        ComM_Mode[i] = COMM_NO_COMMUNICATION;
        ComM_RequestedMode[i] = COMM_NO_COMMUNICATION;
    }
    ComM_Initialized = TRUE;
}

Std_ReturnType ComM_RequestComMode(NetworkHandleType network, ComM_ModeType mode)
{
    Std_ReturnType ret;

    if (ComM_Initialized == FALSE) {
        Det_ReportError(COMM_MODULE_ID, 0u, COMM_REQUEST_COM_MODE_API_ID, COMM_E_UNINIT);
        return E_NOT_OK;
    }

    if (network >= ComM_GetNetworkCount()) {
        Det_ReportError(COMM_MODULE_ID, 0u, COMM_REQUEST_COM_MODE_API_ID, COMM_E_PARAM_NETWORK);
        return E_NOT_OK;
    }

    if (mode > COMM_FULL_COMMUNICATION) {
        Det_ReportError(COMM_MODULE_ID, 0u, COMM_REQUEST_COM_MODE_API_ID, COMM_E_PARAM_MODE);
        return E_NOT_OK;
    }

    ComM_RequestedMode[network] = mode;

    if (mode == COMM_FULL_COMMUNICATION || mode == COMM_SILENT_COMMUNICATION) {
        Nm_NetworkRequest(network);
    } else {
        Nm_NetworkRelease(network);
    }

    ret = CanSM_RequestComMode(network, mode);

    return ret;
}

Std_ReturnType ComM_GetCurrentComMode(NetworkHandleType network, ComM_ModeType* mode)
{
    if (mode == NULL_PTR || ComM_Initialized == FALSE) {
        if (ComM_Initialized == FALSE) {
            Det_ReportError(COMM_MODULE_ID, 0u, COMM_GET_CURRENT_COM_MODE_API_ID, COMM_E_UNINIT);
        } else {
            Det_ReportError(COMM_MODULE_ID, 0u, COMM_GET_CURRENT_COM_MODE_API_ID, COMM_E_PARAM_POINTER);
        }
        return E_NOT_OK;
    }

    if (network >= ComM_GetNetworkCount()) {
        Det_ReportError(COMM_MODULE_ID, 0u, COMM_GET_CURRENT_COM_MODE_API_ID, COMM_E_PARAM_NETWORK);
        return E_NOT_OK;
    }

    *mode = ComM_Mode[network];
    return E_OK;
}

void ComM_MainFunction(void)
{
    if (ComM_Initialized == FALSE) {
        Det_ReportError(COMM_MODULE_ID, 0u, COMM_MAINFUNCTION_API_ID, COMM_E_UNINIT);
        return;
    }

    for (uint8 i = 0u; i < ComM_GetNetworkCount(); i++) {
        ComM_ModeType currentMode = ComM_Mode[i];
        ComM_ModeType requestedMode = ComM_RequestedMode[i];
        ComM_ModeType canSmMode = currentMode;

        if (requestedMode != currentMode) {
            (void)CanSM_RequestComMode(i, requestedMode);
        }

        if (CanSM_GetCurrentComMode(i, &canSmMode) == E_OK) {
            ComM_Mode[i] = canSmMode;
        }
    }
}

void ComM_BusSm_ModeIndication(NetworkHandleType network, ComM_ModeType mode)
{
    if (ComM_Initialized == FALSE) {
        Det_ReportError(COMM_MODULE_ID, 0u, COMM_BUSSM_MODE_IND_API_ID, COMM_E_UNINIT);
        return;
    }

    if (network >= ComM_GetNetworkCount()) {
        Det_ReportError(COMM_MODULE_ID, 0u, COMM_BUSSM_MODE_IND_API_ID, COMM_E_PARAM_NETWORK);
        return;
    }

    ComM_Mode[network] = mode;
}
