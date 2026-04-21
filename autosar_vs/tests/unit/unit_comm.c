/* Simple unit test for ComM minimal network mode handling */
#include <stdio.h>
#include "../../include/Std_Types.h"
#include "../../include/ComM.h"

int main(void)
{
    Std_ReturnType ret;
    ComM_ModeType mode = COMM_NO_COMMUNICATION;

    /* Initialize ComM using default generated config */
    ComM_Init(NULL);

    /* Request full communication on network 0 */
    ret = ComM_RequestComMode(0u, COMM_FULL_COMMUNICATION);
    if (ret != E_OK) {
        printf("unit_comm: ComM_RequestComMode failed\n");
        return 1;
    }

    /* Simulate Bus State Manager indicating full communication */
    ComM_BusSm_ModeIndication(0u, COMM_FULL_COMMUNICATION);

    /* Read back current mode */
    if (ComM_GetCurrentComMode(0u, &mode) != E_OK) {
        printf("unit_comm: ComM_GetCurrentComMode failed\n");
        return 2;
    }

    if (mode != COMM_FULL_COMMUNICATION) {
        printf("unit_comm: unexpected mode %d\n", (int)mode);
        return 3;
    }

    printf("unit_comm: PASS\n");
    return 0;
}
