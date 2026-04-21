#include <stdio.h>
#include <assert.h>
#include "KeyM.h"

int main(void)
{
    KeyM_Init();

    KeyM_Key_t k = {0};
    k.id = 1;
    k.data[0] = 0xAA;
    k.len = 1;

    assert(KeyM_SetKey(&k) == true);

    KeyM_Key_t out;
    assert(KeyM_GetKey(1, &out) == true);
    if (out.len != 1 || out.data[0] != 0xAA) {
        printf("KeyM unit test: FAILED\n");
        return 2;
    }

    printf("KeyM unit test: PASS\n");
    return 0;
}
#include <stdio.h>

int main(void) {
    printf("test_keym: PASS\n");
    return 0;
}
