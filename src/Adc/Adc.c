#include "Adc.h"
#include <stddef.h>

void Adc_Init(void)
{
    /* TODO: initialize ADC peripheral, clocks, and default channel mapping. */
}

int Adc_ReadChannel(uint8_t channel, uint16_t *value)
{
    if (value == NULL) {
        return -1; /* invalid parameter */
    }

    /* TODO: perform ADC channel selection and synchronous conversion. */
    /* Provide a default placeholder value until hardware code is implemented. */
    *value = 0u;
    return 0;
}
#include "Adc.h"
