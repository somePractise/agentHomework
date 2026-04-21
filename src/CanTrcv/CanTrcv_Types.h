/**
 * @file CanTrcv_Types.h
 * @brief CAN Transceiver - Type definitions
 * @details AUTOSAR SWS_CanTrcv R24-11
 * @module CanTrcv
 */

#ifndef CANTRCV_TYPES_H
#define CANTRCV_TYPES_H

#include "Std_Types.h"

/* SWS_CanTrcv_00164 */
typedef enum {
    CANTRCV_TRCVMODE_NORMAL  = 0u,
    CANTRCV_TRCVMODE_STANDBY = 1u,
    CANTRCV_TRCVMODE_SLEEP   = 2u
} CanTrcv_TrcvModeType;

/* SWS_CanTrcv_00165 */
typedef enum {
    CANTRCV_WU_ERROR         = 0u,
    CANTRCV_WU_NOT_SUPPORTED = 1u,
    CANTRCV_WU_BY_BUS        = 2u,
    CANTRCV_WU_INTERNALLY    = 3u,
    CANTRCV_WU_RESET         = 4u,
    CANTRCV_WU_POWER_ON      = 5u,
    CANTRCV_WU_BY_PIN        = 6u,
    CANTRCV_WU_BY_SYSERR     = 7u
} CanTrcv_WakeupReasonType;

#endif /* CANTRCV_TYPES_H */
