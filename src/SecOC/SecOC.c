#include "SecOC.h"

static boolean SecOC_Initialized = FALSE;

void SecOC_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    SecOC_Initialized = TRUE;
}
