/**
 * @file CryIf.h
 * @brief Public header for CryIf (Crypto Interface)
 */

#ifndef AUTOSAR_VS_CRYIF_H
#define AUTOSAR_VS_CRYIF_H

#include "Std_Types.h"

typedef uint32 CryIf_KeyIdType;

typedef uint8 CryIf_ResultType;
#define CRYIF_OK 0u
#define CRYIF_NOT_OK 1u

/**
 * @brief Initialize CryIf module
 * @param ConfigPtr Pointer to configuration (module-specific)
 */
void CryIf_Init(const void* ConfigPtr);

/**
 * @brief Process a crypto job
 * @param jobId Job identifier
 * @return CRYIF_OK on success, CRYIF_NOT_OK on error
 */
CryIf_ResultType CryIf_ProcessJob(uint32 jobId);

#endif /* AUTOSAR_VS_CRYIF_H */
