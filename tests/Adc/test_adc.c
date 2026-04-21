#include "../../src/Adc/Adc.h"
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    Adc_Init();

    uint16_t val = 0u;
    int rc = Adc_ReadChannel(0, &val);

    /* Placeholder assertions for initial test harness */
    if (rc != 0) {
        fprintf(stderr, "Adc_ReadChannel failed (rc=%d)\n", rc);
        return 1;
    }

    printf("Adc placeholder read OK, value=%u\n", val);
    return 0;
}
