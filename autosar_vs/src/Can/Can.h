/* Minimal Can driver sandbox for unit tests */
#ifndef CAN_H
#define CAN_H

#include "../Com/Com.h"
#include "../../include/Std_Types.h"

/* Control test behavior */n
void Can_Reset(void);
void Can_SetNextTransmitResult(Std_ReturnType r);

/* Observability for tests */n
uint8 Can_WasCalled(void);
PduIdType Can_LastPduId(void);
uint32 Can_LastLength(void);
const uint8* Can_LastData(void);

Std_ReturnType Can_Transmit(PduIdType hth, const PduInfoType* PduInfoPtr);
void Can_TxConfirmation(PduIdType hth);

#endif /* CAN_H */
