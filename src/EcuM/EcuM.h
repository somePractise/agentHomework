/**
 * @file EcuM.h
 * @brief ECU State Manager - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module EcuM
 */

#ifndef ECUM_H
#define ECUM_H

#include "Std_Types.h"

/* Module Version Information */
#define ECUM_SW_MAJOR_VERSION    1u
#define ECUM_SW_MINOR_VERSION    0u
#define ECUM_SW_PATCH_VERSION    0u

/* Module ID */
#define ECUM_MODULE_ID           10u

/* API IDs */
#define ECUM_INIT_API_ID           0u
#define ECUM_STARTUP_TWO_API_ID    1u
#define ECUM_STARTUP_THREE_API_ID  2u
#define ECUM_SHUTDOWN_API_ID       3u
#define ECUM_GODOWN_API_ID         4u
#define ECUM_GOSLEEP_API_ID        5u
#define ECUM_REQUEST_RUN_API_ID    6u
#define ECUM_ENABLE_WAKEUP_API_ID  7u
#define ECUM_DISABLE_WAKEUP_API_ID 8u
#define ECUM_CHECK_WAKEUP_API_ID   9u
#define ECUM_GET_STATE_API_ID      10u
#define ECUM_SET_WAKEUP_API_ID     11u
#define ECUM_STARTUP_ONE_API_ID    12u

/* Error IDs */
#define ECUM_E_UNINIT            0x01u
#define ECUM_E_PARAM_POINTER     0x02u
#define ECUM_E_PARAM_VALUE       0x03u

/* Wake-up Source Types */
typedef uint8 EcuM_WakeupSourceType;
#define ECUM_WKSOURCE_NONE       0x00u
#define ECUM_WKSOURCE_CAN        0x01u
#define ECUM_WKSOURCE_POWER      0x02u

/* Wake-up Status */
typedef uint8 EcuM_WakeupStatusType;
#define ECUM_WKSTATUS_NONE       0x00u
#define ECUM_WKSTATUS_PENDING    0x01u
#define ECUM_WKSTATUS_VALIDATED  0x02u
#define ECUM_WKSTATUS_EXPIRED    0x03u

/* ECU State */
typedef uint8 EcuM_StateType;
#define ECUM_STATE_OFF           0x00u
#define ECUM_STATE_STARTUP_ONE   0x01u
#define ECUM_STATE_STARTUP_TWO   0x02u
#define ECUM_STATE_STARTUP_THREE 0x03u
#define ECUM_STATE_RUN           0x04u
#define ECUM_STATE_POST_RUN      0x05u
#define ECUM_STATE_SHUTDOWN      0x06u
#define ECUM_STATE_SLEEP         0x07u

/* Shutdown Target */
typedef uint8 EcuM_ShutdownTargetType;
#define ECUM_SHUTDOWN_TARGET_OFF 0x00u
#define ECUM_SHUTDOWN_TARGET_RESET 0x01u

/* Configuration Type */
typedef struct {
    EcuM_ShutdownTargetType DefaultShutdownTarget;
    EcuM_WakeupSourceType EnabledWakeupSources;
    uint8 DefaultNetwork;
} EcuM_ConfigType;

/**
 * @brief Initialize ECU State Manager
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: EcuM_Init
 */
void EcuM_Init(const EcuM_ConfigType* ConfigPtr);

/**
 * @brief Startup One - Initialize hardware
 * @details SWS Requirement: EcuM_StartupOne
 */
void EcuM_StartupOne(void);

/**
 * @brief Startup Two - Initialize BSW modules
 * @details SWS Requirement: EcuM_StartupTwo
 */
void EcuM_StartupTwo(void);

/**
 * @brief Startup Three - Initialize application
 * @details SWS Requirement: EcuM_StartupThree
 */
void EcuM_StartupThree(void);

/**
 * @brief Request RUN mode
 * @details SWS Requirement: EcuM_RequestRUN
 */
void EcuM_RequestRUN(void);

/**
 * @brief Release RUN mode
 * @details SWS Requirement: EcuM_ReleaseRUN
 */
void EcuM_ReleaseRUN(void);

/**
 * @brief Request POST_RUN mode
 * @details SWS Requirement: EcuM_RequestPOST_RUN
 */
void EcuM_RequestPOST_RUN(void);

/**
 * @brief Request SHUTDOWN
 * @details SWS Requirement: EcuM_RequestSHUTDOWN
 */
void EcuM_RequestSHUTDOWN(void);

/**
 * @brief Shutdown ECU
 * @return E_OK if shutdown successful, E_NOT_OK otherwise
 * @details SWS Requirement: EcuM_Shutdown
 */
Std_ReturnType EcuM_Shutdown(void);

/**
 * @brief Go down sequence
 * @details SWS Requirement: EcuM_GoDown
 */
void EcuM_GoDown(void);

/**
 * @brief Go to sleep (polling mode)
 * @details SWS Requirement: EcuM_GoPoll
 */
void EcuM_GoPoll(void);

/**
 * @brief Go to sleep (interrupt mode)
 * @details SWS Requirement: EcuM_GoSleep
 */
void EcuM_GoSleep(void);

/**
 * @brief Enable wake-up sources
 * @param wakeupSource Wake-up source to enable
 * @details SWS Requirement: EcuM_EnableWakeupSources
 */
void EcuM_EnableWakeupSources(EcuM_WakeupSourceType wakeupSource);

/**
 * @brief Disable wake-up sources
 * @param wakeupSource Wake-up source to disable
 * @details SWS Requirement: EcuM_DisableWakeupSources
 */
void EcuM_DisableWakeupSources(EcuM_WakeupSourceType wakeupSource);

/**
 * @brief Check wake-up status
 * @param wakeupSource Wake-up source to check
 * @return Wake-up status
 * @details SWS Requirement: EcuM_CheckWakeup
 */
EcuM_WakeupStatusType EcuM_CheckWakeup(EcuM_WakeupSourceType wakeupSource);

/**
 * @brief Set wake-up event (called by drivers)
 * @param wakeupSource Wake-up source to set
 * @details SWS Requirement: EcuM_SetWakeupEvent
 */
void EcuM_SetWakeupEvent(EcuM_WakeupSourceType wakeupSource);

/**
 * @brief Get current state
 * @return Current ECU state
 * @details SWS Requirement: EcuM_GetState
 */
EcuM_StateType EcuM_GetState(void);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: EcuM_MainFunction
 */
void EcuM_MainFunction(void);

#endif /* ECUM_H */
