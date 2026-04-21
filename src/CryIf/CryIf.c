#include "CryIf.h"

static boolean CryIf_Initialized = FALSE;

void CryIf_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    CryIf_Initialized = TRUE;
}

CryIf_ResultType CryIf_ProcessJob(uint32 jobId)
{
    (void)jobId;
    if (CryIf_Initialized == FALSE) {
        return CRYIF_NOT_OK;
    }
    return CRYIF_OK;
}
