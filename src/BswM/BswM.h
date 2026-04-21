/**
 * @file BswM.h
 * @brief Basic Software Mode Manager - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module BswM
 */

#ifndef BSWM_H
#define BSWM_H

#include "Std_Types.h"
#include "ComM_Types.h"

/* Module Version Information */
#define BSWM_SW_MAJOR_VERSION    1u
#define BSWM_SW_MINOR_VERSION    0u
#define BSWM_SW_PATCH_VERSION    0u

/* Module ID */
#define BSWM_MODULE_ID           11u

/* API IDs */
#define BSWM_INIT_API_ID         0u
#define BSWM_REQUEST_MODE_API_ID 1u
#define BSWM_CURRENT_STATE_API_ID 2u
#define BSWM_MAINFUNCTION_API_ID 3u

/* Error IDs */
#define BSWM_E_UNINIT            0x01u
#define BSWM_E_PARAM_POINTER     0x02u
#define BSWM_E_PARAM_VALUE       0x03u

/* Network Handle Type */
typedef uint8 NetworkHandleType;
#define BSWM_NETWORK_CAN         0u

/* BswM Mode Type */
typedef uint8 BswM_ModeType;
#define BSWM_MODE_NO_COMMUNICATION 0u
#define BSWM_MODE_FULL_COMMUNICATION 1u
#define BSWM_MODE_SHUTDOWN       2u
#define BSWM_MODE_INVALID        0xFFu

/* BswM State Type */
typedef uint8 BswM_StateType;
#define BSWM_STATE_NO_COMMUNICATION 0u
#define BSWM_STATE_FULL_COMMUNICATION 1u
#define BSWM_STATE_SILENT_COMMUNICATION 2u
#define BSWM_STATE_INVALID          0xFFu

/* BswM Action Type */
typedef uint8 BswM_ActionType;
#define BSWM_ACTION_CANSM_REQUEST_MODE 1u
#define BSWM_ACTION_COMM_REQUEST_MODE  2u

typedef struct {
    BswM_ActionType Action;
    uint8 Param;
} BswM_ActionItemType;

typedef struct {
    const BswM_ActionItemType* Actions;
    uint8 ActionCount;
} BswM_ActionListType;

typedef struct {
    NetworkHandleType Network;
    BswM_ModeType RequestedMode;
    BswM_StateType CurrentState;
    const BswM_ActionListType* ActionList;
} BswM_RuleType;

/* Configuration Type */
typedef struct {
    uint8 NetworkCount;
    const BswM_RuleType* Rules;
    uint8 RuleCount;
} BswM_ConfigType;

extern const BswM_ConfigType BswM_Config;

/**
 * @brief Initialize Basic Software Mode Manager
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: BswM_Init
 */
void BswM_Init(const BswM_ConfigType* ConfigPtr);

/**
 * @brief Request mode for network
 * @param network Network handle
 * @param mode Requested mode
 * @details SWS Requirement: BswM_RequestMode
 */
void BswM_RequestMode(NetworkHandleType network, BswM_ModeType mode);

/**
 * @brief Report current state
 * @param network Network handle
 * @param state Current state
 * @details SWS Requirement: BswM_CurrentState
 */
void BswM_CurrentState(NetworkHandleType network, BswM_StateType state);

/**
 * @brief Action: Request CanSM mode
 * @param network Network handle
 * @param mode Requested mode
 * @details Called by BswM rule engine
 */
void BswM_Action_CanSM_RequestMode(NetworkHandleType network, BswM_ModeType mode);

/**
 * @brief Action: Request ComM mode
 * @param network Network handle
 * @param mode Requested mode
 * @details Called by BswM rule engine
 */
void BswM_Action_ComM_RequestMode(NetworkHandleType network, BswM_ModeType mode);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: BswM_MainFunction
 */
void BswM_MainFunction(void);

#endif /* BSWM_H */

