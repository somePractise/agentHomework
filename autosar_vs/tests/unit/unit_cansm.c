/* Simple unit test for CanSM minimal state transitions */
#include <stdio.h>
#include "CanSM.h"

int main(void)
{
    Std_ReturnType ret;
    ComM_ModeType mode;

    /* Initialize CanSM (uses default CanSM_Config if NULL provided) */
    CanSM_Init(NULL);

    /* Request full communication on network 0 */
    ret = CanSM_RequestComMode(0u, COMM_FULL_COMMUNICATION);
    if (ret != E_OK) {
        printf("unit_cansm: CanSM_RequestComMode failed\n");
        return 1;
    }

    /* Read back current mode */
    if (CanSM_GetCurrentComMode(0u, &mode) != E_OK) {
        printf("unit_cansm: CanSM_GetCurrentComMode failed\n");
        return 2;
    }

    if (mode != COMM_FULL_COMMUNICATION) {
        printf("unit_cansm: unexpected mode %d\n", (int)mode);
        return 3;
    }

    printf("unit_cansm: PASS\n");
    return 0;
}
