/**
 * @file CanSM_Types.h
 * @brief CAN State Manager - Type Definitions
 * @details AUTOSAR SWS R24-11 compliant
 */

#ifndef CANSM_TYPES_H
#define CANSM_TYPES_H

#include "Std_Types.h"

/* State Type */
typedef uint8 CanSM_StateType;
#define CANSM_STATE_NO_COMMUNICATION  0u
#define CANSM_STATE_FULL_COMMUNICATION 1u
#define CANSM_STATE_SILENT_COMMUNICATION 2u
#define CANSM_STATE_BUS_OFF           3u

/* Per-network wakeup tracking (Phase 5c / SWS_CanSM R24-11).
 * NOT_DETECTED: idle, no wakeup pulse seen on this network.
 * DETECTED    : CanTrcv reported a wakeup and the transceiver has NOT yet
 *               transitioned back to NORMAL (CanSM owes ComM a notification
 *               once it does).
 * CONSUMED    : the wakeup has been propagated to ComM via ModeIndication
 *               — no further notification until the next sleep/wake cycle. */
typedef uint8 CanSM_WakeupStateType;
#define CANSM_WAKEUP_NOT_DETECTED     0u
#define CANSM_WAKEUP_DETECTED         1u
#define CANSM_WAKEUP_CONSUMED         2u

/* Configuration Type */
typedef struct {
    uint8 NetworkCount;
    const uint8* ControllerIds;
    uint16 BusOffRecoveryTimeMs;
    uint8 MaxBusOffRecoveryAttempts;
} CanSM_ConfigType;

#endif /* CANSM_TYPES_H */

