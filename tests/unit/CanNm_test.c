/* CanNm_test.c
 * Minimal unit-test placeholder for CanNm module
 */
#include <stdio.h>
#include "../../src/CanNm/CanNm.h"

int main(void)
{
    /* TODO: Add assertions and a proper test framework */
    CanNm_Init();
    CanNm_SetMode(CANNM_MODE_UNINIT);
    CanNm_DeInit();

    printf("CanNm unit-test placeholder executed.\n");
    return 0;
}
