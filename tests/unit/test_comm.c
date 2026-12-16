#include "test_framework.h"
#include "ComM.h"
#include "ComM_Cfg.h"
#include "Det_Stub.h"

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

/* TC-COMM-GET-01 */
static void test_ComM_GetCurrentMode_InvalidNetwork(void)
{
    ComM_ModeType mode = (ComM_ModeType)0xFFu;

    ComM_Init(&ComM_Config);
    DetStub_Reset();

    TEST_ASSERT_EQ_UINT(E_NOT_OK, ComM_GetCurrentComMode(ComM_Config.NetworkCount, &mode));
    TEST_ASSERT_EQ_UINT((ComM_ModeType)0xFFu, mode);

    TEST_ASSERT_EQ_UINT(1u, DetStub_GetErrorCount());
    TEST_ASSERT_EQ_UINT(COMM_MODULE_ID, DetStub_GetLastModuleId());
    TEST_ASSERT_EQ_UINT(COMM_GET_CURRENT_COM_MODE_API_ID, DetStub_GetLastApiId());
    TEST_ASSERT_EQ_UINT(COMM_E_PARAM_NETWORK, DetStub_GetLastErrorId());
}

/* TC-COMM-GET-02 */
static void test_ComM_GetCurrentMode_NullPtr(void)
{
    ComM_Init(&ComM_Config);
    DetStub_Reset();

    TEST_ASSERT_EQ_UINT(E_NOT_OK, ComM_GetCurrentComMode(0u, NULL_PTR));

    TEST_ASSERT_EQ_UINT(1u, DetStub_GetErrorCount());
    TEST_ASSERT_EQ_UINT(COMM_MODULE_ID, DetStub_GetLastModuleId());
    TEST_ASSERT_EQ_UINT(COMM_GET_CURRENT_COM_MODE_API_ID, DetStub_GetLastApiId());
    TEST_ASSERT_EQ_UINT(COMM_E_PARAM_POINTER, DetStub_GetLastErrorId());
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("ComM request updates mode", test_ComM_RequestUpdatesMode);
    (void)Test_Run("ComM invalid network", test_ComM_InvalidNetworkReturnsError);

    /* Test_Run IDs */
    (void)Test_Run("TC-COMM-GET-01", test_ComM_GetCurrentMode_InvalidNetwork);
    (void)Test_Run("TC-COMM-GET-02", test_ComM_GetCurrentMode_NullPtr);

    return Test_Summary();
}
