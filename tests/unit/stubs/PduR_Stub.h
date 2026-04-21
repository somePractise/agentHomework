#ifndef PDUR_STUB_H
#define PDUR_STUB_H

#include "PduR.h"

void PduRStub_Reset(void);
uint8 PduRStub_RxCalled(void);
uint8 PduRStub_TxCalled(void);
PduIdType PduRStub_LastPduId(void);
uint16 PduRStub_LastLength(void);
const uint8* PduRStub_LastData(void);

#endif /* PDUR_STUB_H */
