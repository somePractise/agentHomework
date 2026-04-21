/**
 * @file Mcu.h
 * @brief Microcontroller Driver - Header File
 * @details AUTOSAR MCAL SWS compliant implementation for TC3xx family
 * @module Mcu
 * @target TC3xx (TC397, TC387, etc.)
 */

#ifndef MCU_H
#define MCU_H

#include "Std_Types.h"

/* Module Version Information */
#define MCU_SW_MAJOR_VERSION    1u
#define MCU_SW_MINOR_VERSION    0u
#define MCU_SW_PATCH_VERSION    0u

/* Module ID */
#define MCU_MODULE_ID           32u

/* API IDs */
#define MCU_INIT_API_ID         0u
#define MCU_SET_MODE_API_ID     1u
#define MCU_GET_RESET_REASON_API_ID 2u

/* Error IDs */
#define MCU_E_UNINIT            0x01u
#define MCU_E_PARAM_POINTER     0x02u
#define MCU_E_PARAM_MODE        0x03u
#define MCU_E_PARAM_CLOCK       0x04u

/* Reset Reason Type */
typedef uint8 Mcu_ResetType;
#define MCU_RESET_POWER_ON      0x00u
#define MCU_RESET_WATCHDOG      0x01u
#define MCU_RESET_SOFTWARE      0x02u
#define MCU_RESET_EXTERNAL      0x03u

/* MCU Mode Type */
typedef uint8 Mcu_ModeType;
#define MCU_MODE_NORMAL         0x00u
#define MCU_MODE_SLEEP          0x01u
#define MCU_MODE_STOP           0x02u

/* Clock Type */
typedef uint8 Mcu_ClockType;
#define MCU_CLOCK_FBACK         0x00u  /* fBACK */
#define MCU_CLOCK_FPLL          0x01u  /* fPLL */
#define MCU_CLOCK_FOSC          0x02u  /* fOSC */

/* Clock Configuration Type */
typedef struct {
    Mcu_ClockType ClockSource;
    uint32 ClockFrequency;   /* Frequency in Hz */
} Mcu_ClockConfigType;

/* Configuration Type */
typedef struct {
    const Mcu_ClockConfigType* ClockConfig;
    uint8 ClockConfigSize;
} Mcu_ConfigType;

/**
 * @brief Initialize MCU driver
 * @param ConfigPtr Pointer to configuration
 * @details AUTOSAR MCAL SWS: Mcu_Init
 */
void Mcu_Init(const Mcu_ConfigType* ConfigPtr);

/**
 * @brief Set MCU mode
 * @param McuMode MCU mode
 * @details AUTOSAR MCAL SWS: Mcu_SetMode
 */
void Mcu_SetMode(Mcu_ModeType McuMode);

/**
 * @brief Get reset reason
 * @return Reset reason
 * @details AUTOSAR MCAL SWS: Mcu_GetResetReason
 */
Mcu_ResetType Mcu_GetResetReason(void);

/**
 * @brief Get clock frequency
 * @param Clock Clock type
 * @return Clock frequency in Hz
 * @details AUTOSAR MCAL SWS: Mcu_GetPllStatus
 */
uint32 Mcu_GetClockFrequency(Mcu_ClockType Clock);

/**
 * @brief Get CAN clock frequency
 * @param ControllerId CAN controller identifier
 * @return CAN clock frequency in Hz
 * @details Helper function for CAN driver
 */
uint32 Mcu_GetCanClockFrequency(uint8 ControllerId);

/**
 * @brief Perform software reset
 * @details AUTOSAR MCAL SWS: Mcu_PerformReset
 */
void Mcu_PerformReset(void);

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information structure
 * @details AUTOSAR MCAL SWS: Mcu_GetVersionInfo
 */
void Mcu_GetVersionInfo(Std_VersionInfoType* versioninfo);

#endif /* MCU_H */

