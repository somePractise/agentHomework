#include <stdio.h>
#include "../test_framework.h"
#include "../../../src/CanTrcv/CanTrcv.h"

static void test_init_and_mode_transition(void)
{
    static const CanTrcv_ChannelConfigType channels[] = { { .TransceiverId = 0u, .ControllerId = 0u, .NetworkId = 0u, .WakeupSource = 0u } };
    static const CanTrcv_ConfigType cfg = { .Channels = channels, .ChannelCount = 1u };

    /* Initial sentinel: anything distinct from the expected post-Init mode
     * (NORMAL=0) so the GetOpMode read below can be observed writing. The
     * CanTrcv_TrcvModeType enum only defines NORMAL/STANDBY/SLEEP. */
    CanTrcv_TrcvModeType mode = CANTRCV_TRCVMODE_STANDBY;

    CanTrcv_Init(&cfg);

    if (CanTrcv_GetOpMode(0u, &mode) != E_OK) {
        Test_Fail(__FILE__, __LINE__, "GetOpMode failed after Init");
        return;
    }

    TEST_ASSERT_EQ_UINT(CANTRCV_TRCVMODE_NORMAL, mode);

    TEST_ASSERT_EQ_UINT(E_OK, CanTrcv_SetOpMode(0u, CANTRCV_TRCVMODE_SLEEP));
    TEST_ASSERT_EQ_UINT(E_OK, CanTrcv_GetOpMode(0u, &mode));
    TEST_ASSERT_EQ_UINT(CANTRCV_TRCVMODE_SLEEP, mode);
}

int main(void)
{
    Test_Reset();
    Test_Run("CanTrcv Init & Mode Transition", test_init_and_mode_transition);
    return Test_Summary();
}
