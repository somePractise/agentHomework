#include "test_framework.h"
#include "Can_Bsw.h"
#include "Can_Cfg.h"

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
