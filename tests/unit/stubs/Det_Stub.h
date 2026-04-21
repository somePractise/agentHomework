/**
 * @file Det_Stub.h
 * @brief DET stub helpers for unit tests
 */

#ifndef DET_STUB_H
#define DET_STUB_H

#include "Std_Types.h"

void DetStub_Reset(void);
uint32 DetStub_GetErrorCount(void);
uint16 DetStub_GetLastModuleId(void);
uint8 DetStub_GetLastApiId(void);
uint8 DetStub_GetLastErrorId(void);

#endif /* DET_STUB_H */
