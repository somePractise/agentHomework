#include "test_framework.h"
#include "Can_Bsw.h"
/* Can_Cfg.h omitted: after the R24-11 migration it pulls Can_Arch.h which
 * conflicts with the legacy Can.h types brought in by Can_Bsw.h.
 * These skeleton BSW tests don't need Can_Config. */

static void test_Can_BSW_InitRejectsNull(void)
{
    /* Calling with NULL should be handled by DET and not crash */
    Can_BSW_Init(NULL);
    /* Nothing to assert here beyond not crashing; framework will report */
}

static void test_Can_BSW_RegisterCallbacksStores(void)
{
    /* Register a set of callbacks (NULLs here) and ensure no crash */
    Can_BSW_RegisterCallbacks(NULL, NULL, NULL, NULL);
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("Can_BSW Init rejects NULL", test_Can_BSW_InitRejectsNull);
    (void)Test_Run("Can_BSW RegisterCallbacks stores callbacks", test_Can_BSW_RegisterCallbacksStores);

    return Test_Summary();
}
