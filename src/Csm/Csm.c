/*
 * Csm.c
 * Skeleton implementation for the Csm module.
 */

#include "Csm.h"
#include <stdint.h>

typedef struct {
    uint8_t initialized;
} Csm_StateType;

static Csm_StateType Csm_State = {0};

void Csm_Init(void)
{
    if (!Csm_State.initialized) {
        /* TODO: perform hardware/configuration setup here */
        Csm_State.initialized = 1;
    }
}
#include "Csm.h"

static boolean Csm_Initialized = FALSE;

void Csm_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    Csm_Initialized = TRUE;
}

Csm_ReturnType Csm_SignatureGenerate(uint32 jobId)
{
    (void)jobId;
    if (Csm_Initialized == FALSE) {
        return CSM_E_NOT_OK;
    }
    return CSM_E_OK;
}
