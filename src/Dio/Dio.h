/**
 * @file Dio.h
 * @brief BSW DIO wrapper — host-compatible stub layer
 * @details Declares the BSW-level 2-arg DIO API implemented in src/Dio/Dio.c.
 *          Target builds use the MCAL DIO directly via mcal/TC3xx/Dio/Dio.h.
 */

#ifndef DIO_BSW_H
#define DIO_BSW_H

#include "Std_Types.h"

typedef uint8 Dio_LevelType;

#define DIO_LOW  0x00u
#define DIO_HIGH 0x01u

void Dio_Init(void);
void Dio_WritePin(uint8 port, uint8 pin, Dio_LevelType level);
Dio_LevelType Dio_ReadPin(uint8 port, uint8 pin);

#endif /* DIO_BSW_H */
