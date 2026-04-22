#ifndef CAN_STUB_H
#define CAN_STUB_H

/* Stub implements the R24-11 CAN driver API declared in Can_Arch.h.
 * Historically this pulled in legacy Can.h; that caused Can_HwType to
 * conflict with the Can_Arch.h definition included via CanIf.h. */
#include "Can_Arch.h"

void CanStub_Reset(void);
uint8 CanStub_WriteCalled(void);
uint32 CanStub_LastId(void);
uint8 CanStub_LastLength(void);
const uint8* CanStub_LastData(void);

#endif /* CAN_STUB_H */
