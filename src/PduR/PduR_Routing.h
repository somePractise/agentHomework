/**
 * @file PduR_Routing.h
 * @brief PDU Router - Routing helper interface
 */

#ifndef PDUR_ROUTING_H
#define PDUR_ROUTING_H

#include "Std_Types.h"
#include "PduR_Types.h"

/* Initialize routing helper with configuration */
void PduR_Routing_Init(const PduR_ConfigType* ConfigPtr);

/* Transmit PDU via routing helper */
Std_ReturnType PduR_Routing_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr);

/* Route reception indication to upper layers */
void PduR_Routing_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);

/* Route transmission confirmation to upper layers */
void PduR_Routing_TxConfirmation(PduIdType TxPduId, Std_ReturnType result);

#endif /* PDUR_ROUTING_H */
