#ifndef CRYPTO_H
#define CRYPTO_H

#include <stdint.h>

/* Initialize the Crypto module. Idempotent. */
void Crypto_Init(void);

#endif /* CRYPTO_H */
/**
 * @file Crypto.h
 * @brief Crypto Driver stubs
 */

#ifndef CRYPTO_H
#define CRYPTO_H

#include "Std_Types.h"

typedef uint8 Crypto_ResultType;
#define CRYPTO_OK 0u
#define CRYPTO_NOT_OK 1u

void Crypto_Init(const void* ConfigPtr);
Crypto_ResultType Crypto_ProcessJob(uint32 jobId);

#endif /* CRYPTO_H */
