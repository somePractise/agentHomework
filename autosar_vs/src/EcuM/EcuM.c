/* Minimal EcuM implementation for unit tests
 * - Simple state machine: STARTUP -> RUN -> SLEEP/SHUTDOWN
 * - Wakeup events move from SLEEP -> RUN and notify CanSM
 */

#include "EcuM.h"
#include "../../include/CanSM.h"

static EcuM_StateType g_state = ECUM_STATE_UNINIT;
static uint32 g_pendingWakeup = 0u;

void EcuM_Init(void)
{
    g_state = ECUM_STATE_STARTUP;
    /* For unit tests we assume startup completes immediately into RUN */
    g_state = ECUM_STATE_RUN;
    g_pendingWakeup = 0u;
}

Std_ReturnType EcuM_RequestRun(void)
{
    if (g_state == ECUM_STATE_UNINIT) {
        return E_NOT_OK;
    }
    g_state = ECUM_STATE_RUN;
    /* request CAN full communication as part of run */
    CanSM_SetState(CANSM_FULL);
    return E_OK;
}

Std_ReturnType EcuM_RequestSleep(void)
{
    if (g_state == ECUM_STATE_UNINIT) {
        return E_NOT_OK;
    }
    g_state = ECUM_STATE_SLEEP;
    /* for simplified model, tell CanSM to go to limited/no communication */
    CanSM_SetState(CANSM_LIMITED);
    return E_OK;
}

void EcuM_SetWakeupEvent(uint32 source)
{
    /* record wakeup source; validate step will be explicit in tests */
    g_pendingWakeup = source;
    if (g_state == ECUM_STATE_SLEEP) {
        /* immediately transition to run and notify network manager */
        g_state = ECUM_STATE_RUN;
        CanSM_SetState(CANSM_FULL);
    }
}

Std_ReturnType EcuM_ValidateWakeup(uint32 source)
{
    if (g_pendingWakeup == source) {
        g_pendingWakeup = 0u;
        return E_OK;
    }
    return E_NOT_OK;
}

EcuM_StateType EcuM_GetState(void)
{
    return g_state;
}
