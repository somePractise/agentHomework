/**
 * @file Crypto.h
 * @brief Crypto Driver — STUB (Dragon #3).
 *
 * Per HERE_BE_DRAGONS.md: no crypto primitive has ever run. This header is
 * the minimal API the rest of the BSW links against so that the tree
 * compiles end-to-end. Real Crypto + SecOC is Phase 6+.
 */

#ifndef CRYPTO_H
#define CRYPTO_H

#include "Std_Types.h"

typedef uint8 Crypto_ResultType;
#define CRYPTO_OK       0u
#define CRYPTO_NOT_OK   1u

void              Crypto_Init(const void *ConfigPtr);
Crypto_ResultType Crypto_ProcessJob(uint32 jobId);

#endif /* CRYPTO_H */
