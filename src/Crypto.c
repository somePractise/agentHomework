#include "Crypto.h"
#include <stdbool.h>

static bool initialized = false;

void Crypto_Init(void) {
    if (initialized) {
        return;
    }
    /* Minimal initialization scaffold; extend with real crypto init. */
    initialized = true;
}

bool Crypto_IsInitialized(void) {
    return initialized;
}
