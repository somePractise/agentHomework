/*
 * Dio.h
 * Public BSW header for Dio module (project-level include)
 */
#ifndef AUTOSAR_VS_DIO_H
#define AUTOSAR_VS_DIO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    DIO_LOW = 0,
    DIO_HIGH = 1
} Dio_LevelType;

/** Initialize the Dio driver and software state. */
void Dio_Init(void);

/** Write a logical level to a pin. */
void Dio_WritePin(uint8_t port, uint8_t pin, Dio_LevelType level);

/** Read the logical level of a pin. */
Dio_LevelType Dio_ReadPin(uint8_t port, uint8_t pin);

#ifdef __cplusplus
}
#endif

#endif /* AUTOSAR_VS_DIO_H */
