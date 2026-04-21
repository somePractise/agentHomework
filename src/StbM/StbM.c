#include "StbM.h"

static boolean StbM_Initialized = FALSE;

void StbM_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    StbM_Initialized = TRUE;
}
