/**
 * @file CanTrcv_Stub.h
 * @brief Stub helpers for CanTrcv in unit tests
 */

#ifndef CANTRCV_STUB_H
#define CANTRCV_STUB_H

#include "Std_Types.h"
#include "CanTrcv_Types.h"

void CanTrcvStub_Reset(void);
uint8 CanTrcvStub_SetCalled(void);
uint8 CanTrcvStub_LastId(void);
CanTrcv_TrcvModeType CanTrcvStub_LastMode(void);
void CanTrcvStub_SetWakeupResult(Std_ReturnType result);

#endif /* CANTRCV_STUB_H */
