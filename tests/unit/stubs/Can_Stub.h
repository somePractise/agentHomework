#ifndef CAN_STUB_H
#define CAN_STUB_H

#include "Can.h"

void CanStub_Reset(void);
uint8 CanStub_WriteCalled(void);
uint32 CanStub_LastId(void);
uint8 CanStub_LastLength(void);
const uint8* CanStub_LastData(void);

#endif /* CAN_STUB_H */
