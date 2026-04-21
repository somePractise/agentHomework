/*
 * Csm.h - public header for the Csm (Complex State Machine) module
 * Idempotent, minimal AUTOSAR-style API for use by other modules/tests.
 */

#ifndef AUTOSAR_CSM_H
#define AUTOSAR_CSM_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint8_t Csm_ReturnType;
#define CSM_E_OK    0u
#define CSM_E_NOT_OK 1u

/**
 * Initialize the Csm module.
 * @param ConfigPtr optional configuration pointer (may be NULL)
 */
void Csm_Init(const void* ConfigPtr);

/**
 * Request signature generation for a job id.
 * Minimal stub return semantics (CSM_E_OK / CSM_E_NOT_OK).
 */
Csm_ReturnType Csm_SignatureGenerate(uint32_t jobId);

#ifdef __cplusplus
}
#endif

#endif /* AUTOSAR_CSM_H */
