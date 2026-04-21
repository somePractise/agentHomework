#include "CanSM.h"

static CanSM_StateType g_cansm_state = CANSM_UNINIT;

void CanSM_Init(void)
{
    /* Minimal init: set state to INIT */
    g_cansm_state = CANSM_INIT;
}

CanSM_StateType CanSM_GetState(void)
{
    return g_cansm_state;
}

void CanSM_SetState(CanSM_StateType state)
{
    /* Basic setter for testing; real implementation should validate transitions */
    g_cansm_state = state;
}
/**
 * @file CanSM.c
 * @brief CAN State Manager - Implementation
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanSM
 */

#include "CanSM.h"
#include "CanSM_Types.h"
#include "CanSM_Cfg.h"  /* Must be included for CANSM_CONTROLLER_ID_0 */
#include "Det.h"
#include "CanIf.h"
#include "CanTrcv.h"
#include "BswM.h"
#include "ComM.h"

/* Internal state */
static boolean CanSM_Initialized = FALSE;
static ComM_ModeType CanSM_NetworkMode[CANSM_MAX_NETWORKS];
static ComM_ModeType CanSM_RequestedMode[CANSM_MAX_NETWORKS];
static CanSM_StateType CanSM_NetworkState[CANSM_MAX_NETWORKS];
static CanTrcv_TrcvModeType CanSM_TransceiverMode[CANSM_MAX_NETWORKS];
static uint8 CanSM_BusOffCounter[CANSM_MAX_NETWORKS];
static uint16 CanSM_BusOffTimer[CANSM_MAX_NETWORKS];
static const CanSM_ConfigType* CanSM_ConfigPtr = NULL_PTR;

#ifndef CANSM_MAINFUNCTION_PERIOD_MS
#define CANSM_MAINFUNCTION_PERIOD_MS 10u
#endif

static uint8 CanSM_GetNetworkCount(void)
{
    if (CanSM_ConfigPtr == NULL_PTR) {
        return 0u;
    }

    if (CanSM_ConfigPtr->NetworkCount > CANSM_MAX_NETWORKS) {
        return CANSM_MAX_NETWORKS;
    }

    return CanSM_ConfigPtr->NetworkCount;
}

static uint8 CanSM_GetControllerId(NetworkHandleType network)
{
    if (CanSM_ConfigPtr == NULL_PTR || CanSM_ConfigPtr->ControllerIds == NULL_PTR) {
        return CANSM_CONTROLLER_ID_0;
    }

    if (network >= CanSM_GetNetworkCount()) {
        return CANSM_CONTROLLER_ID_0;
    }

    return CanSM_ConfigPtr->ControllerIds[network];
}

static NetworkHandleType CanSM_GetNetworkFromController(uint8 controllerId)
{
    if (CanSM_ConfigPtr == NULL_PTR || CanSM_ConfigPtr->ControllerIds == NULL_PTR) {
        return CANSM_NETWORK_CAN;
    }

    for (uint8 i = 0u; i < CanSM_GetNetworkCount(); i++) {
        if (CanSM_ConfigPtr->ControllerIds[i] == controllerId) {
            return (NetworkHandleType)i;
        }
    }

    return CANSM_NETWORK_CAN;
}

static void CanSM_NotifyState(NetworkHandleType network, CanSM_StateType state)
{
    ComM_ModeType commMode = COMM_NO_COMMUNICATION;
    BswM_StateType bswmState = BSWM_STATE_NO_COMMUNICATION;

    if (state == CANSM_STATE_FULL_COMMUNICATION) {
        commMode = COMM_FULL_COMMUNICATION;
        bswmState = BSWM_STATE_FULL_COMMUNICATION;
    } else if (state == CANSM_STATE_SILENT_COMMUNICATION) {
        commMode = COMM_SILENT_COMMUNICATION;
        bswmState = BSWM_STATE_SILENT_COMMUNICATION;
    }

    CanSM_NetworkMode[network] = commMode;
    BswM_CurrentState(network, bswmState);
    ComM_BusSm_ModeIndication(network, commMode);
}

/**
 * @brief Initialize CAN State Manager
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: CanSM_Init
 */
void CanSM_Init(const CanSM_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        ConfigPtr = &CanSM_Config;
    }

    CanSM_ConfigPtr = ConfigPtr;

    for (uint8 i = 0u; i < CanSM_GetNetworkCount(); i++) {
        CanSM_NetworkMode[i] = COMM_NO_COMMUNICATION;
        CanSM_RequestedMode[i] = COMM_NO_COMMUNICATION;
        CanSM_NetworkState[i] = CANSM_STATE_NO_COMMUNICATION;
        CanSM_TransceiverMode[i] = CANTRCV_TRCVMODE_NORMAL;
        CanSM_BusOffCounter[i] = 0u;
        CanSM_BusOffTimer[i] = 0u;
    }

    CanSM_Initialized = TRUE;
}

/**
 * @brief Request communication mode
 * @param network Network handle
 * @param mode Requested communication mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanSM_RequestComMode
 */
Std_ReturnType CanSM_RequestComMode(
    NetworkHandleType network,
    ComM_ModeType mode
)
{
    Std_ReturnType ret = E_NOT_OK;

    if (CanSM_Initialized == FALSE) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_REQUEST_COM_MODE_API_ID, CANSM_E_UNINIT);
        return E_NOT_OK;
    }

    if (network >= CanSM_GetNetworkCount()) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_REQUEST_COM_MODE_API_ID, CANSM_E_PARAM_NETWORK);
        return E_NOT_OK;
    }

    CanSM_RequestedMode[network] = mode;
    CanSM_NetworkMode[network] = (CanSM_NetworkState[network] == CANSM_STATE_FULL_COMMUNICATION) ?
        COMM_FULL_COMMUNICATION : COMM_NO_COMMUNICATION;

    if (mode == COMM_FULL_COMMUNICATION) {
        uint8 controllerId = CanSM_GetControllerId(network);
        (void)CanTrcv_SetOpMode((uint8)network, CANTRCV_TRCVMODE_NORMAL);
        CanIf_SetControllerMode(controllerId, CANIF_CS_STARTED);
        CanIf_SetPduMode(controllerId, CANIF_ONLINE);
        CanSM_NetworkState[network] = CANSM_STATE_FULL_COMMUNICATION;
        CanSM_NotifyState(network, CANSM_STATE_FULL_COMMUNICATION);
        ret = E_OK;
    } else if (mode == COMM_SILENT_COMMUNICATION) {
        uint8 controllerId = CanSM_GetControllerId(network);
        (void)CanTrcv_SetOpMode((uint8)network, CANTRCV_TRCVMODE_NORMAL);
        CanIf_SetControllerMode(controllerId, CANIF_CS_STARTED);
        CanIf_SetPduMode(controllerId, CANIF_TX_OFFLINE);
        CanSM_NetworkState[network] = CANSM_STATE_SILENT_COMMUNICATION;
        CanSM_NotifyState(network, CANSM_STATE_SILENT_COMMUNICATION);
        ret = E_OK;
    } else {
        uint8 controllerId = CanSM_GetControllerId(network);
        (void)CanTrcv_SetOpMode((uint8)network, CANTRCV_TRCVMODE_STANDBY);
        CanIf_SetControllerMode(controllerId, CANIF_CS_STOPPED);
        CanIf_SetPduMode(controllerId, CANIF_OFFLINE);
        CanSM_NetworkState[network] = CANSM_STATE_NO_COMMUNICATION;
        CanSM_NotifyState(network, CANSM_STATE_NO_COMMUNICATION);
        ret = E_OK;
    }
    
    return ret;
}

/**
 * @brief Get current communication mode
 * @param network Network handle
 * @param mode Pointer to current mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanSM_GetCurrentComMode
 */
Std_ReturnType CanSM_GetCurrentComMode(
    NetworkHandleType network,
    ComM_ModeType* mode
)
{
    if (mode == NULL_PTR) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_GET_CURRENT_COM_MODE_API_ID, CANSM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (CanSM_Initialized == FALSE) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_GET_CURRENT_COM_MODE_API_ID, CANSM_E_UNINIT);
        return E_NOT_OK;
    }

    if (network >= CanSM_GetNetworkCount()) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_GET_CURRENT_COM_MODE_API_ID, CANSM_E_PARAM_NETWORK);
        return E_NOT_OK;
    }

    *mode = CanSM_NetworkMode[network];
    return E_OK;
}

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: CanSM_MainFunction
 */
void CanSM_MainFunction(void)
{
    if (CanSM_Initialized == FALSE || CanSM_ConfigPtr == NULL_PTR) {
        return;
    }

    for (uint8 i = 0u; i < CanSM_GetNetworkCount(); i++) {
        if (CanSM_NetworkState[i] == CANSM_STATE_BUS_OFF) {
            uint16 recoveryTicks = (uint16)(CanSM_ConfigPtr->BusOffRecoveryTimeMs / CANSM_MAINFUNCTION_PERIOD_MS);
            if (CanSM_BusOffTimer[i] < recoveryTicks) {
                CanSM_BusOffTimer[i]++;
            } else {
                uint8 controllerId = CanSM_GetControllerId(i);
                if (CanSM_BusOffCounter[i] <= CanSM_ConfigPtr->MaxBusOffRecoveryAttempts) {
                    CanIf_SetControllerMode(controllerId, CANIF_CS_STOPPED);
                    CanIf_SetControllerMode(controllerId, CANIF_CS_STARTED);
                    if (CanSM_RequestedMode[i] == COMM_SILENT_COMMUNICATION) {
                        CanIf_SetPduMode(controllerId, CANIF_TX_OFFLINE);
                        CanSM_NetworkState[i] = CANSM_STATE_SILENT_COMMUNICATION;
                    } else {
                        CanIf_SetPduMode(controllerId, CANIF_ONLINE);
                        CanSM_NetworkState[i] = CANSM_STATE_FULL_COMMUNICATION;
                    }
                    CanSM_BusOffTimer[i] = 0u;
                    CanSM_NotifyState(i, CanSM_NetworkState[i]);
                } else {
                    CanIf_SetControllerMode(controllerId, CANIF_CS_STOPPED);
                    CanIf_SetPduMode(controllerId, CANIF_OFFLINE);
                    CanSM_NetworkState[i] = CANSM_STATE_NO_COMMUNICATION;
                    CanSM_BusOffTimer[i] = 0u;
                    CanSM_NotifyState(i, CANSM_STATE_NO_COMMUNICATION);
                }
            }
            continue;
        }

        if ((CanSM_RequestedMode[i] == COMM_FULL_COMMUNICATION ||
             CanSM_RequestedMode[i] == COMM_SILENT_COMMUNICATION) &&
            CanSM_NetworkState[i] == CANSM_STATE_NO_COMMUNICATION) {
            uint8 controllerId = CanSM_GetControllerId(i);
            CanIf_SetControllerMode(controllerId, CANIF_CS_STARTED);
            if (CanSM_RequestedMode[i] == COMM_SILENT_COMMUNICATION) {
                CanIf_SetPduMode(controllerId, CANIF_TX_OFFLINE);
                CanSM_NetworkState[i] = CANSM_STATE_SILENT_COMMUNICATION;
            } else {
                CanIf_SetPduMode(controllerId, CANIF_ONLINE);
                CanSM_NetworkState[i] = CANSM_STATE_FULL_COMMUNICATION;
            }
            CanSM_NotifyState(i, CanSM_NetworkState[i]);
        } else if (CanSM_RequestedMode[i] == COMM_SILENT_COMMUNICATION &&
                   CanSM_NetworkState[i] == CANSM_STATE_FULL_COMMUNICATION) {
            uint8 controllerId = CanSM_GetControllerId(i);
            CanIf_SetPduMode(controllerId, CANIF_TX_OFFLINE);
            CanSM_NetworkState[i] = CANSM_STATE_SILENT_COMMUNICATION;
            CanSM_NotifyState(i, CANSM_STATE_SILENT_COMMUNICATION);
        } else if (CanSM_RequestedMode[i] != COMM_FULL_COMMUNICATION &&
                   CanSM_RequestedMode[i] != COMM_SILENT_COMMUNICATION &&
                   (CanSM_NetworkState[i] == CANSM_STATE_FULL_COMMUNICATION ||
                    CanSM_NetworkState[i] == CANSM_STATE_SILENT_COMMUNICATION)) {
            uint8 controllerId = CanSM_GetControllerId(i);
            CanIf_SetControllerMode(controllerId, CANIF_CS_STOPPED);
            CanIf_SetPduMode(controllerId, CANIF_OFFLINE);
            CanSM_NetworkState[i] = CANSM_STATE_NO_COMMUNICATION;
            CanSM_NotifyState(i, CANSM_STATE_NO_COMMUNICATION);
        }
    }
}

/**
 * @brief Controller bus-off indication (called by CanIf)
 * @param ControllerId Controller identifier
 * @details SWS Requirement: CanSM_ControllerBusOff
 */
void CanSM_ControllerBusOff(uint8 ControllerId)
{
    if (CanSM_Initialized == FALSE) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_CONTROLLER_BUS_OFF_API_ID, CANSM_E_UNINIT);
        return;
    }

    NetworkHandleType network = CanSM_GetNetworkFromController(ControllerId);

    if (network >= CanSM_GetNetworkCount()) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_CONTROLLER_BUS_OFF_API_ID, CANSM_E_PARAM_NETWORK);
        return;
    }

    CanSM_NetworkState[network] = CANSM_STATE_BUS_OFF;
    CanSM_BusOffCounter[network]++;
    CanSM_BusOffTimer[network] = 0u;
    CanSM_NotifyState(network, CANSM_STATE_NO_COMMUNICATION);
}

/**
 * @brief Controller mode indication (called by CanIf)
 * @param ControllerId Controller identifier
 * @param ControllerMode Controller mode
 * @details SWS Requirement: CanSM_ControllerModeIndication
 */
void CanSM_ControllerModeIndication(
    uint8 ControllerId,
    CanIf_ControllerModeType ControllerMode
)
{
    if (CanSM_Initialized == FALSE) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_CONTROLLER_MODE_INDICATION_API_ID, CANSM_E_UNINIT);
        return;
    }

    NetworkHandleType network = CanSM_GetNetworkFromController(ControllerId);

    if (network >= CanSM_GetNetworkCount()) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_CONTROLLER_MODE_INDICATION_API_ID, CANSM_E_PARAM_NETWORK);
        return;
    }

    if (ControllerMode == CANIF_CS_STARTED) {
        if (CanSM_RequestedMode[network] == COMM_SILENT_COMMUNICATION) {
            CanSM_NetworkState[network] = CANSM_STATE_SILENT_COMMUNICATION;
            CanSM_NotifyState(network, CANSM_STATE_SILENT_COMMUNICATION);
        } else {
            CanSM_NetworkState[network] = CANSM_STATE_FULL_COMMUNICATION;
            if (CanSM_RequestedMode[network] == COMM_FULL_COMMUNICATION) {
                CanSM_NotifyState(network, CANSM_STATE_FULL_COMMUNICATION);
            }
        }
    } else {
        CanSM_NetworkState[network] = CANSM_STATE_NO_COMMUNICATION;
        CanSM_NotifyState(network, CANSM_STATE_NO_COMMUNICATION);
    }
}

void CanSM_TransceiverModeIndication(
    NetworkHandleType network,
    CanTrcv_TrcvModeType TransceiverMode
)
{
    if (CanSM_Initialized == FALSE) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_TRCV_MODE_INDICATION_API_ID, CANSM_E_UNINIT);
        return;
    }

    if (network >= CanSM_GetNetworkCount()) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_TRCV_MODE_INDICATION_API_ID, CANSM_E_PARAM_NETWORK);
        return;
    }

    CanSM_TransceiverMode[network] = TransceiverMode;

    if (TransceiverMode != CANTRCV_TRCVMODE_NORMAL) {
        uint8 controllerId = CanSM_GetControllerId(network);
        CanIf_SetControllerMode(controllerId, CANIF_CS_STOPPED);
        CanIf_SetPduMode(controllerId, CANIF_OFFLINE);
        CanSM_NetworkState[network] = CANSM_STATE_NO_COMMUNICATION;
        CanSM_NotifyState(network, CANSM_STATE_NO_COMMUNICATION);
    }
}

Std_ReturnType CanSM_CheckWakeup(NetworkHandleType network)
{
    if (CanSM_Initialized == FALSE) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_CHECK_WAKEUP_API_ID, CANSM_E_UNINIT);
        return E_NOT_OK;
    }

    if (network >= CanSM_GetNetworkCount()) {
        Det_ReportError(CANSM_MODULE_ID, 0u, CANSM_CHECK_WAKEUP_API_ID, CANSM_E_PARAM_NETWORK);
        return E_NOT_OK;
    }

    return CanTrcv_CheckWakeup((uint8)network);
}

