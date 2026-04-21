/* Autosar public header for Mcu - minimal skeleton */
#ifndef AUTOSAR_VS_MCU_H
#define AUTOSAR_VS_MCU_H

#include <stdint.h>

typedef struct {
    uint32_t placeholder;
} Mcu_ConfigType;

/* Initialize the MCU module with configuration */
void Mcu_Init(const Mcu_ConfigType* config);

/* De-initialize the MCU module */
void Mcu_DeInit(void);

/* Retrieve version information (placeholder) */
void Mcu_GetVersionInfo(void);

#endif /* AUTOSAR_VS_MCU_H */
