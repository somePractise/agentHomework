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
