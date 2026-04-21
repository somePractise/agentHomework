#include <stdio.h>
#include "KeyM.h"

int main(void)
{
    KeyM_Init(NULL);

    if (KeyM_LoadKey(1u) != KEYM_OK) {
        printf("KeyM test: FAILED (LoadKey returned NOT_OK)
");
        return 1;
    }

    printf("KeyM test: PASS
");
    return 0;
}
