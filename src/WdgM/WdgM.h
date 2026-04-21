/**
 * @file WdgM.h
 * @brief Watchdog Manager - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module WdgM
 */

#ifndef WDGM_H
#define WDGM_H

#include "Std_Types.h"

/* Module Version Information */
#define WDGM_SW_MAJOR_VERSION    1u
#define WDGM_SW_MINOR_VERSION    0u
#define WDGM_SW_PATCH_VERSION    0u

/* Module ID */
#define WDGM_MODULE_ID           44u

/* API IDs */
#define WDGM_INIT_API_ID         0u
#define WDGM_SETMODE_API_ID      1u
#define WDGM_MAINFUNCTION_API_ID 2u
#define WDGM_CHECKPOINT_API_ID   3u
#define WDGM_GETGLOBAL_API_ID    4u
#define WDGM_GETLOCAL_API_ID     5u
#define WDGM_GETMODE_API_ID      6u
#define WDGM_GETVERSION_API_ID   7u

/* Error IDs */
#define WDGM_E_UNINIT            0x01u
#define WDGM_E_PARAM_POINTER     0x02u
#define WDGM_E_PARAM_SEID        0x03u
#define WDGM_E_PARAM_MODE        0x04u

typedef uint16 WdgM_SupervisedEntityIdType;
typedef uint16 WdgM_CheckpointIdType;

typedef uint8 WdgM_ModeType;
#define WDGM_MODE_OFF  0u
#define WDGM_MODE_SLOW 1u
#define WDGM_MODE_FAST 2u

typedef uint8 WdgM_LocalStatusType;
#define WDGM_LOCAL_STATUS_OK          0u
#define WDGM_LOCAL_STATUS_FAILED      1u
#define WDGM_LOCAL_STATUS_EXPIRED     2u
#define WDGM_LOCAL_STATUS_DEACTIVATED 3u

typedef uint8 WdgM_GlobalStatusType;
#define WDGM_GLOBAL_STATUS_OK       0u
#define WDGM_GLOBAL_STATUS_FAILED   1u
#define WDGM_GLOBAL_STATUS_EXPIRED  2u
#define WDGM_GLOBAL_STATUS_STOPPED  3u

typedef struct {
    WdgM_SupervisedEntityIdType EntityId;
    uint16 MinAlive;
    uint16 MaxAlive;
} WdgM_EntityConfigType;

typedef struct {
    WdgM_ModeType DefaultMode;
    uint16 SlowTriggerTimeout;
    uint16 FastTriggerTimeout;
    const WdgM_EntityConfigType* Entities;
    uint8 EntityCount;
} WdgM_ConfigType;

/**
 * @brief Initialize Watchdog Manager
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: WdgM_Init
 */
void WdgM_Init(const WdgM_ConfigType* ConfigPtr);

/**
 * @brief Set watchdog mode
 * @param Mode Requested mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: WdgM_SetMode
 */
Std_ReturnType WdgM_SetMode(WdgM_ModeType Mode);

/**
 * @brief Get watchdog mode
 * @param ModePtr Pointer to mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: WdgM_GetMode
 */
Std_ReturnType WdgM_GetMode(WdgM_ModeType* ModePtr);

/**
 * @brief Checkpoint reached notification
 * @param SEID Supervised entity identifier
 * @param CheckpointId Checkpoint identifier
 * @return E_OK if accepted, E_NOT_OK otherwise
 * @details SWS Requirement: WdgM_CheckpointReached
 */
Std_ReturnType WdgM_CheckpointReached(
    WdgM_SupervisedEntityIdType SEID,
    WdgM_CheckpointIdType CheckpointId
);

/**
 * @brief Get global status
 * @param StatusPtr Pointer to global status
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: WdgM_GetGlobalStatus
 */
Std_ReturnType WdgM_GetGlobalStatus(WdgM_GlobalStatusType* StatusPtr);

/**
 * @brief Get local status for a supervised entity
 * @param SEID Supervised entity identifier
 * @param StatusPtr Pointer to local status
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: WdgM_GetLocalStatus
 */
Std_ReturnType WdgM_GetLocalStatus(
    WdgM_SupervisedEntityIdType SEID,
    WdgM_LocalStatusType* StatusPtr
);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: WdgM_MainFunction
 */
void WdgM_MainFunction(void);

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information
 * @details SWS Requirement: WdgM_GetVersionInfo
 */
void WdgM_GetVersionInfo(Std_VersionInfoType* versioninfo);

#endif /* WDGM_H */
