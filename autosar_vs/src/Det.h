/* Minimal Det interface for autosar_vs integration tests */
#ifndef AUTOSAR_VS_DET_H
#define AUTOSAR_VS_DET_H

#include "../../include/Std_Types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint16 ModuleId;
    uint8 InstanceId;
    uint8 ApiId;
    uint8 ErrorId;
} Det_ErrorType;

void Det_Init(void);
Std_ReturnType Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId);
uint16 Det_GetErrorCount(void);
Det_ErrorType Det_GetLastError(void);
void Det_Reset(void);

#ifdef __cplusplus
}
#endif

#endif /* AUTOSAR_VS_DET_H */
