#include <stdio.h>
#include "KeyM.h"

int main(void)
{
    KeyM_Init();
    if (KeyM_GetStatus() != KEYM_INITIALIZED) {
        printf("INIT FAIL\n");
        return 1;
    }

    KeyM_Process();

    KeyM_Deinit();
    if (KeyM_GetStatus() != KEYM_UNINITIALIZED) {
        printf("DEINIT FAIL\n");
        return 2;
    }

    printf("OK\n");
    return 0;
}
