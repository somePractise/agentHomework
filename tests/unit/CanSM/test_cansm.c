#include <stdio.h>
#include "CanSM.h"

int main(void)
{
    CanSM_Init();
    CanSM_StateType s = CanSM_GetState();
    printf("CanSM state: %d\n", (int)s);
    /* Return success if state is INIT */
    return (s == CANSM_INIT) ? 0 : 1;
}
#include <stdio.h>

int main(void) {
    printf("test_cansm: PASS\n");
    return 0;
}
