#ifndef CANIF_STUB_H
#define CANIF_STUB_H

#include "PduR_Types.h"

void CanIfStub_Reset(void);
uint8 CanIfStub_WasCalled(void);
PduIdType CanIfStub_LastPduId(void);
uint16 CanIfStub_LastLength(void);
const uint8* CanIfStub_LastData(void);

#endif /* CANIF_STUB_H */
