/**
 * @file CanIf_Types.h
 * @brief CAN Interface - Type Definitions
 * @details AUTOSAR SWS R24-11 compliant
 */

#ifndef CANIF_TYPES_H
#define CANIF_TYPES_H

#include "Std_Types.h"
#include "PduR_Types.h"

/* Controller Mode Type */
typedef uint8 CanIf_ControllerModeType;
#define CANIF_CS_UNINIT          0u
#define CANIF_CS_STOPPED         1u
#define CANIF_CS_STARTED         2u
#define CANIF_CS_SLEEP           3u

typedef uint8 CanIf_PduModeType;
#define CANIF_OFFLINE            0u
#define CANIF_TX_OFFLINE         1u
#define CANIF_RX_OFFLINE         2u
#define CANIF_ONLINE             3u

typedef struct {
    PduIdType PduId;
    uint32 CanId;
    uint8 Hth;
    uint8 Hrh;
    uint8 IsTx;
} CanIf_PduConfigType;

typedef struct {
    const CanIf_PduConfigType* PduConfigs;
    uint8 PduConfigSize;
} CanIf_ConfigType;

#endif /* CANIF_TYPES_H */
