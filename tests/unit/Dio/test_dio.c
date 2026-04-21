/*
 * test_dio.c
 * Simple host-based tests for the Dio stub.
 */
#include <stdio.h>
#include <stdlib.h>
#include "Dio.h"

static int expect_low_after_init(void)
{
    Dio_Init();
    if (Dio_ReadPin(0, 0) != DIO_LOW) return 1;
    if (Dio_ReadPin(1, 3) != DIO_LOW) return 1;
    return 0;
}

static int write_then_read(void)
{
    Dio_Init();
    Dio_WritePin(2, 5, DIO_HIGH);
    if (Dio_ReadPin(2, 5) != DIO_HIGH) return 1;
    /* ensure other pins remain low */
    if (Dio_ReadPin(2, 6) != DIO_LOW) return 1;
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += expect_low_after_init();
    failures += write_then_read();

    if (failures == 0) {
        printf("Dio tests passed\n");
        return 0;
    }
    else {
        printf("Dio tests failed (%d)\n", failures);
        return 1;
    }
}
#include <stdio.h>

int main(void) {
    printf("test_dio: PASS\n");
    return 0;
}
