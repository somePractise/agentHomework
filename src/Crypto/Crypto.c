#include "Crypto.h"

static boolean Crypto_Initialized = FALSE;

void Crypto_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    Crypto_Initialized = TRUE;
}

Crypto_ResultType Crypto_ProcessJob(uint32 jobId)
{
    (void)jobId;
    if (Crypto_Initialized == FALSE) {
        return CRYPTO_NOT_OK;
    }
    return CRYPTO_OK;
}
