/**
 * @file Nm.h
 * @brief Network Management - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module Nm
 */

#ifndef NM_H
#define NM_H

#include "Std_Types.h"

/* Module Version Information */
#define NM_SW_MAJOR_VERSION    1u
#define NM_SW_MINOR_VERSION    0u
#define NM_SW_PATCH_VERSION    0u

/* Module ID */
#define NM_MODULE_ID           29u

/* API IDs */
#define NM_INIT_API_ID         0u
#define NM_NETWORK_REQUEST_API_ID 1u
#define NM_NETWORK_RELEASE_API_ID 2u
#define NM_GET_STATE_API_ID    3u
#define NM_MAINFUNCTION_API_ID 4u

/* Error IDs */
#define NM_E_UNINIT            0x01u
#define NM_E_PARAM_POINTER     0x02u
#define NM_E_PARAM_NETWORK     0x03u

typedef uint8 Nm_ModeType;
#define NM_MODE_BUS_SLEEP 0u
#define NM_MODE_NETWORK 1u

typedef uint8 Nm_StateType;
#define NM_STATE_BUS_SLEEP        0u
#define NM_STATE_PREPARE_BUS_SLEEP 1u
#define NM_STATE_REPEAT_MESSAGE   2u
#define NM_STATE_NORMAL_OPERATION 3u

typedef struct {
    uint8 NetworkCount;
} Nm_ConfigType;

/**
 * @brief Initialize NM
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: Nm_Init
 */
void Nm_Init(const Nm_ConfigType* ConfigPtr);

/**
 * @brief Request network
 * @param NetworkHandle Network handle
 * @details SWS Requirement: Nm_NetworkRequest
 */
void Nm_NetworkRequest(uint8 NetworkHandle);

/**
 * @brief Release network
 * @param NetworkHandle Network handle
 * @details SWS Requirement: Nm_NetworkRelease
 */
void Nm_NetworkRelease(uint8 NetworkHandle);

/**
 * @brief Get NM state and mode
 * @param NetworkHandle Network handle
 * @param StatePtr Pointer to state
 * @param ModePtr Pointer to mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: Nm_GetState
 */
Std_ReturnType Nm_GetState(uint8 NetworkHandle, Nm_StateType* StatePtr, Nm_ModeType* ModePtr);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: Nm_MainFunction
 */
void Nm_MainFunction(void);

#endif /* NM_H */
