/**
 * @file Mcu_Arch.h
 * @brief Mcu MCAL API seam — canonical type and function contract.
 *
 * Both the iLLD adapter (mcal/TC3xx/Mcu/Mcu_iLLD_Adapter.c) and any future
 * backend implement every signature declared here.
 * No iLLD types cross this boundary.
 */

#ifndef MCU_ARCH_H
#define MCU_ARCH_H

#include "Std_Types.h"

/* ---- module identification ----------------------------------------------- */
#define MCU_VENDOR_ID           1u
#define MCU_MODULE_ID           101u
#define MCU_SW_MAJOR_VERSION    1u
#define MCU_SW_MINOR_VERSION    0u
#define MCU_SW_PATCH_VERSION    0u

/* ---- API service IDs ----------------------------------------------------- */
#define MCU_INIT_API_ID                 0x00u
#define MCU_INIT_CLOCK_API_ID           0x01u
#define MCU_DISTRIBUTE_PLL_CLOCK_API_ID 0x02u
#define MCU_GET_PLL_STATUS_API_ID       0x04u
#define MCU_GET_RESET_REASON_API_ID     0x05u
#define MCU_SET_MODE_API_ID             0x08u
#define MCU_PERFORM_RESET_API_ID        0x07u

/* ---- DET error IDs ------------------------------------------------------- */
#define MCU_E_UNINIT            0x01u
#define MCU_E_PARAM_POINTER     0x02u
#define MCU_E_PARAM_CLOCK       0x03u
#define MCU_E_PARAM_MODE        0x08u
#define MCU_E_PLL_NOT_LOCKED    0x0Au

/* ---- Dem event IDs reported by the Mcu MCAL ------------------------------
 * AUTOSAR SWS_Mcu_00255 allows Mcu_DistributePllClock to report a production
 * error when the PLL fails to lock. Until a Dem generator produces
 * Dem_Cfg.h, this project-assigned event ID lets integrators wire a DTC
 * reaction without changing adapter code. Event ID 0 stays reserved for
 * uninitialised / wildcard use. */
#define DEM_EVENT_MCU_PLL_NOT_LOCKED    1u

/* ---- types --------------------------------------------------------------- */
typedef uint8  Mcu_ResetType;
#define MCU_RESET_POWER_ON      0x00u
#define MCU_RESET_WATCHDOG      0x01u
#define MCU_RESET_SOFTWARE      0x02u
#define MCU_RESET_EXTERNAL      0x03u

typedef uint8  Mcu_ModeType;
#define MCU_MODE_NORMAL         0x00u
#define MCU_MODE_SLEEP          0x01u
#define MCU_MODE_STANDBY        0x02u

typedef uint8  Mcu_PllStatusType;
#define MCU_PLL_UNLOCKED        0x00u
#define MCU_PLL_LOCKED          0x01u
#define MCU_PLL_STATUS_UNDEFINED 0x02u

typedef uint8  Mcu_ClockType;    /* index into ClockSettingConfig[] */

/* ---- clock setting ------------------------------------------------------- */
typedef struct {
    uint32 PllFreqHz;           /* target fPLL in Hz — e.g. 300000000 */
    uint32 CanClockHz;          /* target fCAN in Hz — e.g. 80000000  */
    uint32 PeriphClockHz;       /* target fSPB / peripheral clock      */
} Mcu_ClockSettingConfigType;

typedef struct {
    const Mcu_ClockSettingConfigType *ClockSettingConfig;
    uint8                             ClockSettingCount;
    uint8                             DefaultClockSetting;
} Mcu_ConfigType;

/* =========================================================================
 * API function declarations
 * ========================================================================= */

void Mcu_Init(const Mcu_ConfigType *ConfigPtr);

Std_ReturnType    Mcu_InitClock(Mcu_ClockType ClockSetting);
Std_ReturnType    Mcu_DistributePllClock(void);
Mcu_PllStatusType Mcu_GetPllStatus(void);
Mcu_ResetType     Mcu_GetResetReason(void);
void              Mcu_SetMode(Mcu_ModeType McuMode);
void              Mcu_PerformReset(void);

/* ---- non-AUTOSAR helper used by CAN MCAL --------------------------------- */
uint32 Mcu_GetCanClockFrequency(uint8 ControllerId);

/* Returns the Mcu_ClockType currently prepared by Mcu_InitClock (the index
 * into Mcu_ConfigType.ClockSettingConfig). Integrators can use this to
 * validate that the expected clock setting is live without re-reading the
 * SCU registers. Returns 0 before Mcu_InitClock has run. */
Mcu_ClockType Mcu_GetActiveClock(void);

void Mcu_GetVersionInfo(Std_VersionInfoType *versioninfo);

#endif /* MCU_ARCH_H */
