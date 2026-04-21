#include "KeyM.h"

static boolean KeyM_Initialized = FALSE;

void KeyM_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    KeyM_Initialized = TRUE;
}

KeyM_ResultType KeyM_LoadKey(uint32 keyId)
{
    (void)keyId;
    if (KeyM_Initialized == FALSE) {
        return KEYM_NOT_OK;
    }
    return KEYM_OK;
}
