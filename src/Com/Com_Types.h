/**
 * @file Com_Types.h
 * @brief Communication - Type Definitions
 * @details AUTOSAR SWS R24-11 compliant
 */

#ifndef COM_TYPES_H
#define COM_TYPES_H

#include "Std_Types.h"
#include "PduR_Types.h"

/* Signal ID Type */
typedef uint16 Com_SignalIdType;

/* Signal Group ID Type */
typedef uint16 Com_SignalGroupIdType;

typedef struct {
    Com_SignalIdType SignalId;
    PduIdType PduId;
    uint8 Offset;
    uint8 Length;
} Com_SignalConfigType;

typedef struct {
    PduIdType PduId;
    uint8 Length;
    uint16 TxPeriodMs;
    uint16 RxDeadlineMs;
} Com_PduConfigType;

typedef struct {
    const Com_SignalConfigType* SignalConfig;
    uint8 SignalConfigSize;
    const Com_PduConfigType* PduConfig;
    uint8 PduConfigSize;
} Com_ConfigType;

#endif /* COM_TYPES_H */
