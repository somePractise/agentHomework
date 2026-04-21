/*
 * Crypto.h - minimal Crypto module API (scaffold)
 */

#ifndef AUTOSAR_CRYPTO_H
#define AUTOSAR_CRYPTO_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialize the Crypto module. Idempotent.
 */
void Crypto_Init(void);

/**
 * Return true if Crypto has been initialized.
 */
bool Crypto_IsInitialized(void);

#ifdef __cplusplus
}
#endif

#endif /* AUTOSAR_CRYPTO_H */
