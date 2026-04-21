#include "test_framework.h"
#include "Rte.h"

static void test_Rte_WriteBeforeInitFails(void)
{
    TEST_ASSERT_EQ_UINT(E_NOT_OK, Rte_Write_TempC(10u));
}

static void test_Rte_InitDefaults(void)
{
    uint8 led = 0xFFu;
    uint8 sleepReq = 0xFFu;

    Rte_Init();

    TEST_ASSERT_EQ_UINT(E_OK, Rte_Read_LedCommand(&led));
    TEST_ASSERT_EQ_UINT(E_OK, Rte_Read_SleepReq(&sleepReq));
    TEST_ASSERT_EQ_UINT(0u, led);
    TEST_ASSERT_EQ_UINT(0u, sleepReq);
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("Rte write before init fails", test_Rte_WriteBeforeInitFails);
    (void)Test_Run("Rte init defaults", test_Rte_InitDefaults);

    return Test_Summary();
}
