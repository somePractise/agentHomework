#include "test_framework.h"
#include "ComM.h"
#include "ComM_Cfg.h"

static void test_ComM_RequestUpdatesMode(void)
{
    ComM_ModeType mode = COMM_NO_COMMUNICATION;

    ComM_Init(&ComM_Config);

    TEST_ASSERT_EQ_UINT(E_OK, ComM_RequestComMode(0u, COMM_FULL_COMMUNICATION));
    ComM_BusSm_ModeIndication(0u, COMM_FULL_COMMUNICATION);
    TEST_ASSERT_EQ_UINT(E_OK, ComM_GetCurrentComMode(0u, &mode));
    TEST_ASSERT_EQ_UINT(COMM_FULL_COMMUNICATION, mode);
}

static void test_ComM_InvalidNetworkReturnsError(void)
{
    ComM_Init(&ComM_Config);
    TEST_ASSERT_EQ_UINT(E_NOT_OK, ComM_RequestComMode(1u, COMM_FULL_COMMUNICATION));
}

static void test_ComM_GetCurrentModeNullPtr(void)
{
    ComM_Init(&ComM_Config);
    TEST_ASSERT_EQ_UINT(E_NOT_OK, ComM_GetCurrentComMode(0u, NULL_PTR));
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("ComM request updates mode", test_ComM_RequestUpdatesMode);
    (void)Test_Run("ComM invalid network", test_ComM_InvalidNetworkReturnsError);
    (void)Test_Run("ComM null mode pointer", test_ComM_GetCurrentModeNullPtr);

    return Test_Summary();
}
