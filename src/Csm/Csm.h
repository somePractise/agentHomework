/**
 * Csm.h
 * Minimal public API for the Csm (Complex State Machine) module.
 */

#ifndef CSM_H
#define CSM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the Csm module.
 * Safe to call multiple times; the module will perform one-time init.
 */
void Csm_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* CSM_H */
/**
 * @file Csm.h
 * @brief Crypto Service Manager stubs
 */

#ifndef CSM_H
#define CSM_H

#include "Std_Types.h"

typedef uint8 Csm_ReturnType;
#define CSM_E_OK 0u
#define CSM_E_NOT_OK 1u

void Csm_Init(const void* ConfigPtr);
Csm_ReturnType Csm_SignatureGenerate(uint32 jobId);

#endif /* CSM_H */
