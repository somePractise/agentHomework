/*
 * Adc.h
 * Public BSW header for Adc module (project-level include)
 */
#ifndef AUTOSAR_VS_ADC_H
#define AUTOSAR_VS_ADC_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize the ADC driver and hardware resources. */
void Adc_Init(void);

/**
 * Read a single ADC channel synchronously.
 * @param channel  channel index to sample
 * @param value    out parameter for raw ADC sample (0..0xFFFF)
 * @return 0 on success, non-zero on error
 */
int Adc_ReadChannel(uint8_t channel, uint16_t *value);

#ifdef __cplusplus
}
#endif

#endif /* AUTOSAR_VS_ADC_H */
