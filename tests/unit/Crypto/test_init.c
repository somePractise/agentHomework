#include <stdio.h>
#include "Crypto.h"

int main(void) {
    Crypto_Init();
    Crypto_Init(); /* idempotence check */
    if (Crypto_IsInitialized()) {
        printf("test_init: PASS\n");
        return 0;
    } else {
        printf("test_init: FAIL\n");
        return 1;
    }
}
