/**
 * @file EcuM.c
 * @brief ECU State Manager - Implementation
 * @details AUTOSAR SWS R24-11 compliant
 * @module EcuM
 */

#include "EcuM.h"
#include "EcuM_Cfg.h"
#include "Det.h"
#include "Dem.h"
#include "BswM.h"
/* R24-11 seams: Mcu_Cfg.h now brings Mcu_Arch.h and Can_Cfg.h brings Can_Arch.h.
 * The legacy "Mcu.h" and "Can.h" are NOT included here — they would re-define
 * Mcu_ConfigType / Can_HwType with the pre-R24-11 flat layouts and collide
 * with the Arch versions inside this same TU. EcuM only needs the symbols
 * reached via the *_Cfg.h + CanIf.h / Mcu_Arch.h chain. */
#include "Port.h"
#include "Mcu_Cfg.h"
#include "Port_Cfg.h"
#include "Can_Cfg.h"
#include "Adc_Cfg.h"
#include "Pwm_Cfg.h"
#include "CanSM.h"
#include "CanTrcv.h"
#include "CanIf.h"
#include "PduR.h"
#include "Com.h"
#include "ComM.h"
#include "BswM_Cfg.h"
#include "CanSM_Cfg.h"
#include "CanTrcv_Cfg.h"
#include "ComM_Cfg.h"
#include "Nm_Cfg.h"
#include "CanNm_Cfg.h"
#include "CanTp_Cfg.h"
#include "Nm.h"
#include "CanNm.h"
#include "CanTp.h"
#include "WdgIf.h"
#include "WdgM.h"
#include "CryIf.h"
#include "Csm.h"
#include "Crypto.h"
#include "KeyM.h"
#include "SecOC.h"
#include "StbM.h"
#include "Xcp.h"
#include "CanIf_Cfg.h"
#include "PduR_Cfg.h"
#include "Com_Cfg.h"
#include "WdgIf_Cfg.h"
#include "WdgM_Cfg.h"
#include "Dio.h"
#include "Adc.h"
#include "Pwm.h"
#include "Dma.h"
#include "Rte.h"

/* Internal state */
static boolean EcuM_Initialized = FALSE;
static const EcuM_ConfigType* EcuM_ConfigPtr = NULL_PTR;
static EcuM_StateType EcuM_CurrentState = ECUM_STATE_OFF;
static EcuM_ShutdownTargetType EcuM_ShutdownTarget = ECUM_SHUTDOWN_TARGET_OFF;
static EcuM_WakeupSourceType EcuM_EnabledWakeupSources = ECUM_WKSOURCE_NONE;
static EcuM_WakeupSourceType EcuM_PendingWakeupSources = ECUM_WKSOURCE_NONE;
static boolean EcuM_ShutdownRequested = FALSE;

/**
 * @brief Initialize ECU State Manager
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: EcuM_Init
 */
void EcuM_Init(const EcuM_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_INIT_API_ID, ECUM_E_PARAM_POINTER);
        return;
    }

    EcuM_ConfigPtr = ConfigPtr;
    EcuM_ShutdownTarget = ConfigPtr->DefaultShutdownTarget;
    EcuM_EnabledWakeupSources = ConfigPtr->EnabledWakeupSources;
    EcuM_CurrentState = ECUM_STATE_STARTUP_ONE;
    EcuM_ShutdownRequested = FALSE;
    EcuM_PendingWakeupSources = ECUM_WKSOURCE_NONE;
    EcuM_Initialized = TRUE;
}

/**
 * @brief Startup One - Initialize hardware
 * @details Called by application after EcuM_Init
 * @todo Implement hardware initialization sequence
 */
void EcuM_StartupOne(void)
{
    if (EcuM_Initialized == FALSE) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_STARTUP_ONE_API_ID, ECUM_E_UNINIT);
        return;
    }

    Mcu_Init(&Mcu_Config);
    /* Two-phase PLL bring-up (SWS_Mcu_00250 / SWS_Mcu_00255):
     *   1. Mcu_InitClock   — populate PLL configuration (no HW writes).
     *   2. Mcu_DistributePllClock — start PLL, wait lock, switch CPU → PLL.
     * Until this sequence runs, the CPU runs on the backup oscillator. Return
     * values are intentionally discarded: EcuM has no recovery path here, and
     * Mcu_DistributePllClock raises DET with MCU_E_PLL_NOT_LOCKED on failure.
     * Downstream: a future Dem reaction hook should latch PLL failure into a
     * persistent DTC; TODO tracked as a Phase 4 item. */
    (void)Mcu_InitClock(Mcu_Config.DefaultClockSetting);
    (void)Mcu_DistributePllClock();

    Port_Init(&Port_Config);
    
    Can_Init(&Can_Config);
    CanTrcv_Init(&CanTrcv_Config);
    Dio_Init();
    Adc_Init(&Adc_Config);
    Pwm_Init(&Pwm_Config);
    Dma_Init();
    
    EcuM_CurrentState = ECUM_STATE_STARTUP_TWO;
}

/**
 * @brief Startup Two - Initialize BSW modules
 * @details SWS Requirement: EcuM_StartupTwo
 */
void EcuM_StartupTwo(void)
{
    Det_Init();
    Dem_Init(NULL_PTR);

    WdgIf_Init(&WdgIf_Config);
    WdgM_Init(&WdgM_Config);
    
    BswM_Init(&BswM_Config);
    
    CanSM_Init(&CanSM_Config);
    
    CanIf_Init(&CanIf_Config);
    
    PduR_Init(&PduR_Config);
    
    Com_Init(&Com_Config);

    Nm_Init(&Nm_Config);
    CanNm_Init(&CanNm_Config);
    CanTp_Init(&CanTp_Config);
    ComM_Init(&ComM_Config);

    CryIf_Init(NULL_PTR);
    Csm_Init(NULL_PTR);
    Crypto_Init(NULL_PTR);
    KeyM_Init(NULL_PTR);
    SecOC_Init(NULL_PTR);
    StbM_Init(NULL_PTR);
    Xcp_Init(NULL_PTR);
    
    EcuM_CurrentState = ECUM_STATE_STARTUP_THREE;
}

/**
 * @brief Startup Three - Initialize application
 * @details SWS Requirement: EcuM_StartupThree
 */
void EcuM_StartupThree(void)
{
    /* Application_Init(); */
    Rte_Init();

    EcuM_RequestRUN();
}

/**
 * @brief Request RUN mode
 * @details SWS Requirement: EcuM_RequestRUN
 */
void EcuM_RequestRUN(void)
{
    if (EcuM_CurrentState == ECUM_STATE_STARTUP_THREE || EcuM_CurrentState == ECUM_STATE_POST_RUN) {
        uint8 network = (EcuM_ConfigPtr != NULL_PTR) ? EcuM_ConfigPtr->DefaultNetwork : BSWM_NETWORK_CAN;
        BswM_RequestMode(network, BSWM_MODE_FULL_COMMUNICATION);
        EcuM_CurrentState = ECUM_STATE_RUN;
    }
}

/**
 * @brief Release RUN mode
 * @details SWS Requirement: EcuM_ReleaseRUN
 */
void EcuM_ReleaseRUN(void)
{
    if (EcuM_CurrentState == ECUM_STATE_RUN) {
        uint8 network = (EcuM_ConfigPtr != NULL_PTR) ? EcuM_ConfigPtr->DefaultNetwork : BSWM_NETWORK_CAN;
        BswM_RequestMode(network, BSWM_MODE_NO_COMMUNICATION);
        EcuM_CurrentState = ECUM_STATE_POST_RUN;
    }
}

/**
 * @brief Request POST_RUN mode
 * @details SWS Requirement: EcuM_RequestPOST_RUN
 */
void EcuM_RequestPOST_RUN(void)
{
    if (EcuM_CurrentState == ECUM_STATE_RUN) {
        EcuM_CurrentState = ECUM_STATE_POST_RUN;
    }
}

/**
 * @brief Request SHUTDOWN
 * @details SWS Requirement: EcuM_RequestSHUTDOWN
 */
void EcuM_RequestSHUTDOWN(void)
{
    if (EcuM_Initialized == FALSE) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_SHUTDOWN_API_ID, ECUM_E_UNINIT);
        return;
    }

    EcuM_ShutdownRequested = TRUE;
    EcuM_CurrentState = ECUM_STATE_SHUTDOWN;
}

/**
 * @brief Shutdown ECU
 * @return E_OK if shutdown successful, E_NOT_OK otherwise
 * @details SWS Requirement: EcuM_Shutdown
 */
Std_ReturnType EcuM_Shutdown(void)
{
    Std_ReturnType ret = E_OK;

    if (EcuM_Initialized == FALSE) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_SHUTDOWN_API_ID, ECUM_E_UNINIT);
        return E_NOT_OK;
    }

    EcuM_GoDown();

    if (EcuM_ShutdownTarget == ECUM_SHUTDOWN_TARGET_RESET) {
        Mcu_PerformReset();
    } else {
        EcuM_GoSleep();
    }

    return ret;
}

/**
 * @brief Go down sequence
 * @details SWS Requirement: EcuM_GoDown
 */
void EcuM_GoDown(void)
{
    uint8 network = (EcuM_ConfigPtr != NULL_PTR) ? EcuM_ConfigPtr->DefaultNetwork : BSWM_NETWORK_CAN;
    BswM_RequestMode(network, BSWM_MODE_SHUTDOWN);
    (void)ComM_RequestComMode(network, COMM_NO_COMMUNICATION);
    EcuM_DisableWakeupSources(ECUM_WKSOURCE_CAN);
}

/**
 * @brief Go to sleep (polling mode)
 * @details SWS Requirement: EcuM_GoPoll
 */
void EcuM_GoPoll(void)
{
    EcuM_CurrentState = ECUM_STATE_SLEEP;
    
    while (TRUE) {
        EcuM_WakeupStatusType wakeupStatus = EcuM_CheckWakeup(ECUM_WKSOURCE_CAN);
        if (wakeupStatus == ECUM_WKSTATUS_VALIDATED) {
            /* Wake-up detected */
            EcuM_CurrentState = ECUM_STATE_STARTUP_ONE;
            EcuM_StartupOne();
            EcuM_StartupTwo();
            EcuM_StartupThree();
            break;
        }
        
        Mcu_SetMode(MCU_MODE_SLEEP);
    }
}

/**
 * @brief Go to sleep (interrupt mode)
 * @details SWS Requirement: EcuM_GoSleep
 */
void EcuM_GoSleep(void)
{
    EcuM_CurrentState = ECUM_STATE_SLEEP;

    EcuM_EnableWakeupSources(ECUM_WKSOURCE_CAN);

    /* Enter low-power mode (if supported by MCAL) */
    Mcu_SetMode(MCU_MODE_SLEEP);
}

/**
 * @brief Enable wake-up sources
 * @param wakeupSource Wake-up source to enable
 * @details SWS Requirement: EcuM_EnableWakeupSources
 */
void EcuM_EnableWakeupSources(EcuM_WakeupSourceType wakeupSource)
{
    EcuM_WakeupSourceType allowed = ECUM_WKSOURCE_NONE;

    if (EcuM_Initialized == FALSE) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_ENABLE_WAKEUP_API_ID, ECUM_E_UNINIT);
        return;
    }

    if (EcuM_ConfigPtr != NULL_PTR) {
        allowed = EcuM_ConfigPtr->EnabledWakeupSources;
    }

    if ((wakeupSource & allowed) == 0u) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_ENABLE_WAKEUP_API_ID, ECUM_E_PARAM_VALUE);
        return;
    }

    EcuM_EnabledWakeupSources |= (wakeupSource & allowed);

    if (EcuM_CurrentState == ECUM_STATE_SLEEP) {
        EcuM_PendingWakeupSources |= wakeupSource;
    }
}

/**
 * @brief Disable wake-up sources
 * @param wakeupSource Wake-up source to disable
 * @details SWS Requirement: EcuM_DisableWakeupSources
 */
void EcuM_DisableWakeupSources(EcuM_WakeupSourceType wakeupSource)
{
    if (EcuM_Initialized == FALSE) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_DISABLE_WAKEUP_API_ID, ECUM_E_UNINIT);
        return;
    }

    EcuM_EnabledWakeupSources &= ~wakeupSource;
    EcuM_PendingWakeupSources &= ~wakeupSource;
}

/**
 * @brief Check wake-up status
 * @param wakeupSource Wake-up source to check
 * @return Wake-up status
 * @details SWS Requirement: EcuM_CheckWakeup
 */
EcuM_WakeupStatusType EcuM_CheckWakeup(EcuM_WakeupSourceType wakeupSource)
{
    EcuM_WakeupStatusType status = ECUM_WKSTATUS_NONE;

    if (EcuM_Initialized == FALSE) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_CHECK_WAKEUP_API_ID, ECUM_E_UNINIT);
        return ECUM_WKSTATUS_NONE;
    }

    if ((EcuM_EnabledWakeupSources & wakeupSource) == 0u) {
        return ECUM_WKSTATUS_NONE;
    }

    if ((wakeupSource & ECUM_WKSOURCE_CAN) != 0u) {
        uint8 network = (EcuM_ConfigPtr != NULL_PTR) ? EcuM_ConfigPtr->DefaultNetwork : 0u;
        (void)CanSM_CheckWakeup(network);
    }

    if ((EcuM_EnabledWakeupSources & wakeupSource) != 0u) {
        if ((EcuM_PendingWakeupSources & wakeupSource) != 0u) {
            EcuM_PendingWakeupSources &= ~wakeupSource;
            status = ECUM_WKSTATUS_VALIDATED;
        } else {
            status = ECUM_WKSTATUS_PENDING;
        }
    }

    return status;
}

void EcuM_SetWakeupEvent(EcuM_WakeupSourceType wakeupSource)
{
    EcuM_WakeupSourceType allowed = ECUM_WKSOURCE_NONE;

    if (EcuM_Initialized == FALSE) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_SET_WAKEUP_API_ID, ECUM_E_UNINIT);
        return;
    }

    if (EcuM_ConfigPtr != NULL_PTR) {
        allowed = EcuM_ConfigPtr->EnabledWakeupSources;
    }

    if ((wakeupSource & allowed) == 0u) {
        Det_ReportError(ECUM_MODULE_ID, 0u, ECUM_SET_WAKEUP_API_ID, ECUM_E_PARAM_VALUE);
        return;
    }

    EcuM_PendingWakeupSources |= (wakeupSource & allowed);
}

/**
 * @brief Get current state
 * @return Current ECU state
 * @details SWS Requirement: EcuM_GetState
 */
EcuM_StateType EcuM_GetState(void)
{
    return EcuM_CurrentState;
}

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: EcuM_MainFunction
 */
void EcuM_MainFunction(void)
{
    if (EcuM_Initialized == FALSE) {
        return;
    }

    if (EcuM_CurrentState == ECUM_STATE_SHUTDOWN && EcuM_ShutdownRequested != FALSE) {
        EcuM_ShutdownRequested = FALSE;
        (void)EcuM_Shutdown();
    }
}

