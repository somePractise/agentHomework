#include "Dio.h"

/*
 * Dio.c
 * BSW-layer Dio stub for host unit tests.
 * Flat-memory state model: index = (port << 4) | (pin & 0x0F).
 * Hardware writes live in the MCAL driver, not here.
 */

static Dio_LevelType s_pin_states[256];

void Dio_Init(void)
{
    for (int i = 0; i < (int)(sizeof(s_pin_states) / sizeof(s_pin_states[0])); ++i) {
        s_pin_states[i] = DIO_LOW;
    }
}

void Dio_WritePin(uint8_t port, uint8_t pin, Dio_LevelType level)
{
    uint16_t idx = ((uint16_t)port << 4) | (pin & 0x0Fu);
    s_pin_states[idx] = (level == DIO_HIGH) ? DIO_HIGH : DIO_LOW;
}

Dio_LevelType Dio_ReadPin(uint8_t port, uint8_t pin)
{
    uint16_t idx = ((uint16_t)port << 4) | (pin & 0x0Fu);
    return s_pin_states[idx];
}
