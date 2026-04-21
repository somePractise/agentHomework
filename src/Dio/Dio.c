#include "Dio.h"

/*
 * Dio.c
 * BSW-layer DIO stub for host unit tests.
 * Flat-memory state model: index = (port << 4) | (pin & 0x0F).
 * Hardware writes live in the MCAL driver, not here.
 */

static Dio_LevelType s_pin_states[256];

void Dio_Init(void)
{
    uint16 i;
    for (i = 0u; i < 256u; i++) {
        s_pin_states[i] = DIO_LOW;
    }
}

void Dio_WritePin(uint8 port, uint8 pin, Dio_LevelType level)
{
    uint16 idx = ((uint16)port << 4u) | ((uint16)pin & 0x0Fu);
    s_pin_states[idx] = (level == DIO_HIGH) ? DIO_HIGH : DIO_LOW;
}

Dio_LevelType Dio_ReadPin(uint8 port, uint8 pin)
{
    uint16 idx = ((uint16)port << 4u) | ((uint16)pin & 0x0Fu);
    return s_pin_states[idx];
}
