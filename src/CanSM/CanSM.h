/**
 * @file CanSM.h
 * @brief CAN State Manager - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanSM
 */

#ifndef CANSM_H
#define CANSM_H

#include "Std_Types.h"
#include "ComM_Types.h"
#include "CanIf_Types.h"
#include "CanSM_Types.h"
#include "CanSM_Cfg.h"
#include "CanTrcv_Types.h"

/* Module Version Information */
#define CANSM_SW_MAJOR_VERSION    1u
#define CANSM_SW_MINOR_VERSION    0u
#define CANSM_SW_PATCH_VERSION    0u

/* Module ID */
#define CANSM_MODULE_ID           22u

/* API IDs */
#define CANSM_INIT_API_ID         0u
#define CANSM_REQUEST_COM_MODE_API_ID 1u
#define CANSM_GET_CURRENT_COM_MODE_API_ID 2u
#define CANSM_MAINFUNCTION_API_ID 3u
#define CANSM_CONTROLLER_BUS_OFF_API_ID 4u
#define CANSM_CONTROLLER_MODE_INDICATION_API_ID 5u
#define CANSM_TRCV_MODE_INDICATION_API_ID 6u
#define CANSM_CHECK_WAKEUP_API_ID 7u

/* Error IDs */
#define CANSM_E_UNINIT            0x01u
#define CANSM_E_PARAM_POINTER     0x02u
#define CANSM_E_PARAM_NETWORK     0x03u

/* Network Handle Type */
typedef uint8 NetworkHandleType;
#define CANSM_NETWORK_CAN         0u

extern const CanSM_ConfigType CanSM_Config;

/**
 * @brief Initialize CAN State Manager
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: CanSM_Init
 */
void CanSM_Init(const CanSM_ConfigType* ConfigPtr);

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
);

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
);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: CanSM_MainFunction
 */
void CanSM_MainFunction(void);

/**
 * @brief Controller bus-off indication (called by CanIf)
 * @param ControllerId Controller identifier
 * @details SWS Requirement: CanSM_ControllerBusOff
 */
void CanSM_ControllerBusOff(uint8 ControllerId);

/**
 * @brief Controller mode indication (called by CanIf)
 * @param ControllerId Controller identifier
 * @param ControllerMode Controller mode
 * @details SWS Requirement: CanSM_ControllerModeIndication
 */
void CanSM_ControllerModeIndication(
    uint8 ControllerId,
    CanIf_ControllerModeType ControllerMode
);

/**
 * @brief Transceiver mode indication (called by CanTrcv)
 * @param network Network handle
 * @param TransceiverMode Transceiver mode
 * @details SWS Requirement: CanSM_TransceiverModeIndication
 */
void CanSM_TransceiverModeIndication(
    NetworkHandleType network,
    CanTrcv_TrcvModeType TransceiverMode
);

/**
 * @brief Check wakeup for a network (polling)
 * @param network Network handle
 * @return E_OK if wakeup detected, E_NOT_OK otherwise
 * @details SWS Requirement: CanSM_CheckWakeup
 */
Std_ReturnType CanSM_CheckWakeup(NetworkHandleType network);

/**
 * @brief Asynchronous wakeup indication (Phase 5c).
 * @param network Network handle whose transceiver detected a wakeup pulse.
 * @return E_OK if the indication was latched, E_NOT_OK for invalid network.
 * @details SWS_CanSM R24-11 companion to CanSM_CheckWakeup. Call sites:
 *          EcuM wakeup ISR path, CanTrcv wakeup notification, or any
 *          async source that needs to drive CanSM toward COM restart.
 *          On the next CanSM_TransceiverModeIndication(NORMAL) the latched
 *          wakeup drives the network to FULL_COMMUNICATION and fires
 *          ComM_BusSm_ModeIndication + BswM_CurrentState.
 */
Std_ReturnType CanSM_WakeupIndication(NetworkHandleType network);

#endif /* CANSM_H */

