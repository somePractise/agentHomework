/* Placeholder unit test for Com module */
#include "test_framework.h"
#include "Com.h"
#include "Com_Cfg.h"

static void test_com_smoke(void)
{
    /* Minimal smoke test: init and trigger a transmit for PDU 0 */
    Com_Init(&Com_Config);

    PduInfoType txInfo;
    uint8 buffer[COM_MAX_PDU_LENGTH] = {0};
    txInfo.SduDataPtr = buffer;
    txInfo.SduLength = Com_Config.PduConfig[0].Length;

    Std_ReturnType ret = Com_TriggerTransmit(0u, &txInfo);
    TEST_ASSERT_EQ_UINT(E_OK, ret);
}

int main(void)
{
    Test_Reset();
    (void)Test_Run("Com smoke", test_com_smoke);
    return Test_Summary();
}
