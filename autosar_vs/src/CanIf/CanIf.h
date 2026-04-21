/* Minimal CanIf interface for unit tests
 * Implements a tiny subset of AUTOSAR CanIf needed for routing/confirmation tests
 */
#ifndef CANIF_H
#define CANIF_H

#include "../Com/Com.h"
#include "../../include/Std_Types.h"

typedef uint32_t CanIf_PduIdType;

typedef struct {
    CanIf_PduIdType CanIfPduCount;
    const PduIdType* RouteToPdu; /* mapping: CanIfPduId -> upper layer PduId (PduR/Com) */
    const uint32* PduLength; /* expected length per CanIf PDU */
} CanIf_ConfigType;

/* API */
Std_ReturnType CanIf_Init(const CanIf_ConfigType* config);
Std_ReturnType CanIf_Transmit(CanIf_PduIdType CanIfPduId, const PduInfoType* PduInfoPtr);
void CanIf_TxConfirmation(CanIf_PduIdType CanIfPduId);

#endif /* CANIF_H */
