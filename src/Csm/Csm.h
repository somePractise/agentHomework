/**
 * @file Csm.h
 * @brief Crypto Service Manager — STUB (Dragon #3).
 *
 * Per HERE_BE_DRAGONS.md: Csm "stores TRUE, has one stub API". This header
 * is the minimal contract the rest of the BSW links against so the tree
 * compiles end-to-end. Real Csm + Crypto routing is Phase 6+.
 */

#ifndef CSM_H
#define CSM_H

#include "Std_Types.h"

typedef uint8 Csm_ReturnType;
#define CSM_E_OK        0u
#define CSM_E_NOT_OK    1u

void           Csm_Init(const void *ConfigPtr);
Csm_ReturnType Csm_SignatureGenerate(uint32 jobId);

#endif /* CSM_H */
