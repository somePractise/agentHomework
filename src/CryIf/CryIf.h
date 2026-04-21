/**
 * @file CryIf.h
 * @brief Crypto Interface stubs
 */

#ifndef CRYIF_H
#define CRYIF_H

#include "Std_Types.h"

typedef uint32 CryIf_KeyIdType;

typedef uint8 CryIf_ResultType;
#define CRYIF_OK 0u
#define CRYIF_NOT_OK 1u

void CryIf_Init(const void* ConfigPtr);
CryIf_ResultType CryIf_ProcessJob(uint32 jobId);

#endif /* CRYIF_H */
