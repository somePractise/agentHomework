/* Unit test for EcuM state transitions and wakeup handling */
#include <stdio.h>
#include "../../include/Std_Types.h"
#include "../../include/EcuM.h"
#include "../../include/CanSM.h"

int main(void)
{
    EcuM_Init();
    if (EcuM_GetState() != ECUM_STATE_RUN) {
        printf("EcuM did not start in RUN\n");
        return 1;
    }

    /* Request sleep and check transition */
    if (EcuM_RequestSleep() != E_OK) {
        printf("EcuM_RequestSleep failed\n");
        return 2;
    }
    if (EcuM_GetState() != ECUM_STATE_SLEEP) {
        printf("EcuM did not enter SLEEP\n");
        return 3;
    }
    if (CanSM_GetState() != CANSM_LIMITED) {
        printf("CanSM not set to LIMITED on sleep\n");
        return 4;
    }

    /* Simulate wakeup event from CAN (source id=0x10) */
    EcuM_SetWakeupEvent(0x10u);
    if (EcuM_GetState() != ECUM_STATE_RUN) {
        printf("EcuM did not return to RUN on wakeup\n");
        return 5;
    }
    if (CanSM_GetState() != CANSM_FULL) {
        printf("CanSM not set to FULL on wakeup\n");
        return 6;
    }

    /* Validate wakeup: should accept exact source */
    EcuM_RequestSleep();
    EcuM_SetWakeupEvent(0x20u);
    if (EcuM_ValidateWakeup(0x20u) != E_OK) {
        printf("EcuM_ValidateWakeup failed for matching source\n");
        return 7;
    }
    if (EcuM_ValidateWakeup(0x99u) == E_OK) {
        printf("EcuM_ValidateWakeup incorrectly accepted wrong source\n");
        return 8;
    }

    printf("EcuM unit tests passed\n");
    return 0;
}
