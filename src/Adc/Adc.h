#ifndef ADC_H
#define ADC_H

#include <stdint.h>

/** Initialize the ADC driver and hardware resources. */
void Adc_Init(void);

/**
 * Read a single ADC channel synchronously.
 * @param channel  channel index to read
 * @param value    out parameter for raw ADC sample
 * @return 0 on success, non-zero on error
 */
int Adc_ReadChannel(uint8_t channel, uint16_t *value);

#endif /* ADC_H */
/**
 * @file Adc.h
 * @brief BSW ADC wrapper
 */

#ifndef ADC_BSW_H
#define ADC_BSW_H

#include "Std_Types.h"
#include "../../mcal/TC3xx/Adc/Adc.h"

#endif /* ADC_BSW_H */
