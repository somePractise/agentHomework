/**
 * @file WdgIf.h
 * @brief Watchdog Interface - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module WdgIf
 */

#ifndef WDGIF_H
#define WDGIF_H

#include "Std_Types.h"

/* Module Version Information */
#define WDGIF_SW_MAJOR_VERSION    1u
#define WDGIF_SW_MINOR_VERSION    0u
#define WDGIF_SW_PATCH_VERSION    0u

/* Module ID */
#define WDGIF_MODULE_ID           43u

/* API IDs */
#define WDGIF_INIT_API_ID         0u
#define WDGIF_SETMODE_API_ID      1u
#define WDGIF_SETTRIGGER_API_ID   2u
#define WDGIF_GETVERSION_API_ID   3u
#define WDGIF_GETMODE_API_ID      4u

/* Error IDs */
#define WDGIF_E_UNINIT            0x01u
#define WDGIF_E_PARAM_POINTER     0x02u
#define WDGIF_E_PARAM_MODE        0x03u

typedef uint8 WdgIf_ModeType;
#define WDGIF_OFF_MODE  0u
#define WDGIF_SLOW_MODE 1u
#define WDGIF_FAST_MODE 2u

typedef struct {
    uint8 DeviceId;
    WdgIf_ModeType DefaultMode;
    uint16 DefaultTimeout;
    uint16 SlowTimeout;
    uint16 FastTimeout;
} WdgIf_DeviceConfigType;

typedef struct {
    const WdgIf_DeviceConfigType* Devices;
    uint8 DeviceCount;
} WdgIf_ConfigType;

/**
 * @brief Initialize Watchdog Interface
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: WdgIf_Init
 */
void WdgIf_Init(const WdgIf_ConfigType* ConfigPtr);

/**
 * @brief Set watchdog mode
 * @param Mode Requested mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: WdgIf_SetMode
 */
Std_ReturnType WdgIf_SetMode(WdgIf_ModeType Mode);

/**
 * @brief Get watchdog mode
 * @param ModePtr Pointer to mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: WdgIf_GetMode
 */
Std_ReturnType WdgIf_GetMode(WdgIf_ModeType* ModePtr);

/**
 * @brief Set trigger condition
 * @param timeout Timeout in ticks
 * @details SWS Requirement: WdgIf_SetTriggerCondition
 */
void WdgIf_SetTriggerCondition(uint16 timeout);

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information
 * @details SWS Requirement: WdgIf_GetVersionInfo
 */
void WdgIf_GetVersionInfo(Std_VersionInfoType* versioninfo);

#endif /* WDGIF_H */
