/* Placeholder unit test for PduR routing helper */

#include "../../../tests/unit/test_framework.h"
#include "../../../src/PduR/PduR_Routing.h"

static void test_routing_transmit(void)
{
    /* Initialize with NULL configuration should be tolerated by skeleton */
    PduR_Routing_Init(NULL);

    /* Transmit is a placeholder and currently returns E_NOT_OK */
    Std_ReturnType ret = PduR_Routing_Transmit(0u, NULL);
    TEST_ASSERT_EQ_UINT(E_NOT_OK, ret);
}

int main(void)
{
    Test_Reset();
    Test_Run("PduR_Routing_Transmit", test_routing_transmit);
    return Test_Summary();
}
